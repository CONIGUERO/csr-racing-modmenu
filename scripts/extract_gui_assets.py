#!/usr/bin/env python3
"""Extract and prepare game GUI elements from a supplied CSR Racing 5.1.5 APK.

The extracted PNGs are embedded in the patched APK under assets/modmenu/
and loaded by ModMenu.java at runtime. Nothing extracted is stored in the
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
    "GUIFast_SmallStuff_Tint",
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




def _make_toggle_switch(on: bool, Image):
    """Render the ON/OFF switch artwork at 46x26dp (184x104 px).

    The OFF track reproduces the pressed BACK button's vertical gradient from
    the game HUD (near-black #040404 at the top to #2e2e2e at the bottom), with
    a thin gunmetal bevel rim and a brushed-steel dome knob.  ON mirrors that
    shading structure in the game's blue palette: a deep teal-to-cyan vertical
    gradient with a bright cyan rim and an ice-cyan dome knob.
    """
    import math
    from PIL import ImageChops, ImageDraw, ImageFilter

    def lerp(a, b, t):
        return tuple(int(round(a[i] + (b[i] - a[i]) * t)) for i in range(4))

    def grad_at(stops, t):
        for i in range(len(stops) - 1):
            p0, c0 = stops[i]
            p1, c1 = stops[i + 1]
            if p0 <= t <= p1:
                tt = (t - p0) / (p1 - p0) if p1 > p0 else 0.0
                return lerp(c0, c1, tt)
        return stops[-1][1]

    def vgrad(w, h, stops):
        out = Image.new("RGBA", (w, h))
        px = out.load()
        for y in range(h):
            color = grad_at(stops, y / max(1, h - 1))
            for x in range(w):
                px[x, y] = color
        return out

    def rounded_mask(box, radius):
        mask = Image.new("L", (W, H), 0)
        ImageDraw.Draw(mask).rounded_rectangle(
            [box[0] * S, box[1] * S, box[2] * S, box[3] * S],
            radius=radius * S, fill=255,
        )
        return mask

    S = 12
    W, H = 46 * S, 26 * S
    img = Image.new("RGBA", (W, H), (0, 0, 0, 0))

    # Capsule track: 0.8dp inset horizontally, 1.0dp vertically.
    x0, y0, x1, y1 = 0.8, 1.0, 45.2, 25.0
    radius = 12.0
    outer = rounded_mask((x0, y0, x1, y1), radius)
    inner = rounded_mask((x0 + 0.95, y0 + 0.95, x1 - 0.95, y1 - 0.95),
                         radius - 0.95)

    if on:
        # Blue counterpart sharing OFF's dark-top -> brighter-bottom ramp.
        track_stops = [
            (0.0, (10, 74, 102, 255)),
            (0.35, (18, 100, 134, 255)),
            (0.65, (38, 144, 182, 255)),
            (1.0, (92, 208, 244, 255)),
        ]
        rim_stops = [
            (0.0, (164, 238, 255, 240)),
            (0.45, (86, 182, 216, 235)),
            (1.0, (30, 112, 152, 240)),
        ]
        inner_shadow_alpha = 35
        inner_line = (2, 36, 54, 90)
        knob_stops = [
            (0.0, (238, 254, 255, 255)),
            (0.30, (196, 243, 255, 255)),
            (0.62, (126, 216, 246, 255)),
            (0.86, (70, 165, 208, 255)),
            (1.0, (38, 118, 160, 255)),
        ]
        knob_rim_top = (255, 255, 255, 245)
        knob_rim_bottom = (18, 96, 136, 255)
        knob_outline = (10, 64, 92, 255)
        knob_highlight = 0.22
    else:
        # Sampled from the pressed BACK button in the game HUD.
        track_stops = [
            (0.0, (4, 4, 4, 255)),
            (0.35, (15, 15, 15, 255)),
            (0.65, (28, 28, 28, 255)),
            (1.0, (46, 46, 46, 255)),
        ]
        rim_stops = [
            (0.0, (118, 124, 132, 235)),
            (0.45, (64, 68, 74, 215)),
            (1.0, (30, 32, 36, 225)),
        ]
        inner_shadow_alpha = 70
        inner_line = (0, 0, 0, 90)
        knob_stops = [
            (0.0, (214, 222, 232, 255)),
            (0.30, (177, 187, 200, 255)),
            (0.62, (124, 136, 151, 255)),
            (0.86, (83, 93, 106, 255)),
            (1.0, (58, 66, 77, 255)),
        ]
        knob_rim_top = (245, 249, 255, 230)
        knob_rim_bottom = (34, 39, 46, 255)
        knob_outline = (20, 24, 30, 255)
        knob_highlight = 0.18

    # Track fill.
    fill = vgrad(W, H, track_stops)
    fill.putalpha(outer)
    img = Image.alpha_composite(img, fill)

    # Soft inner shadow along the top edge of the capsule.
    shadow = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    sp = shadow.load()
    for y in range(H):
        a = int(inner_shadow_alpha * max(0.0, 1.0 - (y / max(1, H - 1)) / 0.12))
        if a:
            for x in range(W):
                sp[x, y] = (0, 0, 0, a)
    shadow.putalpha(ImageChops.multiply(shadow.getchannel("A"), outer))
    img = Image.alpha_composite(img, shadow)

    # Beveled rim and thin dark inner line.
    rim = vgrad(W, H, rim_stops)
    rim.putalpha(ImageChops.subtract(outer, inner))
    img = Image.alpha_composite(img, rim)

    inner_line_mask = ImageChops.subtract(
        inner,
        rounded_mask((x0 + 1.28, y0 + 1.28, x1 - 1.28, y1 - 1.28),
                     radius - 1.28),
    )
    line = Image.new("RGBA", (W, H), inner_line)
    img = Image.alpha_composite(img, Image.composite(line, Image.new(
        "RGBA", (W, H), (0, 0, 0, 0)), inner_line_mask))

    # Knob: left when OFF, right when ON.
    cx = 33.2 if on else 12.8
    cy = 13.0
    r = 8.4
    R = r * S
    cxp, cyp = cx * S, cy * S

    # Tight drop shadow clipped to the track.
    sh = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    ImageDraw.Draw(sh).ellipse(
        [(cx - r - 0.2) * S, (cy - r + 0.7) * S,
         (cx + r + 0.2) * S, (cy + r + 1.1) * S],
        fill=(0, 0, 0, 130),
    )
    sh = sh.filter(ImageFilter.GaussianBlur(0.55 * S))
    sh.putalpha(ImageChops.multiply(sh.getchannel("A"), inner))
    img = Image.alpha_composite(img, sh)

    # Per-pixel dome shading clipped to the knob circle.
    kbody = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    kpx = kbody.load()
    for yy in range(int(cyp - R), int(cyp + R) + 1):
        for xx in range(int(cxp - R), int(cxp + R) + 1):
            dx = (xx - cxp) / R
            dy = (yy - cyp) / R
            d2 = dx * dx + dy * dy
            if d2 > 1.0:
                continue
            color = grad_at(knob_stops, (dy + 1.0) / 2.0)
            hd = math.hypot(dx + 0.30, dy + 0.36)
            glow = max(0.0, 1.0 - hd / 1.05)
            glow *= glow
            edge = max(0.0, 1.0 - math.sqrt(d2))
            a = min(1.0, glow * knob_highlight * (0.35 + 0.65 * edge))
            color = lerp(color, (255, 255, 255, 255), a)
            dark = min(0.25, max(0.0, dy - 0.3) * 0.35)
            color = lerp(color, (0, 0, 0, 255), dark)
            kpx[xx, yy] = color

    kmask = Image.new("L", (W, H), 0)
    ImageDraw.Draw(kmask).ellipse(
        [cxp - R, cyp - R, cxp + R, cyp + R], fill=255
    )
    kbody.putalpha(kmask)

    # Thin gradient rim inside the knob edge and crisp outer outline.
    krim_mask = Image.new("L", (W, H), 0)
    inset = R - 0.8 * S
    ImageDraw.Draw(krim_mask).ellipse(
        [cxp - inset, cyp - inset, cxp + inset, cyp + inset], fill=255
    )
    krim_ring = ImageChops.subtract(kmask, krim_mask)
    krim = vgrad(W, H, [(0.0, knob_rim_top), (1.0, knob_rim_bottom)])
    krim.putalpha(krim_ring)
    kout = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    ImageDraw.Draw(kout).ellipse(
        [cxp - R, cyp - R, cxp + R, cyp + R],
        outline=knob_outline, width=max(1, int(0.55 * S)),
    )
    img = Image.alpha_composite(img, kbody)
    img = Image.alpha_composite(img, krim)
    img = Image.alpha_composite(img, kout)
    return img.resize((184, 104), Image.LANCZOS)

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
    assets["close_x"] = _square(
        _crop(textures["GUIFast_SmallStuff_Tint"], (200, 305, 256, 360)),
        Image,
    )

    # Exact game UI button skins reversed from the GUIFast_SmallStuff_Tint
    # atlas (the same atlas used by the in-game Options screen and Confirm
    # dialog).  Each button is a 9-patch assembled from the atlas's rounded
    # left cap + 4px stretchable middle strip + horizontally mirrored right
    # cap.  ModMenu.java stretches them with NinePatchDrawable and swaps to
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

    # Main-panel toggle switches (46x26dp).  Dedicated clean switch design:
    # OFF reproduces the pressed BACK button's dark vertical gradient
    # (#040404 -> #2e2e2e) with a beveled gunmetal rim and brushed-steel dome
    # knob; ON is the matching cyan/blue counterpart with bright cyan rim and
    # ice-cyan dome knob.
    assets["toggle_off"] = _make_toggle_switch(False, Image)
    assets["toggle_on"] = _make_toggle_switch(True, Image)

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
