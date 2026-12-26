#!/usr/bin/env python3
"""Extract and prepare game GUI elements from a supplied CSR Racing 5.1.5 APK.

The extracted PNGs are embedded in the patched APK under assets/modmenu/
and loaded by ModMenu.smali at runtime. Nothing extracted is stored in the
repository itself; the base game APK is the source of these UI elements.

Usage:
  extract_gui_assets.py BASE_APK OUT_DIR

Requires:
  pip install -r requirements.txt      (UnityPy + Pillow)
"""
from __future__ import annotations

import shutil
import sys
import tempfile
import types
import zipfile
from pathlib import Path


def _stub_fmod() -> None:
    """UnityPy imports its audio exporter eagerly; fmod_toolkit has no Android build.

    Texture extraction does not touch audio, so provide a harmless stub before
    importing UnityPy on Android/Termux.
    """
    mod = types.ModuleType("fmod_toolkit")
    for name in (
        "get_pyfmodex_system_instance",
        "raw_to_wav",
        "sound_to_wav",
        "subsound_to_wav",
    ):
        setattr(mod, name, lambda *a, **k: None)
    sys.modules.setdefault("fmod_toolkit", mod)


def _load_modules():
    try:
        import UnityPy  # type: ignore
        from PIL import Image  # type: ignore
    except Exception as exc:  # pragma: no cover - dependency hint
        raise SystemExit(
            "error: UnityPy and Pillow are required to extract game GUI assets.\n"
            "       Run: pip install -r requirements.txt\n"
            f"       ({exc})"
        ) from exc
    return UnityPy, Image


# Source Texture2D names in the game's Unity assets.
NEEDED_TEXTURES = {
    "top-bar-2",
    "LogoAtlas",
    "GUIFast_BigButtons",
    "GUIFast_SmallStuff_Tint",
    "Bar_Frame",
    "Bar_Energy",
    "fuelcost_blue",
    "all-upgrades-icon",
    "PlayerProfileAtlas",
    "go_race_button",
    "Pin_battle",
    "upgrade_icon_hit",
}


def _merge_splits(data_dir: Path) -> None:
    """Reassemble Unity .splitN files (levels/sharedassets) into single files."""
    groups: dict[str, list[tuple[int, Path]]] = {}
    for path in data_dir.glob("*.split*"):
        base, _, suffix = path.name.rpartition(".split")
        try:
            part = int(suffix)
        except ValueError:
            continue
        groups.setdefault(base, []).append((part, path))
    for base, parts in groups.items():
        parts.sort()
        out = data_dir / base
        with open(out, "wb") as dst:
            for _, part_path in parts:
                with open(part_path, "rb") as src:
                    shutil.copyfileobj(src, dst)
        for _, part_path in parts:
            part_path.unlink()


def _read_textures(UnityPy, data_dir: Path, wanted: set[str]):
    """Scan the extracted Unity Data directory and return wanted Texture2D images."""
    found = {}
    for path in sorted(data_dir.iterdir()):
        if not path.is_file():
            continue
        if path.name.startswith(("globalgamemanagers", "unity default resources")):
            continue
        try:
            env = UnityPy.load(str(path))
        except Exception:
            continue
        for obj in env.objects:
            if obj.type.name != "Texture2D":
                continue
            try:
                data = obj.read()
                name = data.m_Name
            except Exception:
                continue
            if name not in wanted or name in found:
                continue
            try:
                found[name] = data.image.convert("RGBA")
            except Exception as exc:
                print(f"warning: failed to decode {name} from {path.name}: {exc}",
                      file=sys.stderr)
            if len(found) == len(wanted):
                return found
    return found


def _crop(img, box):
    return img.crop(box)


def _recolor(img, color):
    out = img.copy()
    px = out.load()
    r, g, b = color
    for y in range(out.height):
        for x in range(out.width):
            a = px[x, y][3]
            if a:
                px[x, y] = (r, g, b, a)
    return out


