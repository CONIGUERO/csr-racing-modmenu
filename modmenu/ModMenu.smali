.class public Lcom/bossalien/racer01/ModMenu;
.super Ljava/lang/Object;
.source "ModMenu.java"

.implements Landroid/view/View$OnClickListener;
.implements Landroid/view/View$OnTouchListener;
.implements Ljava/lang/Runnable;


# static fields
.field private static final TAG:Ljava/lang/String; = "CSRModMenu"

.field private static final CFG_NAME:Ljava/lang/String; = "modmenu.cfg"

.field private static final FLAG_COUNT:I = 0x4

.field private static final VALID_MASK:I = 0x59

.field private static KEYS:[Ljava/lang/String;

.field private static LABELS:[Ljava/lang/String;

.field private static IDS:[I

.field private static ICON_NAMES:[Ljava/lang/String;

.field private static UPG_ICON_NAMES:[Ljava/lang/String;

.field private static LANGUAGE_CODES:[Ljava/lang/String;

.field private static LANGUAGE_LABELS:[Ljava/lang/String;

.field private static sLanguageCode:Ljava/lang/String;

.field private static sLanguageLoaded:Z

.field private static sAttached:Z

.field private static sNativeLoaded:Z

.field private static sActivity:Landroid/app/Activity;

.field private static sInstance:Lcom/bossalien/racer01/ModMenu;


# instance fields
.field private activity:Landroid/app/Activity;

.field private density:F

.field private floatingButton:Landroid/widget/Button;

.field private panel:Landroid/widget/LinearLayout;

.field private statusView:Landroid/widget/TextView;

.field private cbs:[Landroid/widget/CheckBox;

.field private btnClose:Landroid/widget/Button;

.field private btnCloseX:Landroid/widget/TextView;

.field private btnResources:Landroid/widget/Button;
.field private btnInstantProgress:Landroid/widget/Button;
.field private btnLanguage:Landroid/widget/Button;

.field private panelVisible:Z

.field private downRawX:F

.field private downRawY:F

.field private startX:F

.field private startY:F

.field private dragging:Z

.field private touchSlop:I

.field private resourcePanel:Landroid/widget/LinearLayout;

.field private resourceStatusView:Landroid/widget/TextView;

.field private resourceControls:Landroid/widget/LinearLayout;

.field private resourceScroll:Landroid/widget/ScrollView;

.field private resourceContent:Landroid/widget/LinearLayout;

.field private btnResCars:Landroid/widget/Button;

.field private btnResUpgrades:Landroid/widget/Button;

.field private btnResBack:Landroid/widget/Button;

.field private btnResClose:Landroid/widget/Button;

.field private resourceVisible:Z

.field private resourceTab:I

.field private carPage:I


.method static constructor <clinit>()V
    .locals 5

    const/4 v0, 0x4

    new-array v1, v0, [Ljava/lang/String;

    const/4 v2, 0x0
    const-string v3, "fuel"
    aput-object v3, v1, v2

    const/4 v2, 0x1
    const-string v3, "nitrous"
    aput-object v3, v1, v2

    const/4 v2, 0x2
    const-string v3, "autoshift"
    aput-object v3, v1, v2

    const/4 v2, 0x3
    const-string v3, "dailybattle"
    aput-object v3, v1, v2

    sput-object v1, Lcom/bossalien/racer01/ModMenu;->KEYS:[Ljava/lang/String;

    new-array v1, v0, [Ljava/lang/String;

    const/4 v2, 0x0
    const-string v3, "Infinite Fuel"
    aput-object v3, v1, v2

    const/4 v2, 0x1
    const-string v3, "Unlimited Super Nitrous"
    aput-object v3, v1, v2

    const/4 v2, 0x2
    const-string v3, "Auto Perfect Shift"
    aput-object v3, v1, v2

    const/4 v2, 0x3
    const-string v3, "Fix Daily Battle"
    aput-object v3, v1, v2

    sput-object v1, Lcom/bossalien/racer01/ModMenu;->LABELS:[Ljava/lang/String;

    new-array v1, v0, [I

    const/4 v2, 0x0
    const/4 v3, 0x0
    aput v3, v1, v2

    const/4 v2, 0x1
    const/4 v3, 0x3
    aput v3, v1, v2

    const/4 v2, 0x2
    const/4 v3, 0x4
    aput v3, v1, v2

    const/4 v2, 0x3
    const/4 v3, 0x6
    aput v3, v1, v2

    sput-object v1, Lcom/bossalien/racer01/ModMenu;->IDS:[I

    const/4 v0, 0x4
    new-array v1, v0, [Ljava/lang/String;
    const/4 v2, 0x0
    const-string v3, "icon_fuel"
    aput-object v3, v1, v2
    const/4 v2, 0x1
    const-string v3, "icon_nitrous"
    aput-object v3, v1, v2
    const/4 v2, 0x2
    const-string v3, "icon_shift"
    aput-object v3, v1, v2
    const/4 v2, 0x3
    const-string v3, "icon_daily"
    aput-object v3, v1, v2
    sput-object v1, Lcom/bossalien/racer01/ModMenu;->ICON_NAMES:[Ljava/lang/String;

    const/4 v0, 0x7
    new-array v1, v0, [Ljava/lang/String;
    const/4 v2, 0x0
    const-string v3, "upg_0"
    aput-object v3, v1, v2
    const/4 v2, 0x1
    const-string v3, "upg_1"
    aput-object v3, v1, v2
    const/4 v2, 0x2
    const-string v3, "upg_2"
    aput-object v3, v1, v2
    const/4 v2, 0x3
    const-string v3, "upg_3"
    aput-object v3, v1, v2
    const/4 v2, 0x4
    const-string v3, "upg_4"
    aput-object v3, v1, v2
    const/4 v2, 0x5
    const-string v3, "upg_5"
    aput-object v3, v1, v2
    const/4 v2, 0x6
    const-string v3, "upg_6"
    aput-object v3, v1, v2
    sput-object v1, Lcom/bossalien/racer01/ModMenu;->UPG_ICON_NAMES:[Ljava/lang/String;

    const/16 v0, 0xb
    new-array v1, v0, [Ljava/lang/String;

    const/4 v2, 0x0
    const-string v3, ""
    aput-object v3, v1, v2

    const/4 v2, 0x1
    const-string v3, "en_US"
    aput-object v3, v1, v2

    const/4 v2, 0x2
    const-string v3, "de_DE"
    aput-object v3, v1, v2

    const/4 v2, 0x3
    const-string v3, "es_ES"
    aput-object v3, v1, v2

    const/4 v2, 0x4
    const-string v3, "fr_FR"
    aput-object v3, v1, v2

    const/4 v2, 0x5
    const-string v3, "it_IT"
    aput-object v3, v1, v2

    const/4 v2, 0x6
    const-string v3, "ja_JP"
    aput-object v3, v1, v2

    const/4 v2, 0x7
    const-string v3, "ko_KR"
    aput-object v3, v1, v2

    const/16 v2, 0x8
    const-string v3, "pt_BR"
    aput-object v3, v1, v2

    const/16 v2, 0x9
    const-string v3, "ru_RU"
    aput-object v3, v1, v2

    const/16 v2, 0xa
    const-string v3, "zh_CN"
    aput-object v3, v1, v2

    sput-object v1, Lcom/bossalien/racer01/ModMenu;->LANGUAGE_CODES:[Ljava/lang/String;

    const/16 v0, 0xb
    new-array v1, v0, [Ljava/lang/String;

    const/4 v2, 0x0
    const-string v3, "System default"
    aput-object v3, v1, v2

    const/4 v2, 0x1
    const-string v3, "English"
    aput-object v3, v1, v2

    const/4 v2, 0x2
    const-string v3, "German"
    aput-object v3, v1, v2

    const/4 v2, 0x3
    const-string v3, "Spanish"
    aput-object v3, v1, v2

    const/4 v2, 0x4
    const-string v3, "French"
    aput-object v3, v1, v2

    const/4 v2, 0x5
    const-string v3, "Italian"
    aput-object v3, v1, v2

    const/4 v2, 0x6
    const-string v3, "Japanese"
    aput-object v3, v1, v2

    const/4 v2, 0x7
    const-string v3, "Korean"
    aput-object v3, v1, v2

    const/16 v2, 0x8
    const-string v3, "Portuguese (Brazil)"
    aput-object v3, v1, v2

    const/16 v2, 0x9
    const-string v3, "Russian"
    aput-object v3, v1, v2

    const/16 v2, 0xa
    const-string v3, "Chinese"
    aput-object v3, v1, v2

    sput-object v1, Lcom/bossalien/racer01/ModMenu;->LANGUAGE_LABELS:[Ljava/lang/String;

    const-string v0, ""
    sput-object v0, Lcom/bossalien/racer01/ModMenu;->sLanguageCode:Ljava/lang/String;

    const/4 v0, 0x0
    sput-boolean v0, Lcom/bossalien/racer01/ModMenu;->sLanguageLoaded:Z
    sput-boolean v0, Lcom/bossalien/racer01/ModMenu;->sAttached:Z
    sput-boolean v0, Lcom/bossalien/racer01/ModMenu;->sNativeLoaded:Z

    :try_start_0
    const-string v0, "modmenu"
    invoke-static {v0}, Ljava/lang/System;->loadLibrary(Ljava/lang/String;)V

    const/4 v0, 0x1
    sput-boolean v0, Lcom/bossalien/racer01/ModMenu;->sNativeLoaded:Z
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    goto :goto_0

    :catch_0
    move-exception v0

    const/4 v1, 0x0
    sput-boolean v1, Lcom/bossalien/racer01/ModMenu;->sNativeLoaded:Z

    const-string v1, "CSRModMenu"
    const-string v2, "libmodmenu load failed (config fallback only)"
    invoke-static {v1, v2, v0}, Landroid/util/Log;->w(Ljava/lang/String;Ljava/lang/String;Ljava/lang/Throwable;)I

    :goto_0
    return-void
.end method

.method private constructor <init>()V
    .locals 0

    invoke-direct {p0}, Ljava/lang/Object;-><init>()V

    return-void
.end method


# native methods
.method public static native nativeInit()V
.end method

.method public static native nativeSetFlag(II)V
.end method

.method public static native nativeGetFlag(I)I
.end method

.method public static native nativeSetNumber(II)V
.end method

.method public static native nativeGetCarCount()I
.end method

.method public static native nativeGetCarName(I)Ljava/lang/String;
.end method

.method public static native nativeIsCarOwned(I)I
.end method

.method public static native nativeGiveCar(I)V
.end method

.method public static native nativeRevokeCar(I)V
.end method

.method public static native nativeGiveAllCars()V
.end method

.method public static native nativeRevokeAllCars()V
.end method

.method public static native nativeGetUpgradeCount()I
.end method

.method public static native nativeGetUpgradeName(I)Ljava/lang/String;
.end method

.method public static native nativeGetUpgradeLevel(I)I
.end method

.method public static native nativeSetUpgradeLevel(II)V
.end method

.method public static native nativeGiveAllUpgrades()V
.end method

.method public static native nativeRevokeAllUpgrades()V
.end method

.method public static native nativeGiveAllCarsUpgrades()V
.end method

.method public static native nativeRevokeAllCarsUpgrades()V
.end method

.method public static native nativeGetSelectedCarName()Ljava/lang/String;
.end method

.method public static native nativeInstantProgress()I
.end method


# virtual / static entry points
.method public static attach(Landroid/app/Activity;)V
    .locals 4

    if-eqz p0, :ret

    sget-boolean v0, Lcom/bossalien/racer01/ModMenu;->sAttached:Z
    if-nez v0, :ret

    const/4 v0, 0x1
    sput-boolean v0, Lcom/bossalien/racer01/ModMenu;->sAttached:Z
    sput-object p0, Lcom/bossalien/racer01/ModMenu;->sActivity:Landroid/app/Activity;

    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->callNativeInit()V

    :try_start_0
    new-instance v0, Lcom/bossalien/racer01/ModMenu;
    invoke-direct {v0}, Lcom/bossalien/racer01/ModMenu;-><init>()V

    sput-object v0, Lcom/bossalien/racer01/ModMenu;->sInstance:Lcom/bossalien/racer01/ModMenu;

    invoke-direct {v0, p0}, Lcom/bossalien/racer01/ModMenu;->start(Landroid/app/Activity;)V
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    goto :ret

    :catch_0
    move-exception v0

    const/4 v1, 0x0
    sput-boolean v1, Lcom/bossalien/racer01/ModMenu;->sAttached:Z

    const-string v1, "CSRModMenu"
    const-string v2, "attach failed"
    invoke-static {v1, v2, v0}, Landroid/util/Log;->e(Ljava/lang/String;Ljava/lang/String;Ljava/lang/Throwable;)I

    :ret
    return-void
.end method


.method private start(Landroid/app/Activity;)V
    .locals 4

    iput-object p1, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;

    invoke-static {}, Landroid/os/Looper;->myLooper()Landroid/os/Looper;
    move-result-object v0

    invoke-static {}, Landroid/os/Looper;->getMainLooper()Landroid/os/Looper;
    move-result-object v1

    if-eq v0, v1, :on_main

    invoke-virtual {p1, p0}, Landroid/app/Activity;->runOnUiThread(Ljava/lang/Runnable;)V
    return-void

    :on_main
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->buildUiSafe()V
    return-void
.end method


.method public run()V
    .locals 1

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->buildUiSafe()V
    return-void
.end method


.method private buildUiSafe()V
    .locals 4

    :try_start_0
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->buildUi()V
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    goto :done

    :catch_0
    move-exception v0

    const-string v1, "CSRModMenu"
    const-string v2, "buildUi failed"
    invoke-static {v1, v2, v0}, Landroid/util/Log;->e(Ljava/lang/String;Ljava/lang/String;Ljava/lang/Throwable;)I

    :done
    return-void
.end method


# safe JNI wrappers
.method private static callNativeInit()V
    .locals 4

    :try_start_0
    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->nativeInit()V
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    goto :done

    :catch_0
    move-exception v0

    const-string v1, "CSRModMenu"
    const-string v2, "nativeInit failed"
    invoke-static {v1, v2, v0}, Landroid/util/Log;->w(Ljava/lang/String;Ljava/lang/String;Ljava/lang/Throwable;)I

    :done
    return-void
.end method


.method private static callNativeSetFlag(II)V
    .locals 4

    :try_start_0
    invoke-static {p0, p1}, Lcom/bossalien/racer01/ModMenu;->nativeSetFlag(II)V
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    goto :done

    :catch_0
    move-exception v0

    const-string v1, "CSRModMenu"
    const-string v2, "nativeSetFlag failed"
    invoke-static {v1, v2, v0}, Landroid/util/Log;->w(Ljava/lang/String;Ljava/lang/String;Ljava/lang/Throwable;)I

    :done
    return-void
.end method


.method private static callNativeSetNumber(II)V
    .locals 4

    :try_start_0
    invoke-static {p0, p1}, Lcom/bossalien/racer01/ModMenu;->nativeSetNumber(II)V
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    goto :done

    :catch_0
    move-exception v0

    const-string v1, "CSRModMenu"
    const-string v2, "nativeSetNumber failed"
    invoke-static {v1, v2, v0}, Landroid/util/Log;->w(Ljava/lang/String;Ljava/lang/String;Ljava/lang/Throwable;)I

    :done
    return-void
.end method


.method private static callNativeGetFlag(I)I
    .locals 3

    :try_start_0
    invoke-static {p0}, Lcom/bossalien/racer01/ModMenu;->nativeGetFlag(I)I
    move-result v1
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    goto :done

    :catch_0
    move-exception v0

    const/4 v1, 0x0

    :done
    return v1
.end method


.method private static callNativeGetCarCount()I
    .locals 2

    :try_start_0
    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->nativeGetCarCount()I
    move-result v0
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    return v0

    :catch_0
    move-exception v0
    const/4 v0, 0x0
    return v0
.end method


.method private static callNativeGetCarName(I)Ljava/lang/String;
    .locals 2

    :try_start_0
    invoke-static {p0}, Lcom/bossalien/racer01/ModMenu;->nativeGetCarName(I)Ljava/lang/String;
    move-result-object v0
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    return-object v0

    :catch_0
    move-exception v0
    const/4 v0, 0x0
    return-object v0
.end method


.method private static callNativeIsCarOwned(I)I
    .locals 2

    :try_start_0
    invoke-static {p0}, Lcom/bossalien/racer01/ModMenu;->nativeIsCarOwned(I)I
    move-result v0
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    return v0

    :catch_0
    move-exception v0
    const/4 v0, 0x0
    return v0
.end method


.method private static callNativeGiveCar(I)V
    .locals 1

    :try_start_0
    invoke-static {p0}, Lcom/bossalien/racer01/ModMenu;->nativeGiveCar(I)V
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    goto :done

    :catch_0
    move-exception v0

    :done
    return-void
.end method


.method private static callNativeRevokeCar(I)V
    .locals 1

    :try_start_0
    invoke-static {p0}, Lcom/bossalien/racer01/ModMenu;->nativeRevokeCar(I)V
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    goto :done

    :catch_0
    move-exception v0

    :done
    return-void
.end method


.method private static callNativeGiveAllCars()V
    .locals 1

    :try_start_0
    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->nativeGiveAllCars()V
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    goto :done

    :catch_0
    move-exception v0

    :done
    return-void
.end method


.method private static callNativeRevokeAllCars()V
    .locals 1

    :try_start_0
    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->nativeRevokeAllCars()V
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    goto :done

    :catch_0
    move-exception v0

    :done
    return-void
.end method


.method private static callNativeGetUpgradeCount()I
    .locals 2

    :try_start_0
    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->nativeGetUpgradeCount()I
    move-result v0
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    return v0

    :catch_0
    move-exception v0
    const/4 v0, 0x0
    return v0
.end method


.method private static callNativeGetUpgradeName(I)Ljava/lang/String;
    .locals 2

    :try_start_0
    invoke-static {p0}, Lcom/bossalien/racer01/ModMenu;->nativeGetUpgradeName(I)Ljava/lang/String;
    move-result-object v0
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    return-object v0

    :catch_0
    move-exception v0
    const/4 v0, 0x0
    return-object v0
.end method


.method private static callNativeGetUpgradeLevel(I)I
    .locals 2

    :try_start_0
    invoke-static {p0}, Lcom/bossalien/racer01/ModMenu;->nativeGetUpgradeLevel(I)I
    move-result v0
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    return v0

    :catch_0
    move-exception v0
    const/4 v0, 0x0
    return v0
.end method


.method private static callNativeSetUpgradeLevel(II)V
    .locals 1

    :try_start_0
    invoke-static {p0, p1}, Lcom/bossalien/racer01/ModMenu;->nativeSetUpgradeLevel(II)V
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    goto :done

    :catch_0
    move-exception v0

    :done
    return-void
.end method


.method private static callNativeGiveAllUpgrades()V
    .locals 1

    :try_start_0
    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->nativeGiveAllUpgrades()V
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    goto :done

    :catch_0
    move-exception v0

    :done
    return-void
.end method


.method private static callNativeRevokeAllUpgrades()V
    .locals 1

    :try_start_0
    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->nativeRevokeAllUpgrades()V
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    goto :done

    :catch_0
    move-exception v0

    :done
    return-void
.end method


.method private static callNativeGiveAllCarsUpgrades()V
    .locals 1

    :try_start_0
    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->nativeGiveAllCarsUpgrades()V
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    goto :done

    :catch_0
    move-exception v0

    :done
    return-void
.end method


.method private static callNativeRevokeAllCarsUpgrades()V
    .locals 1

    :try_start_0
    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->nativeRevokeAllCarsUpgrades()V
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    goto :done

    :catch_0
    move-exception v0

    :done
    return-void
.end method


.method private static callNativeGetSelectedCarName()Ljava/lang/String;
    .locals 2

    :try_start_0
    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->nativeGetSelectedCarName()Ljava/lang/String;
    move-result-object v0
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    return-object v0

    :catch_0
    move-exception v0
    const/4 v0, 0x0
    return-object v0
.end method

.method private static callNativeInstantProgress()I
    .locals 2

    :try_start_0
    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->nativeInstantProgress()I
    move-result v0
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    return v0

    :catch_0
    move-exception v0
    const/16 v0, -0xa
    return v0
.end method


# small UI helpers
.method public static getLanguageOverride(Landroid/content/Context;)Ljava/lang/String;
    .locals 7

    sget-boolean v0, Lcom/bossalien/racer01/ModMenu;->sLanguageLoaded:Z

    if-nez v0, :loaded

    const/4 v0, 0x1
    sput-boolean v0, Lcom/bossalien/racer01/ModMenu;->sLanguageLoaded:Z

    const-string v0, ""
    sput-object v0, Lcom/bossalien/racer01/ModMenu;->sLanguageCode:Ljava/lang/String;

    :try_start_0
    if-eqz p0, :loaded

    invoke-virtual {p0}, Landroid/content/Context;->getFilesDir()Ljava/io/File;
    move-result-object v0

    if-eqz v0, :loaded

    new-instance v1, Ljava/io/File;
    const-string v2, "modmenu.cfg"
    invoke-direct {v1, v0, v2}, Ljava/io/File;-><init>(Ljava/io/File;Ljava/lang/String;)V

    invoke-virtual {v1}, Ljava/io/File;->exists()Z
    move-result v0

    if-eqz v0, :loaded

    new-instance v0, Ljava/io/BufferedReader;
    new-instance v2, Ljava/io/FileReader;
    invoke-direct {v2, v1}, Ljava/io/FileReader;-><init>(Ljava/io/File;)V
    invoke-direct {v0, v2}, Ljava/io/BufferedReader;-><init>(Ljava/io/Reader;)V

    :lang_loop
    invoke-virtual {v0}, Ljava/io/BufferedReader;->readLine()Ljava/lang/String;
    move-result-object v2

    if-eqz v2, :lang_close

    const-string v3, "language="
    invoke-virtual {v2, v3}, Ljava/lang/String;->startsWith(Ljava/lang/String;)Z
    move-result v3

    if-eqz v3, :lang_next

    const/16 v3, 0x9
    invoke-virtual {v2, v3}, Ljava/lang/String;->substring(I)Ljava/lang/String;
    move-result-object v2

    invoke-virtual {v2}, Ljava/lang/String;->trim()Ljava/lang/String;
    move-result-object v2

    sput-object v2, Lcom/bossalien/racer01/ModMenu;->sLanguageCode:Ljava/lang/String;
    goto :lang_close

    :lang_next
    goto :lang_loop

    :lang_close
    invoke-virtual {v0}, Ljava/io/BufferedReader;->close()V
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    goto :loaded

    :catch_0
    move-exception v0

    :loaded
    sget-object v0, Lcom/bossalien/racer01/ModMenu;->sLanguageCode:Ljava/lang/String;

    if-eqz v0, :empty

    invoke-virtual {v0}, Ljava/lang/String;->length()I
    move-result v1

    if-lez v1, :empty

    return-object v0

    :empty
    const/4 v0, 0x0

    return-object v0
.end method


.method private static getLanguageIndex()I
    .locals 4

    sget-object v0, Lcom/bossalien/racer01/ModMenu;->LANGUAGE_CODES:[Ljava/lang/String;
    sget-object v1, Lcom/bossalien/racer01/ModMenu;->sLanguageCode:Ljava/lang/String;

    if-eqz v1, :zero

    const/4 v2, 0x0

    :loop
    array-length v3, v0
    if-ge v2, v3, :zero

    aget-object v3, v0, v2
    invoke-virtual {v1, v3}, Ljava/lang/String;->equals(Ljava/lang/Object;)Z
    move-result v3

    if-eqz v3, :next

    return v2

    :next
    add-int/lit8 v2, v2, 0x1
    goto :loop

    :zero
    const/4 v2, 0x0
    return v2
.end method


.method public static setLanguageByIndex(I)V
    .locals 5

    sget-object v0, Lcom/bossalien/racer01/ModMenu;->LANGUAGE_CODES:[Ljava/lang/String;

    if-ltz p0, :bad

    array-length v1, v0
    if-ge p0, v1, :bad

    aget-object v2, v0, p0
    sput-object v2, Lcom/bossalien/racer01/ModMenu;->sLanguageCode:Ljava/lang/String;

    const/4 v2, 0x1
    sput-boolean v2, Lcom/bossalien/racer01/ModMenu;->sLanguageLoaded:Z

    sget-object v2, Lcom/bossalien/racer01/ModMenu;->sInstance:Lcom/bossalien/racer01/ModMenu;
    if-eqz v2, :no_save

    invoke-direct {v2}, Lcom/bossalien/racer01/ModMenu;->saveConfig()V

    :no_save
    sget-object v2, Lcom/bossalien/racer01/ModMenu;->sActivity:Landroid/app/Activity;
    if-eqz v2, :done

    sget-object v3, Lcom/bossalien/racer01/ModMenu;->LANGUAGE_LABELS:[Ljava/lang/String;
    aget-object v3, v3, p0

    new-instance v4, Ljava/lang/StringBuilder;
    invoke-direct {v4}, Ljava/lang/StringBuilder;-><init>()V

    const-string v1, "Language: "
    invoke-virtual {v4, v1}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    invoke-virtual {v4, v3}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    const-string v1, "\nRestart the app to apply."
    invoke-virtual {v4, v1}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    invoke-virtual {v4}, Ljava/lang/StringBuilder;->toString()Ljava/lang/String;
    move-result-object v3

    const/4 v4, 0x1
    invoke-static {v2, v3, v4}, Landroid/widget/Toast;->makeText(Landroid/content/Context;Ljava/lang/CharSequence;I)Landroid/widget/Toast;
    move-result-object v2
    invoke-virtual {v2}, Landroid/widget/Toast;->show()V

    :done
    return-void

    :bad
    return-void
.end method


.method private showLanguageDialog()V
    .locals 5

    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    if-eqz v0, :ret

    invoke-static {v0}, Lcom/bossalien/racer01/ModMenu;->getLanguageOverride(Landroid/content/Context;)Ljava/lang/String;

    new-instance v1, Landroid/app/AlertDialog$Builder;
    invoke-direct {v1, v0}, Landroid/app/AlertDialog$Builder;-><init>(Landroid/content/Context;)V

    const-string v2, "SET LANGUAGE"
    invoke-virtual {v1, v2}, Landroid/app/AlertDialog$Builder;->setTitle(Ljava/lang/CharSequence;)Landroid/app/AlertDialog$Builder;

    sget-object v2, Lcom/bossalien/racer01/ModMenu;->LANGUAGE_LABELS:[Ljava/lang/String;

    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->getLanguageIndex()I
    move-result v3

    new-instance v4, Lcom/bossalien/racer01/ModMenu$LangListener;
    invoke-direct {v4}, Lcom/bossalien/racer01/ModMenu$LangListener;-><init>()V

    invoke-virtual {v1, v2, v3, v4}, Landroid/app/AlertDialog$Builder;->setSingleChoiceItems([Ljava/lang/CharSequence;ILandroid/content/DialogInterface$OnClickListener;)Landroid/app/AlertDialog$Builder;

    const-string v2, "CLOSE"
    const/4 v3, 0
    invoke-virtual {v1, v2, v3}, Landroid/app/AlertDialog$Builder;->setNegativeButton(Ljava/lang/CharSequence;Landroid/content/DialogInterface$OnClickListener;)Landroid/app/AlertDialog$Builder;

    invoke-virtual {v1}, Landroid/app/AlertDialog$Builder;->show()Landroid/app/AlertDialog;
    return-void

    :ret
    return-void
.end method


.method private dp(I)I
    .locals 2

    int-to-float v0, p1

    iget v1, p0, Lcom/bossalien/racer01/ModMenu;->density:F
    mul-float/2addr v0, v1

    const/high16 v1, 0x3f000000
    add-float/2addr v0, v1

    float-to-int v0, v0

    return v0
.end method


# game GUI element helpers
.method private loadAssetBitmap(Ljava/lang/String;)Landroid/graphics/Bitmap;
    .locals 4

    const/4 v0, 0x0
    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    if-eqz v1, :done

    :try_start_0
    invoke-virtual {v1}, Landroid/app/Activity;->getAssets()Landroid/content/res/AssetManager;
    move-result-object v1
    new-instance v2, Ljava/lang/StringBuilder;
    invoke-direct {v2}, Ljava/lang/StringBuilder;-><init>()V
    const-string v3, "modmenu/"
    invoke-virtual {v2, v3}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    invoke-virtual {v2, p1}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    const-string v3, ".png"
    invoke-virtual {v2, v3}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    invoke-virtual {v2}, Ljava/lang/StringBuilder;->toString()Ljava/lang/String;
    move-result-object v2
    invoke-virtual {v1, v2}, Landroid/content/res/AssetManager;->open(Ljava/lang/String;)Ljava/io/InputStream;
    move-result-object v1
    invoke-static {v1}, Landroid/graphics/BitmapFactory;->decodeStream(Ljava/io/InputStream;)Landroid/graphics/Bitmap;
    move-result-object v0
    invoke-virtual {v1}, Ljava/io/InputStream;->close()V
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0
    goto :done

    :catch_0
    move-exception v1
    const/4 v0, 0x0

    :done
    return-object v0
.end method


.method private makeAssetDrawable(Ljava/lang/String;)Landroid/graphics/drawable/BitmapDrawable;
    .locals 3

    const/4 v0, 0x0
    invoke-direct {p0, p1}, Lcom/bossalien/racer01/ModMenu;->loadAssetBitmap(Ljava/lang/String;)Landroid/graphics/Bitmap;
    move-result-object v1
    if-eqz v1, :done

    iget-object v2, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    if-eqz v2, :done

    new-instance v0, Landroid/graphics/drawable/BitmapDrawable;
    invoke-virtual {v2}, Landroid/app/Activity;->getResources()Landroid/content/res/Resources;
    move-result-object v2
    invoke-direct {v0, v2, v1}, Landroid/graphics/drawable/BitmapDrawable;-><init>(Landroid/content/res/Resources;Landroid/graphics/Bitmap;)V
    sget v1, Landroid/view/Gravity;->FILL:I
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/BitmapDrawable;->setGravity(I)V
    const/4 v1, 0x1
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/BitmapDrawable;->setFilterBitmap(Z)V
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/BitmapDrawable;->setAntiAlias(Z)V

    :done
    return-object v0
.end method


.method private makeAssetIcon(Ljava/lang/String;I)Landroid/widget/ImageView;
    .locals 5

    new-instance v0, Landroid/widget/ImageView;
    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v0, v1}, Landroid/widget/ImageView;-><init>(Landroid/content/Context;)V

    invoke-direct {p0, p1}, Lcom/bossalien/racer01/ModMenu;->loadAssetBitmap(Ljava/lang/String;)Landroid/graphics/Bitmap;
    move-result-object v1
    if-eqz v1, :no_bmp
    invoke-virtual {v0, v1}, Landroid/widget/ImageView;->setImageBitmap(Landroid/graphics/Bitmap;)V

    :no_bmp
    sget-object v1, Landroid/widget/ImageView$ScaleType;->FIT_CENTER:Landroid/widget/ImageView$ScaleType;
    invoke-virtual {v0, v1}, Landroid/widget/ImageView;->setScaleType(Landroid/widget/ImageView$ScaleType;)V
    const/4 v1, 0x0
    invoke-virtual {v0, v1}, Landroid/view/View;->setClickable(Z)V
    invoke-virtual {v0, v1}, Landroid/view/View;->setFocusable(Z)V

    invoke-direct {p0, p2}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2
    new-instance v3, Landroid/widget/LinearLayout$LayoutParams;
    invoke-direct {v3, v2, v2}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/16 v2, 0x10
    iput v2, v3, Landroid/widget/LinearLayout$LayoutParams;->gravity:I
    const/16 v2, 0x8
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2
    invoke-virtual {v3, v1, v1, v2, v1}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    invoke-virtual {v0, v3}, Landroid/view/View;->setLayoutParams(Landroid/view/ViewGroup$LayoutParams;)V
    return-object v0
.end method


.method private setButtonIcon(Landroid/widget/Button;Ljava/lang/String;)V
    .locals 5

    invoke-direct {p0, p2}, Lcom/bossalien/racer01/ModMenu;->loadAssetBitmap(Ljava/lang/String;)Landroid/graphics/Bitmap;
    move-result-object v0
    if-eqz v0, :done

    const/16 v1, 0x14
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    const/4 v2, 0x1
    invoke-static {v0, v1, v1, v2}, Landroid/graphics/Bitmap;->createScaledBitmap(Landroid/graphics/Bitmap;IIZ)Landroid/graphics/Bitmap;
    move-result-object v0

    new-instance v1, Landroid/graphics/drawable/BitmapDrawable;
    iget-object v2, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-virtual {v2}, Landroid/app/Activity;->getResources()Landroid/content/res/Resources;
    move-result-object v2
    invoke-direct {v1, v2, v0}, Landroid/graphics/drawable/BitmapDrawable;-><init>(Landroid/content/res/Resources;Landroid/graphics/Bitmap;)V

    const/4 v2, 0x0
    invoke-virtual {p1, v1, v2, v2, v2}, Landroid/widget/TextView;->setCompoundDrawablesWithIntrinsicBounds(Landroid/graphics/drawable/Drawable;Landroid/graphics/drawable/Drawable;Landroid/graphics/drawable/Drawable;Landroid/graphics/drawable/Drawable;)V
    const/16 v1, 0x8
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    invoke-virtual {p1, v1}, Landroid/widget/TextView;->setCompoundDrawablePadding(I)V

    :done
    return-void
.end method


.method private applyGameTypeface(Landroid/widget/TextView;)V
    .locals 2

    const-string v0, "sans-serif-condensed"
    const/4 v1, 0x1
    invoke-static {v0, v1}, Landroid/graphics/Typeface;->create(Ljava/lang/String;I)Landroid/graphics/Typeface;
    move-result-object v0
    invoke-virtual {p1, v0}, Landroid/widget/TextView;->setTypeface(Landroid/graphics/Typeface;)V
    return-void
.end method


.method private makeGoldGradient()Landroid/graphics/drawable/GradientDrawable;
    .locals 5

    new-instance v0, Landroid/graphics/drawable/GradientDrawable;
    invoke-direct {v0}, Landroid/graphics/drawable/GradientDrawable;-><init>()V

    const/4 v1, 0x3
    new-array v1, v1, [I
    const/4 v2, 0x0
    const v3, -7606
    aput v3, v1, v2
    const/4 v2, 0x1
    const v3, -678365
    aput v3, v1, v2
    const/4 v2, 0x2
    const v3, -2526705
    aput v3, v1, v2
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setColors([I)V

    sget-object v1, Landroid/graphics/drawable/GradientDrawable$Orientation;->TOP_BOTTOM:Landroid/graphics/drawable/GradientDrawable$Orientation;
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setOrientation(Landroid/graphics/drawable/GradientDrawable$Orientation;)V

    const/16 v1, 0xa
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    int-to-float v1, v1
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setCornerRadius(F)V

    const/4 v1, 0x2
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    const v2, -15002616
    invoke-virtual {v0, v1, v2}, Landroid/graphics/drawable/GradientDrawable;->setStroke(II)V
    return-object v0
.end method


.method private makeSteelGradient()Landroid/graphics/drawable/GradientDrawable;
    .locals 5

    new-instance v0, Landroid/graphics/drawable/GradientDrawable;
    invoke-direct {v0}, Landroid/graphics/drawable/GradientDrawable;-><init>()V

    const/4 v1, 0x3
    new-array v1, v1, [I
    const/4 v2, 0x0
    const v3, -10919574
    aput v3, v1, v2
    const/4 v2, 0x1
    const v3, -13946826
    aput v3, v1, v2
    const/4 v2, 0x2
    const v3, -15460582
    aput v3, v1, v2
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setColors([I)V

    sget-object v1, Landroid/graphics/drawable/GradientDrawable$Orientation;->TOP_BOTTOM:Landroid/graphics/drawable/GradientDrawable$Orientation;
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setOrientation(Landroid/graphics/drawable/GradientDrawable$Orientation;)V

    const/16 v1, 0x9
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    int-to-float v1, v1
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setCornerRadius(F)V

    const/4 v1, 0x1
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    const v2, -7366237
    invoke-virtual {v0, v1, v2}, Landroid/graphics/drawable/GradientDrawable;->setStroke(II)V
    return-object v0
.end method


.method private makeBlackNormalGradient()Landroid/graphics/drawable/GradientDrawable;
    .locals 5

    new-instance v0, Landroid/graphics/drawable/GradientDrawable;
    invoke-direct {v0}, Landroid/graphics/drawable/GradientDrawable;-><init>()V

    const/4 v1, 0x5
    new-array v1, v1, [I
    const/4 v2, 0x0
    const v3, -6513508
    aput v3, v1, v2
    const/4 v2, 0x1
    const v3, -9803158
    aput v3, v1, v2
    const/4 v2, 0x2
    const v3, -16777216
    aput v3, v1, v2
    const/4 v2, 0x3
    const v3, -15987700
    aput v3, v1, v2
    const/4 v2, 0x4
    const v3, -14145496
    aput v3, v1, v2
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setColors([I)V

    sget-object v1, Landroid/graphics/drawable/GradientDrawable$Orientation;->TOP_BOTTOM:Landroid/graphics/drawable/GradientDrawable$Orientation;
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setOrientation(Landroid/graphics/drawable/GradientDrawable$Orientation;)V

    const/16 v1, 0xa
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    int-to-float v1, v1
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setCornerRadius(F)V

    const/4 v1, 0x1
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    const v2, -16777216
    invoke-virtual {v0, v1, v2}, Landroid/graphics/drawable/GradientDrawable;->setStroke(II)V

    return-object v0
.end method


.method private makeBlackPressedGradient()Landroid/graphics/drawable/GradientDrawable;
    .locals 3

    new-instance v0, Landroid/graphics/drawable/GradientDrawable;
    invoke-direct {v0}, Landroid/graphics/drawable/GradientDrawable;-><init>()V

    const v1, -16777216
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setColor(I)V

    const/16 v1, 0xa
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    int-to-float v1, v1
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setCornerRadius(F)V

    const/4 v1, 0x1
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    const v2, -9539986
    invoke-virtual {v0, v1, v2}, Landroid/graphics/drawable/GradientDrawable;->setStroke(II)V

    return-object v0
.end method


.method private makeBlueNormalGradient()Landroid/graphics/drawable/GradientDrawable;
    .locals 5

    new-instance v0, Landroid/graphics/drawable/GradientDrawable;
    invoke-direct {v0}, Landroid/graphics/drawable/GradientDrawable;-><init>()V

    const/4 v1, 0x5
    new-array v1, v1, [I
    const/4 v2, 0x0
    const v3, -4918017
    aput v3, v1, v2
    const/4 v2, 0x1
    const v3, -8399625
    aput v3, v1, v2
    const/4 v2, 0x2
    const v3, -12475172
    aput v3, v1, v2
    const/4 v2, 0x3
    const v3, -12608312
    aput v3, v1, v2
    const/4 v2, 0x4
    const v3, -11555120
    aput v3, v1, v2
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setColors([I)V

    sget-object v1, Landroid/graphics/drawable/GradientDrawable$Orientation;->TOP_BOTTOM:Landroid/graphics/drawable/GradientDrawable$Orientation;
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setOrientation(Landroid/graphics/drawable/GradientDrawable$Orientation;)V

    const/16 v1, 0xa
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    int-to-float v1, v1
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setCornerRadius(F)V

    const/4 v1, 0x1
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    const v2, -7345409
    invoke-virtual {v0, v1, v2}, Landroid/graphics/drawable/GradientDrawable;->setStroke(II)V

    return-object v0
.end method


.method private makeBluePressedGradient()Landroid/graphics/drawable/GradientDrawable;
    .locals 3

    new-instance v0, Landroid/graphics/drawable/GradientDrawable;
    invoke-direct {v0}, Landroid/graphics/drawable/GradientDrawable;-><init>()V

    const v1, -10307626
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setColor(I)V

    const/16 v1, 0xa
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    int-to-float v1, v1
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setCornerRadius(F)V

    const/4 v1, 0x1
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    const v2, -11494975
    invoke-virtual {v0, v1, v2}, Landroid/graphics/drawable/GradientDrawable;->setStroke(II)V

    return-object v0
.end method


# Serialized Res_png_9patch chunks in DEVICE byte order (little-endian).
# validateNinePatchChunk() expects device order; it does not call fileToDevice().
# The aapt2 .flat npTc chunks are PNG/file order (big-endian padding/divs/colors)
# and must be byte-swapped before being passed to NinePatchDrawable.
.method private static getButtonChunk(I)[B
    .locals 1

    packed-switch p0, :pswitch_data_0

    const/4 v0, 0x0
    return-object v0

    :pswitch_0
    const/16 v0, 0x54
    new-array v0, v0, [B
    fill-array-data v0, :array_0
    return-object v0

    :pswitch_1
    const/16 v0, 0x54
    new-array v0, v0, [B
    fill-array-data v0, :array_1
    return-object v0

    :pswitch_2
    const/16 v0, 0x54
    new-array v0, v0, [B
    fill-array-data v0, :array_2
    return-object v0

    :pswitch_3
    const/16 v0, 0x54
    new-array v0, v0, [B
    fill-array-data v0, :array_3
    return-object v0

    :pswitch_data_0
    .packed-switch 0x0
        :pswitch_0
        :pswitch_1
        :pswitch_2
        :pswitch_3
    .end packed-switch

    :array_0
    .array-data 1
        0x01t 0x02t 0x02t 0x09t 0x20t 0x00t 0x00t 0x00t 0x28t 0x00t 0x00t 0x00t
        0x0ct 0x00t 0x00t 0x00t 0x0ct 0x00t 0x00t 0x00t 0x08t 0x00t 0x00t 0x00t
        0x08t 0x00t 0x00t 0x00t 0x30t 0x00t 0x00t 0x00t 0x10t 0x00t 0x00t 0x00t
        0x14t 0x00t 0x00t 0x00t 0x08t 0x00t 0x00t 0x00t 0x3at 0x00t 0x00t 0x00t
        0x01t 0x00t 0x00t 0x00t 0x01t 0x00t 0x00t 0x00t 0x01t 0x00t 0x00t 0x00t
        0x01t 0x00t 0x00t 0x00t 0x01t 0x00t 0x00t 0x00t 0x01t 0x00t 0x00t 0x00t
        0x01t 0x00t 0x00t 0x00t 0x01t 0x00t 0x00t 0x00t 0x01t 0x00t 0x00t 0x00t
    .end array-data

    :array_1
    .array-data 1
        0x01t 0x02t 0x02t 0x09t 0x20t 0x00t 0x00t 0x00t 0x28t 0x00t 0x00t 0x00t
        0x0ct 0x00t 0x00t 0x00t 0x0ct 0x00t 0x00t 0x00t 0x08t 0x00t 0x00t 0x00t
        0x08t 0x00t 0x00t 0x00t 0x30t 0x00t 0x00t 0x00t 0x10t 0x00t 0x00t 0x00t
        0x14t 0x00t 0x00t 0x00t 0x08t 0x00t 0x00t 0x00t 0x3at 0x00t 0x00t 0x00t
        0x01t 0x00t 0x00t 0x00t 0x01t 0x00t 0x00t 0x00t 0x01t 0x00t 0x00t 0x00t
        0x01t 0x00t 0x00t 0x00t 0x00t 0x00t 0x00t 0xfft 0x01t 0x00t 0x00t 0x00t
        0x01t 0x00t 0x00t 0x00t 0x01t 0x00t 0x00t 0x00t 0x01t 0x00t 0x00t 0x00t
    .end array-data

    :array_2
    .array-data 1
        0x01t 0x02t 0x02t 0x09t 0x20t 0x00t 0x00t 0x00t 0x28t 0x00t 0x00t 0x00t
        0x0ct 0x00t 0x00t 0x00t 0x0ct 0x00t 0x00t 0x00t 0x08t 0x00t 0x00t 0x00t
        0x08t 0x00t 0x00t 0x00t 0x30t 0x00t 0x00t 0x00t 0x16t 0x00t 0x00t 0x00t
        0x1at 0x00t 0x00t 0x00t 0x0at 0x00t 0x00t 0x00t 0x46t 0x00t 0x00t 0x00t
        0x01t 0x00t 0x00t 0x00t 0x01t 0x00t 0x00t 0x00t 0x01t 0x00t 0x00t 0x00t
        0x01t 0x00t 0x00t 0x00t 0x01t 0x00t 0x00t 0x00t 0x01t 0x00t 0x00t 0x00t
        0x01t 0x00t 0x00t 0x00t 0x01t 0x00t 0x00t 0x00t 0x01t 0x00t 0x00t 0x00t
    .end array-data

    :array_3
    .array-data 1
        0x01t 0x02t 0x02t 0x09t 0x20t 0x00t 0x00t 0x00t 0x28t 0x00t 0x00t 0x00t
        0x0ct 0x00t 0x00t 0x00t 0x0ct 0x00t 0x00t 0x00t 0x08t 0x00t 0x00t 0x00t
        0x08t 0x00t 0x00t 0x00t 0x30t 0x00t 0x00t 0x00t 0x16t 0x00t 0x00t 0x00t
        0x1at 0x00t 0x00t 0x00t 0x0dt 0x00t 0x00t 0x00t 0x43t 0x00t 0x00t 0x00t
        0x01t 0x00t 0x00t 0x00t 0x01t 0x00t 0x00t 0x00t 0x01t 0x00t 0x00t 0x00t
        0x01t 0x00t 0x00t 0x00t 0xd6t 0xb7t 0x62t 0xfft 0x01t 0x00t 0x00t 0x00t
        0x01t 0x00t 0x00t 0x00t 0x01t 0x00t 0x00t 0x00t 0x01t 0x00t 0x00t 0x00t
    .end array-data

.end method


.method private makeNinePatchDrawable(Ljava/lang/String;[B)Landroid/graphics/drawable/Drawable;
    .locals 8

    invoke-direct {p0, p1}, Lcom/bossalien/racer01/ModMenu;->loadAssetBitmap(Ljava/lang/String;)Landroid/graphics/Bitmap;
    move-result-object v0
    if-eqz v0, :fail
    if-eqz p2, :fail

    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    if-eqz v1, :fail

    invoke-virtual {v1}, Landroid/app/Activity;->getResources()Landroid/content/res/Resources;
    move-result-object v3

    invoke-virtual {v3}, Landroid/content/res/Resources;->getDisplayMetrics()Landroid/util/DisplayMetrics;
    move-result-object v2
    iget v2, v2, Landroid/util/DisplayMetrics;->densityDpi:I
    invoke-virtual {v0, v2}, Landroid/graphics/Bitmap;->setDensity(I)V

    move-object v2, v0
    move-object v1, v3
    move-object v3, p2
    const/4 v4, 0
    const/4 v5, 0
    new-instance v0, Landroid/graphics/drawable/NinePatchDrawable;
    invoke-direct/range {v0 .. v5}, Landroid/graphics/drawable/NinePatchDrawable;-><init>(Landroid/content/res/Resources;Landroid/graphics/Bitmap;[BLandroid/graphics/Rect;Ljava/lang/String;)V
    return-object v0

    :fail
    const/4 v0, 0
    return-object v0
.end method


.method private makeBlackNormalDrawable()Landroid/graphics/drawable/Drawable;
    .locals 5

    const/4 v0, 0x0
    invoke-static {v0}, Lcom/bossalien/racer01/ModMenu;->getButtonChunk(I)[B
    move-result-object v0

    const-string v1, "btn_black_normal"
    invoke-direct {p0, v1, v0}, Lcom/bossalien/racer01/ModMenu;->makeNinePatchDrawable(Ljava/lang/String;[B)Landroid/graphics/drawable/Drawable;
    move-result-object v0
    if-eqz v0, :fallback
    return-object v0

    :fallback
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeBlackNormalGradient()Landroid/graphics/drawable/GradientDrawable;
    move-result-object v0
    return-object v0
.end method


.method private makeBlackPressedDrawable()Landroid/graphics/drawable/Drawable;
    .locals 5

    const/4 v0, 0x1
    invoke-static {v0}, Lcom/bossalien/racer01/ModMenu;->getButtonChunk(I)[B
    move-result-object v0

    const-string v1, "btn_black_pressed"
    invoke-direct {p0, v1, v0}, Lcom/bossalien/racer01/ModMenu;->makeNinePatchDrawable(Ljava/lang/String;[B)Landroid/graphics/drawable/Drawable;
    move-result-object v0
    if-eqz v0, :fallback
    return-object v0

    :fallback
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeBlackPressedGradient()Landroid/graphics/drawable/GradientDrawable;
    move-result-object v0
    return-object v0
.end method


.method private makeBlueNormalDrawable()Landroid/graphics/drawable/Drawable;
    .locals 5

    const/4 v0, 0x2
    invoke-static {v0}, Lcom/bossalien/racer01/ModMenu;->getButtonChunk(I)[B
    move-result-object v0

    const-string v1, "btn_blue_normal"
    invoke-direct {p0, v1, v0}, Lcom/bossalien/racer01/ModMenu;->makeNinePatchDrawable(Ljava/lang/String;[B)Landroid/graphics/drawable/Drawable;
    move-result-object v0
    if-eqz v0, :fallback
    return-object v0

    :fallback
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeBlueNormalGradient()Landroid/graphics/drawable/GradientDrawable;
    move-result-object v0
    return-object v0
.end method


.method private makeBluePressedDrawable()Landroid/graphics/drawable/Drawable;
    .locals 5

    const/4 v0, 0x3
    invoke-static {v0}, Lcom/bossalien/racer01/ModMenu;->getButtonChunk(I)[B
    move-result-object v0

    const-string v1, "btn_blue_pressed"
    invoke-direct {p0, v1, v0}, Lcom/bossalien/racer01/ModMenu;->makeNinePatchDrawable(Ljava/lang/String;[B)Landroid/graphics/drawable/Drawable;
    move-result-object v0
    if-eqz v0, :fallback
    return-object v0

    :fallback
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeBluePressedGradient()Landroid/graphics/drawable/GradientDrawable;
    move-result-object v0
    return-object v0
.end method


.method private makeBlackButtonBg()Landroid/graphics/drawable/StateListDrawable;
    .locals 5

    new-instance v0, Landroid/graphics/drawable/StateListDrawable;
    invoke-direct {v0}, Landroid/graphics/drawable/StateListDrawable;-><init>()V

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeBlackPressedDrawable()Landroid/graphics/drawable/Drawable;
    move-result-object v1

    const/4 v2, 0x1
    new-array v2, v2, [I
    const v3, 0x10100a7
    const/4 v4, 0x0
    aput v3, v2, v4
    invoke-virtual {v0, v2, v1}, Landroid/graphics/drawable/StateListDrawable;->addState([ILandroid/graphics/drawable/Drawable;)V

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeBlackNormalDrawable()Landroid/graphics/drawable/Drawable;
    move-result-object v1

    const/4 v2, 0x0
    new-array v2, v2, [I
    invoke-virtual {v0, v2, v1}, Landroid/graphics/drawable/StateListDrawable;->addState([ILandroid/graphics/drawable/Drawable;)V

    return-object v0
.end method


.method private makeBlueButtonBg()Landroid/graphics/drawable/StateListDrawable;
    .locals 5

    new-instance v0, Landroid/graphics/drawable/StateListDrawable;
    invoke-direct {v0}, Landroid/graphics/drawable/StateListDrawable;-><init>()V

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeBluePressedDrawable()Landroid/graphics/drawable/Drawable;
    move-result-object v1

    const/4 v2, 0x1
    new-array v2, v2, [I
    const v3, 0x10100a7
    const/4 v4, 0x0
    aput v3, v2, v4
    invoke-virtual {v0, v2, v1}, Landroid/graphics/drawable/StateListDrawable;->addState([ILandroid/graphics/drawable/Drawable;)V

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeBlueNormalDrawable()Landroid/graphics/drawable/Drawable;
    move-result-object v1

    const/4 v2, 0x0
    new-array v2, v2, [I
    invoke-virtual {v0, v2, v1}, Landroid/graphics/drawable/StateListDrawable;->addState([ILandroid/graphics/drawable/Drawable;)V

    return-object v0
.end method


.method private makePanelBg()Landroid/graphics/drawable/Drawable;
    .locals 5

    new-instance v0, Landroid/graphics/drawable/GradientDrawable;
    invoke-direct {v0}, Landroid/graphics/drawable/GradientDrawable;-><init>()V

    const/4 v1, 0x3
    new-array v1, v1, [I
    const/4 v2, 0x0
    const v3, -15197409
    aput v3, v1, v2
    const/4 v2, 0x1
    const v3, -16184820
    aput v3, v1, v2
    const/4 v2, 0x2
    const v3, -16777216
    aput v3, v1, v2
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setColors([I)V

    sget-object v1, Landroid/graphics/drawable/GradientDrawable$Orientation;->TOP_BOTTOM:Landroid/graphics/drawable/GradientDrawable$Orientation;
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setOrientation(Landroid/graphics/drawable/GradientDrawable$Orientation;)V

    const/16 v1, 0xe
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    int-to-float v1, v1
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setCornerRadius(F)V

    const/4 v1, 0x2
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    const v2, -7366237
    invoke-virtual {v0, v1, v2}, Landroid/graphics/drawable/GradientDrawable;->setStroke(II)V
    return-object v0
.end method


.method private makeGoldBg()Landroid/graphics/drawable/Drawable;
    .locals 1

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeBlueButtonBg()Landroid/graphics/drawable/StateListDrawable;
    move-result-object v0
    return-object v0
.end method


.method private makeSteelBg()Landroid/graphics/drawable/Drawable;
    .locals 1

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeBlackButtonBg()Landroid/graphics/drawable/StateListDrawable;
    move-result-object v0
    return-object v0
.end method


.method private makeRoundBgR(III)Landroid/graphics/drawable/GradientDrawable;
    .locals 4

    new-instance v0, Landroid/graphics/drawable/GradientDrawable;
    invoke-direct {v0}, Landroid/graphics/drawable/GradientDrawable;-><init>()V

    invoke-virtual {v0, p1}, Landroid/graphics/drawable/GradientDrawable;->setColor(I)V

    invoke-direct {p0, p3}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    int-to-float v1, v1
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setCornerRadius(F)V

    const/4 v2, 0x1
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2
    invoke-virtual {v0, v2, p2}, Landroid/graphics/drawable/GradientDrawable;->setStroke(II)V

    return-object v0
.end method


.method private makeRoundBg(II)Landroid/graphics/drawable/GradientDrawable;
    .locals 1

    const/16 v0, 0xa
    invoke-direct {p0, p1, p2, v0}, Lcom/bossalien/racer01/ModMenu;->makeRoundBgR(III)Landroid/graphics/drawable/GradientDrawable;
    move-result-object v0

    return-object v0
.end method


.method private makeGradientBg(IIII)Landroid/graphics/drawable/GradientDrawable;
    .locals 4

    new-instance v0, Landroid/graphics/drawable/GradientDrawable;
    invoke-direct {v0}, Landroid/graphics/drawable/GradientDrawable;-><init>()V

    const/4 v1, 0x2
    new-array v1, v1, [I
    const/4 v2, 0x0
    aput p1, v1, v2
    const/4 v2, 0x1
    aput p2, v1, v2
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setColors([I)V

    sget-object v1, Landroid/graphics/drawable/GradientDrawable$Orientation;->TOP_BOTTOM:Landroid/graphics/drawable/GradientDrawable$Orientation;
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setOrientation(Landroid/graphics/drawable/GradientDrawable$Orientation;)V

    invoke-direct {p0, p4}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    int-to-float v1, v1
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setCornerRadius(F)V

    const/4 v2, 2
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2
    invoke-virtual {v0, v2, p3}, Landroid/graphics/drawable/GradientDrawable;->setStroke(II)V

    return-object v0
.end method


.method private makeToggleDrawable()Landroid/graphics/drawable/StateListDrawable;
    .locals 6

    # Dedicated game-style ON/OFF switch art extracted/prepared at build time
    const-string v1, "toggle_on"
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->makeAssetDrawable(Ljava/lang/String;)Landroid/graphics/drawable/BitmapDrawable;
    move-result-object v1
    if-eqz v1, :legacy

    const-string v2, "toggle_off"
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->makeAssetDrawable(Ljava/lang/String;)Landroid/graphics/drawable/BitmapDrawable;
    move-result-object v2
    if-eqz v2, :legacy

    new-instance v0, Landroid/graphics/drawable/StateListDrawable;
    invoke-direct {v0}, Landroid/graphics/drawable/StateListDrawable;-><init>()V

    const/4 v3, 0x1
    new-array v3, v3, [I
    const/4 v4, 0x0
    const v5, 0x10100a0
    aput v5, v3, v4
    invoke-virtual {v0, v3, v1}, Landroid/graphics/drawable/StateListDrawable;->addState([ILandroid/graphics/drawable/Drawable;)V

    const/4 v3, 0x0
    new-array v3, v3, [I
    invoke-virtual {v0, v3, v2}, Landroid/graphics/drawable/StateListDrawable;->addState([ILandroid/graphics/drawable/Drawable;)V
    return-object v0

    :legacy
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeToggleDrawableLegacy()Landroid/graphics/drawable/StateListDrawable;
    move-result-object v0
    return-object v0
.end method


.method private makeToggleDrawableLegacy()Landroid/graphics/drawable/StateListDrawable;
    .locals 12

    new-instance v0, Landroid/graphics/drawable/StateListDrawable;
    invoke-direct {v0}, Landroid/graphics/drawable/StateListDrawable;-><init>()V

    # OFF track: black glossy pill
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeBlackNormalDrawable()Landroid/graphics/drawable/Drawable;
    move-result-object v1

    # OFF thumb
    new-instance v2, Landroid/graphics/drawable/GradientDrawable;
    invoke-direct {v2}, Landroid/graphics/drawable/GradientDrawable;-><init>()V
    const/4 v3, 0x1
    invoke-virtual {v2, v3}, Landroid/graphics/drawable/GradientDrawable;->setShape(I)V
    const v3, -7498081
    invoke-virtual {v2, v3}, Landroid/graphics/drawable/GradientDrawable;->setColor(I)V

    const/4 v3, 0x2
    new-array v3, v3, [Landroid/graphics/drawable/Drawable;
    const/4 v4, 0x0
    aput-object v1, v3, v4
    const/4 v4, 0x1
    aput-object v2, v3, v4
    new-instance v4, Landroid/graphics/drawable/LayerDrawable;
    invoke-direct {v4, v3}, Landroid/graphics/drawable/LayerDrawable;-><init>([Landroid/graphics/drawable/Drawable;)V

    const/4 v5, 0x1
    const/4 v6, 0x3
    invoke-direct {p0, v6}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v6
    move v7, v6
    const/16 v3, 0x17
    invoke-direct {p0, v3}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v8
    move v9, v6
    invoke-virtual/range {v4 .. v9}, Landroid/graphics/drawable/LayerDrawable;->setLayerInset(IIIII)V
    move-object v10, v4

    # ON track: blue glossy pill
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeBlueNormalDrawable()Landroid/graphics/drawable/Drawable;
    move-result-object v1

    # ON thumb
    new-instance v2, Landroid/graphics/drawable/GradientDrawable;
    invoke-direct {v2}, Landroid/graphics/drawable/GradientDrawable;-><init>()V
    const/4 v3, 0x1
    invoke-virtual {v2, v3}, Landroid/graphics/drawable/GradientDrawable;->setShape(I)V
    const v3, -854536
    invoke-virtual {v2, v3}, Landroid/graphics/drawable/GradientDrawable;->setColor(I)V

    const/4 v3, 0x2
    new-array v3, v3, [Landroid/graphics/drawable/Drawable;
    const/4 v4, 0x0
    aput-object v1, v3, v4
    const/4 v4, 0x1
    aput-object v2, v3, v4
    new-instance v4, Landroid/graphics/drawable/LayerDrawable;
    invoke-direct {v4, v3}, Landroid/graphics/drawable/LayerDrawable;-><init>([Landroid/graphics/drawable/Drawable;)V

    const/4 v5, 0x1
    const/16 v3, 0x17
    invoke-direct {p0, v3}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v6
    const/4 v3, 0x3
    invoke-direct {p0, v3}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v7
    move v8, v7
    move v9, v7
    invoke-virtual/range {v4 .. v9}, Landroid/graphics/drawable/LayerDrawable;->setLayerInset(IIIII)V
    move-object v11, v4

    const/4 v1, 0x1
    new-array v1, v1, [I
    const v2, 0x10100a0
    const/4 v3, 0x0
    aput v2, v1, v3
    invoke-virtual {v0, v1, v11}, Landroid/graphics/drawable/StateListDrawable;->addState([ILandroid/graphics/drawable/Drawable;)V

    const/4 v1, 0x0
    new-array v1, v1, [I
    invoke-virtual {v0, v1, v10}, Landroid/graphics/drawable/StateListDrawable;->addState([ILandroid/graphics/drawable/Drawable;)V

    return-object v0
.end method


.method private makeTopRoundBgR(III)Landroid/graphics/drawable/GradientDrawable;
    .locals 5

    new-instance v0, Landroid/graphics/drawable/GradientDrawable;
    invoke-direct {v0}, Landroid/graphics/drawable/GradientDrawable;-><init>()V
    invoke-virtual {v0, p1}, Landroid/graphics/drawable/GradientDrawable;->setColor(I)V

    invoke-direct {p0, p3}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    int-to-float v1, v1
    const/4 v2, 0
    int-to-float v2, v2
    const/16 v3, 8
    new-array v3, v3, [F
    const/4 v4, 0
    aput v1, v3, v4
    const/4 v4, 1
    aput v1, v3, v4
    const/4 v4, 2
    aput v1, v3, v4
    const/4 v4, 3
    aput v1, v3, v4
    const/4 v4, 4
    aput v2, v3, v4
    const/4 v4, 5
    aput v2, v3, v4
    const/4 v4, 6
    aput v2, v3, v4
    const/4 v4, 7
    aput v2, v3, v4
    invoke-virtual {v0, v3}, Landroid/graphics/drawable/GradientDrawable;->setCornerRadii([F)V

    const/4 v2, 1
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2
    invoke-virtual {v0, v2, p2}, Landroid/graphics/drawable/GradientDrawable;->setStroke(II)V
    return-object v0
.end method


.method private makeTopGradientBg(IIII)Landroid/graphics/drawable/GradientDrawable;
    .locals 5

    new-instance v0, Landroid/graphics/drawable/GradientDrawable;
    invoke-direct {v0}, Landroid/graphics/drawable/GradientDrawable;-><init>()V

    const/4 v1, 2
    new-array v1, v1, [I
    const/4 v2, 0
    aput p1, v1, v2
    const/4 v2, 1
    aput p2, v1, v2
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setColors([I)V
    sget-object v1, Landroid/graphics/drawable/GradientDrawable$Orientation;->TOP_BOTTOM:Landroid/graphics/drawable/GradientDrawable$Orientation;
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setOrientation(Landroid/graphics/drawable/GradientDrawable$Orientation;)V

    invoke-direct {p0, p4}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    int-to-float v1, v1
    const/4 v2, 0
    int-to-float v2, v2
    const/16 v3, 8
    new-array v3, v3, [F
    const/4 v4, 0
    aput v1, v3, v4
    const/4 v4, 1
    aput v1, v3, v4
    const/4 v4, 2
    aput v1, v3, v4
    const/4 v4, 3
    aput v1, v3, v4
    const/4 v4, 4
    aput v2, v3, v4
    const/4 v4, 5
    aput v2, v3, v4
    const/4 v4, 6
    aput v2, v3, v4
    const/4 v4, 7
    aput v2, v3, v4
    invoke-virtual {v0, v3}, Landroid/graphics/drawable/GradientDrawable;->setCornerRadii([F)V

    const/4 v2, 2
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2
    invoke-virtual {v0, v2, p3}, Landroid/graphics/drawable/GradientDrawable;->setStroke(II)V
    return-object v0
.end method


.method private makeTabButton(Ljava/lang/String;)Landroid/widget/Button;
    .locals 7

    new-instance v0, Landroid/widget/Button;
    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v0, v1}, Landroid/widget/Button;-><init>(Landroid/content/Context;)V

    invoke-virtual {v0, p1}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V
    const v1, -854536
    invoke-virtual {v0, v1}, Landroid/widget/TextView;->setTextColor(I)V
    const/high16 v1, 0x41400000
    invoke-virtual {v0, v1}, Landroid/widget/TextView;->setTextSize(F)V
    invoke-direct {p0, v0}, Lcom/bossalien/racer01/ModMenu;->applyGameTypeface(Landroid/widget/TextView;)V
    const/4 v1, 0
    invoke-virtual {v0, v1}, Landroid/widget/TextView;->setAllCaps(Z)V
    const/16 v1, 0x11
    invoke-virtual {v0, v1}, Landroid/widget/TextView;->setGravity(I)V

    const/16 v1, 0xa
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2
    const/4 v1, 0x2
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v3
    invoke-virtual {v0, v2, v3, v2, v3}, Landroid/view/View;->setPadding(IIII)V

    const/16 v1, 0x64
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    invoke-virtual {v0, v1}, Landroid/view/View;->setMinimumWidth(I)V
    const/16 v1, 0x20
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    invoke-virtual {v0, v1}, Landroid/view/View;->setMinimumHeight(I)V

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeSteelBg()Landroid/graphics/drawable/Drawable;
    move-result-object v4
    invoke-virtual {v0, v4}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V

    const/4 v1, 1
    invoke-virtual {v0, v1}, Landroid/view/View;->setClickable(Z)V
    return-object v0
.end method


.method private stylePrimaryButton(Landroid/widget/Button;)V
    .locals 2

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeBlueButtonBg()Landroid/graphics/drawable/StateListDrawable;
    move-result-object v0
    invoke-virtual {p1, v0}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V

    const v0, -16047568
    invoke-virtual {p1, v0}, Landroid/widget/TextView;->setTextColor(I)V

    invoke-direct {p0, p1}, Lcom/bossalien/racer01/ModMenu;->applyGameTypeface(Landroid/widget/TextView;)V

    return-void
.end method


.method private styleTabButton(Landroid/widget/Button;Z)V
    .locals 2

    if-eqz p2, :inactive

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeBlueButtonBg()Landroid/graphics/drawable/StateListDrawable;
    move-result-object v0
    invoke-virtual {p1, v0}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V
    const v0, -16047568
    invoke-virtual {p1, v0}, Landroid/widget/TextView;->setTextColor(I)V
    invoke-direct {p0, p1}, Lcom/bossalien/racer01/ModMenu;->applyGameTypeface(Landroid/widget/TextView;)V
    const/4 v0, 2
    invoke-direct {p0, v0}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v0
    int-to-float v0, v0
    invoke-virtual {p1, v0}, Landroid/view/View;->setElevation(F)V
    return-void

    :inactive
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeBlackButtonBg()Landroid/graphics/drawable/StateListDrawable;
    move-result-object v0
    invoke-virtual {p1, v0}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V
    const v0, -854536
    invoke-virtual {p1, v0}, Landroid/widget/TextView;->setTextColor(I)V
    invoke-direct {p0, p1}, Lcom/bossalien/racer01/ModMenu;->applyGameTypeface(Landroid/widget/TextView;)V
    const/4 v0, 0
    int-to-float v0, v0
    invoke-virtual {p1, v0}, Landroid/view/View;->setElevation(F)V
    return-void
.end method


.method private makeButton(Ljava/lang/String;)Landroid/widget/Button;
    .locals 5

    new-instance v0, Landroid/widget/Button;
    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v0, v1}, Landroid/widget/Button;-><init>(Landroid/content/Context;)V

    invoke-virtual {v0, p1}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V
    const v1, -854536
    invoke-virtual {v0, v1}, Landroid/widget/TextView;->setTextColor(I)V
    const/high16 v1, 0x41600000
    invoke-virtual {v0, v1}, Landroid/widget/TextView;->setTextSize(F)V
    invoke-direct {p0, v0}, Lcom/bossalien/racer01/ModMenu;->applyGameTypeface(Landroid/widget/TextView;)V
    const/4 v1, 0x0
    invoke-virtual {v0, v1}, Landroid/widget/TextView;->setAllCaps(Z)V
    const/16 v1, 0x11
    invoke-virtual {v0, v1}, Landroid/widget/TextView;->setGravity(I)V

    const/16 v1, 0xa
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2
    const/16 v1, 0x2
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v3
    invoke-virtual {v0, v2, v3, v2, v3}, Landroid/view/View;->setPadding(IIII)V

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeSteelBg()Landroid/graphics/drawable/Drawable;
    move-result-object v4
    invoke-virtual {v0, v4}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V

    const/16 v1, 0x1f
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    invoke-virtual {v0, v1}, Landroid/view/View;->setMinimumHeight(I)V
    const/4 v1, 0x1
    invoke-virtual {v0, v1}, Landroid/view/View;->setClickable(Z)V
    const/4 v1, 0x2
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    int-to-float v1, v1
    invoke-virtual {v0, v1}, Landroid/view/View;->setElevation(F)V
    return-object v0
.end method


.method private makeSmallButton(Ljava/lang/String;)Landroid/widget/Button;
    .locals 3

    invoke-direct {p0, p1}, Lcom/bossalien/racer01/ModMenu;->makeButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v0
    const/high16 v1, 0x41300000
    invoke-virtual {v0, v1}, Landroid/widget/TextView;->setTextSize(F)V

    const/16 v1, 0x8
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    const/4 v2, 0x2
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2
    invoke-virtual {v0, v1, v2, v1, v2}, Landroid/view/View;->setPadding(IIII)V

    const/16 v1, 0x22
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    invoke-virtual {v0, v1}, Landroid/view/View;->setMinimumWidth(I)V
    const/16 v1, 0x18
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    invoke-virtual {v0, v1}, Landroid/view/View;->setMinimumHeight(I)V
    return-object v0
.end method


.method private makeRow()Landroid/widget/LinearLayout;
    .locals 2

    new-instance v0, Landroid/widget/LinearLayout;

    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v0, v1}, Landroid/widget/LinearLayout;-><init>(Landroid/content/Context;)V

    const/4 v1, 0x0
    invoke-virtual {v0, v1}, Landroid/widget/LinearLayout;->setOrientation(I)V

    return-object v0
.end method


.method private addWeightedView(Landroid/view/ViewGroup;Landroid/view/View;F)V
    .locals 4

    new-instance v0, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v1, 0x0
    const/16 v2, 0x1f
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2
    invoke-direct {v0, v1, v2, p3}, Landroid/widget/LinearLayout$LayoutParams;-><init>(IIF)V

    const/16 v1, 0x3
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1

    const/4 v2, 0x0
    invoke-virtual {v0, v1, v2, v1, v2}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V

    invoke-virtual {p1, p2, v0}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V
    return-void
.end method


.method private addWrapView(Landroid/view/ViewGroup;Landroid/view/View;)V
    .locals 4

    new-instance v0, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v1, -0x2
    const/16 v3, 0x1f
    invoke-direct {p0, v3}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v3
    invoke-direct {v0, v1, v3}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V

    const/16 v1, 0x3
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1

    const/4 v2, 0x0
    invoke-virtual {v0, v1, v2, v1, v2}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V

    invoke-virtual {p1, p2, v0}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V
    return-void
.end method


.method private setActionButtonHeight(Landroid/view/View;)V
    .locals 2

    invoke-virtual {p1}, Landroid/view/View;->getLayoutParams()Landroid/view/ViewGroup$LayoutParams;
    move-result-object v0

    const/16 v1, 0x1f
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1

    iput v1, v0, Landroid/view/ViewGroup$LayoutParams;->height:I
    invoke-virtual {p1, v0}, Landroid/view/View;->setLayoutParams(Landroid/view/ViewGroup$LayoutParams;)V
    return-void
.end method


.method private setButtonWidthDp(Landroid/view/View;I)V
    .locals 2

    invoke-virtual {p1}, Landroid/view/View;->getLayoutParams()Landroid/view/ViewGroup$LayoutParams;
    move-result-object v0

    invoke-direct {p0, p2}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1

    iput v1, v0, Landroid/view/ViewGroup$LayoutParams;->width:I
    invoke-virtual {p1, v0}, Landroid/view/View;->setLayoutParams(Landroid/view/ViewGroup$LayoutParams;)V
    return-void
.end method


.method private addFullWidthView(Landroid/view/ViewGroup;Landroid/view/View;)V
    .locals 4

    new-instance v0, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v1, -0x1
    const/4 v2, -0x2
    invoke-direct {v0, v1, v2}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V

    const/4 v1, 0x2
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1

    const/4 v2, 0x1
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2

    invoke-virtual {v0, v1, v2, v1, v2}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V

    invoke-virtual {p1, p2, v0}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    return-void
.end method


.method private createFloatingButton()V
    .locals 6

    const-string v0, "MOD"
    invoke-direct {p0, v0}, Lcom/bossalien/racer01/ModMenu;->makeButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v0
    iput-object v0, p0, Lcom/bossalien/racer01/ModMenu;->floatingButton:Landroid/widget/Button;

    # Game's yellow/orange button plate (tik: cleaned in-game '+' button)
    const-string v1, "mod_button"
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->makeAssetDrawable(Ljava/lang/String;)Landroid/graphics/drawable/BitmapDrawable;
    move-result-object v1
    if-eqz v1, :bg_fallback
    invoke-virtual {v0, v1}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V
    goto :bg_done

    :bg_fallback
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeGoldGradient()Landroid/graphics/drawable/GradientDrawable;
    move-result-object v1
    invoke-virtual {v0, v1}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V

    :bg_done
    const v1, -15068410
    invoke-virtual {v0, v1}, Landroid/widget/TextView;->setTextColor(I)V
    const/high16 v1, 0x41800000
    invoke-virtual {v0, v1}, Landroid/widget/TextView;->setTextSize(F)V
    invoke-direct {p0, v0}, Lcom/bossalien/racer01/ModMenu;->applyGameTypeface(Landroid/widget/TextView;)V
    const v1, 0x3d4ccccd
    invoke-virtual {v0, v1}, Landroid/widget/TextView;->setLetterSpacing(F)V

    const/16 v1, 0xc
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2
    const/16 v1, 0x8
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v3
    invoke-virtual {v0, v2, v3, v2, v3}, Landroid/view/View;->setPadding(IIII)V

    const/16 v1, 0x40
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    invoke-virtual {v0, v1}, Landroid/view/View;->setMinimumWidth(I)V
    const/16 v1, 0x32
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    invoke-virtual {v0, v1}, Landroid/view/View;->setMinimumHeight(I)V

    const/4 v1, 6
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    int-to-float v1, v1
    invoke-virtual {v0, v1}, Landroid/view/View;->setElevation(F)V

    const/4 v1, 1
    invoke-virtual {v0, v1}, Landroid/view/View;->setClickable(Z)V
    invoke-virtual {v0, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    invoke-virtual {v0, p0}, Landroid/view/View;->setOnTouchListener(Landroid/view/View$OnTouchListener;)V
    return-void
.end method


.method private createPanel()V
    .locals 15

    new-instance v0, Landroid/widget/LinearLayout;
    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v0, v1}, Landroid/widget/LinearLayout;-><init>(Landroid/content/Context;)V
    const/4 v1, 1
    invoke-virtual {v0, v1}, Landroid/widget/LinearLayout;->setOrientation(I)V

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makePanelBg()Landroid/graphics/drawable/Drawable;
    move-result-object v1
    invoke-virtual {v0, v1}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V

    const/16 v1, 0xc
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    invoke-virtual {v0, v1, v1, v1, v1}, Landroid/view/View;->setPadding(IIII)V
    const/16 v2, 8
    invoke-virtual {v0, v2}, Landroid/view/View;->setVisibility(I)V
    const/16 v1, 8
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    int-to-float v1, v1
    invoke-virtual {v0, v1}, Landroid/view/View;->setElevation(F)V
    iput-object v0, p0, Lcom/bossalien/racer01/ModMenu;->panel:Landroid/widget/LinearLayout;

    # Header row with game carbon-fibre strip
    new-instance v1, Landroid/widget/LinearLayout;
    iget-object v2, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v1, v2}, Landroid/widget/LinearLayout;-><init>(Landroid/content/Context;)V
    const/4 v2, 0
    invoke-virtual {v1, v2}, Landroid/widget/LinearLayout;->setOrientation(I)V
    const/16 v2, 0x10
    invoke-virtual {v1, v2}, Landroid/widget/LinearLayout;->setGravity(I)V

    const-string v2, "header_bar"
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->makeAssetDrawable(Ljava/lang/String;)Landroid/graphics/drawable/BitmapDrawable;
    move-result-object v2
    if-eqz v2, :hdr_nobg
    invoke-virtual {v1, v2}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V
    const/16 v2, 0x6
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2
    const/16 v3, 0x4
    invoke-direct {p0, v3}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v3
    invoke-virtual {v1, v2, v3, v2, v3}, Landroid/view/View;->setPadding(IIII)V

    :hdr_nobg
    # Game logo
    new-instance v2, Landroid/widget/ImageView;
    iget-object v3, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v2, v3}, Landroid/widget/ImageView;-><init>(Landroid/content/Context;)V
    const-string v3, "logo_csr"
    invoke-direct {p0, v3}, Lcom/bossalien/racer01/ModMenu;->loadAssetBitmap(Ljava/lang/String;)Landroid/graphics/Bitmap;
    move-result-object v3
    if-eqz v3, :logo_nobmp
    invoke-virtual {v2, v3}, Landroid/widget/ImageView;->setImageBitmap(Landroid/graphics/Bitmap;)V

    :logo_nobmp
    sget-object v3, Landroid/widget/ImageView$ScaleType;->FIT_CENTER:Landroid/widget/ImageView$ScaleType;
    invoke-virtual {v2, v3}, Landroid/widget/ImageView;->setScaleType(Landroid/widget/ImageView$ScaleType;)V
    const/4 v3, 0
    invoke-virtual {v2, v3}, Landroid/view/View;->setClickable(Z)V
    const/16 v3, 0x40
    invoke-direct {p0, v3}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v3
    const/16 v4, 0x18
    invoke-direct {p0, v4}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v4
    new-instance v5, Landroid/widget/LinearLayout$LayoutParams;
    invoke-direct {v5, v3, v4}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/16 v3, 0x8
    invoke-direct {p0, v3}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v3
    const/4 v4, 0
    invoke-virtual {v5, v4, v4, v3, v4}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    invoke-virtual {v1, v2, v5}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    # Title column
    new-instance v2, Landroid/widget/LinearLayout;
    iget-object v3, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v2, v3}, Landroid/widget/LinearLayout;-><init>(Landroid/content/Context;)V
    const/4 v3, 1
    invoke-virtual {v2, v3}, Landroid/widget/LinearLayout;->setOrientation(I)V
    new-instance v6, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v3, 0
    const/4 v4, -2
    const/high16 v7, 0x3f800000
    invoke-direct {v6, v3, v4, v7}, Landroid/widget/LinearLayout$LayoutParams;-><init>(IIF)V
    invoke-virtual {v1, v2, v6}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    new-instance v3, Landroid/widget/TextView;
    iget-object v6, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v3, v6}, Landroid/widget/TextView;-><init>(Landroid/content/Context;)V
    const-string v6, "MOD MENU"
    invoke-virtual {v3, v6}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V
    const/high16 v6, 0x41900000
    invoke-virtual {v3, v6}, Landroid/widget/TextView;->setTextSize(F)V
    const v6, -854536
    invoke-virtual {v3, v6}, Landroid/widget/TextView;->setTextColor(I)V
    invoke-direct {p0, v3}, Lcom/bossalien/racer01/ModMenu;->applyGameTypeface(Landroid/widget/TextView;)V
    const v6, 0x3d75c28f
    invoke-virtual {v3, v6}, Landroid/widget/TextView;->setLetterSpacing(F)V
    invoke-virtual {v2, v3}, Landroid/view/ViewGroup;->addView(Landroid/view/View;)V

    # Status pill using the game's metal bar frame
    new-instance v3, Landroid/widget/TextView;
    iget-object v6, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v3, v6}, Landroid/widget/TextView;-><init>(Landroid/content/Context;)V
    const-string v6, "native=...  flags=0x0"
    invoke-virtual {v3, v6}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V
    const/high16 v6, 0x41200000
    invoke-virtual {v3, v6}, Landroid/widget/TextView;->setTextSize(F)V
    invoke-direct {p0, v3}, Lcom/bossalien/racer01/ModMenu;->applyGameTypeface(Landroid/widget/TextView;)V
    const v6, -3682088
    invoke-virtual {v3, v6}, Landroid/widget/TextView;->setTextColor(I)V
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeSteelBg()Landroid/graphics/drawable/Drawable;
    move-result-object v6
    invoke-virtual {v3, v6}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V
    const/16 v6, 0x8
    invoke-direct {p0, v6}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v6
    const/4 v7, 2
    invoke-direct {p0, v7}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v7
    invoke-virtual {v3, v6, v7, v6, v7}, Landroid/view/View;->setPadding(IIII)V
    new-instance v6, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v7, -2
    invoke-direct {v6, v7, v7}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/4 v7, 0
    const/4 v8, 4
    invoke-direct {p0, v8}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v8
    invoke-virtual {v6, v7, v8, v7, v7}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    invoke-virtual {v2, v3, v6}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V
    iput-object v3, p0, Lcom/bossalien/racer01/ModMenu;->statusView:Landroid/widget/TextView;

    # Close button using the game's red X badge
    new-instance v2, Landroid/widget/TextView;
    iget-object v3, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v2, v3}, Landroid/widget/TextView;-><init>(Landroid/content/Context;)V
    const-string v3, "×"
    invoke-virtual {v2, v3}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V
    const/high16 v3, 0x41a00000
    invoke-virtual {v2, v3}, Landroid/widget/TextView;->setTextSize(F)V
    const v3, -854536
    invoke-virtual {v2, v3}, Landroid/widget/TextView;->setTextColor(I)V
    const/16 v3, 0x11
    invoke-virtual {v2, v3}, Landroid/widget/TextView;->setGravity(I)V
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->applyGameTypeface(Landroid/widget/TextView;)V
    const-string v3, "close_x"
    invoke-direct {p0, v3}, Lcom/bossalien/racer01/ModMenu;->makeAssetDrawable(Ljava/lang/String;)Landroid/graphics/drawable/BitmapDrawable;
    move-result-object v3
    if-eqz v3, :close_fallback
    invoke-virtual {v2, v3}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V
    const-string v3, ""
    invoke-virtual {v2, v3}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V
    goto :close_done

    :close_fallback
    const v3, -7464165
    const v4, -7366237
    const/16 v5, 0xb
    invoke-direct {p0, v3, v4, v5}, Lcom/bossalien/racer01/ModMenu;->makeRoundBgR(III)Landroid/graphics/drawable/GradientDrawable;
    move-result-object v3
    invoke-virtual {v2, v3}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V

    :close_done
    const/16 v3, 0x22
    invoke-direct {p0, v3}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v3
    new-instance v4, Landroid/widget/LinearLayout$LayoutParams;
    invoke-direct {v4, v3, v3}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    invoke-virtual {v1, v2, v4}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V
    const/4 v3, 1
    invoke-virtual {v2, v3}, Landroid/view/View;->setClickable(Z)V
    invoke-virtual {v2, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    iput-object v2, p0, Lcom/bossalien/racer01/ModMenu;->btnCloseX:Landroid/widget/TextView;

    new-instance v2, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v3, -1
    const/4 v4, -2
    invoke-direct {v2, v3, v4}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/4 v3, 0
    const/16 v4, 0x8
    invoke-direct {p0, v4}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v4
    invoke-virtual {v2, v3, v3, v3, v4}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    invoke-virtual {v0, v1, v2}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    # Checkbox array and restore flags
    const/4 v1, 4
    new-array v2, v1, [Landroid/widget/CheckBox;
    iput-object v2, p0, Lcom/bossalien/racer01/ModMenu;->cbs:[Landroid/widget/CheckBox;

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->readConfigMask()I
    move-result v3

    sget-boolean v4, Lcom/bossalien/racer01/ModMenu;->sNativeLoaded:Z
    if-eqz v4, :after_restore

    const/4 v4, 0
    :restore_loop
    if-ge v4, v1, :after_restore
    sget-object v6, Lcom/bossalien/racer01/ModMenu;->IDS:[I
    aget v6, v6, v4
    const/4 v7, 1
    shl-int v8, v7, v6
    and-int v8, v8, v3
    if-eqz v8, :restore_next
    invoke-static {v6, v7}, Lcom/bossalien/racer01/ModMenu;->callNativeSetFlag(II)V
    :restore_next
    add-int/lit8 v4, v4, 1
    goto :restore_loop

    :after_restore
    const/4 v4, 0

    :cb_loop
    const/4 v5, 4
    if-ge v4, v5, :cb_done

    # Toggle switch
    new-instance v6, Landroid/widget/CheckBox;
    iget-object v5, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v6, v5}, Landroid/widget/CheckBox;-><init>(Landroid/content/Context;)V
    const-string v5, ""
    invoke-virtual {v6, v5}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V
    const/4 v5, 0
    invoke-virtual {v6, v5}, Landroid/widget/CompoundButton;->setButtonDrawable(Landroid/graphics/drawable/Drawable;)V
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeToggleDrawable()Landroid/graphics/drawable/StateListDrawable;
    move-result-object v5
    invoke-virtual {v6, v5}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V
    invoke-virtual {v6, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V

    sget-boolean v5, Lcom/bossalien/racer01/ModMenu;->sNativeLoaded:Z
    if-eqz v5, :cb_use_cfg
    sget-object v5, Lcom/bossalien/racer01/ModMenu;->IDS:[I
    aget v5, v5, v4
    invoke-static {v5}, Lcom/bossalien/racer01/ModMenu;->callNativeGetFlag(I)I
    move-result v5
    goto :cb_got_state
    :cb_use_cfg
    sget-object v5, Lcom/bossalien/racer01/ModMenu;->IDS:[I
    aget v5, v5, v4
    const/4 v7, 1
    shl-int v8, v7, v5
    and-int v5, v8, v3
    :cb_got_state
    if-eqz v5, :cb_set_zero
    const/4 v5, 1
    goto :cb_do_set
    :cb_set_zero
    const/4 v5, 0
    :cb_do_set
    invoke-virtual {v6, v5}, Landroid/widget/CompoundButton;->setChecked(Z)V

    # Row label
    new-instance v10, Landroid/widget/TextView;
    iget-object v5, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v10, v5}, Landroid/widget/TextView;-><init>(Landroid/content/Context;)V
    sget-object v5, Lcom/bossalien/racer01/ModMenu;->LABELS:[Ljava/lang/String;
    aget-object v5, v5, v4
    invoke-virtual {v10, v5}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V
    const v5, -854536
    invoke-virtual {v10, v5}, Landroid/widget/TextView;->setTextColor(I)V
    const/high16 v5, 0x41600000
    invoke-virtual {v10, v5}, Landroid/widget/TextView;->setTextSize(F)V
    invoke-direct {p0, v10}, Lcom/bossalien/racer01/ModMenu;->applyGameTypeface(Landroid/widget/TextView;)V

    # Row card: dark steel gradient with game silver border
    new-instance v11, Landroid/widget/LinearLayout;
    iget-object v5, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v11, v5}, Landroid/widget/LinearLayout;-><init>(Landroid/content/Context;)V
    const/4 v5, 0
    invoke-virtual {v11, v5}, Landroid/widget/LinearLayout;->setOrientation(I)V
    const/16 v5, 0x10
    invoke-virtual {v11, v5}, Landroid/widget/LinearLayout;->setGravity(I)V
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeBlackButtonBg()Landroid/graphics/drawable/StateListDrawable;
    move-result-object v5
    invoke-virtual {v11, v5}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V
    const/16 v5, 0xa
    invoke-direct {p0, v5}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v5
    const/16 v7, 0x2
    invoke-direct {p0, v7}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v7
    invoke-virtual {v11, v5, v7, v5, v7}, Landroid/view/View;->setPadding(IIII)V
    const/4 v5, 1
    invoke-virtual {v11, v5}, Landroid/view/View;->setClickable(Z)V
    invoke-virtual {v11, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    const/16 v5, 0x3e8
    add-int v5, v5, v4
    invoke-static {v5}, Ljava/lang/Integer;->valueOf(I)Ljava/lang/Integer;
    move-result-object v5
    invoke-virtual {v11, v5}, Landroid/view/View;->setTag(Ljava/lang/Object;)V

    # Game icon for this mod row
    sget-object v12, Lcom/bossalien/racer01/ModMenu;->ICON_NAMES:[Ljava/lang/String;
    aget-object v12, v12, v4
    const/16 v13, 0x1a
    invoke-direct {p0, v12, v13}, Lcom/bossalien/racer01/ModMenu;->makeAssetIcon(Ljava/lang/String;I)Landroid/widget/ImageView;
    move-result-object v12
    invoke-virtual {v11, v12}, Landroid/view/ViewGroup;->addView(Landroid/view/View;)V

    new-instance v5, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v7, 0
    const/4 v8, -2
    const/high16 v9, 0x3f800000
    invoke-direct {v5, v7, v8, v9}, Landroid/widget/LinearLayout$LayoutParams;-><init>(IIF)V
    const/16 v7, 0x10
    iput v7, v5, Landroid/widget/LinearLayout$LayoutParams;->gravity:I
    invoke-virtual {v11, v10, v5}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    const/16 v5, 0x2e
    invoke-direct {p0, v5}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v5
    const/16 v7, 0x1a
    invoke-direct {p0, v7}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v7
    new-instance v8, Landroid/widget/LinearLayout$LayoutParams;
    invoke-direct {v8, v5, v7}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/16 v5, 0x10
    iput v5, v8, Landroid/widget/LinearLayout$LayoutParams;->gravity:I
    invoke-virtual {v11, v6, v8}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    aput-object v6, v2, v4

    new-instance v5, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v7, -1
    const/16 v8, 0x1f
    invoke-direct {p0, v8}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v8
    invoke-direct {v5, v7, v8}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/4 v7, 0
    const/16 v8, 0x8
    invoke-direct {p0, v8}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v8
    invoke-virtual {v5, v7, v7, v7, v8}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    invoke-virtual {v0, v11, v5}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    add-int/lit8 v4, v4, 1
    goto :cb_loop

    :cb_done
    # Instant Progress action button (replaces the old Instant Win toggle)
    const-string v5, "INSTANT PROGRESS"
    invoke-direct {p0, v5}, Lcom/bossalien/racer01/ModMenu;->makeButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v12
    iput-object v12, p0, Lcom/bossalien/racer01/ModMenu;->btnInstantProgress:Landroid/widget/Button;
    invoke-direct {p0, v12}, Lcom/bossalien/racer01/ModMenu;->stylePrimaryButton(Landroid/widget/Button;)V
    const-string v5, "icon_win"
    invoke-direct {p0, v12, v5}, Lcom/bossalien/racer01/ModMenu;->setButtonIcon(Landroid/widget/Button;Ljava/lang/String;)V
    invoke-virtual {v12, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    invoke-direct {p0, v0, v12}, Lcom/bossalien/racer01/ModMenu;->addFullWidthView(Landroid/view/ViewGroup;Landroid/view/View;)V
    invoke-direct {p0, v12}, Lcom/bossalien/racer01/ModMenu;->setActionButtonHeight(Landroid/view/View;)V

    # Language selection action
    const-string v5, "SET LANGUAGE"
    invoke-direct {p0, v5}, Lcom/bossalien/racer01/ModMenu;->makeButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v12
    iput-object v12, p0, Lcom/bossalien/racer01/ModMenu;->btnLanguage:Landroid/widget/Button;
    invoke-virtual {v12, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    invoke-direct {p0, v12}, Lcom/bossalien/racer01/ModMenu;->stylePrimaryButton(Landroid/widget/Button;)V
    invoke-direct {p0, v0, v12}, Lcom/bossalien/racer01/ModMenu;->addFullWidthView(Landroid/view/ViewGroup;Landroid/view/View;)V
    invoke-direct {p0, v12}, Lcom/bossalien/racer01/ModMenu;->setActionButtonHeight(Landroid/view/View;)V

    # Footer actions (Resources is the only bottom action; all on/off removed)
    new-instance v4, Landroid/widget/LinearLayout;
    iget-object v5, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v4, v5}, Landroid/widget/LinearLayout;-><init>(Landroid/content/Context;)V
    const/4 v5, 0
    invoke-virtual {v4, v5}, Landroid/widget/LinearLayout;->setOrientation(I)V
    const/16 v5, 0x10
    invoke-virtual {v4, v5}, Landroid/widget/LinearLayout;->setGravity(I)V

    const/high16 v13, 0x3f800000
    const-string v5, "RESOURCES"
    invoke-direct {p0, v5}, Lcom/bossalien/racer01/ModMenu;->makeButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v12
    iput-object v12, p0, Lcom/bossalien/racer01/ModMenu;->btnResources:Landroid/widget/Button;
    invoke-virtual {v12, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    invoke-direct {p0, v12}, Lcom/bossalien/racer01/ModMenu;->stylePrimaryButton(Landroid/widget/Button;)V
    invoke-direct {p0, v4, v12, v13}, Lcom/bossalien/racer01/ModMenu;->addWeightedView(Landroid/view/ViewGroup;Landroid/view/View;F)V
    invoke-direct {p0, v12}, Lcom/bossalien/racer01/ModMenu;->setActionButtonHeight(Landroid/view/View;)V

    new-instance v5, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v7, -1
    const/4 v8, -2
    invoke-direct {v5, v7, v8}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/4 v7, 0
    const/4 v8, 2
    invoke-direct {p0, v8}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v8
    invoke-virtual {v5, v7, v8, v7, v7}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    invoke-virtual {v0, v4, v5}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->updateStatus()V
    return-void
.end method


.method private computeResourceListHeightPx()I
    .locals 5

    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    if-eqz v0, :fallback

    invoke-virtual {v0}, Landroid/app/Activity;->getResources()Landroid/content/res/Resources;
    move-result-object v0
    if-eqz v0, :fallback

    invoke-virtual {v0}, Landroid/content/res/Resources;->getDisplayMetrics()Landroid/util/DisplayMetrics;
    move-result-object v0
    if-eqz v0, :fallback

    iget v1, v0, Landroid/util/DisplayMetrics;->heightPixels:I

    # Reserve panel top + chrome + bottom margin: 68 + 191 + 8 = 267dp
    const/16 v2, 0x44
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2
    sub-int/2addr v1, v2

    const/16 v2, 0xbf
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2
    sub-int/2addr v1, v2

    const/16 v2, 0x8
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2
    sub-int/2addr v1, v2

    # rows = floor((available + 4dp) / 32dp)
    const/4 v2, 0x4
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2
    add-int/2addr v1, v2

    const/16 v2, 0x20
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2
    div-int/2addr v1, v2

    # clamp to 3..6 rows
    const/4 v2, 0x3
    if-ge v1, v2, :min_ok
    move v1, v2

    :min_ok
    const/4 v2, 0x6
    if-le v1, v2, :max_ok
    move v1, v2

    :max_ok
    # height = rows * 32dp - 4dp
    const/16 v2, 0x20
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2
    mul-int/2addr v1, v2

    const/4 v2, 0x4
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2
    sub-int/2addr v1, v2

    if-gez v1, :ok
    const/4 v1, 0x0

    :ok
    return v1

    :fallback
    const/16 v0, 0x7c
    invoke-direct {p0, v0}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v0
    return v0
.end method


.method private createResourcePanel()V
    .locals 15

    new-instance v0, Landroid/widget/LinearLayout;
    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v0, v1}, Landroid/widget/LinearLayout;-><init>(Landroid/content/Context;)V
    const/4 v1, 1
    invoke-virtual {v0, v1}, Landroid/widget/LinearLayout;->setOrientation(I)V

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makePanelBg()Landroid/graphics/drawable/Drawable;
    move-result-object v1
    invoke-virtual {v0, v1}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V

    const/16 v1, 0xa
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    invoke-virtual {v0, v1, v1, v1, v1}, Landroid/view/View;->setPadding(IIII)V
    const/16 v2, 8
    invoke-virtual {v0, v2}, Landroid/view/View;->setVisibility(I)V
    const/16 v1, 8
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1
    int-to-float v1, v1
    invoke-virtual {v0, v1}, Landroid/view/View;->setElevation(F)V
    iput-object v0, p0, Lcom/bossalien/racer01/ModMenu;->resourcePanel:Landroid/widget/LinearLayout;

    # Header with game carbon strip + CSR logo
    new-instance v1, Landroid/widget/LinearLayout;
    iget-object v2, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v1, v2}, Landroid/widget/LinearLayout;-><init>(Landroid/content/Context;)V
    const/4 v2, 0
    invoke-virtual {v1, v2}, Landroid/widget/LinearLayout;->setOrientation(I)V
    const/16 v2, 0x10
    invoke-virtual {v1, v2}, Landroid/widget/LinearLayout;->setGravity(I)V

    const-string v2, "header_bar"
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->makeAssetDrawable(Ljava/lang/String;)Landroid/graphics/drawable/BitmapDrawable;
    move-result-object v2
    if-eqz v2, :rhdr_nobg
    invoke-virtual {v1, v2}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V
    const/16 v2, 0x6
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2
    const/16 v3, 0x4
    invoke-direct {p0, v3}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v3
    invoke-virtual {v1, v2, v3, v2, v3}, Landroid/view/View;->setPadding(IIII)V

    :rhdr_nobg
    new-instance v2, Landroid/widget/ImageView;
    iget-object v3, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v2, v3}, Landroid/widget/ImageView;-><init>(Landroid/content/Context;)V
    const-string v3, "logo_csr"
    invoke-direct {p0, v3}, Lcom/bossalien/racer01/ModMenu;->loadAssetBitmap(Ljava/lang/String;)Landroid/graphics/Bitmap;
    move-result-object v3
    if-eqz v3, :rlogo_nobmp
    invoke-virtual {v2, v3}, Landroid/widget/ImageView;->setImageBitmap(Landroid/graphics/Bitmap;)V

    :rlogo_nobmp
    sget-object v3, Landroid/widget/ImageView$ScaleType;->FIT_CENTER:Landroid/widget/ImageView$ScaleType;
    invoke-virtual {v2, v3}, Landroid/widget/ImageView;->setScaleType(Landroid/widget/ImageView$ScaleType;)V
    const/4 v3, 0
    invoke-virtual {v2, v3}, Landroid/view/View;->setClickable(Z)V
    const/16 v3, 0x3c
    invoke-direct {p0, v3}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v3
    const/16 v4, 0x17
    invoke-direct {p0, v4}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v4
    new-instance v5, Landroid/widget/LinearLayout$LayoutParams;
    invoke-direct {v5, v3, v4}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/16 v3, 0x8
    invoke-direct {p0, v3}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v3
    const/4 v4, 0
    invoke-virtual {v5, v4, v4, v3, v4}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    invoke-virtual {v1, v2, v5}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    new-instance v2, Landroid/widget/LinearLayout;
    iget-object v3, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v2, v3}, Landroid/widget/LinearLayout;-><init>(Landroid/content/Context;)V
    const/4 v3, 1
    invoke-virtual {v2, v3}, Landroid/widget/LinearLayout;->setOrientation(I)V
    new-instance v5, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v3, 0
    const/4 v4, -2
    const/high16 v6, 0x3f800000
    invoke-direct {v5, v3, v4, v6}, Landroid/widget/LinearLayout$LayoutParams;-><init>(IIF)V
    invoke-virtual {v1, v2, v5}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    new-instance v3, Landroid/widget/TextView;
    iget-object v5, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v3, v5}, Landroid/widget/TextView;-><init>(Landroid/content/Context;)V
    const-string v5, "RESOURCE MANAGER"
    invoke-virtual {v3, v5}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V
    const/high16 v5, 0x41800000
    invoke-virtual {v3, v5}, Landroid/widget/TextView;->setTextSize(F)V
    const v5, -854536
    invoke-virtual {v3, v5}, Landroid/widget/TextView;->setTextColor(I)V
    invoke-direct {p0, v3}, Lcom/bossalien/racer01/ModMenu;->applyGameTypeface(Landroid/widget/TextView;)V
    const v5, 0x3d4ccccd
    invoke-virtual {v3, v5}, Landroid/widget/TextView;->setLetterSpacing(F)V
    invoke-virtual {v2, v3}, Landroid/view/ViewGroup;->addView(Landroid/view/View;)V

    new-instance v3, Landroid/widget/TextView;
    iget-object v5, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v3, v5}, Landroid/widget/TextView;-><init>(Landroid/content/Context;)V
    const-string v5, "native=..."
    invoke-virtual {v3, v5}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V
    const/high16 v5, 0x41100000
    invoke-virtual {v3, v5}, Landroid/widget/TextView;->setTextSize(F)V
    const v5, -3682088
    invoke-virtual {v3, v5}, Landroid/widget/TextView;->setTextColor(I)V
    invoke-direct {p0, v3}, Lcom/bossalien/racer01/ModMenu;->applyGameTypeface(Landroid/widget/TextView;)V
    const/4 v5, 1
    invoke-virtual {v3, v5}, Landroid/widget/TextView;->setSingleLine(Z)V
    sget-object v5, Landroid/text/TextUtils$TruncateAt;->END:Landroid/text/TextUtils$TruncateAt;
    invoke-virtual {v3, v5}, Landroid/widget/TextView;->setEllipsize(Landroid/text/TextUtils$TruncateAt;)V
    new-instance v5, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v6, -2
    invoke-direct {v5, v6, v6}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/4 v6, 0
    const/4 v7, 2
    invoke-direct {p0, v7}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v7
    invoke-virtual {v5, v6, v7, v6, v6}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    invoke-virtual {v2, v3, v5}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V
    iput-object v3, p0, Lcom/bossalien/racer01/ModMenu;->resourceStatusView:Landroid/widget/TextView;

    new-instance v2, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v3, -1
    const/4 v4, -2
    invoke-direct {v2, v3, v4}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/4 v3, 0
    const/4 v4, 4
    invoke-direct {p0, v4}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v4
    invoke-virtual {v2, v3, v3, v3, v4}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    invoke-virtual {v0, v1, v2}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    # Game-style tabs
    new-instance v1, Landroid/widget/LinearLayout;
    iget-object v2, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v1, v2}, Landroid/widget/LinearLayout;-><init>(Landroid/content/Context;)V
    const/4 v2, 0
    invoke-virtual {v1, v2}, Landroid/widget/LinearLayout;->setOrientation(I)V
    const/16 v2, 0x10
    invoke-virtual {v1, v2}, Landroid/widget/LinearLayout;->setGravity(I)V

    const-string v5, "CARS"
    invoke-direct {p0, v5}, Lcom/bossalien/racer01/ModMenu;->makeTabButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v5
    iput-object v5, p0, Lcom/bossalien/racer01/ModMenu;->btnResCars:Landroid/widget/Button;
    invoke-virtual {v5, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    const-string v6, "icon_cars"
    invoke-direct {p0, v5, v6}, Lcom/bossalien/racer01/ModMenu;->setButtonIcon(Landroid/widget/Button;Ljava/lang/String;)V
    new-instance v6, Landroid/widget/LinearLayout$LayoutParams;
    const/16 v7, 0x70
    invoke-direct {p0, v7}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v7
    const/16 v8, 0x1f
    invoke-direct {p0, v8}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v8
    invoke-direct {v6, v7, v8}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/4 v7, 0
    const/4 v8, 6
    invoke-direct {p0, v8}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v8
    invoke-virtual {v6, v7, v7, v8, v7}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    invoke-virtual {v1, v5, v6}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    const-string v5, "UPGRADES"
    invoke-direct {p0, v5}, Lcom/bossalien/racer01/ModMenu;->makeTabButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v5
    iput-object v5, p0, Lcom/bossalien/racer01/ModMenu;->btnResUpgrades:Landroid/widget/Button;
    invoke-virtual {v5, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    const-string v6, "icon_upgrades"
    invoke-direct {p0, v5, v6}, Lcom/bossalien/racer01/ModMenu;->setButtonIcon(Landroid/widget/Button;Ljava/lang/String;)V
    new-instance v6, Landroid/widget/LinearLayout$LayoutParams;
    const/16 v7, 0x70
    invoke-direct {p0, v7}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v7
    const/16 v8, 0x1f
    invoke-direct {p0, v8}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v8
    invoke-direct {v6, v7, v8}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    invoke-virtual {v1, v5, v6}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V
    invoke-virtual {v0, v1}, Landroid/view/ViewGroup;->addView(Landroid/view/View;)V

    new-instance v1, Landroid/view/View;
    iget-object v2, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v1, v2}, Landroid/view/View;-><init>(Landroid/content/Context;)V
    const v2, -8616047
    invoke-virtual {v1, v2}, Landroid/view/View;->setBackgroundColor(I)V
    new-instance v2, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v3, -1
    const/4 v4, 1
    invoke-direct {p0, v4}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v4
    invoke-direct {v2, v3, v4}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    invoke-virtual {v0, v1, v2}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    # Controls toolbar sits directly on the panel (no nested card around it)
    new-instance v2, Landroid/widget/LinearLayout;
    iget-object v3, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v2, v3}, Landroid/widget/LinearLayout;-><init>(Landroid/content/Context;)V
    const/4 v3, 1
    invoke-virtual {v2, v3}, Landroid/widget/LinearLayout;->setOrientation(I)V
    iput-object v2, p0, Lcom/bossalien/racer01/ModMenu;->resourceControls:Landroid/widget/LinearLayout;

    new-instance v3, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v4, -1
    const/4 v5, -2
    invoke-direct {v3, v4, v5}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/4 v4, 0
    const/4 v5, 4
    invoke-direct {p0, v5}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v5
    const/4 v6, 2
    invoke-direct {p0, v6}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v6
    invoke-virtual {v3, v6, v5, v6, v4}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    invoke-virtual {v0, v2, v3}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    # List card
    new-instance v1, Landroid/widget/LinearLayout;
    iget-object v2, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v1, v2}, Landroid/widget/LinearLayout;-><init>(Landroid/content/Context;)V
    const/4 v2, 1
    invoke-virtual {v1, v2}, Landroid/widget/LinearLayout;->setOrientation(I)V
    const v2, -14408668
    const v3, -16382458
    const v4, -9800836
    const/16 v5, 0xa
    invoke-direct {p0, v2, v3, v4, v5}, Lcom/bossalien/racer01/ModMenu;->makeGradientBg(IIII)Landroid/graphics/drawable/GradientDrawable;
    move-result-object v2
    invoke-virtual {v1, v2}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V
    const/16 v2, 6
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2
    invoke-virtual {v1, v2, v2, v2, v2}, Landroid/view/View;->setPadding(IIII)V

    new-instance v2, Landroid/widget/ScrollView;
    iget-object v3, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v2, v3}, Landroid/widget/ScrollView;-><init>(Landroid/content/Context;)V
    const/4 v3, 0
    invoke-virtual {v2, v3}, Landroid/view/View;->setVerticalScrollBarEnabled(Z)V
    const/4 v3, 2
    invoke-virtual {v2, v3}, Landroid/view/View;->setOverScrollMode(I)V
    iput-object v2, p0, Lcom/bossalien/racer01/ModMenu;->resourceScroll:Landroid/widget/ScrollView;

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->computeResourceListHeightPx()I
    move-result v4
    new-instance v5, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v3, -1
    invoke-direct {v5, v3, v4}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    invoke-virtual {v1, v2, v5}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    new-instance v2, Landroid/widget/LinearLayout;
    iget-object v3, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v2, v3}, Landroid/widget/LinearLayout;-><init>(Landroid/content/Context;)V
    const/4 v3, 1
    invoke-virtual {v2, v3}, Landroid/widget/LinearLayout;->setOrientation(I)V
    iput-object v2, p0, Lcom/bossalien/racer01/ModMenu;->resourceContent:Landroid/widget/LinearLayout;
    new-instance v3, Landroid/widget/FrameLayout$LayoutParams;
    const/4 v4, -1
    const/4 v5, -2
    invoke-direct {v3, v4, v5}, Landroid/widget/FrameLayout$LayoutParams;-><init>(II)V
    iget-object v4, p0, Lcom/bossalien/racer01/ModMenu;->resourceScroll:Landroid/widget/ScrollView;
    invoke-virtual {v4, v2, v3}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    new-instance v2, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v3, -1
    const/4 v4, -2
    invoke-direct {v2, v3, v4}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/4 v3, 0
    const/4 v4, 0
    invoke-virtual {v2, v3, v3, v3, v4}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    invoke-virtual {v0, v1, v2}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    # Bottom bar: BACK ... CLOSE
    new-instance v1, Landroid/widget/LinearLayout;
    iget-object v2, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v1, v2}, Landroid/widget/LinearLayout;-><init>(Landroid/content/Context;)V
    const/4 v2, 0
    invoke-virtual {v1, v2}, Landroid/widget/LinearLayout;->setOrientation(I)V
    const/16 v2, 0x10
    invoke-virtual {v1, v2}, Landroid/widget/LinearLayout;->setGravity(I)V

    const-string v5, "BACK"
    invoke-direct {p0, v5}, Lcom/bossalien/racer01/ModMenu;->makeSmallButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v5
    iput-object v5, p0, Lcom/bossalien/racer01/ModMenu;->btnResBack:Landroid/widget/Button;
    invoke-virtual {v5, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    invoke-direct {p0, v1, v5}, Lcom/bossalien/racer01/ModMenu;->addWrapView(Landroid/view/ViewGroup;Landroid/view/View;)V
    const/16 v6, 0x5c
    invoke-direct {p0, v5, v6}, Lcom/bossalien/racer01/ModMenu;->setButtonWidthDp(Landroid/view/View;I)V

    new-instance v5, Landroid/view/View;
    iget-object v6, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v5, v6}, Landroid/view/View;-><init>(Landroid/content/Context;)V
    new-instance v6, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v7, 0
    const/4 v8, 1
    const/high16 v9, 0x3f800000
    invoke-direct {v6, v7, v8, v9}, Landroid/widget/LinearLayout$LayoutParams;-><init>(IIF)V
    invoke-virtual {v1, v5, v6}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    const-string v5, "CLOSE"
    invoke-direct {p0, v5}, Lcom/bossalien/racer01/ModMenu;->makeSmallButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v5
    iput-object v5, p0, Lcom/bossalien/racer01/ModMenu;->btnResClose:Landroid/widget/Button;
    invoke-virtual {v5, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    invoke-direct {p0, v1, v5}, Lcom/bossalien/racer01/ModMenu;->addWrapView(Landroid/view/ViewGroup;Landroid/view/View;)V
    const/16 v6, 0x5c
    invoke-direct {p0, v5, v6}, Lcom/bossalien/racer01/ModMenu;->setButtonWidthDp(Landroid/view/View;I)V

    new-instance v2, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v3, -1
    const/4 v4, -2
    invoke-direct {v2, v3, v4}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/4 v3, 0
    const/4 v4, 5
    invoke-direct {p0, v4}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v4
    invoke-virtual {v2, v3, v4, v3, v3}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    invoke-virtual {v0, v1, v2}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V
    return-void
.end method


.method private positionPanelsBelowButton()V
    .locals 8

    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->floatingButton:Landroid/widget/Button;
    if-eqz v0, :ret

    invoke-virtual {v0}, Landroid/view/View;->getX()F
    move-result v4
    float-to-int v4, v4

    invoke-virtual {v0}, Landroid/view/View;->getY()F
    move-result v5
    float-to-int v5, v5

    invoke-virtual {v0}, Landroid/view/View;->getHeight()I
    move-result v6
    if-gtz v6, :button_height_ok
    const/16 v7, 0x32
    invoke-direct {p0, v7}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v6

    :button_height_ok
    # Menu top sits just below the floating MOD button.
    const/4 v7, 0x4
    invoke-direct {p0, v7}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v7
    add-int/2addr v5, v6
    add-int/2addr v5, v7

    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->panel:Landroid/widget/LinearLayout;
    if-eqz v1, :main_done
    invoke-direct {p0, v1, v4, v5}, Lcom/bossalien/racer01/ModMenu;->positionPanelView(Landroid/view/View;II)V

    :main_done
    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->resourcePanel:Landroid/widget/LinearLayout;
    if-eqz v1, :ret
    invoke-direct {p0, v1, v4, v5}, Lcom/bossalien/racer01/ModMenu;->positionPanelView(Landroid/view/View;II)V

    :ret
    return-void
.end method


.method private positionPanelView(Landroid/view/View;II)V
    .locals 7

    if-eqz p1, :ret

    iget-object v3, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    if-eqz v3, :ret
    invoke-virtual {v3}, Landroid/app/Activity;->getResources()Landroid/content/res/Resources;
    move-result-object v3
    invoke-virtual {v3}, Landroid/content/res/Resources;->getDisplayMetrics()Landroid/util/DisplayMetrics;
    move-result-object v3
    iget v5, v3, Landroid/util/DisplayMetrics;->widthPixels:I
    iget v6, v3, Landroid/util/DisplayMetrics;->heightPixels:I

    invoke-virtual {p1}, Landroid/view/View;->getWidth()I
    move-result v1
    if-gtz v1, :width_ok
    invoke-virtual {p1}, Landroid/view/View;->getLayoutParams()Landroid/view/ViewGroup$LayoutParams;
    move-result-object v0
    if-eqz v0, :no_lp_width
    iget v1, v0, Landroid/view/ViewGroup$LayoutParams;->width:I

    :no_lp_width
    if-gtz v1, :width_ok
    const/16 v2, 0x12c
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1

    :width_ok
    invoke-virtual {p1}, Landroid/view/View;->getHeight()I
    move-result v2
    if-gtz v2, :height_ok
    invoke-virtual {p1}, Landroid/view/View;->getMeasuredHeight()I
    move-result v2

    :height_ok
    if-gtz v2, :height_ready
    invoke-virtual {p1}, Landroid/view/View;->getVisibility()I
    move-result v3
    if-nez v3, :height_ready
    const/high16 v3, 0x40000000
    invoke-static {v1, v3}, Landroid/view/View$MeasureSpec;->makeMeasureSpec(II)I
    move-result v3
    const/4 v4, 0
    invoke-virtual {p1, v3, v4}, Landroid/view/View;->measure(II)V
    invoke-virtual {p1}, Landroid/view/View;->getMeasuredHeight()I
    move-result v2

    :height_ready
    # Keep the panel on-screen while keeping it anchored to the button.
    sub-int v3, v5, v1
    if-gez v3, :max_x_ok
    const/4 v3, 0

    :max_x_ok
    if-gez p2, :x_nonnegative
    const/4 p2, 0

    :x_nonnegative
    if-le p2, v3, :x_ok
    move p2, v3

    :x_ok
    if-lez v2, :y_ok
    sub-int v4, v6, v2
    if-gez v4, :max_y_ok
    const/4 v4, 0

    :max_y_ok
    if-gez p3, :y_nonnegative
    const/4 p3, 0

    :y_nonnegative
    if-le p3, v4, :y_ok
    move p3, v4

    :y_ok
    int-to-float v3, p2
    invoke-virtual {p1, v3}, Landroid/view/View;->setX(F)V
    int-to-float v4, p3
    invoke-virtual {p1, v4}, Landroid/view/View;->setY(F)V

    :ret
    return-void
.end method


.method private buildUi()V
    .locals 12

    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    if-eqz v0, :ret

    invoke-static {v0}, Lcom/bossalien/racer01/ModMenu;->getLanguageOverride(Landroid/content/Context;)Ljava/lang/String;

    invoke-virtual {v0}, Landroid/app/Activity;->getResources()Landroid/content/res/Resources;
    move-result-object v1
    invoke-virtual {v1}, Landroid/content/res/Resources;->getDisplayMetrics()Landroid/util/DisplayMetrics;
    move-result-object v1

    iget v2, v1, Landroid/util/DisplayMetrics;->density:F
    iput v2, p0, Lcom/bossalien/racer01/ModMenu;->density:F
    iget v3, v1, Landroid/util/DisplayMetrics;->widthPixels:I

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->createFloatingButton()V
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->createPanel()V
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->createResourcePanel()V

    const/16 v1, 0xc
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v4
    const/16 v1, 0x38
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v5
    const/4 v6, 0
    const/4 v2, -2

    # Main panel 300dp wide
    const/16 v1, 0x12c
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v8
    new-instance v10, Landroid/widget/FrameLayout$LayoutParams;
    invoke-direct {v10, v8, v2}, Landroid/widget/FrameLayout$LayoutParams;-><init>(II)V
    const/16 v1, 0x33
    iput v1, v10, Landroid/widget/FrameLayout$LayoutParams;->gravity:I
    invoke-virtual {v10, v6, v6, v6, v6}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    iget-object v9, p0, Lcom/bossalien/racer01/ModMenu;->panel:Landroid/widget/LinearLayout;
    invoke-virtual {v0, v9, v10}, Landroid/app/Activity;->addContentView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    # Resource panel width: min(screen - 24dp, max(320dp, 72% screen))
    const/16 v1, 0x48
    mul-int v7, v3, v1
    const/16 v1, 0x64
    div-int v7, v7, v1
    const/16 v1, 0x140
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v8
    if-ge v7, v8, :w_min_ok
    move v7, v8
    :w_min_ok
    const/16 v1, 0x18
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v8
    sub-int v8, v3, v8
    if-le v7, v8, :w_max_ok
    move v7, v8
    :w_max_ok

    new-instance v10, Landroid/widget/FrameLayout$LayoutParams;
    invoke-direct {v10, v7, v2}, Landroid/widget/FrameLayout$LayoutParams;-><init>(II)V
    const/16 v1, 0x33
    iput v1, v10, Landroid/widget/FrameLayout$LayoutParams;->gravity:I
    invoke-virtual {v10, v6, v6, v6, v6}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    iget-object v9, p0, Lcom/bossalien/racer01/ModMenu;->resourcePanel:Landroid/widget/LinearLayout;
    invoke-virtual {v0, v9, v10}, Landroid/app/Activity;->addContentView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    # Floating MOD button top-left
    new-instance v10, Landroid/widget/FrameLayout$LayoutParams;
    invoke-direct {v10, v2, v2}, Landroid/widget/FrameLayout$LayoutParams;-><init>(II)V
    const/16 v1, 0x33
    iput v1, v10, Landroid/widget/FrameLayout$LayoutParams;->gravity:I
    invoke-virtual {v10, v4, v4, v6, v6}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    iget-object v9, p0, Lcom/bossalien/racer01/ModMenu;->floatingButton:Landroid/widget/Button;
    invoke-virtual {v0, v9, v10}, Landroid/app/Activity;->addContentView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    :ret
    return-void
.end method


.method private readConfigMask()I
    .locals 7

    const/4 v0, 0x0

    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    if-eqz v1, :ret

    invoke-virtual {v1}, Landroid/app/Activity;->getFilesDir()Ljava/io/File;
    move-result-object v1
    if-eqz v1, :ret

    new-instance v2, Ljava/io/File;
    const-string v3, "modmenu.cfg"
    invoke-direct {v2, v1, v3}, Ljava/io/File;-><init>(Ljava/io/File;Ljava/lang/String;)V

    invoke-virtual {v2}, Ljava/io/File;->exists()Z
    move-result v3
    if-eqz v3, :ret

    :try_start_0
    new-instance v3, Ljava/io/BufferedReader;
    new-instance v4, Ljava/io/FileReader;
    invoke-direct {v4, v2}, Ljava/io/FileReader;-><init>(Ljava/io/File;)V
    invoke-direct {v3, v4}, Ljava/io/BufferedReader;-><init>(Ljava/io/Reader;)V

    :loop
    invoke-virtual {v3}, Ljava/io/BufferedReader;->readLine()Ljava/lang/String;
    move-result-object v4

    if-eqz v4, :close

    const-string v5, "flags="
    invoke-virtual {v4, v5}, Ljava/lang/String;->startsWith(Ljava/lang/String;)Z
    move-result v5
    if-eqz v5, :next

    const/4 v5, 0x6
    invoke-virtual {v4, v5}, Ljava/lang/String;->substring(I)Ljava/lang/String;
    move-result-object v4

    invoke-virtual {v4}, Ljava/lang/String;->trim()Ljava/lang/String;
    move-result-object v4

    invoke-static {v4}, Ljava/lang/Integer;->parseInt(Ljava/lang/String;)I
    move-result v0

    const/16 v5, 0x59
    and-int/2addr v0, v5

    goto :close

    :next
    goto :loop

    :close
    invoke-virtual {v3}, Ljava/io/BufferedReader;->close()V
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    goto :ret

    :catch_0
    move-exception v1

    :ret
    return v0
.end method


.method private saveConfig()V
    .locals 10

    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    if-eqz v0, :ret

    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->cbs:[Landroid/widget/CheckBox;
    if-eqz v1, :ret

    :try_start_0
    new-instance v2, Ljava/lang/StringBuilder;
    invoke-direct {v2}, Ljava/lang/StringBuilder;-><init>()V

    const/4 v3, 0x0
    const/4 v4, 0x0

    :loop
    const/4 v8, 0x4
    if-ge v3, v8, :after_loop

    sget-object v8, Lcom/bossalien/racer01/ModMenu;->KEYS:[Ljava/lang/String;
    aget-object v7, v8, v3
    invoke-virtual {v2, v7}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;

    const/16 v7, 0x3d
    invoke-virtual {v2, v7}, Ljava/lang/StringBuilder;->append(C)Ljava/lang/StringBuilder;

    aget-object v7, v1, v3
    invoke-virtual {v7}, Landroid/widget/CompoundButton;->isChecked()Z
    move-result v7

    if-eqz v7, :cond_zero

    sget-object v8, Lcom/bossalien/racer01/ModMenu;->IDS:[I
    aget v6, v8, v3
    const/4 v8, 0x1
    shl-int v8, v8, v6
    or-int v4, v4, v8
    const-string v5, "1\n"
    goto :do_append

    :cond_zero
    const-string v5, "0\n"

    :do_append
    invoke-virtual {v2, v5}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;

    add-int/lit8 v3, v3, 0x1
    goto :loop

    :after_loop
    const-string v7, "flags="
    invoke-virtual {v2, v7}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;

    invoke-static {v4}, Ljava/lang/Integer;->toString(I)Ljava/lang/String;
    move-result-object v7
    invoke-virtual {v2, v7}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;

    const-string v7, "\n"
    invoke-virtual {v2, v7}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;

    const-string v7, "language="
    invoke-virtual {v2, v7}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;

    sget-object v7, Lcom/bossalien/racer01/ModMenu;->sLanguageCode:Ljava/lang/String;
    if-eqz v7, :lang_done

    invoke-virtual {v2, v7}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;

    :lang_done
    const-string v7, "\n"
    invoke-virtual {v2, v7}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;

    invoke-virtual {v2}, Ljava/lang/StringBuilder;->toString()Ljava/lang/String;
    move-result-object v2

    invoke-virtual {v0}, Landroid/app/Activity;->getFilesDir()Ljava/io/File;
    move-result-object v0

    new-instance v3, Ljava/io/File;
    const-string v7, "modmenu.cfg"
    invoke-direct {v3, v0, v7}, Ljava/io/File;-><init>(Ljava/io/File;Ljava/lang/String;)V

    new-instance v4, Ljava/io/FileOutputStream;
    invoke-direct {v4, v3}, Ljava/io/FileOutputStream;-><init>(Ljava/io/File;)V

    const-string v7, "UTF-8"
    invoke-virtual {v2, v7}, Ljava/lang/String;->getBytes(Ljava/lang/String;)[B
    move-result-object v2

    invoke-virtual {v4, v2}, Ljava/io/FileOutputStream;->write([B)V
    invoke-virtual {v4}, Ljava/io/FileOutputStream;->flush()V
    invoke-virtual {v4}, Ljava/io/FileOutputStream;->close()V
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    goto :ret

    :catch_0
    move-exception v0

    :ret
    return-void
.end method


.method private updateStatus()V
    .locals 7

    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->statusView:Landroid/widget/TextView;
    if-eqz v0, :ret

    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->cbs:[Landroid/widget/CheckBox;
    if-eqz v1, :ret

    const/4 v2, 0x0
    const/4 v3, 0x0

    :loop
    const/4 v4, 0x4
    if-ge v2, v4, :done

    aget-object v4, v1, v2
    invoke-virtual {v4}, Landroid/widget/CompoundButton;->isChecked()Z
    move-result v4
    if-eqz v4, :next

    sget-object v4, Lcom/bossalien/racer01/ModMenu;->IDS:[I
    aget v4, v4, v2
    const/4 v5, 0x1
    shl-int v4, v5, v4
    or-int v3, v3, v4

    :next
    add-int/lit8 v2, v2, 0x1
    goto :loop

    :done
    new-instance v4, Ljava/lang/StringBuilder;
    invoke-direct {v4}, Ljava/lang/StringBuilder;-><init>()V

    const-string v5, "native="
    invoke-virtual {v4, v5}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;

    sget-boolean v5, Lcom/bossalien/racer01/ModMenu;->sNativeLoaded:Z
    if-eqz v5, :native_off

    const-string v5, "OK"
    goto :got_native

    :native_off
    const-string v5, "OFF"

    :got_native
    invoke-virtual {v4, v5}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;

    const-string v5, "  flags=0x"
    invoke-virtual {v4, v5}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;

    invoke-static {v3}, Ljava/lang/Integer;->toHexString(I)Ljava/lang/String;
    move-result-object v5
    invoke-virtual {v4, v5}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;

    invoke-virtual {v4}, Ljava/lang/StringBuilder;->toString()Ljava/lang/String;
    move-result-object v4

    invoke-virtual {v0, v4}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V

    :ret
    return-void
.end method


.method private updateResourceStatus()V
    .locals 6

    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->resourceStatusView:Landroid/widget/TextView;
    if-eqz v0, :ret

    new-instance v1, Ljava/lang/StringBuilder;
    invoke-direct {v1}, Ljava/lang/StringBuilder;-><init>()V

    const-string v2, "native="
    invoke-virtual {v1, v2}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;

    sget-boolean v2, Lcom/bossalien/racer01/ModMenu;->sNativeLoaded:Z
    if-eqz v2, :not_loaded

    const-string v2, "OK"
    invoke-virtual {v1, v2}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;

    const-string v2, "  cars="
    invoke-virtual {v1, v2}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;

    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->callNativeGetCarCount()I
    move-result v3
    invoke-virtual {v1, v3}, Ljava/lang/StringBuilder;->append(I)Ljava/lang/StringBuilder;

    const-string v2, "  upgrades="
    invoke-virtual {v1, v2}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;

    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->callNativeGetUpgradeCount()I
    move-result v3
    invoke-virtual {v1, v3}, Ljava/lang/StringBuilder;->append(I)Ljava/lang/StringBuilder;

    const-string v2, "  car="
    invoke-virtual {v1, v2}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;

    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->callNativeGetSelectedCarName()Ljava/lang/String;
    move-result-object v3
    if-nez v3, :sel_ok

    const-string v3, "Unknown"

    :sel_ok
    invoke-virtual {v1, v3}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    goto :done

    :not_loaded
    const-string v2, "OFF  (resource actions disabled)"
    invoke-virtual {v1, v2}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;

    :done
    invoke-virtual {v1}, Ljava/lang/StringBuilder;->toString()Ljava/lang/String;
    move-result-object v1

    invoke-virtual {v0, v1}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V

    :ret
    return-void
.end method


.method private showInstantResult(I)V
    .locals 2

    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->statusView:Landroid/widget/TextView;
    if-nez v0, :ret

    if-nez p1, :ok

    const/4 v1, -0x1
    if-ne p1, v1, :no_event

    const/4 v1, -0x4
    if-ne p1, v1, :busy

    const-string v1, "Instant Progress: event data unavailable"
    goto :set_text

    :busy
    const-string v1, "Instant Progress: finish current screen/cutscene first"
    goto :set_text

    :no_event
    const-string v1, "Instant Progress: select an event on the main map first"
    goto :set_text

    :ok
    const-string v1, "Instant Progress: win awarded"

    :set_text
    invoke-virtual {v0, v1}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V

    :ret
    return-void
.end method


.method private togglePanel()V
    .locals 3

    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->panel:Landroid/widget/LinearLayout;
    if-eqz v0, :ret

    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->resourcePanel:Landroid/widget/LinearLayout;

    iget-boolean v2, p0, Lcom/bossalien/racer01/ModMenu;->panelVisible:Z
    if-nez v2, :hide

    iget-boolean v2, p0, Lcom/bossalien/racer01/ModMenu;->resourceVisible:Z
    if-nez v2, :hide

    # Show main panel, hide resource panel
    const/4 v2, 0x0
    invoke-virtual {v0, v2}, Landroid/view/View;->setVisibility(I)V

    const/4 v2, 0x1
    iput-boolean v2, p0, Lcom/bossalien/racer01/ModMenu;->panelVisible:Z
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->positionPanelsBelowButton()V

    if-eqz v1, :show_done

    const/16 v2, 0x8
    invoke-virtual {v1, v2}, Landroid/view/View;->setVisibility(I)V

    const/4 v2, 0x0
    iput-boolean v2, p0, Lcom/bossalien/racer01/ModMenu;->resourceVisible:Z

    :show_done
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->updateStatus()V
    return-void

    :hide
    const/16 v2, 0x8
    invoke-virtual {v0, v2}, Landroid/view/View;->setVisibility(I)V

    const/4 v2, 0x0
    iput-boolean v2, p0, Lcom/bossalien/racer01/ModMenu;->panelVisible:Z

    if-eqz v1, :ret

    const/16 v2, 0x8
    invoke-virtual {v1, v2}, Landroid/view/View;->setVisibility(I)V

    const/4 v2, 0x0
    iput-boolean v2, p0, Lcom/bossalien/racer01/ModMenu;->resourceVisible:Z

    :ret
    return-void
.end method


.method private hidePanel()V
    .locals 3

    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->panel:Landroid/widget/LinearLayout;
    const/16 v2, 0x8

    if-eqz v0, :main_gone

    invoke-virtual {v0, v2}, Landroid/view/View;->setVisibility(I)V

    :main_gone
    const/4 v1, 0x0
    iput-boolean v1, p0, Lcom/bossalien/racer01/ModMenu;->panelVisible:Z

    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->resourcePanel:Landroid/widget/LinearLayout;
    if-eqz v0, :ret

    invoke-virtual {v0, v2}, Landroid/view/View;->setVisibility(I)V

    iput-boolean v1, p0, Lcom/bossalien/racer01/ModMenu;->resourceVisible:Z

    :ret
    return-void
.end method


.method private showResourcePanel()V
    .locals 3

    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->resourcePanel:Landroid/widget/LinearLayout;
    if-eqz v0, :ret

    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->panel:Landroid/widget/LinearLayout;
    const/16 v2, 0x8
    if-eqz v1, :main_hidden

    invoke-virtual {v1, v2}, Landroid/view/View;->setVisibility(I)V

    :main_hidden
    const/4 v2, 0x0
    iput-boolean v2, p0, Lcom/bossalien/racer01/ModMenu;->panelVisible:Z

    const/4 v2, 0x0
    invoke-virtual {v0, v2}, Landroid/view/View;->setVisibility(I)V

    const/4 v2, 0x1
    iput-boolean v2, p0, Lcom/bossalien/racer01/ModMenu;->resourceVisible:Z
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->positionPanelsBelowButton()V

    const/4 v2, 0x0
    iput v2, p0, Lcom/bossalien/racer01/ModMenu;->carPage:I

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->updateResourceStatus()V
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->showCarsTab()V

    :ret
    return-void
.end method


.method private showMainPanel()V
    .locals 3

    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->resourcePanel:Landroid/widget/LinearLayout;
    const/16 v2, 0x8
    if-eqz v1, :res_hidden

    invoke-virtual {v1, v2}, Landroid/view/View;->setVisibility(I)V

    :res_hidden
    const/4 v2, 0x0
    iput-boolean v2, p0, Lcom/bossalien/racer01/ModMenu;->resourceVisible:Z

    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->panel:Landroid/widget/LinearLayout;
    if-eqz v0, :ret

    const/4 v2, 0x0
    invoke-virtual {v0, v2}, Landroid/view/View;->setVisibility(I)V

    const/4 v2, 0x1
    iput-boolean v2, p0, Lcom/bossalien/racer01/ModMenu;->panelVisible:Z
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->positionPanelsBelowButton()V

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->updateStatus()V

    :ret
    return-void
.end method


.method private showCarsTab()V
    .locals 15

    const/4 v0, 0x0
    iput v0, p0, Lcom/bossalien/racer01/ModMenu;->resourceTab:I

    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->resourceControls:Landroid/widget/LinearLayout;
    if-eqz v0, :ret

    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->resourceContent:Landroid/widget/LinearLayout;
    if-eqz v1, :ret

    invoke-virtual {v0}, Landroid/view/ViewGroup;->removeAllViews()V
    invoke-virtual {v1}, Landroid/view/ViewGroup;->removeAllViews()V

    iget-object v2, p0, Lcom/bossalien/racer01/ModMenu;->btnResCars:Landroid/widget/Button;
    const/4 v3, 1
    invoke-direct {p0, v2, v3}, Lcom/bossalien/racer01/ModMenu;->styleTabButton(Landroid/widget/Button;Z)V
    iget-object v2, p0, Lcom/bossalien/racer01/ModMenu;->btnResUpgrades:Landroid/widget/Button;
    const/4 v3, 0
    invoke-direct {p0, v2, v3}, Lcom/bossalien/racer01/ModMenu;->styleTabButton(Landroid/widget/Button;Z)V

    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->callNativeGetCarCount()I
    move-result v2

    const/4 v3, 0
    const/4 v4, 0

    if-lez v2, :zero_count

    add-int/lit8 v3, v2, 0x13
    const/16 v5, 0x14
    div-int/2addr v3, v5

    iget v4, p0, Lcom/bossalien/racer01/ModMenu;->carPage:I
    if-gez v4, :page_nonneg

    const/4 v4, 0

    :page_nonneg
    add-int/lit8 v5, v3, -0x1
    if-le v4, v5, :page_clamped

    move v4, v5

    :page_clamped
    iput v4, p0, Lcom/bossalien/racer01/ModMenu;->carPage:I
    goto :after_page

    :zero_count
    const/4 v4, 0
    iput v4, p0, Lcom/bossalien/racer01/ModMenu;->carPage:I

    :after_page
    const/4 v5, 0
    const/4 v6, 0

    :owned_loop
    if-ge v6, v2, :owned_done

    invoke-static {v6}, Lcom/bossalien/racer01/ModMenu;->callNativeIsCarOwned(I)I
    move-result v7
    if-eqz v7, :owned_next

    add-int/lit8 v5, v5, 0x1

    :owned_next
    add-int/lit8 v6, v6, 0x1
    goto :owned_loop

    :owned_done
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeRow()Landroid/widget/LinearLayout;
    move-result-object v6

    const-string v7, "GIVE ALL"
    invoke-direct {p0, v7}, Lcom/bossalien/racer01/ModMenu;->makeSmallButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v8

    const/16 v9, -0x65
    invoke-static {v9}, Ljava/lang/Integer;->valueOf(I)Ljava/lang/Integer;
    move-result-object v9
    invoke-virtual {v8, v9}, Landroid/view/View;->setTag(Ljava/lang/Object;)V
    invoke-virtual {v8, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    invoke-direct {p0, v8}, Lcom/bossalien/racer01/ModMenu;->stylePrimaryButton(Landroid/widget/Button;)V
    invoke-direct {p0, v6, v8}, Lcom/bossalien/racer01/ModMenu;->addWrapView(Landroid/view/ViewGroup;Landroid/view/View;)V
    const/16 v9, 0x5c
    invoke-direct {p0, v8, v9}, Lcom/bossalien/racer01/ModMenu;->setButtonWidthDp(Landroid/view/View;I)V

    const-string v7, "REVOKE ALL"
    invoke-direct {p0, v7}, Lcom/bossalien/racer01/ModMenu;->makeSmallButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v8

    const/16 v9, -0x66
    invoke-static {v9}, Ljava/lang/Integer;->valueOf(I)Ljava/lang/Integer;
    move-result-object v9
    invoke-virtual {v8, v9}, Landroid/view/View;->setTag(Ljava/lang/Object;)V
    invoke-virtual {v8, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    invoke-direct {p0, v6, v8}, Lcom/bossalien/racer01/ModMenu;->addWrapView(Landroid/view/ViewGroup;Landroid/view/View;)V
    const/16 v9, 0x5c
    invoke-direct {p0, v8, v9}, Lcom/bossalien/racer01/ModMenu;->setButtonWidthDp(Landroid/view/View;I)V

    const/4 v8, 0
    if-lez v3, :page_num_ready

    add-int/lit8 v8, v4, 0x1

    :page_num_ready
    new-instance v9, Landroid/widget/TextView;
    iget-object v10, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v9, v10}, Landroid/widget/TextView;-><init>(Landroid/content/Context;)V

    new-instance v10, Ljava/lang/StringBuilder;
    invoke-direct {v10}, Ljava/lang/StringBuilder;-><init>()V
    const-string v11, "CARS "
    invoke-virtual {v10, v11}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    invoke-virtual {v10, v8}, Ljava/lang/StringBuilder;->append(I)Ljava/lang/StringBuilder;
    const-string v11, "/"
    invoke-virtual {v10, v11}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    invoke-virtual {v10, v3}, Ljava/lang/StringBuilder;->append(I)Ljava/lang/StringBuilder;
    const-string v11, "   owned "
    invoke-virtual {v10, v11}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    invoke-virtual {v10, v5}, Ljava/lang/StringBuilder;->append(I)Ljava/lang/StringBuilder;
    invoke-virtual {v10}, Ljava/lang/StringBuilder;->toString()Ljava/lang/String;
    move-result-object v10

    invoke-virtual {v9, v10}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V
    const v10, -1378305
    const v10, -10495745
    invoke-virtual {v9, v10}, Landroid/widget/TextView;->setTextColor(I)V
    const/high16 v10, 0x41200000
    invoke-virtual {v9, v10}, Landroid/widget/TextView;->setTextSize(F)V
    invoke-direct {p0, v9}, Lcom/bossalien/racer01/ModMenu;->applyGameTypeface(Landroid/widget/TextView;)V
    const/16 v10, 0x11
    invoke-virtual {v9, v10}, Landroid/widget/TextView;->setGravity(I)V
    const/4 v10, 1
    invoke-virtual {v9, v10}, Landroid/widget/TextView;->setSingleLine(Z)V

    const/4 v10, 0
    const/16 v11, 0x6
    invoke-direct {p0, v11}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v11
    invoke-virtual {v9, v11, v10, v11, v10}, Landroid/view/View;->setPadding(IIII)V

    const/high16 v10, 0x3f800000
    invoke-direct {p0, v6, v9, v10}, Lcom/bossalien/racer01/ModMenu;->addWeightedView(Landroid/view/ViewGroup;Landroid/view/View;F)V

    const-string v7, "PREV"
    invoke-direct {p0, v7}, Lcom/bossalien/racer01/ModMenu;->makeSmallButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v8

    const/16 v9, -0x67
    invoke-static {v9}, Ljava/lang/Integer;->valueOf(I)Ljava/lang/Integer;
    move-result-object v9
    invoke-virtual {v8, v9}, Landroid/view/View;->setTag(Ljava/lang/Object;)V
    invoke-virtual {v8, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    invoke-direct {p0, v6, v8}, Lcom/bossalien/racer01/ModMenu;->addWrapView(Landroid/view/ViewGroup;Landroid/view/View;)V
    const/16 v9, 0x36
    invoke-direct {p0, v8, v9}, Lcom/bossalien/racer01/ModMenu;->setButtonWidthDp(Landroid/view/View;I)V

    const-string v7, "NEXT"
    invoke-direct {p0, v7}, Lcom/bossalien/racer01/ModMenu;->makeSmallButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v8

    const/16 v9, -0x68
    invoke-static {v9}, Ljava/lang/Integer;->valueOf(I)Ljava/lang/Integer;
    move-result-object v9
    invoke-virtual {v8, v9}, Landroid/view/View;->setTag(Ljava/lang/Object;)V
    invoke-virtual {v8, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    invoke-direct {p0, v6, v8}, Lcom/bossalien/racer01/ModMenu;->addWrapView(Landroid/view/ViewGroup;Landroid/view/View;)V
    const/16 v9, 0x36
    invoke-direct {p0, v8, v9}, Lcom/bossalien/racer01/ModMenu;->setButtonWidthDp(Landroid/view/View;I)V

    new-instance v7, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v8, -1
    const/4 v9, -2
    invoke-direct {v7, v8, v9}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/4 v8, 0
    const/4 v9, 4
    invoke-direct {p0, v9}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v9
    invoke-virtual {v7, v8, v8, v8, v9}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    invoke-virtual {v0, v6, v7}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    const/16 v6, 0x14
    mul-int v6, v4, v6
    add-int/lit8 v7, v6, 0x14
    if-le v7, v2, :end_ok

    move v7, v2

    :end_ok
    move v8, v6

    :car_loop
    if-ge v8, v7, :cars_done

    invoke-static {v8}, Lcom/bossalien/racer01/ModMenu;->callNativeGetCarName(I)Ljava/lang/String;
    move-result-object v9

    if-eqz v9, :name_fallback

    invoke-virtual {v9}, Ljava/lang/String;->length()I
    move-result v10
    if-nez v10, :name_ok

    :name_fallback
    new-instance v10, Ljava/lang/StringBuilder;
    invoke-direct {v10}, Ljava/lang/StringBuilder;-><init>()V
    const-string v11, "Car "
    invoke-virtual {v10, v11}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    invoke-virtual {v10, v8}, Ljava/lang/StringBuilder;->append(I)Ljava/lang/StringBuilder;
    invoke-virtual {v10}, Ljava/lang/StringBuilder;->toString()Ljava/lang/String;
    move-result-object v9

    :name_ok
    new-instance v11, Ljava/lang/StringBuilder;
    invoke-direct {v11}, Ljava/lang/StringBuilder;-><init>()V
    invoke-virtual {v11, v8}, Ljava/lang/StringBuilder;->append(I)Ljava/lang/StringBuilder;
    const-string v10, ".  "
    invoke-virtual {v11, v10}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    invoke-virtual {v11, v9}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    invoke-virtual {v11}, Ljava/lang/StringBuilder;->toString()Ljava/lang/String;
    move-result-object v11

    invoke-static {v8}, Lcom/bossalien/racer01/ModMenu;->callNativeIsCarOwned(I)I
    move-result v10

    new-instance v12, Landroid/widget/LinearLayout;
    iget-object v13, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v12, v13}, Landroid/widget/LinearLayout;-><init>(Landroid/content/Context;)V
    const/4 v13, 0
    invoke-virtual {v12, v13}, Landroid/widget/LinearLayout;->setOrientation(I)V
    const/16 v13, 0x10
    invoke-virtual {v12, v13}, Landroid/widget/LinearLayout;->setGravity(I)V

    if-eqz v10, :car_owned_bg

    const v13, -15717574
    const v14, -11552536
    goto :car_set_bg

    :car_owned_bg
    const v13, -15065566
    const v14, -11379610

    :car_set_bg
    const/16 v9, 8
    invoke-direct {p0, v13, v14, v9}, Lcom/bossalien/racer01/ModMenu;->makeRoundBgR(III)Landroid/graphics/drawable/GradientDrawable;
    move-result-object v13
    invoke-virtual {v12, v13}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V

    const/16 v9, 0xa
    invoke-direct {p0, v9}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v9
    const/4 v13, 4
    invoke-direct {p0, v13}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v13
    invoke-virtual {v12, v9, v13, v9, v13}, Landroid/view/View;->setPadding(IIII)V

    const/4 v9, 1
    invoke-virtual {v12, v9}, Landroid/view/View;->setClickable(Z)V
    invoke-virtual {v12, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    invoke-static {v8}, Ljava/lang/Integer;->valueOf(I)Ljava/lang/Integer;
    move-result-object v9
    invoke-virtual {v12, v9}, Landroid/view/View;->setTag(Ljava/lang/Object;)V

    const-string v13, "icon_cars"
    const/16 v14, 0x14
    invoke-direct {p0, v13, v14}, Lcom/bossalien/racer01/ModMenu;->makeAssetIcon(Ljava/lang/String;I)Landroid/widget/ImageView;
    move-result-object v13
    invoke-virtual {v12, v13}, Landroid/view/ViewGroup;->addView(Landroid/view/View;)V

    new-instance v13, Landroid/widget/TextView;
    iget-object v14, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v13, v14}, Landroid/widget/TextView;-><init>(Landroid/content/Context;)V
    invoke-virtual {v13, v11}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V
    const v14, -854536
    invoke-virtual {v13, v14}, Landroid/widget/TextView;->setTextColor(I)V
    const/high16 v14, 0x41380000
    invoke-virtual {v13, v14}, Landroid/widget/TextView;->setTextSize(F)V
    invoke-direct {p0, v13}, Lcom/bossalien/racer01/ModMenu;->applyGameTypeface(Landroid/widget/TextView;)V

    new-instance v14, Landroid/widget/TextView;
    iget-object v9, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v14, v9}, Landroid/widget/TextView;-><init>(Landroid/content/Context;)V

    if-eqz v10, :status_unowned
    const-string v9, "OWNED"
    const v11, -7346433
    const v6, -15717574
    goto :status_set

    :status_unowned
    const-string v9, "ADD"
    const v11, -3682088
    const v6, -15065566

    :status_set
    invoke-virtual {v14, v9}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V
    invoke-virtual {v14, v11}, Landroid/widget/TextView;->setTextColor(I)V
    const/high16 v9, 0x41100000
    invoke-virtual {v14, v9}, Landroid/widget/TextView;->setTextSize(F)V
    invoke-direct {p0, v14}, Lcom/bossalien/racer01/ModMenu;->applyGameTypeface(Landroid/widget/TextView;)V
    const/16 v9, 0x11
    invoke-virtual {v14, v9}, Landroid/widget/TextView;->setGravity(I)V
    if-eqz v10, :status_bg_add
    const v5, -11552536
    goto :status_bg_set

    :status_bg_add
    const v5, -11379610

    :status_bg_set
    const/16 v9, 0x7
    invoke-direct {p0, v6, v5, v9}, Lcom/bossalien/racer01/ModMenu;->makeRoundBgR(III)Landroid/graphics/drawable/GradientDrawable;
    move-result-object v6
    invoke-virtual {v14, v6}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V
    const/16 v9, 0x6
    invoke-direct {p0, v9}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v9
    const/4 v11, 1
    invoke-direct {p0, v11}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v11
    invoke-virtual {v14, v9, v11, v9, v11}, Landroid/view/View;->setPadding(IIII)V

    new-instance v9, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v6, 0
    const/4 v5, -2
    const/high16 v10, 0x3f800000
    invoke-direct {v9, v6, v5, v10}, Landroid/widget/LinearLayout$LayoutParams;-><init>(IIF)V
    const/16 v6, 0x10
    iput v6, v9, Landroid/widget/LinearLayout$LayoutParams;->gravity:I
    invoke-virtual {v12, v13, v9}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    new-instance v9, Landroid/widget/LinearLayout$LayoutParams;
    const/16 v6, 0x32
    invoke-direct {p0, v6}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v6
    const/16 v5, 0x14
    invoke-direct {p0, v5}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v5
    invoke-direct {v9, v6, v5}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/16 v6, 0x10
    iput v6, v9, Landroid/widget/LinearLayout$LayoutParams;->gravity:I
    invoke-virtual {v12, v14, v9}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    new-instance v9, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v6, -1
    const/16 v10, 0x1c
    invoke-direct {p0, v10}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v10
    invoke-direct {v9, v6, v10}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/4 v6, 0
    const/4 v10, 4
    invoke-direct {p0, v10}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v10
    invoke-virtual {v9, v6, v6, v6, v10}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    invoke-virtual {v1, v12, v9}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    add-int/lit8 v8, v8, 0x1
    goto :car_loop

    :cars_done
    if-lez v2, :add_empty_msg

    goto :ret

    :add_empty_msg
    new-instance v6, Landroid/widget/TextView;
    iget-object v7, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v6, v7}, Landroid/widget/TextView;-><init>(Landroid/content/Context;)V
    const-string v7, "No cars available (native unavailable?)"
    invoke-virtual {v6, v7}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V
    const v7, -3682088
    invoke-virtual {v6, v7}, Landroid/widget/TextView;->setTextColor(I)V
    const/high16 v7, 0x41400000
    invoke-virtual {v6, v7}, Landroid/widget/TextView;->setTextSize(F)V
    invoke-direct {p0, v6}, Lcom/bossalien/racer01/ModMenu;->applyGameTypeface(Landroid/widget/TextView;)V
    const/16 v7, 0x11
    invoke-virtual {v6, v7}, Landroid/widget/TextView;->setGravity(I)V
    const/16 v7, 0x8
    invoke-direct {p0, v7}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v7
    invoke-virtual {v6, v7, v7, v7, v7}, Landroid/view/View;->setPadding(IIII)V
    invoke-virtual {v1, v6}, Landroid/view/ViewGroup;->addView(Landroid/view/View;)V

    :ret
    return-void
.end method


.method private showUpgradesTab()V
    .locals 15

    const/4 v0, 1
    iput v0, p0, Lcom/bossalien/racer01/ModMenu;->resourceTab:I

    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->resourceControls:Landroid/widget/LinearLayout;
    if-eqz v0, :ret

    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->resourceContent:Landroid/widget/LinearLayout;
    if-eqz v1, :ret

    invoke-virtual {v0}, Landroid/view/ViewGroup;->removeAllViews()V
    invoke-virtual {v1}, Landroid/view/ViewGroup;->removeAllViews()V

    iget-object v2, p0, Lcom/bossalien/racer01/ModMenu;->btnResCars:Landroid/widget/Button;
    const/4 v3, 0
    invoke-direct {p0, v2, v3}, Lcom/bossalien/racer01/ModMenu;->styleTabButton(Landroid/widget/Button;Z)V
    iget-object v2, p0, Lcom/bossalien/racer01/ModMenu;->btnResUpgrades:Landroid/widget/Button;
    const/4 v3, 1
    invoke-direct {p0, v2, v3}, Lcom/bossalien/racer01/ModMenu;->styleTabButton(Landroid/widget/Button;Z)V

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->makeRow()Landroid/widget/LinearLayout;
    move-result-object v3

    const-string v4, "MAX ALL"
    invoke-direct {p0, v4}, Lcom/bossalien/racer01/ModMenu;->makeSmallButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v5

    const/16 v6, -0xc9
    invoke-static {v6}, Ljava/lang/Integer;->valueOf(I)Ljava/lang/Integer;
    move-result-object v6
    invoke-virtual {v5, v6}, Landroid/view/View;->setTag(Ljava/lang/Object;)V
    invoke-virtual {v5, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    invoke-direct {p0, v5}, Lcom/bossalien/racer01/ModMenu;->stylePrimaryButton(Landroid/widget/Button;)V
    const/high16 v6, 0x3f800000
    invoke-direct {p0, v3, v5, v6}, Lcom/bossalien/racer01/ModMenu;->addWeightedView(Landroid/view/ViewGroup;Landroid/view/View;F)V

    const-string v4, "ZERO ALL"
    invoke-direct {p0, v4}, Lcom/bossalien/racer01/ModMenu;->makeSmallButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v5

    const/16 v6, -0xca
    invoke-static {v6}, Ljava/lang/Integer;->valueOf(I)Ljava/lang/Integer;
    move-result-object v6
    invoke-virtual {v5, v6}, Landroid/view/View;->setTag(Ljava/lang/Object;)V
    invoke-virtual {v5, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    const/high16 v6, 0x3f800000
    invoke-direct {p0, v3, v5, v6}, Lcom/bossalien/racer01/ModMenu;->addWeightedView(Landroid/view/ViewGroup;Landroid/view/View;F)V

    const-string v4, "ALL CARS MAX"
    invoke-direct {p0, v4}, Lcom/bossalien/racer01/ModMenu;->makeSmallButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v5

    const/16 v6, -0xcb
    invoke-static {v6}, Ljava/lang/Integer;->valueOf(I)Ljava/lang/Integer;
    move-result-object v6
    invoke-virtual {v5, v6}, Landroid/view/View;->setTag(Ljava/lang/Object;)V
    invoke-virtual {v5, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    invoke-direct {p0, v5}, Lcom/bossalien/racer01/ModMenu;->stylePrimaryButton(Landroid/widget/Button;)V
    const/high16 v6, 0x3f800000
    invoke-direct {p0, v3, v5, v6}, Lcom/bossalien/racer01/ModMenu;->addWeightedView(Landroid/view/ViewGroup;Landroid/view/View;F)V

    const-string v4, "ALL CARS ZERO"
    invoke-direct {p0, v4}, Lcom/bossalien/racer01/ModMenu;->makeSmallButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v5

    const/16 v6, -0xcc
    invoke-static {v6}, Ljava/lang/Integer;->valueOf(I)Ljava/lang/Integer;
    move-result-object v6
    invoke-virtual {v5, v6}, Landroid/view/View;->setTag(Ljava/lang/Object;)V
    invoke-virtual {v5, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    const/high16 v6, 0x3f800000
    invoke-direct {p0, v3, v5, v6}, Lcom/bossalien/racer01/ModMenu;->addWeightedView(Landroid/view/ViewGroup;Landroid/view/View;F)V

    new-instance v4, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v5, -1
    const/4 v6, -2
    invoke-direct {v4, v5, v6}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/4 v5, 0
    const/4 v6, 4
    invoke-direct {p0, v6}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v6
    invoke-virtual {v4, v5, v5, v5, v6}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    invoke-virtual {v0, v3, v4}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->callNativeGetUpgradeCount()I
    move-result v6
    const/4 v7, 0

    :upg_loop
    if-ge v7, v6, :upg_done

    invoke-static {v7}, Lcom/bossalien/racer01/ModMenu;->callNativeGetUpgradeName(I)Ljava/lang/String;
    move-result-object v8
    if-eqz v8, :uname_fallback

    invoke-virtual {v8}, Ljava/lang/String;->length()I
    move-result v9
    if-nez v9, :uname_ok

    :uname_fallback
    new-instance v9, Ljava/lang/StringBuilder;
    invoke-direct {v9}, Ljava/lang/StringBuilder;-><init>()V
    const-string v10, "Upgrade "
    invoke-virtual {v9, v10}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    invoke-virtual {v9, v7}, Ljava/lang/StringBuilder;->append(I)Ljava/lang/StringBuilder;
    invoke-virtual {v9}, Ljava/lang/StringBuilder;->toString()Ljava/lang/String;
    move-result-object v8

    :uname_ok
    invoke-static {v7}, Lcom/bossalien/racer01/ModMenu;->callNativeGetUpgradeLevel(I)I
    move-result v9

    new-instance v10, Landroid/widget/LinearLayout;
    iget-object v11, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v10, v11}, Landroid/widget/LinearLayout;-><init>(Landroid/content/Context;)V
    const/4 v11, 0
    invoke-virtual {v10, v11}, Landroid/widget/LinearLayout;->setOrientation(I)V
    const/16 v11, 0x10
    invoke-virtual {v10, v11}, Landroid/widget/LinearLayout;->setGravity(I)V

    const v11, -14408668
    const v12, -16382458
    const v13, -9800836
    const/16 v14, 8
    invoke-direct {p0, v11, v12, v13, v14}, Lcom/bossalien/racer01/ModMenu;->makeGradientBg(IIII)Landroid/graphics/drawable/GradientDrawable;
    move-result-object v11
    invoke-virtual {v10, v11}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V

    const/16 v11, 0xa
    invoke-direct {p0, v11}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v11
    const/4 v12, 1
    invoke-direct {p0, v12}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v12
    invoke-virtual {v10, v11, v12, v11, v12}, Landroid/view/View;->setPadding(IIII)V

    sget-object v11, Lcom/bossalien/racer01/ModMenu;->UPG_ICON_NAMES:[Ljava/lang/String;
    array-length v12, v11
    if-ge v7, v12, :upg_icon_ok
    const-string v11, "icon_upgrades"
    goto :upg_icon_load

    :upg_icon_ok
    aget-object v11, v11, v7

    :upg_icon_load
    const/16 v12, 0x12
    invoke-direct {p0, v11, v12}, Lcom/bossalien/racer01/ModMenu;->makeAssetIcon(Ljava/lang/String;I)Landroid/widget/ImageView;
    move-result-object v11
    invoke-virtual {v10, v11}, Landroid/view/ViewGroup;->addView(Landroid/view/View;)V

    new-instance v11, Landroid/widget/TextView;
    iget-object v12, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v11, v12}, Landroid/widget/TextView;-><init>(Landroid/content/Context;)V
    invoke-virtual {v11, v8}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V
    const v12, -854536
    invoke-virtual {v11, v12}, Landroid/widget/TextView;->setTextColor(I)V
    const/high16 v12, 0x41380000
    invoke-virtual {v11, v12}, Landroid/widget/TextView;->setTextSize(F)V
    invoke-direct {p0, v11}, Lcom/bossalien/racer01/ModMenu;->applyGameTypeface(Landroid/widget/TextView;)V

    new-instance v12, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v13, 0
    const/4 v14, -2
    const/high16 v8, 0x3f800000
    invoke-direct {v12, v13, v14, v8}, Landroid/widget/LinearLayout$LayoutParams;-><init>(IIF)V
    const/16 v13, 0x10
    iput v13, v12, Landroid/widget/LinearLayout$LayoutParams;->gravity:I
    invoke-virtual {v10, v11, v12}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    new-instance v11, Landroid/widget/TextView;
    iget-object v12, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v11, v12}, Landroid/widget/TextView;-><init>(Landroid/content/Context;)V

    new-instance v12, Ljava/lang/StringBuilder;
    invoke-direct {v12}, Ljava/lang/StringBuilder;-><init>()V
    const-string v13, "LVL "
    invoke-virtual {v12, v13}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    invoke-virtual {v12, v9}, Ljava/lang/StringBuilder;->append(I)Ljava/lang/StringBuilder;
    const-string v13, "/5"
    invoke-virtual {v12, v13}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    invoke-virtual {v12}, Ljava/lang/StringBuilder;->toString()Ljava/lang/String;
    move-result-object v12
    invoke-virtual {v11, v12}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V
    const v12, -7346433
    invoke-virtual {v11, v12}, Landroid/widget/TextView;->setTextColor(I)V
    const/high16 v12, 0x41100000
    invoke-virtual {v11, v12}, Landroid/widget/TextView;->setTextSize(F)V
    invoke-direct {p0, v11}, Lcom/bossalien/racer01/ModMenu;->applyGameTypeface(Landroid/widget/TextView;)V
    const v12, -15455174
    const v13, -11552536
    const/16 v14, 0x7
    invoke-direct {p0, v12, v13, v14}, Lcom/bossalien/racer01/ModMenu;->makeRoundBgR(III)Landroid/graphics/drawable/GradientDrawable;
    move-result-object v12
    invoke-virtual {v11, v12}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V
    const/16 v12, 0x6
    invoke-direct {p0, v12}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v12
    const/4 v13, 1
    invoke-direct {p0, v13}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v13
    invoke-virtual {v11, v12, v13, v12, v13}, Landroid/view/View;->setPadding(IIII)V

    new-instance v12, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v13, -2
    invoke-direct {v12, v13, v13}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/16 v13, 0x10
    iput v13, v12, Landroid/widget/LinearLayout$LayoutParams;->gravity:I
    const/4 v13, 0
    const/16 v14, 0x4
    invoke-direct {p0, v14}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v14
    invoke-virtual {v12, v13, v13, v14, v13}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    invoke-virtual {v10, v11, v12}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    const-string v11, "MAX"
    invoke-direct {p0, v11}, Lcom/bossalien/racer01/ModMenu;->makeSmallButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v12

    const/4 v11, 2
    mul-int v13, v7, v11
    invoke-static {v13}, Ljava/lang/Integer;->valueOf(I)Ljava/lang/Integer;
    move-result-object v13
    invoke-virtual {v12, v13}, Landroid/view/View;->setTag(Ljava/lang/Object;)V
    invoke-virtual {v12, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    invoke-direct {p0, v12}, Lcom/bossalien/racer01/ModMenu;->stylePrimaryButton(Landroid/widget/Button;)V
    new-instance v13, Landroid/widget/LinearLayout$LayoutParams;
    const/16 v11, 0x3a
    invoke-direct {p0, v11}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v11
    const/16 v14, 0x1a
    invoke-direct {p0, v14}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v14
    invoke-direct {v13, v11, v14}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/4 v11, 0
    const/4 v14, 6
    invoke-direct {p0, v14}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v14
    invoke-virtual {v13, v14, v11, v11, v11}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    invoke-virtual {v10, v12, v13}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    const-string v11, "0"
    invoke-direct {p0, v11}, Lcom/bossalien/racer01/ModMenu;->makeSmallButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v12

    const/4 v11, 2
    mul-int v13, v7, v11
    add-int/lit8 v13, v13, 0x1
    invoke-static {v13}, Ljava/lang/Integer;->valueOf(I)Ljava/lang/Integer;
    move-result-object v13
    invoke-virtual {v12, v13}, Landroid/view/View;->setTag(Ljava/lang/Object;)V
    invoke-virtual {v12, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    new-instance v13, Landroid/widget/LinearLayout$LayoutParams;
    const/16 v11, 0x2c
    invoke-direct {p0, v11}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v11
    const/16 v14, 0x1a
    invoke-direct {p0, v14}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v14
    invoke-direct {v13, v11, v14}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/4 v11, 0
    const/4 v14, 6
    invoke-direct {p0, v14}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v14
    invoke-virtual {v13, v14, v11, v11, v11}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    invoke-virtual {v10, v12, v13}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    new-instance v13, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v11, -1
    const/16 v14, 0x1c
    invoke-direct {p0, v14}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v14
    invoke-direct {v13, v11, v14}, Landroid/widget/LinearLayout$LayoutParams;-><init>(II)V
    const/4 v11, 0
    const/4 v14, 4
    invoke-direct {p0, v14}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v14
    invoke-virtual {v13, v11, v11, v11, v14}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V
    invoke-virtual {v1, v10, v13}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    add-int/lit8 v7, v7, 0x1
    goto :upg_loop

    :upg_done
    if-lez v6, :add_upg_empty

    goto :ret

    :add_upg_empty
    new-instance v6, Landroid/widget/TextView;
    iget-object v7, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v6, v7}, Landroid/widget/TextView;-><init>(Landroid/content/Context;)V
    const-string v7, "No upgrades available (native unavailable?)"
    invoke-virtual {v6, v7}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V
    const v7, -3682088
    invoke-virtual {v6, v7}, Landroid/widget/TextView;->setTextColor(I)V
    const/high16 v7, 0x41400000
    invoke-virtual {v6, v7}, Landroid/widget/TextView;->setTextSize(F)V
    invoke-direct {p0, v6}, Lcom/bossalien/racer01/ModMenu;->applyGameTypeface(Landroid/widget/TextView;)V
    const/16 v7, 0x11
    invoke-virtual {v6, v7}, Landroid/widget/TextView;->setGravity(I)V
    const/16 v7, 0x8
    invoke-direct {p0, v7}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v7
    invoke-virtual {v6, v7, v7, v7, v7}, Landroid/view/View;->setPadding(IIII)V
    invoke-virtual {v1, v6}, Landroid/view/ViewGroup;->addView(Landroid/view/View;)V

    :ret
    return-void
.end method


.method public onClick(Landroid/view/View;)V
    .locals 3

    :try_start_0
    invoke-direct {p0, p1}, Lcom/bossalien/racer01/ModMenu;->handleClick(Landroid/view/View;)V
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    return-void

    :catch_0
    move-exception v0

    const-string v1, "CSRModMenu"
    const-string v2, "UI action failed"
    invoke-static {v1, v2, v0}, Landroid/util/Log;->e(Ljava/lang/String;Ljava/lang/String;Ljava/lang/Throwable;)I

    return-void
.end method


.method private handleClick(Landroid/view/View;)V
    .locals 7

    if-eqz p1, :ret

    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->floatingButton:Landroid/widget/Button;
    if-ne p1, v0, :not_float

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->togglePanel()V
    return-void

    :not_float
    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->btnClose:Landroid/widget/Button;
    if-ne p1, v0, :not_close

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->hidePanel()V
    return-void

    :not_close
    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->btnCloseX:Landroid/widget/TextView;
    if-ne p1, v0, :not_close_x

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->hidePanel()V
    return-void

    :not_close_x
    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->btnResources:Landroid/widget/Button;
    if-ne p1, v0, :not_resources

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->showResourcePanel()V
    return-void

    :not_resources
    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->btnInstantProgress:Landroid/widget/Button;
    if-ne p1, v0, :not_instant_progress

    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->callNativeInstantProgress()I
    move-result v0
    invoke-direct {p0, v0}, Lcom/bossalien/racer01/ModMenu;->showInstantResult(I)V
    return-void

    :not_instant_progress
    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->btnLanguage:Landroid/widget/Button;
    if-ne p1, v0, :not_language

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->showLanguageDialog()V
    return-void

    :not_language
    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->btnResCars:Landroid/widget/Button;
    if-ne p1, v0, :not_res_cars

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->showCarsTab()V
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->updateResourceStatus()V
    return-void

    :not_res_cars
    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->btnResUpgrades:Landroid/widget/Button;
    if-ne p1, v0, :not_res_upgrades

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->showUpgradesTab()V
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->updateResourceStatus()V
    return-void

    :not_res_upgrades
    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->btnResBack:Landroid/widget/Button;
    if-ne p1, v0, :not_res_back

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->showMainPanel()V
    return-void

    :not_res_back
    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->btnResClose:Landroid/widget/Button;
    if-ne p1, v0, :not_res_close

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->hidePanel()V
    return-void

    :not_res_close
    # Main toggle row tag -> toggle matching checkbox
    invoke-virtual {p1}, Landroid/view/View;->getTag()Ljava/lang/Object;
    move-result-object v0
    instance-of v1, v0, Ljava/lang/Integer;
    if-eqz v1, :not_main_row_tag
    check-cast v0, Ljava/lang/Integer;
    invoke-virtual {v0}, Ljava/lang/Integer;->intValue()I
    move-result v2
    const/16 v3, 0x3e8
    sub-int/2addr v2, v3
    if-ltz v2, :not_main_row_tag
    const/4 v3, 4
    if-ge v2, v3, :not_main_row_tag
    iget-object v3, p0, Lcom/bossalien/racer01/ModMenu;->cbs:[Landroid/widget/CheckBox;
    if-eqz v3, :not_main_row_tag
    aget-object v4, v3, v2
    invoke-virtual {v4}, Landroid/widget/CompoundButton;->isChecked()Z
    move-result v3
    xor-int/lit8 v3, v3, 0x1
    invoke-virtual {v4, v3}, Landroid/widget/CompoundButton;->setChecked(Z)V
    sget-object v5, Lcom/bossalien/racer01/ModMenu;->IDS:[I
    aget v5, v5, v2
    invoke-static {v5, v3}, Lcom/bossalien/racer01/ModMenu;->callNativeSetFlag(II)V
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->saveConfig()V
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->updateStatus()V
    return-void

    :not_main_row_tag
    # Main flag checkboxes
    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->cbs:[Landroid/widget/CheckBox;
    if-eqz v1, :check_dynamic

    const/4 v2, 0x0
    array-length v3, v1

    :cb_loop
    if-ge v2, v3, :check_dynamic

    aget-object v4, v1, v2
    if-ne p1, v4, :cb_next

    invoke-virtual {v4}, Landroid/widget/CompoundButton;->isChecked()Z
    move-result v4

    if-eqz v4, :val_zero

    const/4 v4, 0x1
    goto :call_set

    :val_zero
    const/4 v4, 0x0

    :call_set
    sget-object v5, Lcom/bossalien/racer01/ModMenu;->IDS:[I
    aget v5, v5, v2
    invoke-static {v5, v4}, Lcom/bossalien/racer01/ModMenu;->callNativeSetFlag(II)V

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->saveConfig()V
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->updateStatus()V
    return-void

    :cb_next
    add-int/lit8 v2, v2, 0x1
    goto :cb_loop

    :check_dynamic
    invoke-virtual {p1}, Landroid/view/View;->getTag()Ljava/lang/Object;
    move-result-object v0
    if-eqz v0, :ret

    instance-of v1, v0, Ljava/lang/Integer;
    if-eqz v1, :ret

    check-cast v0, Ljava/lang/Integer;
    invoke-virtual {v0}, Ljava/lang/Integer;->intValue()I
    move-result v2

    iget v3, p0, Lcom/bossalien/racer01/ModMenu;->resourceTab:I
    if-nez v3, :upgrade_tag_route

    # Cars tab action (tag >= 0 is car index; negative are controls)
    if-ltz v2, :car_special

    invoke-static {v2}, Lcom/bossalien/racer01/ModMenu;->callNativeIsCarOwned(I)I
    move-result v3
    if-nez v3, :car_revoke

    invoke-static {v2}, Lcom/bossalien/racer01/ModMenu;->callNativeGiveCar(I)V
    goto :car_refresh

    :car_revoke
    invoke-static {v2}, Lcom/bossalien/racer01/ModMenu;->callNativeRevokeCar(I)V

    :car_refresh
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->showCarsTab()V
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->updateResourceStatus()V
    return-void

    :car_special
    const/16 v4, -0x65
    if-ne v2, v4, :not_car_give_all

    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->callNativeGiveAllCars()V
    goto :car_refresh

    :not_car_give_all
    const/16 v4, -0x66
    if-ne v2, v4, :not_car_revoke_all

    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->callNativeRevokeAllCars()V
    goto :car_refresh

    :not_car_revoke_all
    const/16 v4, -0x67
    if-ne v2, v4, :not_car_prev

    iget v3, p0, Lcom/bossalien/racer01/ModMenu;->carPage:I
    if-lez v3, :car_prev_done

    add-int/lit8 v3, v3, -0x1
    iput v3, p0, Lcom/bossalien/racer01/ModMenu;->carPage:I

    :car_prev_done
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->showCarsTab()V
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->updateResourceStatus()V
    return-void

    :not_car_prev
    const/16 v4, -0x68
    if-ne v2, v4, :car_tag_done

    iget v3, p0, Lcom/bossalien/racer01/ModMenu;->carPage:I
    add-int/lit8 v3, v3, 0x1
    iput v3, p0, Lcom/bossalien/racer01/ModMenu;->carPage:I
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->showCarsTab()V
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->updateResourceStatus()V
    return-void

    :car_tag_done
    return-void

    :upgrade_tag_route
    # Upgrades tab action
    if-ltz v2, :upg_special

    and-int/lit8 v4, v2, 0x1
    shr-int/lit8 v3, v2, 0x1
    if-nez v4, :upg_zero

    const/4 v4, 0x5
    invoke-static {v3, v4}, Lcom/bossalien/racer01/ModMenu;->callNativeSetUpgradeLevel(II)V
    goto :upg_refresh

    :upg_zero
    const/4 v4, 0x0
    invoke-static {v3, v4}, Lcom/bossalien/racer01/ModMenu;->callNativeSetUpgradeLevel(II)V

    :upg_refresh
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->showUpgradesTab()V
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->updateResourceStatus()V
    return-void

    :upg_special
    const/16 v4, -0xc9
    if-ne v2, v4, :not_upg_max_all

    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->callNativeGiveAllUpgrades()V
    goto :upg_refresh

    :not_upg_max_all
    const/16 v4, -0xca
    if-ne v2, v4, :not_upg_zero_all

    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->callNativeRevokeAllUpgrades()V
    goto :upg_refresh

    :not_upg_zero_all
    const/16 v4, -0xcb
    if-ne v2, v4, :not_upg_all_cars_max

    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->callNativeGiveAllCarsUpgrades()V
    goto :upg_refresh

    :not_upg_all_cars_max
    const/16 v4, -0xcc
    if-ne v2, v4, :upg_tag_done

    invoke-static {}, Lcom/bossalien/racer01/ModMenu;->callNativeRevokeAllCarsUpgrades()V
    goto :upg_refresh

    :upg_tag_done
    :ret
    return-void
.end method


.method public onTouch(Landroid/view/View;Landroid/view/MotionEvent;)Z
    .locals 3

    :try_start_0
    invoke-direct {p0, p1, p2}, Lcom/bossalien/racer01/ModMenu;->handleTouch(Landroid/view/View;Landroid/view/MotionEvent;)Z
    move-result v0
    :try_end_0
    .catch Ljava/lang/Throwable; {:try_start_0 .. :try_end_0} :catch_0

    return v0

    :catch_0
    move-exception v0

    const-string v1, "CSRModMenu"
    const-string v2, "touch handling failed"
    invoke-static {v1, v2, v0}, Landroid/util/Log;->w(Ljava/lang/String;Ljava/lang/String;Ljava/lang/Throwable;)I

    const/4 v0, 0x0
    return v0
.end method


.method private handleTouch(Landroid/view/View;Landroid/view/MotionEvent;)Z
    .locals 12

    if-eqz p1, :fail
    if-eqz p2, :fail

    invoke-virtual {p2}, Landroid/view/MotionEvent;->getActionMasked()I
    move-result v0

    if-nez v0, :not_down

    # ACTION_DOWN
    invoke-virtual {p1}, Landroid/view/View;->getX()F
    move-result v1
    iput v1, p0, Lcom/bossalien/racer01/ModMenu;->startX:F

    invoke-virtual {p1}, Landroid/view/View;->getY()F
    move-result v1
    iput v1, p0, Lcom/bossalien/racer01/ModMenu;->startY:F

    invoke-virtual {p2}, Landroid/view/MotionEvent;->getRawX()F
    move-result v1
    iput v1, p0, Lcom/bossalien/racer01/ModMenu;->downRawX:F

    invoke-virtual {p2}, Landroid/view/MotionEvent;->getRawY()F
    move-result v1
    iput v1, p0, Lcom/bossalien/racer01/ModMenu;->downRawY:F

    const/4 v1, 0x0
    iput-boolean v1, p0, Lcom/bossalien/racer01/ModMenu;->dragging:Z

    # Scaled touch slop
    const/16 v1, 0x8
    iget-object v2, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    if-eqz v2, :slop_set

    invoke-static {v2}, Landroid/view/ViewConfiguration;->get(Landroid/content/Context;)Landroid/view/ViewConfiguration;
    move-result-object v2
    invoke-virtual {v2}, Landroid/view/ViewConfiguration;->getScaledTouchSlop()I
    move-result v1

    :slop_set
    iput v1, p0, Lcom/bossalien/racer01/ModMenu;->touchSlop:I

    const/4 v0, 0x1
    return v0

    :not_down
    const/4 v1, 0x2
    if-ne v0, v1, :not_move

    # ACTION_MOVE
    invoke-virtual {p2}, Landroid/view/MotionEvent;->getRawX()F
    move-result v1
    iget v2, p0, Lcom/bossalien/racer01/ModMenu;->downRawX:F
    sub-float/2addr v1, v2

    invoke-virtual {p2}, Landroid/view/MotionEvent;->getRawY()F
    move-result v2
    iget v3, p0, Lcom/bossalien/racer01/ModMenu;->downRawY:F
    sub-float/2addr v2, v3

    iget-boolean v3, p0, Lcom/bossalien/racer01/ModMenu;->dragging:Z
    if-nez v3, :do_drag

    invoke-static {v1}, Ljava/lang/Math;->abs(F)F
    move-result v3
    invoke-static {v2}, Ljava/lang/Math;->abs(F)F
    move-result v4
    iget v5, p0, Lcom/bossalien/racer01/ModMenu;->touchSlop:I
    int-to-float v5, v5

    cmpl-float v6, v3, v5
    if-lez v6, :check_dy

    const/4 v3, 0x1
    iput-boolean v3, p0, Lcom/bossalien/racer01/ModMenu;->dragging:Z
    goto :do_drag

    :check_dy
    cmpl-float v6, v4, v5
    if-lez v6, :no_drag

    const/4 v3, 0x1
    iput-boolean v3, p0, Lcom/bossalien/racer01/ModMenu;->dragging:Z
    goto :do_drag

    :no_drag
    const/4 v0, 0x1
    return v0

    :do_drag
    iget v3, p0, Lcom/bossalien/racer01/ModMenu;->startX:F
    add-float/2addr v3, v1

    iget v4, p0, Lcom/bossalien/racer01/ModMenu;->startY:F
    add-float/2addr v4, v2

    iget-object v5, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    if-eqz v5, :skip_clamp

    invoke-virtual {v5}, Landroid/app/Activity;->getResources()Landroid/content/res/Resources;
    move-result-object v5
    invoke-virtual {v5}, Landroid/content/res/Resources;->getDisplayMetrics()Landroid/util/DisplayMetrics;
    move-result-object v5

    iget v6, v5, Landroid/util/DisplayMetrics;->widthPixels:I
    invoke-virtual {p1}, Landroid/view/View;->getWidth()I
    move-result v7
    sub-int/2addr v6, v7
    int-to-float v7, v6
    const/4 v8, 0x0
    cmpl-float v9, v7, v8
    if-gez v9, :max_x_ok
    const/4 v7, 0x0
    :max_x_ok
    cmpl-float v9, v3, v8
    if-gez v9, :x_pos
    const/4 v3, 0x0
    :x_pos
    cmpl-float v9, v3, v7
    if-lez v9, :x_done
    move v3, v7
    :x_done

    iget v6, v5, Landroid/util/DisplayMetrics;->heightPixels:I
    invoke-virtual {p1}, Landroid/view/View;->getHeight()I
    move-result v7
    sub-int/2addr v6, v7
    int-to-float v7, v6
    const/4 v8, 0x0
    cmpl-float v9, v7, v8
    if-gez v9, :max_y_ok
    const/4 v7, 0x0
    :max_y_ok
    cmpl-float v9, v4, v8
    if-gez v9, :y_pos
    const/4 v4, 0x0
    :y_pos
    cmpl-float v9, v4, v7
    if-lez v9, :y_done
    move v4, v7
    :y_done

    :skip_clamp
    invoke-virtual {p1, v3}, Landroid/view/View;->setX(F)V
    invoke-virtual {p1, v4}, Landroid/view/View;->setY(F)V
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->positionPanelsBelowButton()V

    const/4 v0, 0x1
    return v0

    :not_move
    const/4 v1, 0x1
    if-ne v0, v1, :not_up

    # ACTION_UP
    iget-boolean v1, p0, Lcom/bossalien/racer01/ModMenu;->dragging:Z
    if-eqz v1, :do_click

    goto :after_click

    :do_click
    invoke-virtual {p1}, Landroid/view/View;->performClick()Z
    move-result v1

    :after_click
    const/4 v1, 0x0
    iput-boolean v1, p0, Lcom/bossalien/racer01/ModMenu;->dragging:Z
    const/4 v0, 0x1
    return v0

    :not_up
    const/4 v1, 0x3
    if-ne v0, v1, :fail

    # ACTION_CANCEL
    const/4 v1, 0x0
    iput-boolean v1, p0, Lcom/bossalien/racer01/ModMenu;->dragging:Z
    const/4 v0, 0x1
    return v0

    :fail
    const/4 v0, 0x0
    return v0
.end method
