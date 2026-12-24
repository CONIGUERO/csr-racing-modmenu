.class public Lcom/bossalien/racer01/ModMenu;
.super Ljava/lang/Object;
.source "ModMenu.java"

.implements Landroid/view/View$OnClickListener;
.implements Landroid/view/View$OnTouchListener;
.implements Ljava/lang/Runnable;


# static fields
.field private static final TAG:Ljava/lang/String; = "CSRModMenu"

.field private static final CFG_NAME:Ljava/lang/String; = "modmenu.cfg"

.field private static final FLAG_COUNT:I = 0x6

.field private static KEYS:[Ljava/lang/String;

.field private static LABELS:[Ljava/lang/String;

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

.field private btnAllOn:Landroid/widget/Button;

.field private btnAllOff:Landroid/widget/Button;

.field private btnClose:Landroid/widget/Button;

.field private panelVisible:Z

.field private downRawX:F

.field private downRawY:F

.field private startX:F

.field private startY:F

.field private dragging:Z


.method static constructor <clinit>()V
    .locals 5

    const/4 v0, 0x6

    new-array v1, v0, [Ljava/lang/String;

    const/4 v2, 0x0
    const-string v3, "fuel"
    aput-object v3, v1, v2

    const/4 v2, 0x1
    const-string v3, "cars"
    aput-object v3, v1, v2

    const/4 v2, 0x2
    const-string v3, "upgrades"
    aput-object v3, v1, v2

    const/4 v2, 0x3
    const-string v3, "nitrous"
    aput-object v3, v1, v2

    const/4 v2, 0x4
    const-string v3, "autoshift"
    aput-object v3, v1, v2

    const/4 v2, 0x5
    const-string v3, "win"
    aput-object v3, v1, v2

    sput-object v1, Lcom/bossalien/racer01/ModMenu;->KEYS:[Ljava/lang/String;

    new-array v1, v0, [Ljava/lang/String;

    const/4 v2, 0x0
    const-string v3, "Infinite Fuel"
    aput-object v3, v1, v2

    const/4 v2, 0x1
    const-string v3, "Unlock / Free Cars"
    aput-object v3, v1, v2

    const/4 v2, 0x2
    const-string v3, "Free / Max Upgrades"
    aput-object v3, v1, v2

    const/4 v2, 0x3
    const-string v3, "Unlimited Super Nitrous"
    aput-object v3, v1, v2

    const/4 v2, 0x4
    const-string v3, "Auto Perfect Shift"
    aput-object v3, v1, v2

    const/4 v2, 0x5
    const-string v3, "Instant Win Race"
    aput-object v3, v1, v2

    sput-object v1, Lcom/bossalien/racer01/ModMenu;->LABELS:[Ljava/lang/String;

    const/4 v0, 0x0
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


# virtual methods
.method public static native nativeInit()V
.end method

.method public static native nativeSetFlag(II)V
.end method

.method public static native nativeGetFlag(I)I
.end method

.method public static native nativeSetNumber(II)V
.end method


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


.method private makeRoundBg(II)Landroid/graphics/drawable/GradientDrawable;
    .locals 3

    new-instance v0, Landroid/graphics/drawable/GradientDrawable;
    invoke-direct {v0}, Landroid/graphics/drawable/GradientDrawable;-><init>()V

    invoke-virtual {v0, p1}, Landroid/graphics/drawable/GradientDrawable;->setColor(I)V

    const/16 v1, 0x8
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1

    int-to-float v1, v1
    invoke-virtual {v0, v1}, Landroid/graphics/drawable/GradientDrawable;->setCornerRadius(F)V

    const/4 v2, 0x1
    invoke-direct {p0, v2}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2

    invoke-virtual {v0, v2, p2}, Landroid/graphics/drawable/GradientDrawable;->setStroke(II)V

    return-object v0
.end method


.method private makeButton(Ljava/lang/String;)Landroid/widget/Button;
    .locals 8

    new-instance v0, Landroid/widget/Button;

    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v0, v1}, Landroid/widget/Button;-><init>(Landroid/content/Context;)V

    invoke-virtual {v0, p1}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V

    const/4 v1, -0x1
    invoke-virtual {v0, v1}, Landroid/widget/TextView;->setTextColor(I)V

    const/high16 v1, 0x41600000
    invoke-virtual {v0, v1}, Landroid/widget/TextView;->setTextSize(F)V

    const/16 v1, 0x6
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2

    const/4 v1, 0x2
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v3

    invoke-virtual {v0, v2, v3, v2, v3}, Landroid/view/View;->setPadding(IIII)V

    const v4, -584699336

    const v5, -16718337
    invoke-direct {p0, v4, v5}, Lcom/bossalien/racer01/ModMenu;->makeRoundBg(II)Landroid/graphics/drawable/GradientDrawable;
    move-result-object v6

    invoke-virtual {v0, v6}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V

    return-object v0
.end method


.method private createFloatingButton()V
    .locals 6

    const-string v0, "MOD"
    invoke-direct {p0, v0}, Lcom/bossalien/racer01/ModMenu;->makeButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v0

    iput-object v0, p0, Lcom/bossalien/racer01/ModMenu;->floatingButton:Landroid/widget/Button;

    const v1, -585800256

    const v2, -16718337
    invoke-direct {p0, v1, v2}, Lcom/bossalien/racer01/ModMenu;->makeRoundBg(II)Landroid/graphics/drawable/GradientDrawable;
    move-result-object v1

    invoke-virtual {v0, v1}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V

    sget-object v1, Landroid/graphics/Typeface;->DEFAULT_BOLD:Landroid/graphics/Typeface;
    invoke-virtual {v0, v1}, Landroid/widget/TextView;->setTypeface(Landroid/graphics/Typeface;)V

    const/16 v1, 0x8
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v2

    const/16 v1, 0x4
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v3

    invoke-virtual {v0, v2, v3, v2, v3}, Landroid/view/View;->setPadding(IIII)V

    const/16 v1, 0x34
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1

    invoke-virtual {v0, v1}, Landroid/view/View;->setMinimumWidth(I)V

    const/16 v1, 0x24
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1

    invoke-virtual {v0, v1}, Landroid/view/View;->setMinimumHeight(I)V

    invoke-virtual {v0, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V
    invoke-virtual {v0, p0}, Landroid/view/View;->setOnTouchListener(Landroid/view/View$OnTouchListener;)V

    return-void
.end method


.method private createPanel()V
    .locals 14

    new-instance v0, Landroid/widget/LinearLayout;

    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v0, v1}, Landroid/widget/LinearLayout;-><init>(Landroid/content/Context;)V

    const/4 v1, 0x1
    invoke-virtual {v0, v1}, Landroid/widget/LinearLayout;->setOrientation(I)V

    const v1, -300279270

    const v2, -16718337
    invoke-direct {p0, v1, v2}, Lcom/bossalien/racer01/ModMenu;->makeRoundBg(II)Landroid/graphics/drawable/GradientDrawable;
    move-result-object v1

    invoke-virtual {v0, v1}, Landroid/view/View;->setBackground(Landroid/graphics/drawable/Drawable;)V

    const/16 v1, 0xc
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1

    invoke-virtual {v0, v1, v1, v1, v1}, Landroid/view/View;->setPadding(IIII)V

    iput-object v0, p0, Lcom/bossalien/racer01/ModMenu;->panel:Landroid/widget/LinearLayout;

    const/16 v1, 0x8
    invoke-virtual {v0, v1}, Landroid/view/View;->setVisibility(I)V

    # Title
    new-instance v1, Landroid/widget/TextView;

    iget-object v2, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v1, v2}, Landroid/widget/TextView;-><init>(Landroid/content/Context;)V

    const-string v2, "CSR MOD MENU"
    invoke-virtual {v1, v2}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V

    const/high16 v2, 0x41800000
    invoke-virtual {v1, v2}, Landroid/widget/TextView;->setTextSize(F)V

    const v2, -16718337
    invoke-virtual {v1, v2}, Landroid/widget/TextView;->setTextColor(I)V

    sget-object v2, Landroid/graphics/Typeface;->DEFAULT_BOLD:Landroid/graphics/Typeface;
    invoke-virtual {v1, v2}, Landroid/widget/TextView;->setTypeface(Landroid/graphics/Typeface;)V

    const/4 v2, 0x0
    const/16 v3, 0x6
    invoke-direct {p0, v3}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v3

    invoke-virtual {v1, v2, v2, v2, v3}, Landroid/view/View;->setPadding(IIII)V

    invoke-virtual {v0, v1}, Landroid/view/ViewGroup;->addView(Landroid/view/View;)V

    # Status
    new-instance v1, Landroid/widget/TextView;

    iget-object v2, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v1, v2}, Landroid/widget/TextView;-><init>(Landroid/content/Context;)V

    const-string v2, "native=...  flags=0x0"
    invoke-virtual {v1, v2}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V

    const/high16 v2, 0x41300000
    invoke-virtual {v1, v2}, Landroid/widget/TextView;->setTextSize(F)V

    const v2, -5592406
    invoke-virtual {v1, v2}, Landroid/widget/TextView;->setTextColor(I)V

    const/4 v2, 0x0
    const/16 v3, 0x8
    invoke-direct {p0, v3}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v3

    invoke-virtual {v1, v2, v2, v2, v3}, Landroid/view/View;->setPadding(IIII)V

    iput-object v1, p0, Lcom/bossalien/racer01/ModMenu;->statusView:Landroid/widget/TextView;

    invoke-virtual {v0, v1}, Landroid/view/ViewGroup;->addView(Landroid/view/View;)V

    # Checkboxes array
    const/4 v1, 0x6
    new-array v5, v1, [Landroid/widget/CheckBox;

    iput-object v5, p0, Lcom/bossalien/racer01/ModMenu;->cbs:[Landroid/widget/CheckBox;

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->readConfigMask()I
    move-result v2

    # Restore saved flags into native lib if it is loaded
    sget-boolean v4, Lcom/bossalien/racer01/ModMenu;->sNativeLoaded:Z
    if-eqz v4, :after_restore

    const/4 v4, 0x0

    :restore_loop
    const/4 v6, 0x6
    if-ge v4, v6, :after_restore

    const/4 v3, 0x1
    shl-int v3, v3, v4
    and-int v3, v2, v3
    if-eqz v3, :restore_next

    const/4 v6, 0x1
    invoke-static {v4, v6}, Lcom/bossalien/racer01/ModMenu;->callNativeSetFlag(II)V

    :restore_next
    add-int/lit8 v4, v4, 0x1
    goto :restore_loop

    :after_restore
    # Build checkboxes
    const/4 v4, 0x0

    :cb_loop
    const/4 v6, 0x6
    if-ge v4, v6, :cb_done

    new-instance v7, Landroid/widget/CheckBox;

    iget-object v6, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v7, v6}, Landroid/widget/CheckBox;-><init>(Landroid/content/Context;)V

    sget-object v6, Lcom/bossalien/racer01/ModMenu;->LABELS:[Ljava/lang/String;
    aget-object v6, v6, v4
    invoke-virtual {v7, v6}, Landroid/widget/TextView;->setText(Ljava/lang/CharSequence;)V

    const/4 v6, -0x1
    invoke-virtual {v7, v6}, Landroid/widget/TextView;->setTextColor(I)V

    const/high16 v6, 0x41600000
    invoke-virtual {v7, v6}, Landroid/widget/TextView;->setTextSize(F)V

    const v6, -16718337
    invoke-static {v6}, Landroid/content/res/ColorStateList;->valueOf(I)Landroid/content/res/ColorStateList;
    move-result-object v6

    invoke-virtual {v7, v6}, Landroid/widget/CompoundButton;->setButtonTintList(Landroid/content/res/ColorStateList;)V

    # Initial checked state
    sget-boolean v6, Lcom/bossalien/racer01/ModMenu;->sNativeLoaded:Z
    if-eqz v6, :use_cfg_state

    invoke-static {v4}, Lcom/bossalien/racer01/ModMenu;->callNativeGetFlag(I)I
    move-result v6
    goto :got_state

    :use_cfg_state
    const/4 v6, 0x1
    shl-int v6, v6, v4
    and-int v6, v2, v6

    :got_state
    if-eqz v6, :set_unchecked

    const/4 v8, 0x1
    goto :do_set_checked

    :set_unchecked
    const/4 v8, 0x0

    :do_set_checked
    invoke-virtual {v7, v8}, Landroid/widget/CompoundButton;->setChecked(Z)V

    invoke-virtual {v7, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V

    aput-object v7, v5, v4

    invoke-virtual {v0, v7}, Landroid/view/ViewGroup;->addView(Landroid/view/View;)V

    add-int/lit8 v4, v4, 0x1
    goto :cb_loop

    :cb_done
    # Buttons row
    new-instance v10, Landroid/widget/LinearLayout;

    iget-object v6, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-direct {v10, v6}, Landroid/widget/LinearLayout;-><init>(Landroid/content/Context;)V

    const/4 v6, 0x0
    invoke-virtual {v10, v6}, Landroid/widget/LinearLayout;->setOrientation(I)V

    # ALL ON
    const-string v6, "ALL ON"
    invoke-direct {p0, v6}, Lcom/bossalien/racer01/ModMenu;->makeButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v11

    iput-object v11, p0, Lcom/bossalien/racer01/ModMenu;->btnAllOn:Landroid/widget/Button;

    invoke-virtual {v11, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V

    new-instance v12, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v6, 0x0
    const/4 v7, -0x2
    const/high16 v8, 0x3f800000
    invoke-direct {v12, v6, v7, v8}, Landroid/widget/LinearLayout$LayoutParams;-><init>(IIF)V

    const/4 v6, 0x2
    invoke-direct {p0, v6}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v6

    const/4 v7, 0x0
    invoke-virtual {v12, v6, v7, v6, v7}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V

    invoke-virtual {v10, v11, v12}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    # ALL OFF
    const-string v6, "ALL OFF"
    invoke-direct {p0, v6}, Lcom/bossalien/racer01/ModMenu;->makeButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v11

    iput-object v11, p0, Lcom/bossalien/racer01/ModMenu;->btnAllOff:Landroid/widget/Button;

    invoke-virtual {v11, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V

    new-instance v12, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v6, 0x0
    const/4 v7, -0x2
    const/high16 v8, 0x3f800000
    invoke-direct {v12, v6, v7, v8}, Landroid/widget/LinearLayout$LayoutParams;-><init>(IIF)V

    const/4 v6, 0x2
    invoke-direct {p0, v6}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v6

    const/4 v7, 0x0
    invoke-virtual {v12, v6, v7, v6, v7}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V

    invoke-virtual {v10, v11, v12}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    # CLOSE
    const-string v6, "CLOSE"
    invoke-direct {p0, v6}, Lcom/bossalien/racer01/ModMenu;->makeButton(Ljava/lang/String;)Landroid/widget/Button;
    move-result-object v11

    iput-object v11, p0, Lcom/bossalien/racer01/ModMenu;->btnClose:Landroid/widget/Button;

    invoke-virtual {v11, p0}, Landroid/view/View;->setOnClickListener(Landroid/view/View$OnClickListener;)V

    new-instance v12, Landroid/widget/LinearLayout$LayoutParams;
    const/4 v6, 0x0
    const/4 v7, -0x2
    const/high16 v8, 0x3f800000
    invoke-direct {v12, v6, v7, v8}, Landroid/widget/LinearLayout$LayoutParams;-><init>(IIF)V

    invoke-virtual {v10, v11, v12}, Landroid/view/ViewGroup;->addView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    invoke-virtual {v0, v10}, Landroid/view/ViewGroup;->addView(Landroid/view/View;)V

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->updateStatus()V

    return-void
.end method


.method private buildUi()V
    .locals 12

    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    if-eqz v0, :ret

    invoke-virtual {v0}, Landroid/app/Activity;->getResources()Landroid/content/res/Resources;
    move-result-object v1

    invoke-virtual {v1}, Landroid/content/res/Resources;->getDisplayMetrics()Landroid/util/DisplayMetrics;
    move-result-object v1

    iget v1, v1, Landroid/util/DisplayMetrics;->density:F
    iput v1, p0, Lcom/bossalien/racer01/ModMenu;->density:F

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->createFloatingButton()V
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->createPanel()V

    # Panel LayoutParams (width 240dp, height wrap, top-left offset)
    const/16 v1, 0xf0
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v1

    const/4 v2, -0x2
    new-instance v3, Landroid/widget/FrameLayout$LayoutParams;
    invoke-direct {v3, v1, v2}, Landroid/widget/FrameLayout$LayoutParams;-><init>(II)V

    const/16 v1, 0x33
    iput v1, v3, Landroid/widget/FrameLayout$LayoutParams;->gravity:I

    const/16 v1, 0x8
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v4

    const/16 v1, 0x38
    invoke-direct {p0, v1}, Lcom/bossalien/racer01/ModMenu;->dp(I)I
    move-result v5

    const/4 v6, 0x0
    invoke-virtual {v3, v4, v5, v6, v6}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V

    iget-object v7, p0, Lcom/bossalien/racer01/ModMenu;->panel:Landroid/widget/LinearLayout;

    iget-object v8, p0, Lcom/bossalien/racer01/ModMenu;->activity:Landroid/app/Activity;
    invoke-virtual {v8, v7, v3}, Landroid/app/Activity;->addContentView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

    # Floating button LayoutParams (wrap, wrap, top-left 8dp)
    new-instance v3, Landroid/widget/FrameLayout$LayoutParams;
    invoke-direct {v3, v2, v2}, Landroid/widget/FrameLayout$LayoutParams;-><init>(II)V

    const/16 v1, 0x33
    iput v1, v3, Landroid/widget/FrameLayout$LayoutParams;->gravity:I

    invoke-virtual {v3, v4, v4, v6, v6}, Landroid/view/ViewGroup$MarginLayoutParams;->setMargins(IIII)V

    iget-object v7, p0, Lcom/bossalien/racer01/ModMenu;->floatingButton:Landroid/widget/Button;
    invoke-virtual {v8, v7, v3}, Landroid/app/Activity;->addContentView(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V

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
    .locals 8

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
    const/4 v7, 0x6
    if-ge v3, v7, :after_loop

    sget-object v7, Lcom/bossalien/racer01/ModMenu;->KEYS:[Ljava/lang/String;
    aget-object v7, v7, v3
    invoke-virtual {v2, v7}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;

    const/16 v7, 0x3d
    invoke-virtual {v2, v7}, Ljava/lang/StringBuilder;->append(C)Ljava/lang/StringBuilder;

    aget-object v7, v1, v3
    invoke-virtual {v7}, Landroid/widget/CompoundButton;->isChecked()Z
    move-result v7
    if-eqz v7, :cond_zero

    const-string v7, "1\n"
    const/4 v6, 0x1
    shl-int v6, v6, v3
    or-int v4, v4, v6
    goto :do_append

    :cond_zero
    const-string v7, "0\n"

    :do_append
    invoke-virtual {v2, v7}, Ljava/lang/StringBuilder;->append(Ljava/lang/String;)Ljava/lang/StringBuilder;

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
    const/4 v4, 0x6
    if-ge v2, v4, :done

    aget-object v4, v1, v2
    invoke-virtual {v4}, Landroid/widget/CompoundButton;->isChecked()Z
    move-result v4
    if-eqz v4, :next

    const/4 v4, 0x1
    shl-int v4, v4, v2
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


.method private setAll(Z)V
    .locals 5

    const/4 v0, 0x0

    :loop
    const/4 v1, 0x6
    if-ge v0, v1, :done

    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->cbs:[Landroid/widget/CheckBox;
    aget-object v2, v1, v0

    invoke-virtual {v2, p1}, Landroid/widget/CompoundButton;->setChecked(Z)V

    if-eqz p1, :zero

    const/4 v3, 0x1
    goto :got_val

    :zero
    const/4 v3, 0x0

    :got_val
    invoke-static {v0, v3}, Lcom/bossalien/racer01/ModMenu;->callNativeSetFlag(II)V

    add-int/lit8 v0, v0, 0x1
    goto :loop

    :done
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->saveConfig()V
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->updateStatus()V
    return-void
.end method


.method private togglePanel()V
    .locals 2

    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->panel:Landroid/widget/LinearLayout;
    if-eqz v0, :ret

    iget-boolean v1, p0, Lcom/bossalien/racer01/ModMenu;->panelVisible:Z
    if-eqz v1, :show

    const/16 v1, 0x8
    invoke-virtual {v0, v1}, Landroid/view/View;->setVisibility(I)V

    const/4 v1, 0x0
    iput-boolean v1, p0, Lcom/bossalien/racer01/ModMenu;->panelVisible:Z
    goto :ret

    :show
    const/4 v1, 0x0
    invoke-virtual {v0, v1}, Landroid/view/View;->setVisibility(I)V

    const/4 v1, 0x1
    iput-boolean v1, p0, Lcom/bossalien/racer01/ModMenu;->panelVisible:Z

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->updateStatus()V

    :ret
    return-void
.end method


.method private hidePanel()V
    .locals 2

    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->panel:Landroid/widget/LinearLayout;
    if-eqz v0, :ret

    const/16 v1, 0x8
    invoke-virtual {v0, v1}, Landroid/view/View;->setVisibility(I)V

    const/4 v1, 0x0
    iput-boolean v1, p0, Lcom/bossalien/racer01/ModMenu;->panelVisible:Z

    :ret
    return-void
.end method


.method public onClick(Landroid/view/View;)V
    .locals 5

    if-eqz p1, :ret

    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->floatingButton:Landroid/widget/Button;
    if-ne p1, v0, :not_float

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->togglePanel()V
    return-void

    :not_float
    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->btnAllOn:Landroid/widget/Button;
    if-ne p1, v0, :not_all_on

    const/4 v0, 0x1
    invoke-direct {p0, v0}, Lcom/bossalien/racer01/ModMenu;->setAll(Z)V
    return-void

    :not_all_on
    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->btnAllOff:Landroid/widget/Button;
    if-ne p1, v0, :not_all_off

    const/4 v0, 0x0
    invoke-direct {p0, v0}, Lcom/bossalien/racer01/ModMenu;->setAll(Z)V
    return-void

    :not_all_off
    iget-object v0, p0, Lcom/bossalien/racer01/ModMenu;->btnClose:Landroid/widget/Button;
    if-ne p1, v0, :not_close

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->hidePanel()V
    return-void

    :not_close
    iget-object v1, p0, Lcom/bossalien/racer01/ModMenu;->cbs:[Landroid/widget/CheckBox;
    if-eqz v1, :ret

    const/4 v2, 0x0
    array-length v3, v1

    :loop
    if-ge v2, v3, :ret

    aget-object v4, v1, v2
    if-ne p1, v4, :next

    invoke-virtual {v4}, Landroid/widget/CompoundButton;->isChecked()Z
    move-result v4

    if-eqz v4, :val_zero

    const/4 v4, 0x1
    goto :call_set

    :val_zero
    const/4 v4, 0x0

    :call_set
    invoke-static {v2, v4}, Lcom/bossalien/racer01/ModMenu;->callNativeSetFlag(II)V

    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->saveConfig()V
    invoke-direct {p0}, Lcom/bossalien/racer01/ModMenu;->updateStatus()V
    return-void

    :next
    add-int/lit8 v2, v2, 0x1
    goto :loop

    :ret
    return-void
.end method


.method public onTouch(Landroid/view/View;Landroid/view/MotionEvent;)Z
    .locals 12

    if-eqz p1, :fail
    if-eqz p2, :fail

    invoke-virtual {p2}, Landroid/view/MotionEvent;->getAction()I
    move-result v0

    if-nez v0, :not_down

    # ACTION_DOWN
    invoke-virtual {p1}, Landroid/view/View;->getTranslationX()F
    move-result v1
    iput v1, p0, Lcom/bossalien/racer01/ModMenu;->startX:F

    invoke-virtual {p1}, Landroid/view/View;->getTranslationY()F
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

    const/4 v0, 0x1
    return v0

    :not_down
    const/4 v1, 0x2
    if-ne v0, v1, :not_move

    # ACTION_MOVE
    invoke-virtual {p2}, Landroid/view/MotionEvent;->getRawX()F
    move-result v1
    iget v2, p0, Lcom/bossalien/racer01/ModMenu;->downRawX:F
    sub-float v1, v1, v2

    invoke-virtual {p2}, Landroid/view/MotionEvent;->getRawY()F
    move-result v2
    iget v3, p0, Lcom/bossalien/racer01/ModMenu;->downRawY:F
    sub-float v2, v2, v3

    iget-boolean v3, p0, Lcom/bossalien/racer01/ModMenu;->dragging:Z
    if-nez v3, :do_drag

    invoke-static {v1}, Ljava/lang/Math;->abs(F)F
    move-result v3

    invoke-static {v2}, Ljava/lang/Math;->abs(F)F
    move-result v4

    iget v5, p0, Lcom/bossalien/racer01/ModMenu;->density:F
    const/high16 v6, 0x40800000
    mul-float v5, v5, v6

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
    add-float v3, v3, v1

    iget v4, p0, Lcom/bossalien/racer01/ModMenu;->startY:F
    add-float v4, v4, v2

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
    cmpl-float v9, v3, v8
    if-ltz v9, :x_pos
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

    cmpl-float v9, v4, v8
    if-ltz v9, :y_pos
    const/4 v4, 0x0
    :y_pos
    cmpl-float v9, v4, v7
    if-lez v9, :y_done
    move v4, v7
    :y_done

    :skip_clamp
    invoke-virtual {p1, v3}, Landroid/view/View;->setTranslationX(F)V
    invoke-virtual {p1, v4}, Landroid/view/View;->setTranslationY(F)V

    const/4 v0, 0x1
    return v0

    :not_move
    const/4 v1, 0x1
    if-ne v0, v1, :not_up

    # ACTION_UP
    iget-boolean v1, p0, Lcom/bossalien/racer01/ModMenu;->dragging:Z
    if-nez v1, :no_click

    invoke-virtual {p1}, Landroid/view/View;->performClick()Z
    move-result v1

    :no_click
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
