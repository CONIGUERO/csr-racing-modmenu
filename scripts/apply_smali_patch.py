#!/usr/bin/env python3
"""Install ModMenu.smali into a baksmali tree and patch CSRPlayerActivity.onCreate.

Usage: python3 scripts/apply_smali_patch.py [SMALI_ROOT]
Default SMALI_ROOT: build/work/smali
"""
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
MODMENU_SMALI = ROOT / "modmenu" / "ModMenu.smali"
TARGET_DIR = Path("com/bossalien/racer01")
ATTACH_CALL = "    invoke-static {p0}, Lcom/bossalien/racer01/ModMenu;->attach(Landroid/app/Activity;)V\n"


def main() -> None:
    if not MODMENU_SMALI.is_file():
        raise SystemExit(f"missing {MODMENU_SMALI}")
    root = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("build/work/smali")
    pkg = root / TARGET_DIR
    if not pkg.is_dir():
        raise SystemExit(f"missing package dir: {pkg}")

    dst = pkg / "ModMenu.smali"
    dst.write_text(MODMENU_SMALI.read_text())
    print(f"installed {dst}")

    act = pkg / "CSRPlayerActivity.smali"
    if not act.is_file():
        raise SystemExit(f"missing {act} (is this the CSR Racing 5.1.5 base APK?)")
    text = act.read_text()
    if "ModMenu;->attach(Landroid/app/Activity;)V" in text:
        print(f"CSRPlayerActivity already patched: {act}")
        return

    needle = (
        '    const-string p1, "onCreate END"\n'
        "\n"
        "    invoke-static {v0, p1}, Landroid/util/Log;->d(Ljava/lang/String;Ljava/lang/String;)I\n"
        "\n"
        "    return-void\n"
        ".end method\n"
        "\n"
        ".method public onDestroy()V"
    )
    replacement = (
        '    const-string p1, "onCreate END"\n'
        "\n"
        "    invoke-static {v0, p1}, Landroid/util/Log;->d(Ljava/lang/String;Ljava/lang/String;)I\n"
        "\n"
        + ATTACH_CALL
        + "\n"
        "    return-void\n"
        ".end method\n"
        "\n"
        ".method public onDestroy()V"
    )
    count = text.count(needle)
    if count != 1:
        raise SystemExit(
            f"CSRPlayerActivity onCreate anchor not found exactly once (count={count})"
        )
    act.write_text(text.replace(needle, replacement))
    print(f"patched {act}")


if __name__ == "__main__":
    main()