def _square(img, Image, size=64, margin=4):
    work = img.copy()
    work.thumbnail((size - 2 * margin, size - 2 * margin), Image.LANCZOS)
    out = Image.new("RGBA", (size, size), (0, 0, 0, 0))
    out.alpha_composite(
        work,
        ((size - work.width) // 2, (size - work.height) // 2),
    )
    return out


def _clean_mod_button(img, image_mod):
    """Remove the '+' glyph from the in-game yellow button, leaving its plate."""
    work = img.copy()
    px = work.load()
    for y in range(14, 49):
        left = px[17, y]
        right = px[47, y]
        for x in range(18, 47):
            t = (x - 17) / 30.0
            px[x, y] = tuple(
                int(left[i] * (1 - t) + right[i] * t) for i in range(3)
            ) + (255,)
    return work


def _make_header_bar(img, Image):
    """Tile the game's carbon-fibre bar texture horizontally into a header strip."""
    tile = img.convert("RGBA")
    wide = Image.new("RGBA", (tile.width * 64, tile.height), (0, 0, 0, 0))
    for i in range(64):
        wide.alpha_composite(tile, (i * tile.width, 0))
    return wide.resize((512, 128), Image.LANCZOS)


def main() -> None:
    if len(sys.argv) != 3:
        raise SystemExit(__doc__)
    apk = Path(sys.argv[1])
    out_dir = Path(sys.argv[2])
    if not apk.is_file():
        raise SystemExit(f"base APK not found: {apk}")

    _stub_fmod()
    UnityPy, Image = _load_modules()

    out_dir.mkdir(parents=True, exist_ok=True)

    with tempfile.TemporaryDirectory(prefix="csr-gui-") as tmp:
        data_dir = Path(tmp) / "Data"
        data_dir.mkdir()
        with zipfile.ZipFile(apk) as zf:
            for name in zf.namelist():
                if not name.startswith("assets/bin/Data/"):
                    continue
                rel = name[len("assets/bin/Data/"):]
                if not rel or rel.endswith("/"):
                    continue
                dst = data_dir / rel
                dst.parent.mkdir(parents=True, exist_ok=True)
                with zf.open(name) as src, open(dst, "wb") as target:
                    shutil.copyfileobj(src, target)
        _merge_splits(data_dir)
        textures = _read_textures(UnityPy, data_dir, NEEDED_TEXTURES)

    missing = sorted(NEEDED_TEXTURES - set(textures))
    if missing:
        raise SystemExit(
            "error: required game GUI textures not found in base APK: "
            + ", ".join(missing)
        )

    assets: dict[str, object] = {}
    assets["header_bar"] = _make_header_bar(textures["top-bar-2"], Image)
    assets["logo_csr"] = _crop(textures["LogoAtlas"], (0, 861, 415, 1023))
    assets["mod_button"] = _clean_mod_button(
        _crop(textures["GUIFast_BigButtons"], (0, 63, 64, 125)), Image
    )
    assets["close_x"] = _square(
        _crop(textures["GUIFast_SmallStuff_Tint"], (200, 305, 256, 360)),
        Image,
    )

    # Exact game UI button skins reversed from the GUIFast_SmallStuff_Tint
    # atlas (the same atlas used by the in-game Options screen and Confirm
    # dialog).  Each button is a 9-patch assembled from the atlas's rounded
    # left cap + 4px stretchable middle strip + horizontally mirrored right
    # cap.  ModMenu.smali stretches them with NinePatchDrawable and swaps to
    # the pressed 9-patch through a StateListDrawable.
    tint = textures["GUIFast_SmallStuff_Tint"]

    def _button9(cap_box, strip_box):
        cap = _crop(tint, cap_box)
        strip = _crop(tint, strip_box)
        right = cap.transpose(Image.FLIP_LEFT_RIGHT)
        out = Image.new(
            "RGBA", (cap.width + strip.width + right.width, cap.height),
            (0, 0, 0, 0),
        )
        out.alpha_composite(cap, (0, 0))
        out.alpha_composite(strip, (cap.width, 0))
        out.alpha_composite(right, (cap.width + strip.width, 0))
        return out

    # black glossy (Options screen normal button)
    assets["btn_black_normal"] = _button9(
        (82, 266, 98, 332), (433, 140, 437, 206)
    )
    # black flat with grey border (pressed / selected black button)
    assets["btn_black_pressed"] = _button9(
        (82, 137, 98, 203), (428, 140, 432, 206)
    )
    # cyan glossy (Confirm dialog normal button)
    assets["btn_blue_normal"] = _button9(
        (109, 260, 131, 340), (423, 134, 427, 214)
    )
    # cyan flat (Confirm dialog pressed button).  The raw pressed slice is
    # 34x72 with its body almost edge-to-edge, while the normal glowing slice
    # is 48x80 with ~9px of glow padding around the body.  Drawing both into
    # the same view bounds made the pressed state visibly larger, so pad the
    # flat tile onto the same 48x80 canvas (offset 7,4) to keep the solid
    # button body identical between normal and pressed states.
    flat = _button9((50, 135, 65, 207), (438, 138, 442, 210))
    assets["btn_blue_pressed"] = Image.new("RGBA", (48, 80), (0, 0, 0, 0))
    assets["btn_blue_pressed"].alpha_composite(flat, (7, 4))
    assets["bar_frame"] = _crop(textures["Bar_Frame"], (0, 0, 176, 44))
    assets["energy_bar"] = _crop(textures["Bar_Energy"], (0, 0, 172, 40))

    # Main menu row icons
    assets["icon_fuel"] = _square(
        _crop(textures["fuelcost_blue"], (1, 1, 63, 48)), Image
    )
    assets["icon_nitrous"] = _square(
        _crop(textures["all-upgrades-icon"], (68, 66, 102, 118)), Image
    )
    assets["icon_shift"] = _square(
        _crop(textures["PlayerProfileAtlas"], (0, 44, 57, 101)), Image
    )
    assets["icon_win"] = _square(
        _crop(textures["go_race_button"], (0, 0, 76, 48)), Image
    )
    assets["icon_daily"] = _square(
        _recolor(_crop(textures["Pin_battle"], (12, 7, 120, 79)),
                 (225, 232, 240)),
        Image,
    )

    # Resource tabs and rows
    assets["icon_cars"] = _square(
        _crop(textures["PlayerProfileAtlas"], (135, 32, 192, 88)), Image
    )
    assets["icon_upgrades"] = _square(
        _recolor(_crop(textures["upgrade_icon_hit"], (13, 27, 118, 97)),
                 (200, 225, 240)),
        Image,
    )

    # Upgrade category icons in native order:
    # Engine, Turbo, Intake, Nitrous, Body, Tires, Transmission
    upgrade_boxes = [
        (86, 16, 153, 62),     # Engine
        (172, 13, 225, 63),    # Turbo
        (0, 73, 60, 113),      # Intake
        (68, 66, 102, 118),    # Nitrous
        (114, 77, 195, 106),   # Body
        (205, 67, 256, 117),   # Tires
        (22, 16, 70, 62),      # Transmission
    ]
    for i, box in enumerate(upgrade_boxes):
        assets[f"upg_{i}"] = _square(
            _crop(textures["all-upgrades-icon"], box), Image
        )

    for name, img in assets.items():
        path = out_dir / f"{name}.png"
        img.save(path, "PNG", optimize=True)
        print(f"prepared {path.name} ({img.width}x{img.height})")
    print(f"extracted {len(assets)} game GUI assets from {apk.name}")


if __name__ == "__main__":
    main()
