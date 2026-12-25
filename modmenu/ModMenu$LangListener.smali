.class public Lcom/bossalien/racer01/ModMenu$LangListener;
.super Ljava/lang/Object;
.source "ModMenu.java"

.implements Landroid/content/DialogInterface$OnClickListener;

.method public constructor <init>()V
    .locals 0

    invoke-direct {p0}, Ljava/lang/Object;-><init>()V

    return-void
.end method

.method public onClick(Landroid/content/DialogInterface;I)V
    .locals 0

    invoke-static {p2}, Lcom/bossalien/racer01/ModMenu;->setLanguageByIndex(I)V

    invoke-interface {p1}, Landroid/content/DialogInterface;->dismiss()V

    return-void
.end method
