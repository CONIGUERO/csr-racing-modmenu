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
MODMENU_LISTENER_SMALI = ROOT / "modmenu" / "ModMenu$LangListener.smali"
TARGET_DIR = Path("com/bossalien/racer01")
ATTACH_CALL = "    invoke-static {p0}, Lcom/bossalien/racer01/ModMenu;->attach(Landroid/app/Activity;)V\n"


def patch_notification_client(pkg: Path) -> None:
    """Shorten the synchronous 500 ms IPC waits in the notification client.

    Dialog/cutscene screen changes cause the game to synchronously add/remove
    local notifications from Unity's main thread. Each call blocks up to 500 ms
    waiting for CSRNotificationService; on a cold service that is 2.5-5 s of
    frozen UI before a narrative scene appears. The Intent is still delivered
    asynchronously and a timeout already falls back to 0, so cap the wait at
    50 ms instead. This preserves the service response when it is ready quickly
    while bounding the worst-case stall.
    """
    client = pkg / "l.smali"
    if not client.is_file():
        raise SystemExit(f"missing notification client: {client}")
    text = client.read_text()
    if "what.ordinal() = " not in text:
        raise SystemExit(f"unexpected notification client layout: {client}")
    # Match only the three wait-loop / FutureTask.get timeout constants used by
    # CSRNotificationServiceClient (methods b, c, and f).
    import re
    pattern = re.compile(r"(const-wide/16\s+v\d+,\s*)0x1f4\b")
    patched_pattern = re.compile(r"const-wide/16\s+v\d+,\s*0x32\b")
    new_text, count = pattern.subn(r"\g<1>0x32", text)
    patched_count = len(patched_pattern.findall(text))
    if count == 3 and patched_count == 0:
        client.write_text(new_text)
        print(f"patched notification client timeouts (500 ms -> 50 ms): {client}")
        return
    if count == 0 and patched_count == 3:
        print(f"notification client timeouts already patched: {client}")
        return
    raise SystemExit(
        f"unexpected notification client timeout constants in {client}: "
        f"found {count} at 0x1f4 (expected 3) and {patched_count} already at 0x32"
    )


def patch_language_override(pkg: Path) -> None:
    """Make CSRPlayerActivity.getLanguages(int) honor the mod language override.

    The game asks the Java activity for the system locale via
    getLanguages(1); AndroidPlatform/Unity then passes that string into
    LocalisationManager.LanguageCodeToISO6391. Return the user-selected mod
    locale (if any) instead of Locale.getDefault(), allowing the app language
    to differ from the phone language.
    """
    act = pkg / "CSRPlayerActivity.smali"
    if not act.is_file():
        raise SystemExit(f"missing CSRPlayerActivity: {act}")
    text = act.read_text()
    if "ModMenu;->getLanguageOverride" in text:
        print(f"CSRPlayerActivity language override already patched: {act}")
        return
    needle = (
        "    :cond_6\n"
        "    invoke-static {}, Ljava/util/Locale;->getDefault()Ljava/util/Locale;\n"
    )
    replacement = (
        "    :cond_6\n"
        "    invoke-static {p0}, Lcom/bossalien/racer01/ModMenu;->getLanguageOverride(Landroid/content/Context;)Ljava/lang/String;\n"
        "\n"
        "    move-result-object v0\n"
        "\n"
        "    if-eqz v0, :no_language_override\n"
        "\n"
        "    return-object v0\n"
        "\n"
        "    :no_language_override\n"
        "    invoke-static {}, Ljava/util/Locale;->getDefault()Ljava/util/Locale;\n"
    )
    count = text.count(needle)
    if count != 1:
        raise SystemExit(
            f"expected getLanguages Locale.getDefault anchor once in {act}, found {count}"
        )
    act.write_text(text.replace(needle, replacement))
    print(f"patched getLanguages system-locale override: {act}")


def main() -> None:
    if not MODMENU_SMALI.is_file():
        raise SystemExit(f"missing {MODMENU_SMALI}")
    if not MODMENU_LISTENER_SMALI.is_file():
        raise SystemExit(f"missing {MODMENU_LISTENER_SMALI}")
    root = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("build/work/smali")
    pkg = root / TARGET_DIR
    if not pkg.is_dir():
        raise SystemExit(f"missing package dir: {pkg}")

    dst = pkg / "ModMenu.smali"
    dst.write_text(MODMENU_SMALI.read_text())
    print(f"installed {dst}")

    listener_dst = pkg / "ModMenu$LangListener.smali"
    listener_dst.write_text(MODMENU_LISTENER_SMALI.read_text())
    print(f"installed {listener_dst}")

    patch_notification_client(pkg)
    patch_language_override(pkg)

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
