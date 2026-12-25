#!/usr/bin/env python3
"""Verify that a modded APK only changes what the build is allowed to change.

Usage: python3 scripts/verify_apk.py BASE_APK MOD_APK

Allowed differences:
  - classes.dex replaced (must contain ModMenu)
  - lib/arm64-v8a/libmodmenu.so added (ELF)
  - assets/modmenu/*.png game GUI elements added (PNG)
  - META-INF/* signature files changed/added/removed by signing

Every other entry must keep identical bytes and compression method, including
resources.arsc (ZIP_STORED) and lib/arm64-v8a/libil2cpp.so.
"""
import hashlib
import sys
import zipfile

ALLOWED_ADDED = {"lib/arm64-v8a/libmodmenu.so"}
ALLOWED_CHANGED = {"classes.dex"}


def digest(zf: zipfile.ZipFile, name: str) -> str:
    h = hashlib.sha256()
    with zf.open(name) as f:
        while True:
            chunk = f.read(1024 * 1024)
            if not chunk:
                break
            h.update(chunk)
    return h.hexdigest()


def is_signature_entry(name: str) -> bool:
    return name.startswith("META-INF/") and (
        name == "META-INF/MANIFEST.MF"
        or name.endswith((".SF", ".RSA", ".DSA", ".EC"))
    )


def is_gui_asset_entry(name: str) -> bool:
    return (
        name.startswith("assets/modmenu/")
        and name.endswith(".png")
        and "/" not in name[len("assets/modmenu/"):]
    )


def main() -> None:
    if len(sys.argv) != 3:
        raise SystemExit(__doc__)
    base_path, mod_path = sys.argv[1], sys.argv[2]
    with zipfile.ZipFile(base_path) as base, zipfile.ZipFile(mod_path) as mod:
        base_names = set(base.namelist())
        mod_names = set(mod.namelist())

        added = mod_names - base_names
        removed = base_names - mod_names
        bad_added = {
            n for n in added
            if n not in ALLOWED_ADDED
            and not is_gui_asset_entry(n)
            and not is_signature_entry(n)
        }
        bad_removed = {n for n in removed if not is_signature_entry(n)}
        if bad_added:
            raise SystemExit(f"unexpected added entries: {sorted(bad_added)}")
        if bad_removed:
            raise SystemExit(f"unexpected removed entries: {sorted(bad_removed)}")
        for required in ALLOWED_ADDED:
            if required not in mod_names:
                raise SystemExit(f"missing expected entry: {required}")

        gui_assets = sorted(n for n in added if is_gui_asset_entry(n))
        if not gui_assets:
            raise SystemExit("missing assets/modmenu/*.png game GUI assets")
        for name in gui_assets:
            if not mod.read(name).startswith(b"\x89PNG\r\n\x1a\n"):
                raise SystemExit(f"not a valid PNG: {name}")

        changed = []
        for name in sorted(base_names & mod_names):
            if name in ALLOWED_CHANGED or is_signature_entry(name):
                continue
            bi, mi = base.getinfo(name), mod.getinfo(name)
            if bi.compress_type != mi.compress_type:
                raise SystemExit(
                    f"compression method changed for {name}: "
                    f"{bi.compress_type} -> {mi.compress_type}"
                )
            if bi.file_size != mi.file_size or bi.CRC != mi.CRC:
                raise SystemExit(f"entry changed unexpectedly: {name}")
            if digest(base, name) != digest(mod, name):
                raise SystemExit(f"entry changed unexpectedly: {name}")

        for name in ALLOWED_CHANGED:
            if name not in base_names or name not in mod_names:
                raise SystemExit(f"missing {name} in base or modded APK")
            changed.append(name)

        if mod.getinfo("resources.arsc").compress_type != zipfile.ZIP_STORED:
            raise SystemExit("resources.arsc is not ZIP_STORED in modded APK")
        if base.getinfo("resources.arsc").compress_type != mod.getinfo("resources.arsc").compress_type:
            raise SystemExit("resources.arsc compression method differs from base APK")

        dex = mod.read("classes.dex")
        if not dex.startswith(b"dex\n"):
            raise SystemExit("classes.dex does not have a DEX header")
        if b"Lcom/bossalien/racer01/ModMenu;" not in dex:
            raise SystemExit("classes.dex does not contain ModMenu")
        if b"Lcom/bossalien/racer01/CSRPlayerActivity;" not in dex:
            raise SystemExit("classes.dex does not contain CSRPlayerActivity")

        so = mod.read("lib/arm64-v8a/libmodmenu.so")
        if not so.startswith(b"\x7fELF"):
            raise SystemExit("libmodmenu.so is not an ELF file")

        if base.read("classes.dex") == dex:
            raise SystemExit("classes.dex was not modified")

        print("verified: only classes.dex changed; libmodmenu.so and GUI assets added")
        print(f"  entries: {len(base_names)} -> {len(mod_names)}")
        print("  resources.arsc: ZIP_STORED, identical to base")
        print("  libil2cpp.so: identical to base")
        print(f"  classes.dex: {len(dex):,} bytes, ModMenu present")
        print(f"  libmodmenu.so: {len(so):,} bytes")
        print(f"  game GUI assets: {len(gui_assets)} PNG files under assets/modmenu/")


if __name__ == "__main__":
    main()
