#!/usr/bin/env python3
"""Verify that a modded APK only changes what the build is allowed to change.

Usage: python3 scripts/verify_apk.py BASE_APK MOD_APK

Allowed differences:
  - classes.dex replaced (must contain ModMenu)
  - lib/arm64-v8a/libmodmenu.so added (AArch64 ELF)
  - assets/modmenu/*.png game GUI elements added (PNG)
  - META-INF/* signature files changed/added/removed by signing

Every other entry must keep identical bytes and compression method, including
resources.arsc (ZIP_STORED) and lib/arm64-v8a/libil2cpp.so. The modded APK
must also have consistent local/central headers and 4-byte-aligned file data
for every ZIP_STORED entry (including resources.arsc).
"""
import hashlib
import struct
import sys
import zipfile

ALLOWED_ADDED = {"lib/arm64-v8a/libmodmenu.so"}
ALLOWED_CHANGED = {"classes.dex"}
LOCAL = struct.Struct("<IHHHHHIIIHH")
ELF_MAGIC = b"\x7fELF"
ELFCLASS64 = 2
ELFDATA2LSB = 1
EM_AARCH64 = 183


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


def local_header_info(zf: zipfile.ZipFile, info: zipfile.ZipInfo) -> tuple:
    """Read the local file header and return (data_offset, method, flags, crc, csize, usize)."""
    f = zf.fp
    f.seek(info.header_offset)
    hdr = f.read(30)
    if len(hdr) != 30:
        raise SystemExit(f"short local header for {info.filename}")
    (sig, _ver, flags, method, _mt, _md, crc, csize, usize,
     nlen, elen) = LOCAL.unpack(hdr)
    if sig != 0x04034B50:
        raise SystemExit(f"bad local header signature for {info.filename}")
    data_offset = info.header_offset + 30 + nlen + elen
    return data_offset, method, flags, crc, csize, usize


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

        if "resources.arsc" not in mod_names:
            raise SystemExit("missing resources.arsc in modded APK")
        if mod.getinfo("resources.arsc").compress_type != zipfile.ZIP_STORED:
            raise SystemExit("resources.arsc is not ZIP_STORED in modded APK")
        if base.getinfo("resources.arsc").compress_type != mod.getinfo("resources.arsc").compress_type:
            raise SystemExit("resources.arsc compression method differs from base APK")

        # Validate local headers against central directory metadata and check
        # alignment of every ZIP_STORED entry (including resources.arsc).
        arsc_offset = None
        mod_file_size = mod.fp.seek(0, 2)
        for info in mod.infolist():
            data_offset, method, flags, crc, csize, usize = local_header_info(mod, info)
            if method != info.compress_type:
                raise SystemExit(
                    f"local/central compression method mismatch for {info.filename}: "
                    f"{method} != {info.compress_type}"
                )
            if not (flags & 0x08):
                if (crc != info.CRC or csize != info.compress_size
                        or usize != info.file_size):
                    raise SystemExit(
                        f"local/central metadata mismatch for {info.filename}"
                    )
            if info.compress_type == zipfile.ZIP_STORED:
                if data_offset + info.compress_size > mod_file_size:
                    raise SystemExit(f"entry data out of bounds: {info.filename}")
                # Signature files are rewritten by the signing step and are not
                # part of the APK payload alignment requirements.
                if not is_signature_entry(info.filename) and data_offset % 4 != 0:
                    raise SystemExit(
                        f"stored entry not 4-byte aligned: {info.filename} "
                        f"(data offset {data_offset})"
                    )
            if info.filename == "resources.arsc":
                arsc_offset = data_offset
        if arsc_offset is None:
            raise SystemExit("resources.arsc was not checked")
        if arsc_offset % 4 != 0:
            raise SystemExit(
                f"resources.arsc data offset is not 4-byte aligned: {arsc_offset}"
            )

        dex = mod.read("classes.dex")
        if not dex.startswith(b"dex\n"):
            raise SystemExit("classes.dex does not have a DEX header")
        if b"Lcom/bossalien/racer01/ModMenu;" not in dex:
            raise SystemExit("classes.dex does not contain ModMenu")
        if b"Lcom/bossalien/racer01/ModMenu$LangListener;" not in dex:
            raise SystemExit("classes.dex does not contain ModMenu$LangListener")
        for native_method in (
            b"nativeInit",
            b"nativeSetFlag",
            b"nativeGetFlag",
            b"nativeSetNumber",
            b"nativeGetCarCount",
            b"nativeGetCarName",
            b"nativeIsCarOwned",
            b"nativeGiveCar",
            b"nativeRevokeCar",
            b"nativeGiveAllCars",
            b"nativeRevokeAllCars",
            b"nativeGetUpgradeCount",
            b"nativeGetUpgradeName",
            b"nativeGetUpgradeLevel",
            b"nativeSetUpgradeLevel",
            b"nativeGiveAllUpgrades",
            b"nativeRevokeAllUpgrades",
            b"nativeGiveAllCarsUpgrades",
            b"nativeRevokeAllCarsUpgrades",
            b"nativeGetSelectedCarName",
            b"nativeInstantProgress",
        ):
            if native_method not in dex:
                raise SystemExit(
                    f"classes.dex does not contain {native_method.decode()} native method"
                )
        if b"Lcom/bossalien/racer01/CSRPlayerActivity;" not in dex:
            raise SystemExit("classes.dex does not contain CSRPlayerActivity")

        so_info = mod.getinfo("lib/arm64-v8a/libmodmenu.so")
        with mod.open(so_info) as f:
            ehdr = f.read(20)
        if len(ehdr) < 20 or not ehdr.startswith(ELF_MAGIC):
            raise SystemExit("libmodmenu.so is not an ELF file")
        if ehdr[4] != ELFCLASS64:
            raise SystemExit("libmodmenu.so is not a 64-bit ELF")
        if ehdr[5] != ELFDATA2LSB:
            raise SystemExit("libmodmenu.so is not a little-endian ELF")
        e_machine = struct.unpack_from("<H", ehdr, 18)[0]
        if e_machine != EM_AARCH64:
            raise SystemExit(
                f"libmodmenu.so is not AArch64 ELF (e_machine={e_machine})"
            )

        if base.read("classes.dex") == dex:
            raise SystemExit("classes.dex was not modified")

        print("verified: only classes.dex changed; libmodmenu.so and GUI assets added")
        print(f"  entries: {len(base_names)} -> {len(mod_names)}")
        print("  resources.arsc: ZIP_STORED, 4-byte aligned, identical to base")
        print("  libil2cpp.so: identical to base")
        print(f"  classes.dex: {len(dex):,} bytes, ModMenu present")
        print(f"  libmodmenu.so: {so_info.file_size:,} bytes, AArch64 ELF")
        print(f"  game GUI assets: {len(gui_assets)} PNG files under assets/modmenu/")


if __name__ == "__main__":
    main()
