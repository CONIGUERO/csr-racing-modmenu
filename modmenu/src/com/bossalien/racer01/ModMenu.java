package com.bossalien.racer01;

import android.R;
import android.app.Activity;
import android.app.AlertDialog;
import android.content.Context;
import android.content.DialogInterface;
import android.content.res.Resources;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.Typeface;
import android.graphics.drawable.BitmapDrawable;
import android.graphics.drawable.Drawable;
import android.graphics.drawable.GradientDrawable;
import android.graphics.drawable.LayerDrawable;
import android.graphics.drawable.NinePatchDrawable;
import android.graphics.drawable.StateListDrawable;
import android.os.Looper;
import android.text.TextUtils;
import android.util.DisplayMetrics;
import android.util.Log;
import android.view.Gravity;
import android.view.MotionEvent;
import android.view.View;
import android.view.ViewConfiguration;
import android.view.ViewGroup;
import android.widget.Button;
import android.widget.CheckBox;
import android.widget.FrameLayout;
import android.widget.ImageView;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;
import android.widget.Toast;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileOutputStream;
import java.io.FileReader;
import java.io.InputStream;

public class ModMenu implements View.OnClickListener, View.OnTouchListener, Runnable {
    private static final String TAG = "CSRModMenu";
    private static final String CFG_NAME = "modmenu.cfg";
    private static final int FLAG_COUNT = 4;
    private static final int VALID_MASK = 0x59;

    private static final int COLOR_TEXT_LIGHT = -854536;
    private static final int COLOR_TEXT_SUBTLE = -3682088;
    private static final int COLOR_TEXT_ON_BLUE = -16047568;
    private static final int COLOR_TEXT_HIGHLIGHT = -7346433;
    private static final int COLOR_TEXT_CARS_COUNT = -10495745;

    private static String[] KEYS = {"fuel", "nitrous", "autoshift", "dailybattle"};
    private static String[] LABELS = {
            "Infinite Fuel",
            "Unlimited Super Nitrous",
            "Auto Perfect Shift + Start",
            "Fix Daily Battle"
    };
    private static int[] IDS = {0, 3, 4, 6};
    private static String[] ICON_NAMES = {"icon_fuel", "icon_nitrous", "icon_shift", "icon_daily"};
    private static String[] UPG_ICON_NAMES = {
            "upg_0", "upg_1", "upg_2", "upg_3", "upg_4", "upg_5", "upg_6"
    };
    private static String[] LANGUAGE_CODES = {
            "", "en_US", "de_DE", "es_ES", "fr_FR", "it_IT",
            "ja_JP", "ko_KR", "pt_BR", "ru_RU", "zh_CN"
    };
    private static String[] LANGUAGE_LABELS = {
            "System default", "English", "German", "Spanish", "French", "Italian",
            "Japanese", "Korean", "Portuguese (Brazil)", "Russian", "Chinese"
    };

    private static String sLanguageCode = "";
    private static boolean sLanguageLoaded = false;
    private static boolean sAttached = false;
    private static boolean sNativeLoaded = false;
    private static Activity sActivity;
    private static ModMenu sInstance;

    private Activity activity;
    private float density;
    private Button floatingButton;
    private LinearLayout panel;
    private LinearLayout panelHeader;
    private TextView statusView;
    private CheckBox[] cbs;
    private TextView btnCloseX;
    private Button btnResources;
    private Button btnInstantProgress;
    private Button btnLanguage;
    private boolean panelVisible;
    private float downRawX;
    private float downRawY;
    private float startX;
    private float startY;
    private boolean dragging;
    private float dragMaxX;
    private float dragMaxY;
    private boolean dragClampValid;
    private int touchSlop;
    private LinearLayout resourcePanel;
    private LinearLayout resourceHeader;
    private TextView resourceStatusView;
    private LinearLayout resourceControls;
    private ScrollView resourceScroll;
    private LinearLayout resourceContent;
    private Button btnResCars;
    private Button btnResUpgrades;
    private Button btnResBack;
    private Button btnResClose;
    private boolean resourceVisible;
    private int resourceTab;
    private int carPage;

    static {
        try {
            System.loadLibrary("modmenu");
            sNativeLoaded = true;
        } catch (Throwable t) {
            sNativeLoaded = false;
            Log.w(TAG, "libmodmenu load failed (config fallback only)", t);
        }
    }

    private ModMenu() {
    }

    public static void attach(Activity activity) {
        if (activity == null || sAttached) {
            return;
        }
        sAttached = true;
        sActivity = activity;
        callNativeInit();
        try {
            ModMenu instance = new ModMenu();
            sInstance = instance;
            instance.start(activity);
        } catch (Throwable t) {
            sAttached = false;
            Log.e(TAG, "attach failed", t);
        }
    }

    private void start(Activity activity) {
        this.activity = activity;
        if (Looper.myLooper() != Looper.getMainLooper()) {
            activity.runOnUiThread(this);
        } else {
            buildUiSafe();
        }
    }

    @Override
    public void run() {
        buildUiSafe();
    }

    private void buildUiSafe() {
        try {
            buildUi();
        } catch (Throwable t) {
            Log.e(TAG, "buildUi failed", t);
        }
    }

    private static void callNativeInit() {
        try {
            nativeInit();
        } catch (Throwable t) {
            Log.w(TAG, "nativeInit failed", t);
        }
    }

    private static void callNativeSetFlag(int flag, int value) {
        try {
            nativeSetFlag(flag, value);
        } catch (Throwable t) {
            Log.w(TAG, "nativeSetFlag failed", t);
        }
    }

    private static int callNativeGetFlag(int flag) {
        try {
            return nativeGetFlag(flag);
        } catch (Throwable t) {
            return 0;
        }
    }

    private static int callNativeGetCarCount() {
        try {
            return nativeGetCarCount();
        } catch (Throwable t) {
            return 0;
        }
    }

    private static String callNativeGetCarName(int index) {
        try {
            return nativeGetCarName(index);
        } catch (Throwable t) {
            return null;
        }
    }

    private static int callNativeIsCarOwned(int index) {
        try {
            return nativeIsCarOwned(index);
        } catch (Throwable t) {
            return 0;
        }
    }

    private static void callNativeGiveCar(int index) {
        try {
            nativeGiveCar(index);
        } catch (Throwable t) {
            // Native unavailable; ignore.
        }
    }

    private static void callNativeRevokeCar(int index) {
        try {
            nativeRevokeCar(index);
        } catch (Throwable t) {
            // Native unavailable; ignore.
        }
    }

    private static void callNativeGiveAllCars() {
        try {
            nativeGiveAllCars();
        } catch (Throwable t) {
            // Native unavailable; ignore.
        }
    }

    private static void callNativeRevokeAllCars() {
        try {
            nativeRevokeAllCars();
        } catch (Throwable t) {
            // Native unavailable; ignore.
        }
    }

    private static int callNativeGetUpgradeCount() {
        try {
            return nativeGetUpgradeCount();
        } catch (Throwable t) {
            return 0;
        }
    }

    private static String callNativeGetUpgradeName(int index) {
        try {
            return nativeGetUpgradeName(index);
        } catch (Throwable t) {
            return null;
        }
    }

    private static int callNativeGetUpgradeLevel(int index) {
        try {
            return nativeGetUpgradeLevel(index);
        } catch (Throwable t) {
            return 0;
        }
    }

    private static void callNativeSetUpgradeLevel(int index, int level) {
        try {
            nativeSetUpgradeLevel(index, level);
        } catch (Throwable t) {
            // Native unavailable; ignore.
        }
    }

    private static void callNativeGiveAllUpgrades() {
        try {
            nativeGiveAllUpgrades();
        } catch (Throwable t) {
            // Native unavailable; ignore.
        }
    }

    private static void callNativeRevokeAllUpgrades() {
        try {
            nativeRevokeAllUpgrades();
        } catch (Throwable t) {
            // Native unavailable; ignore.
        }
    }

    private static void callNativeGiveAllCarsUpgrades() {
        try {
            nativeGiveAllCarsUpgrades();
        } catch (Throwable t) {
            // Native unavailable; ignore.
        }
    }

    private static void callNativeRevokeAllCarsUpgrades() {
        try {
            nativeRevokeAllCarsUpgrades();
        } catch (Throwable t) {
            // Native unavailable; ignore.
        }
    }

    private static String callNativeGetSelectedCarName() {
        try {
            return nativeGetSelectedCarName();
        } catch (Throwable t) {
            return null;
        }
    }

    private static int callNativeInstantProgress() {
        try {
            return nativeInstantProgress();
        } catch (Throwable t) {
            return -10;
        }
    }

    public static String getLanguageOverride(Context context) {
        if (!sLanguageLoaded) {
            sLanguageLoaded = true;
            sLanguageCode = "";
            if (context != null) {
                try {
                    File filesDir = context.getFilesDir();
                    if (filesDir != null) {
                        File cfgFile = new File(filesDir, CFG_NAME);
                        if (cfgFile.exists()) {
                            BufferedReader reader = new BufferedReader(new FileReader(cfgFile));
                            while (true) {
                                String line = reader.readLine();
                                if (line == null) {
                                    break;
                                }
                                if (line.startsWith("language=")) {
                                    sLanguageCode = line.substring(9).trim();
                                    break;
                                }
                            }
                            reader.close();
                        }
                    }
                } catch (Throwable t) {
                    // Config unavailable; fall back to system default.
                }
            }
        }
        String code = sLanguageCode;
        if (code == null || code.length() <= 0) {
            return null;
        }
        return code;
    }

    private static int getLanguageIndex() {
        String code = sLanguageCode;
        if (code == null) {
            return 0;
        }
        for (int i = 0; i < LANGUAGE_CODES.length; i++) {
            if (code.equals(LANGUAGE_CODES[i])) {
                return i;
            }
        }
        return 0;
    }

    public static void setLanguageByIndex(int index) {
        if (index < 0 || index >= LANGUAGE_CODES.length) {
            return;
        }
        sLanguageCode = LANGUAGE_CODES[index];
        sLanguageLoaded = true;
        ModMenu instance = sInstance;
        if (instance != null) {
            instance.saveConfig();
        }
        Activity activity = sActivity;
        if (activity != null) {
            Toast.makeText(activity,
                    "Language: " + LANGUAGE_LABELS[index] + "\nRestart the app to apply.",
                    Toast.LENGTH_LONG).show();
        }
    }

    private void showLanguageDialog() {
        Activity activity = this.activity;
        if (activity == null) {
            return;
        }
        getLanguageOverride(activity);
        AlertDialog.Builder builder = new AlertDialog.Builder(activity);
        builder.setTitle("SET LANGUAGE");
        builder.setSingleChoiceItems(LANGUAGE_LABELS, getLanguageIndex(), new LangListener());
        builder.setNegativeButton("CLOSE", null);
        builder.show();
    }

    private int dp(int value) {
        return (int) (value * density + 0.5f);
    }

    private Bitmap loadAssetBitmap(String name) {
        Activity activity = this.activity;
        if (activity == null) {
            return null;
        }
        try {
            InputStream input = activity.getAssets().open("modmenu/" + name + ".png");
            Bitmap bitmap = BitmapFactory.decodeStream(input);
            input.close();
            return bitmap;
        } catch (Throwable t) {
            return null;
        }
    }

    private BitmapDrawable makeAssetDrawable(String name) {
        Bitmap bitmap = loadAssetBitmap(name);
        if (bitmap == null) {
            return null;
        }
        Activity activity = this.activity;
        if (activity == null) {
            return null;
        }
        BitmapDrawable drawable = new BitmapDrawable(activity.getResources(), bitmap);
        drawable.setGravity(Gravity.FILL);
        drawable.setFilterBitmap(true);
        drawable.setAntiAlias(true);
        return drawable;
    }

    private ImageView makeAssetIcon(String name, int sizeDp) {
        ImageView imageView = new ImageView(this.activity);
        Bitmap bitmap = loadAssetBitmap(name);
        if (bitmap != null) {
            imageView.setImageBitmap(bitmap);
        }
        imageView.setScaleType(ImageView.ScaleType.FIT_CENTER);
        imageView.setClickable(false);
        imageView.setFocusable(false);
        int size = dp(sizeDp);
        LinearLayout.LayoutParams params = new LinearLayout.LayoutParams(size, size);
        params.gravity = Gravity.CENTER_VERTICAL;
        params.setMargins(0, 0, dp(8), 0);
        imageView.setLayoutParams(params);
        return imageView;
    }

    private void setButtonIcon(Button button, String name) {
        setButtonIcon(button, name, 20, 8);
    }

    private void setButtonIcon(Button button, String name, int sizeDp, int paddingDp) {
        Bitmap bitmap = loadAssetBitmap(name);
        if (bitmap == null) {
            return;
        }
        int size = dp(sizeDp);
        Bitmap scaled = Bitmap.createScaledBitmap(bitmap, size, size, true);
        BitmapDrawable drawable = new BitmapDrawable(this.activity.getResources(), scaled);
        button.setCompoundDrawablesWithIntrinsicBounds(drawable, null, null, null);
        button.setCompoundDrawablePadding(dp(paddingDp));
    }

    private void applyGameTypeface(TextView textView) {
        textView.setTypeface(Typeface.create("sans-serif-condensed", 1));
    }

    private GradientDrawable makeBlackNormalGradient() {
        GradientDrawable drawable = new GradientDrawable();
        drawable.setColors(new int[]{-6513508, -9803158, -16777216, -15987700, -14145496});
        drawable.setOrientation(GradientDrawable.Orientation.TOP_BOTTOM);
        drawable.setCornerRadius(dp(10));
        drawable.setStroke(dp(1), -16777216);
        return drawable;
    }

    private GradientDrawable makeBlackPressedGradient() {
        GradientDrawable drawable = new GradientDrawable();
        drawable.setColor(-16777216);
        drawable.setCornerRadius(dp(10));
        drawable.setStroke(dp(1), -9539986);
        return drawable;
    }

    private GradientDrawable makeBlueNormalGradient() {
        GradientDrawable drawable = new GradientDrawable();
        drawable.setColors(new int[]{-4918017, -8399625, -12475172, -12608312, -11555120});
        drawable.setOrientation(GradientDrawable.Orientation.TOP_BOTTOM);
        drawable.setCornerRadius(dp(10));
        drawable.setStroke(dp(1), -7345409);
        return drawable;
    }

    private GradientDrawable makeBluePressedGradient() {
        GradientDrawable drawable = new GradientDrawable();
        drawable.setColor(-10307626);
        drawable.setCornerRadius(dp(10));
        drawable.setStroke(dp(1), -11494975);
        return drawable;
    }

    private static byte[] getButtonChunk(int index) {
        switch (index) {
            case 0:
                return new byte[]{
                        1, 2, 2, 9, 32, 0, 0, 0, 40, 0, 0, 0, 12, 0, 0, 0, 12, 0, 0, 0, 8, 0, 0, 0,
                        8, 0, 0, 0, 48, 0, 0, 0, 16, 0, 0, 0, 20, 0, 0, 0, 8, 0, 0, 0, 58, 0, 0, 0,
                        1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
                        1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0
                };
            case 1:
                return new byte[]{
                        1, 2, 2, 9, 32, 0, 0, 0, 40, 0, 0, 0, 12, 0, 0, 0, 12, 0, 0, 0, 8, 0, 0, 0,
                        8, 0, 0, 0, 48, 0, 0, 0, 16, 0, 0, 0, 20, 0, 0, 0, 8, 0, 0, 0, 58, 0, 0, 0,
                        1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, -1, 1, 0, 0, 0,
                        1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0
                };
            case 2:
                return new byte[]{
                        1, 2, 2, 9, 32, 0, 0, 0, 40, 0, 0, 0, 12, 0, 0, 0, 12, 0, 0, 0, 8, 0, 0, 0,
                        8, 0, 0, 0, 48, 0, 0, 0, 22, 0, 0, 0, 26, 0, 0, 0, 10, 0, 0, 0, 70, 0, 0, 0,
                        1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
                        1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0
                };
            case 3:
                return new byte[]{
                        1, 2, 2, 9, 32, 0, 0, 0, 40, 0, 0, 0, 12, 0, 0, 0, 12, 0, 0, 0, 8, 0, 0, 0,
                        8, 0, 0, 0, 48, 0, 0, 0, 22, 0, 0, 0, 26, 0, 0, 0, 13, 0, 0, 0, 67, 0, 0, 0,
                        1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, -42, -73, 98, -1, 1, 0, 0, 0,
                        1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0
                };
            default:
                return null;
        }
    }

    private Drawable makeNinePatchDrawable(String name, byte[] chunk) {
        Bitmap bitmap = loadAssetBitmap(name);
        if (bitmap == null || chunk == null) {
            return null;
        }
        Activity activity = this.activity;
        if (activity == null) {
            return null;
        }
        Resources resources = activity.getResources();
        bitmap.setDensity(resources.getDisplayMetrics().densityDpi);
        return new NinePatchDrawable(resources, bitmap, chunk, null, null);
    }

    private Drawable makeBlackNormalDrawable() {
        Drawable drawable = makeNinePatchDrawable("btn_black_normal", getButtonChunk(0));
        return drawable != null ? drawable : makeBlackNormalGradient();
    }

    private Drawable makeBlackPressedDrawable() {
        Drawable drawable = makeNinePatchDrawable("btn_black_pressed", getButtonChunk(1));
        return drawable != null ? drawable : makeBlackPressedGradient();
    }

    private Drawable makeBlueNormalDrawable() {
        Drawable drawable = makeNinePatchDrawable("btn_blue_normal", getButtonChunk(2));
        return drawable != null ? drawable : makeBlueNormalGradient();
    }

    private Drawable makeBluePressedDrawable() {
        Drawable drawable = makeNinePatchDrawable("btn_blue_pressed", getButtonChunk(3));
        return drawable != null ? drawable : makeBluePressedGradient();
    }

    private StateListDrawable makeBlackButtonBg() {
        StateListDrawable drawable = new StateListDrawable();
        drawable.addState(new int[]{R.attr.state_pressed}, makeBlackPressedDrawable());
        drawable.addState(new int[0], makeBlackNormalDrawable());
        return drawable;
    }

    private StateListDrawable makeBlueButtonBg() {
        StateListDrawable drawable = new StateListDrawable();
        drawable.addState(new int[]{R.attr.state_pressed}, makeBluePressedDrawable());
        drawable.addState(new int[0], makeBlueNormalDrawable());
        return drawable;
    }

    private Drawable makePanelBg() {
        GradientDrawable drawable = new GradientDrawable();
        drawable.setColors(new int[]{-15197409, -16184820, -16777216});
        drawable.setOrientation(GradientDrawable.Orientation.TOP_BOTTOM);
        drawable.setCornerRadius(dp(14));
        drawable.setStroke(dp(2), -7366237);
        return drawable;
    }

    private Drawable makeSteelBg() {
        return makeBlackButtonBg();
    }

    private GradientDrawable makeRoundBgR(int fillColor, int strokeColor, int radiusDp) {
        GradientDrawable drawable = new GradientDrawable();
        drawable.setColor(fillColor);
        drawable.setCornerRadius(dp(radiusDp));
        drawable.setStroke(dp(1), strokeColor);
        return drawable;
    }

    private GradientDrawable makeGradientBg(int topColor, int bottomColor, int strokeColor, int radiusDp) {
        return makeGradientBg(topColor, bottomColor, strokeColor, radiusDp, 2);
    }

    private GradientDrawable makeGradientBg(int topColor, int bottomColor, int strokeColor, int radiusDp, int strokeWidthDp) {
        GradientDrawable drawable = new GradientDrawable();
        drawable.setColors(new int[]{topColor, bottomColor});
        drawable.setOrientation(GradientDrawable.Orientation.TOP_BOTTOM);
        drawable.setCornerRadius(dp(radiusDp));
        drawable.setStroke(dp(strokeWidthDp), strokeColor);
        return drawable;
    }

    private StateListDrawable makeToggleDrawable() {
        BitmapDrawable onDrawable = makeAssetDrawable("toggle_on");
        if (onDrawable == null) {
            return makeToggleDrawableLegacy();
        }
        BitmapDrawable offDrawable = makeAssetDrawable("toggle_off");
        if (offDrawable == null) {
            return makeToggleDrawableLegacy();
        }
        StateListDrawable drawable = new StateListDrawable();
        drawable.addState(new int[]{R.attr.state_checked}, onDrawable);
        drawable.addState(new int[0], offDrawable);
        return drawable;
    }

    private StateListDrawable makeToggleDrawableLegacy() {
        StateListDrawable drawable = new StateListDrawable();

        Drawable offTrack = makeBlackNormalDrawable();
        GradientDrawable offThumb = new GradientDrawable();
        offThumb.setShape(1);
        offThumb.setColor(-7498081);
        LayerDrawable offLayer = new LayerDrawable(new Drawable[]{offTrack, offThumb});
        offLayer.setLayerInset(1, dp(3), dp(3), dp(23), dp(3));

        Drawable onTrack = makeBlueNormalDrawable();
        GradientDrawable onThumb = new GradientDrawable();
        onThumb.setShape(1);
        onThumb.setColor(COLOR_TEXT_LIGHT);
        LayerDrawable onLayer = new LayerDrawable(new Drawable[]{onTrack, onThumb});
        onLayer.setLayerInset(1, dp(23), dp(3), dp(3), dp(3));

        drawable.addState(new int[]{R.attr.state_checked}, onLayer);
        drawable.addState(new int[0], offLayer);
        return drawable;
    }

    private Button makeTabButton(String text) {
        Button button = new Button(this.activity);
        button.setText(text);
        button.setTextColor(COLOR_TEXT_LIGHT);
        button.setTextSize(11.5f);
        applyGameTypeface(button);
        button.setAllCaps(false);
        button.setGravity(Gravity.CENTER);
        button.setPadding(dp(8), dp(1), dp(8), dp(1));
        button.setMinimumWidth(0);
        button.setMinimumHeight(dp(26));
        button.setBackground(makeSteelBg());
        button.setClickable(true);
        return button;
    }

    private void stylePrimaryButton(Button button) {
        button.setBackground(makeBlueButtonBg());
        button.setTextColor(COLOR_TEXT_ON_BLUE);
        applyGameTypeface(button);
    }

    private void styleTabButton(Button button, boolean active) {
        if (active) {
            button.setBackground(makeBlueButtonBg());
            button.setTextColor(COLOR_TEXT_ON_BLUE);
            applyGameTypeface(button);
            button.setElevation(dp(2));
            return;
        }
        button.setBackground(makeBlackButtonBg());
        button.setTextColor(COLOR_TEXT_LIGHT);
        applyGameTypeface(button);
        button.setElevation(0);
    }

    private Button makeButton(String text) {
        Button button = new Button(this.activity);
        button.setText(text);
        button.setTextColor(COLOR_TEXT_LIGHT);
        button.setTextSize(14.0f);
        applyGameTypeface(button);
        button.setAllCaps(false);
        button.setGravity(Gravity.CENTER);
        button.setPadding(dp(10), dp(2), dp(10), dp(2));
        button.setBackground(makeSteelBg());
        button.setMinimumHeight(dp(31));
        button.setClickable(true);
        button.setElevation(dp(2));
        return button;
    }

    private Button makeSmallButton(String text) {
        Button button = makeButton(text);
        button.setTextSize(11.0f);
        button.setPadding(dp(8), dp(2), dp(8), dp(2));
        button.setMinimumWidth(dp(34));
        button.setMinimumHeight(dp(24));
        return button;
    }

    private Button makeCompactButton(String text, float textSize, int paddingHorizontalDp) {
        Button button = makeSmallButton(text);
        button.setTextSize(textSize);
        button.setPadding(dp(paddingHorizontalDp), 0, dp(paddingHorizontalDp), 0);
        button.setMinimumWidth(0);
        button.setMinimumHeight(0);
        return button;
    }

    private Button makeCompactToolbarButton(String text) {
        return makeCompactButton(text, 10.5f, 6);
    }

    private void addCompactWeightedView(LinearLayout parent, View view, float weight,
            int leftMarginDp, int rightMarginDp) {
        LinearLayout.LayoutParams params = new LinearLayout.LayoutParams(0, dp(24), weight);
        params.setMargins(dp(leftMarginDp), 0, dp(rightMarginDp), 0);
        parent.addView(view, params);
    }

    private void addCompactFixedView(LinearLayout parent, View view, int widthDp,
            int leftMarginDp, int rightMarginDp) {
        LinearLayout.LayoutParams params = new LinearLayout.LayoutParams(dp(widthDp), dp(24));
        params.setMargins(dp(leftMarginDp), 0, dp(rightMarginDp), 0);
        parent.addView(view, params);
    }

    private LinearLayout.LayoutParams makeToolbarParams() {
        LinearLayout.LayoutParams params = new LinearLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT);
        params.setMargins(0, 0, 0, dp(3));
        return params;
    }

    private LinearLayout makeRow() {
        LinearLayout row = new LinearLayout(this.activity);
        row.setOrientation(LinearLayout.HORIZONTAL);
        return row;
    }

    private void addWeightedView(ViewGroup parent, View view, float weight) {
        LinearLayout.LayoutParams params = new LinearLayout.LayoutParams(0, dp(31), weight);
        int margin = dp(3);
        params.setMargins(margin, 0, margin, 0);
        parent.addView(view, params);
    }

    private void addWrapView(ViewGroup parent, View view) {
        LinearLayout.LayoutParams params = new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.WRAP_CONTENT, dp(31));
        int margin = dp(3);
        params.setMargins(margin, 0, margin, 0);
        parent.addView(view, params);
    }

    private void setActionButtonHeight(View view) {
        ViewGroup.LayoutParams params = view.getLayoutParams();
        params.height = dp(31);
        view.setLayoutParams(params);
    }

    private void setButtonWidthDp(View view, int widthDp) {
        ViewGroup.LayoutParams params = view.getLayoutParams();
        params.width = dp(widthDp);
        view.setLayoutParams(params);
    }

    private void addFullWidthView(ViewGroup parent, View view) {
        LinearLayout.LayoutParams params = new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT, LinearLayout.LayoutParams.WRAP_CONTENT);
        int horizontal = dp(2);
        int vertical = dp(1);
        params.setMargins(horizontal, vertical, horizontal, vertical);
        parent.addView(view, params);
    }

    private void createFloatingButton() {
        Button button = makeButton("MOD");
        this.floatingButton = button;
        button.setBackground(makeSteelBg());
        button.setTextColor(COLOR_TEXT_LIGHT);
        button.setTextSize(16.0f);
        applyGameTypeface(button);
        button.setLetterSpacing(0.05f);
        button.setPadding(dp(12), dp(8), dp(12), dp(8));
        button.setMinimumWidth(dp(64));
        button.setMinimumHeight(dp(50));
        button.setElevation(dp(6));
        button.setClickable(true);
        button.setOnClickListener(this);
        button.setOnTouchListener(this);
    }

    private void createPanel() {
        LinearLayout panel = new LinearLayout(this.activity);
        panel.setOrientation(LinearLayout.VERTICAL);
        panel.setBackground(makePanelBg());
        int padding = dp(12);
        panel.setPadding(padding, padding, padding, padding);
        panel.setVisibility(View.GONE);
        panel.setElevation(dp(8));
        this.panel = panel;

        LinearLayout header = new LinearLayout(this.activity);
        header.setOrientation(LinearLayout.HORIZONTAL);
        header.setGravity(Gravity.CENTER_VERTICAL);
        Drawable headerBg = makeAssetDrawable("header_bar");
        if (headerBg != null) {
            header.setBackground(headerBg);
            int paddingH = dp(6);
            int paddingV = dp(4);
            header.setPadding(paddingH, paddingV, paddingH, paddingV);
        }
        this.panelHeader = header;
        header.setClickable(true);
        header.setOnTouchListener(this);

        ImageView logo = new ImageView(this.activity);
        Bitmap logoBitmap = loadAssetBitmap("logo_csr");
        if (logoBitmap != null) {
            logo.setImageBitmap(logoBitmap);
        }
        logo.setScaleType(ImageView.ScaleType.FIT_CENTER);
        logo.setClickable(false);
        LinearLayout.LayoutParams logoParams = new LinearLayout.LayoutParams(dp(64), dp(24));
        logoParams.setMargins(0, 0, dp(8), 0);
        header.addView(logo, logoParams);

        LinearLayout titleColumn = new LinearLayout(this.activity);
        titleColumn.setOrientation(LinearLayout.VERTICAL);
        header.addView(titleColumn, new LinearLayout.LayoutParams(0, ViewGroup.LayoutParams.WRAP_CONTENT, 1.0f));

        TextView titleView = new TextView(this.activity);
        titleView.setText("MOD MENU");
        titleView.setTextSize(18.0f);
        titleView.setTextColor(COLOR_TEXT_LIGHT);
        applyGameTypeface(titleView);
        titleView.setLetterSpacing(0.06f);
        titleColumn.addView(titleView);

        TextView statusView = new TextView(this.activity);
        statusView.setText("native=...  flags=0x0");
        statusView.setTextSize(10.0f);
        applyGameTypeface(statusView);
        statusView.setTextColor(COLOR_TEXT_SUBTLE);
        statusView.setBackground(makeSteelBg());
        statusView.setPadding(dp(8), dp(2), dp(8), dp(2));
        LinearLayout.LayoutParams statusParams = new LinearLayout.LayoutParams(
                ViewGroup.LayoutParams.WRAP_CONTENT, ViewGroup.LayoutParams.WRAP_CONTENT);
        statusParams.setMargins(0, dp(4), 0, 0);
        titleColumn.addView(statusView, statusParams);
        this.statusView = statusView;

        TextView closeButton = new TextView(this.activity);
        closeButton.setText("×");
        closeButton.setTextSize(20.0f);
        closeButton.setTextColor(COLOR_TEXT_LIGHT);
        closeButton.setGravity(Gravity.CENTER);
        applyGameTypeface(closeButton);
        Drawable closeBg = makeAssetDrawable("close_x");
        if (closeBg != null) {
            closeButton.setBackground(closeBg);
            closeButton.setText("");
        } else {
            closeButton.setBackground(makeRoundBgR(-7464165, -7366237, 11));
        }
        int closeSize = dp(34);
        header.addView(closeButton, new LinearLayout.LayoutParams(closeSize, closeSize));
        closeButton.setClickable(true);
        closeButton.setOnClickListener(this);
        this.btnCloseX = closeButton;

        LinearLayout.LayoutParams headerParams = new LinearLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT);
        headerParams.setMargins(0, 0, 0, dp(8));
        panel.addView(header, headerParams);

        CheckBox[] checkBoxes = new CheckBox[FLAG_COUNT];
        this.cbs = checkBoxes;
        int configMask = readConfigMask();
        if (sNativeLoaded) {
            for (int i = 0; i < FLAG_COUNT; i++) {
                int flagId = IDS[i];
                if (((1 << flagId) & configMask) != 0) {
                    callNativeSetFlag(flagId, 1);
                }
            }
        }
        for (int i = 0; i < FLAG_COUNT; i++) {
            CheckBox checkBox = new CheckBox(this.activity);
            checkBox.setText("");
            checkBox.setButtonDrawable(null);
            checkBox.setBackground(makeToggleDrawable());
            checkBox.setOnClickListener(this);
            boolean checked = sNativeLoaded
                    ? callNativeGetFlag(IDS[i]) != 0
                    : ((1 << IDS[i]) & configMask) != 0;
            checkBox.setChecked(checked);

            TextView labelView = new TextView(this.activity);
            labelView.setText(LABELS[i]);
            labelView.setTextColor(COLOR_TEXT_LIGHT);
            labelView.setTextSize(14.0f);
            applyGameTypeface(labelView);

            LinearLayout row = new LinearLayout(this.activity);
            row.setOrientation(LinearLayout.HORIZONTAL);
            row.setGravity(Gravity.CENTER_VERTICAL);
            row.setBackground(makeBlackButtonBg());
            row.setPadding(dp(10), dp(2), dp(10), dp(2));
            row.setClickable(true);
            row.setOnClickListener(this);
            row.setTag(Integer.valueOf(1000 + i));
            row.addView(makeAssetIcon(ICON_NAMES[i], 26));

            LinearLayout.LayoutParams labelParams = new LinearLayout.LayoutParams(
                    0, ViewGroup.LayoutParams.WRAP_CONTENT, 1.0f);
            labelParams.gravity = Gravity.CENTER_VERTICAL;
            row.addView(labelView, labelParams);

            LinearLayout.LayoutParams checkBoxParams = new LinearLayout.LayoutParams(dp(46), dp(26));
            checkBoxParams.gravity = Gravity.CENTER_VERTICAL;
            row.addView(checkBox, checkBoxParams);
            checkBoxes[i] = checkBox;

            LinearLayout.LayoutParams rowParams = new LinearLayout.LayoutParams(
                    ViewGroup.LayoutParams.MATCH_PARENT, dp(31));
            rowParams.setMargins(0, 0, 0, dp(8));
            panel.addView(row, rowParams);
        }

        Button instantButton = makeButton("INSTANT PROGRESS");
        this.btnInstantProgress = instantButton;
        stylePrimaryButton(instantButton);
        setButtonIcon(instantButton, "icon_win");
        instantButton.setOnClickListener(this);
        addFullWidthView(panel, instantButton);
        setActionButtonHeight(instantButton);

        Button languageButton = makeButton("SET LANGUAGE");
        this.btnLanguage = languageButton;
        languageButton.setOnClickListener(this);
        stylePrimaryButton(languageButton);
        addFullWidthView(panel, languageButton);
        setActionButtonHeight(languageButton);

        LinearLayout footer = new LinearLayout(this.activity);
        footer.setOrientation(LinearLayout.HORIZONTAL);
        footer.setGravity(Gravity.CENTER_VERTICAL);

        Button resourcesButton = makeButton("RESOURCES");
        this.btnResources = resourcesButton;
        resourcesButton.setOnClickListener(this);
        stylePrimaryButton(resourcesButton);
        addWeightedView(footer, resourcesButton, 1.0f);
        setActionButtonHeight(resourcesButton);

        LinearLayout.LayoutParams footerParams = new LinearLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT);
        footerParams.setMargins(0, dp(2), 0, 0);
        panel.addView(footer, footerParams);

        updateStatus();
    }

    private int computeResourceListHeightPx() {
        Activity activity = this.activity;
        if (activity == null) {
            return dp(124);
        }
        Resources resources = activity.getResources();
        if (resources == null) {
            return dp(124);
        }
        DisplayMetrics metrics = resources.getDisplayMetrics();
        if (metrics == null) {
            return dp(124);
        }
        int available = metrics.heightPixels - dp(66) - dp(4) - dp(151);
        int rows = (available + dp(2)) / dp(28);
        if (rows < 3) {
            rows = 3;
        }
        if (rows > 7) {
            rows = 7;
        }
        if (rows < 1) {
            return 0;
        }
        int height = (rows * dp(28)) - dp(2);
        if (height < 0) {
            return 0;
        }
        return height;
    }

    private void createResourcePanel() {
        LinearLayout resourcePanel = new LinearLayout(this.activity);
        resourcePanel.setOrientation(LinearLayout.VERTICAL);
        resourcePanel.setBackground(makePanelBg());
        int panelPadding = dp(8);
        resourcePanel.setPadding(panelPadding, panelPadding, panelPadding, panelPadding);
        resourcePanel.setVisibility(View.GONE);
        resourcePanel.setElevation(dp(8));
        this.resourcePanel = resourcePanel;

        LinearLayout header = new LinearLayout(this.activity);
        header.setOrientation(LinearLayout.HORIZONTAL);
        header.setGravity(Gravity.CENTER_VERTICAL);
        header.setPadding(dp(6), dp(2), dp(6), dp(2));
        Drawable headerBg = makeAssetDrawable("header_bar");
        if (headerBg != null) {
            header.setBackground(headerBg);
        }
        this.resourceHeader = header;
        header.setClickable(true);
        header.setOnTouchListener(this);

        ImageView logo = new ImageView(this.activity);
        Bitmap logoBitmap = loadAssetBitmap("logo_csr");
        if (logoBitmap != null) {
            logo.setImageBitmap(logoBitmap);
        }
        logo.setScaleType(ImageView.ScaleType.FIT_CENTER);
        logo.setClickable(false);
        LinearLayout.LayoutParams logoParams = new LinearLayout.LayoutParams(dp(50), dp(20));
        logoParams.setMargins(0, 0, dp(8), 0);
        header.addView(logo, logoParams);

        LinearLayout titleColumn = new LinearLayout(this.activity);
        titleColumn.setOrientation(LinearLayout.VERTICAL);
        header.addView(titleColumn, new LinearLayout.LayoutParams(0, ViewGroup.LayoutParams.WRAP_CONTENT, 1.0f));

        TextView titleView = new TextView(this.activity);
        titleView.setText("RESOURCE MANAGER");
        titleView.setTextSize(14.5f);
        titleView.setTextColor(COLOR_TEXT_LIGHT);
        applyGameTypeface(titleView);
        titleView.setSingleLine(true);
        titleView.setLetterSpacing(0.05f);
        titleColumn.addView(titleView);

        TextView statusView = new TextView(this.activity);
        statusView.setText("native=...");
        statusView.setTextSize(9.0f);
        statusView.setTextColor(COLOR_TEXT_SUBTLE);
        applyGameTypeface(statusView);
        statusView.setSingleLine(true);
        statusView.setEllipsize(TextUtils.TruncateAt.END);
        LinearLayout.LayoutParams statusParams = new LinearLayout.LayoutParams(
                ViewGroup.LayoutParams.WRAP_CONTENT, ViewGroup.LayoutParams.WRAP_CONTENT);
        statusParams.setMargins(0, dp(1), 0, 0);
        titleColumn.addView(statusView, statusParams);
        this.resourceStatusView = statusView;

        LinearLayout.LayoutParams headerParams = new LinearLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT, dp(38));
        headerParams.setMargins(0, 0, 0, dp(3));
        resourcePanel.addView(header, headerParams);

        LinearLayout tabs = new LinearLayout(this.activity);
        tabs.setOrientation(LinearLayout.HORIZONTAL);
        tabs.setGravity(Gravity.CENTER_VERTICAL);

        Button carsTab = makeTabButton("CARS");
        this.btnResCars = carsTab;
        carsTab.setOnClickListener(this);
        setButtonIcon(carsTab, "icon_cars", 18, 6);
        LinearLayout.LayoutParams carsTabParams = new LinearLayout.LayoutParams(
                0, ViewGroup.LayoutParams.MATCH_PARENT, 1.0f);
        carsTabParams.setMargins(0, 0, dp(2), 0);
        tabs.addView(carsTab, carsTabParams);

        Button upgradesTab = makeTabButton("UPGRADES");
        this.btnResUpgrades = upgradesTab;
        upgradesTab.setOnClickListener(this);
        setButtonIcon(upgradesTab, "icon_upgrades", 18, 6);
        LinearLayout.LayoutParams upgradesTabParams = new LinearLayout.LayoutParams(
                0, ViewGroup.LayoutParams.MATCH_PARENT, 1.0f);
        upgradesTabParams.setMargins(dp(2), 0, 0, 0);
        tabs.addView(upgradesTab, upgradesTabParams);
        resourcePanel.addView(tabs, new LinearLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT, dp(26)));

        View divider = new View(this.activity);
        divider.setBackgroundColor(-8616047);
        resourcePanel.addView(divider, new LinearLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT, dp(1)));

        LinearLayout controls = new LinearLayout(this.activity);
        controls.setOrientation(LinearLayout.VERTICAL);
        this.resourceControls = controls;
        LinearLayout.LayoutParams controlsParams = new LinearLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT);
        controlsParams.setMargins(dp(2), dp(3), dp(2), 0);
        resourcePanel.addView(controls, controlsParams);

        LinearLayout listCard = new LinearLayout(this.activity);
        listCard.setOrientation(LinearLayout.VERTICAL);
        listCard.setBackground(makeGradientBg(-14408668, -16382458, -9800836, 10));
        listCard.setPadding(dp(5), dp(5), dp(5), dp(5));

        ScrollView scrollView = new ScrollView(this.activity);
        scrollView.setVerticalScrollBarEnabled(false);
        scrollView.setOverScrollMode(View.OVER_SCROLL_NEVER);
        this.resourceScroll = scrollView;
        listCard.addView(scrollView, new LinearLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT, computeResourceListHeightPx()));

        LinearLayout content = new LinearLayout(this.activity);
        content.setOrientation(LinearLayout.VERTICAL);
        this.resourceContent = content;
        this.resourceScroll.addView(content, new FrameLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT));

        LinearLayout.LayoutParams listCardParams = new LinearLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT);
        listCardParams.setMargins(0, 0, 0, 0);
        resourcePanel.addView(listCard, listCardParams);

        LinearLayout bottomBar = new LinearLayout(this.activity);
        bottomBar.setOrientation(LinearLayout.HORIZONTAL);
        bottomBar.setGravity(Gravity.CENTER_VERTICAL);

        Button backButton = makeCompactToolbarButton("BACK");
        this.btnResBack = backButton;
        backButton.setOnClickListener(this);
        addCompactFixedView(bottomBar, backButton, 80, 2, 2);

        bottomBar.addView(new View(this.activity), new LinearLayout.LayoutParams(0, 1, 1.0f));

        Button closeButton = makeCompactToolbarButton("CLOSE");
        this.btnResClose = closeButton;
        closeButton.setOnClickListener(this);
        addCompactFixedView(bottomBar, closeButton, 80, 2, 2);

        LinearLayout.LayoutParams bottomParams = new LinearLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT);
        bottomParams.setMargins(0, dp(3), 0, 0);
        resourcePanel.addView(bottomBar, bottomParams);
    }

    private void positionPanelsBelowButton() {
        Button button = this.floatingButton;
        if (button == null) {
            return;
        }
        int x = (int) button.getX();
        int y = (int) button.getY();
        int height = button.getHeight();
        if (height <= 0) {
            height = dp(50);
        }
        int panelY = y + height + dp(4);
        LinearLayout mainPanel = this.panel;
        if (mainPanel != null) {
            positionPanelView(mainPanel, x, panelY);
        }
        LinearLayout resourcePanel = this.resourcePanel;
        if (resourcePanel != null) {
            positionPanelView(resourcePanel, x, panelY);
        }
    }

    private void positionPanelView(View view, int x, int y) {
        if (view == null) {
            return;
        }
        Activity activity = this.activity;
        if (activity == null) {
            return;
        }
        DisplayMetrics metrics = activity.getResources().getDisplayMetrics();
        int screenWidth = metrics.widthPixels;
        int screenHeight = metrics.heightPixels;

        int width = view.getWidth();
        if (width <= 0) {
            ViewGroup.LayoutParams params = view.getLayoutParams();
            if (params != null) {
                width = params.width;
            }
            if (width <= 0) {
                width = dp(300);
            }
        }
        int height = view.getHeight();
        if (height <= 0) {
            height = view.getMeasuredHeight();
        }
        if (height <= 0 && view.getVisibility() == View.VISIBLE) {
            view.measure(View.MeasureSpec.makeMeasureSpec(width, View.MeasureSpec.EXACTLY), 0);
            height = view.getMeasuredHeight();
        }

        int maxX = screenWidth - width;
        if (maxX < 0) {
            maxX = 0;
        }
        if (x < 0) {
            x = 0;
        }
        if (x > maxX) {
            x = maxX;
        }
        if (height > 0) {
            int maxY = screenHeight - height;
            if (maxY < 0) {
                maxY = 0;
            }
            if (y < 0) {
                y = 0;
            }
            if (y > maxY) {
                y = maxY;
            }
        }
        view.setX(x);
        view.setY(y);
    }

    private void buildUi() {
        Activity activity = this.activity;
        if (activity == null) {
            return;
        }
        getLanguageOverride(activity);
        DisplayMetrics metrics = activity.getResources().getDisplayMetrics();
        this.density = metrics.density;
        int screenWidth = metrics.widthPixels;

        createFloatingButton();
        createPanel();
        createResourcePanel();

        int margin = dp(12);
        FrameLayout.LayoutParams panelParams = new FrameLayout.LayoutParams(dp(300),
                ViewGroup.LayoutParams.WRAP_CONTENT);
        panelParams.gravity = Gravity.TOP | Gravity.LEFT;
        panelParams.setMargins(0, 0, 0, 0);
        activity.addContentView(this.panel, panelParams);

        int resourceWidth = (screenWidth * 72) / 100;
        int minWidth = dp(320);
        if (resourceWidth < minWidth) {
            resourceWidth = minWidth;
        }
        int maxWidth = screenWidth - dp(24);
        if (resourceWidth > maxWidth) {
            resourceWidth = maxWidth;
        }
        FrameLayout.LayoutParams resourceParams = new FrameLayout.LayoutParams(resourceWidth,
                ViewGroup.LayoutParams.WRAP_CONTENT);
        resourceParams.gravity = Gravity.TOP | Gravity.LEFT;
        resourceParams.setMargins(0, 0, 0, 0);
        activity.addContentView(this.resourcePanel, resourceParams);

        FrameLayout.LayoutParams floatingParams = new FrameLayout.LayoutParams(
                ViewGroup.LayoutParams.WRAP_CONTENT, ViewGroup.LayoutParams.WRAP_CONTENT);
        floatingParams.gravity = Gravity.TOP | Gravity.LEFT;
        floatingParams.setMargins(margin, margin, 0, 0);
        activity.addContentView(this.floatingButton, floatingParams);
    }

    private int readConfigMask() {
        int mask = 0;
        Activity activity = this.activity;
        if (activity == null) {
            return mask;
        }
        File filesDir = activity.getFilesDir();
        if (filesDir == null) {
            return mask;
        }
        File cfgFile = new File(filesDir, CFG_NAME);
        if (!cfgFile.exists()) {
            return mask;
        }
        try {
            BufferedReader reader = new BufferedReader(new FileReader(cfgFile));
            while (true) {
                String line = reader.readLine();
                if (line == null) {
                    break;
                }
                if (line.startsWith("flags=")) {
                    mask = Integer.parseInt(line.substring(6).trim()) & VALID_MASK;
                    break;
                }
            }
            reader.close();
        } catch (Throwable t) {
            // Config unavailable; use default mask.
        }
        return mask;
    }

    private void saveConfig() {
        Activity activity = this.activity;
        if (activity == null) {
            return;
        }
        CheckBox[] checkBoxes = this.cbs;
        if (checkBoxes == null) {
            return;
        }
        try {
            StringBuilder builder = new StringBuilder();
            int mask = 0;
            for (int i = 0; i < FLAG_COUNT; i++) {
                builder.append(KEYS[i]);
                builder.append('=');
                if (checkBoxes[i].isChecked()) {
                    mask |= 1 << IDS[i];
                    builder.append("1\n");
                } else {
                    builder.append("0\n");
                }
            }
            builder.append("flags=");
            builder.append(Integer.toString(mask));
            builder.append("\n");
            builder.append("language=");
            String language = sLanguageCode;
            if (language != null) {
                builder.append(language);
            }
            builder.append("\n");
            String content = builder.toString();
            FileOutputStream output = new FileOutputStream(new File(activity.getFilesDir(), CFG_NAME));
            output.write(content.getBytes("UTF-8"));
            output.flush();
            output.close();
        } catch (Throwable t) {
            // Config write failed; ignore.
        }
    }

    private void updateStatus() {
        TextView statusView = this.statusView;
        if (statusView == null) {
            return;
        }
        CheckBox[] checkBoxes = this.cbs;
        if (checkBoxes == null) {
            return;
        }
        int mask = 0;
        for (int i = 0; i < FLAG_COUNT; i++) {
            if (checkBoxes[i].isChecked()) {
                mask |= 1 << IDS[i];
            }
        }
        StringBuilder builder = new StringBuilder();
        builder.append("native=");
        builder.append(sNativeLoaded ? "OK" : "OFF");
        builder.append("  flags=0x");
        builder.append(Integer.toHexString(mask));
        statusView.setText(builder.toString());
    }

    private void updateResourceStatus() {
        TextView statusView = this.resourceStatusView;
        if (statusView == null) {
            return;
        }
        StringBuilder builder = new StringBuilder();
        builder.append("native=");
        if (sNativeLoaded) {
            builder.append("OK");
            builder.append("  cars=");
            builder.append(callNativeGetCarCount());
            builder.append("  upgrades=");
            builder.append(callNativeGetUpgradeCount());
            builder.append("  car=");
            String carName = callNativeGetSelectedCarName();
            if (carName == null) {
                carName = "Unknown";
            }
            builder.append(carName);
        } else {
            builder.append("OFF  (resource actions disabled)");
        }
        statusView.setText(builder.toString());
    }

    private void showInstantResult(int result) {
        TextView statusView = this.statusView;
        if (statusView == null) {
            return;
        }
        String message;
        if (result == 0) {
            message = "Instant Progress: win awarded";
        } else if (result == -1) {
            message = "Instant Progress: select an event on the main map first";
        } else if (result == -4) {
            message = "Instant Progress: finish current screen/cutscene first";
        } else {
            message = "Instant Progress: event data unavailable";
        }
        statusView.setText(message);
    }

    private void togglePanel() {
        LinearLayout panel = this.panel;
        if (panel == null) {
            return;
        }
        LinearLayout resourcePanel = this.resourcePanel;
        if (this.panelVisible || this.resourceVisible) {
            panel.setVisibility(View.GONE);
            this.panelVisible = false;
            if (resourcePanel != null) {
                resourcePanel.setVisibility(View.GONE);
                this.resourceVisible = false;
            }
            return;
        }
        panel.setVisibility(View.VISIBLE);
        this.panelVisible = true;
        positionPanelsBelowButton();
        if (resourcePanel != null) {
            resourcePanel.setVisibility(View.GONE);
            this.resourceVisible = false;
        }
        updateStatus();
    }

    private void hidePanel() {
        LinearLayout panel = this.panel;
        if (panel != null) {
            panel.setVisibility(View.GONE);
        }
        this.panelVisible = false;
        LinearLayout resourcePanel = this.resourcePanel;
        if (resourcePanel != null) {
            resourcePanel.setVisibility(View.GONE);
            this.resourceVisible = false;
        }
    }

    private void showResourcePanel() {
        LinearLayout resourcePanel = this.resourcePanel;
        if (resourcePanel == null) {
            return;
        }
        LinearLayout panel = this.panel;
        if (panel != null) {
            panel.setVisibility(View.GONE);
        }
        this.panelVisible = false;
        resourcePanel.setVisibility(View.VISIBLE);
        this.resourceVisible = true;
        positionPanelsBelowButton();
        this.carPage = 0;
        updateResourceStatus();
        showCarsTab();
    }

    private void showMainPanel() {
        LinearLayout resourcePanel = this.resourcePanel;
        if (resourcePanel != null) {
            resourcePanel.setVisibility(View.GONE);
        }
        this.resourceVisible = false;
        LinearLayout panel = this.panel;
        if (panel != null) {
            panel.setVisibility(View.VISIBLE);
            this.panelVisible = true;
            positionPanelsBelowButton();
            updateStatus();
        }
    }

    private void showCarsTab() {
        this.resourceTab = 0;
        LinearLayout controls = this.resourceControls;
        if (controls == null) {
            return;
        }
        LinearLayout content = this.resourceContent;
        if (content == null) {
            return;
        }
        controls.removeAllViews();
        content.removeAllViews();
        styleTabButton(this.btnResCars, true);
        styleTabButton(this.btnResUpgrades, false);

        int carCount = callNativeGetCarCount();
        int pageCount;
        int page;
        if (carCount > 0) {
            pageCount = (carCount + 19) / 20;
            page = this.carPage;
            if (page < 0) {
                page = 0;
            }
            int lastPage = pageCount - 1;
            if (page > lastPage) {
                page = lastPage;
            }
            this.carPage = page;
        } else {
            pageCount = 0;
            page = 0;
            this.carPage = 0;
        }

        int ownedCount = 0;
        for (int i = 0; i < carCount; i++) {
            if (callNativeIsCarOwned(i) != 0) {
                ownedCount++;
            }
        }

        LinearLayout toolbar = makeRow();
        Button giveAll = makeCompactToolbarButton("GIVE ALL");
        giveAll.setTag(-101);
        giveAll.setOnClickListener(this);
        stylePrimaryButton(giveAll);
        addCompactFixedView(toolbar, giveAll, 64, 2, 2);

        Button revokeAll = makeCompactToolbarButton("REVOKE ALL");
        revokeAll.setTag(-102);
        revokeAll.setOnClickListener(this);
        addCompactFixedView(toolbar, revokeAll, 76, 2, 2);

        int pageNumber = pageCount > 0 ? page + 1 : 0;
        TextView pageLabel = new TextView(this.activity);
        pageLabel.setText("CARS " + pageNumber + "/" + pageCount + "   owned " + ownedCount);
        pageLabel.setTextColor(COLOR_TEXT_CARS_COUNT);
        pageLabel.setTextSize(9.0f);
        applyGameTypeface(pageLabel);
        pageLabel.setGravity(Gravity.CENTER);
        pageLabel.setSingleLine(true);
        pageLabel.setEllipsize(TextUtils.TruncateAt.END);
        pageLabel.setPadding(dp(4), 0, dp(4), 0);
        addCompactWeightedView(toolbar, pageLabel, 1.0f, 0, 0);

        Button prevButton = makeCompactToolbarButton("PREV");
        prevButton.setTag(-103);
        prevButton.setOnClickListener(this);
        addCompactFixedView(toolbar, prevButton, 38, 2, 2);

        Button nextButton = makeCompactToolbarButton("NEXT");
        nextButton.setTag(-104);
        nextButton.setOnClickListener(this);
        addCompactFixedView(toolbar, nextButton, 38, 2, 2);

        controls.addView(toolbar, makeToolbarParams());

        int firstCar = page * 20;
        int endCar = firstCar + 20;
        if (endCar > carCount) {
            endCar = carCount;
        }
        for (int carIndex = firstCar; carIndex < endCar; carIndex++) {
            String carName = callNativeGetCarName(carIndex);
            if (carName == null || carName.length() == 0) {
                carName = "Car " + carIndex;
            }
            String label = carIndex + ".  " + carName;
            int owned = callNativeIsCarOwned(carIndex);

            LinearLayout row = new LinearLayout(this.activity);
            row.setOrientation(LinearLayout.HORIZONTAL);
            row.setGravity(Gravity.CENTER_VERTICAL);
            int rowFillColor;
            int rowStrokeColor;
            if (owned != 0) {
                rowFillColor = -15717574;
                rowStrokeColor = -11552536;
            } else {
                rowFillColor = -15065566;
                rowStrokeColor = -11379610;
            }
            row.setBackground(makeRoundBgR(rowFillColor, rowStrokeColor, 7));
            row.setPadding(dp(8), 0, dp(8), 0);
            row.setClickable(true);
            row.setOnClickListener(this);
            row.setTag(Integer.valueOf(carIndex));
            row.addView(makeAssetIcon("icon_cars", 17));

            TextView nameView = new TextView(this.activity);
            nameView.setText(label);
            nameView.setTextColor(COLOR_TEXT_LIGHT);
            nameView.setTextSize(11.0f);
            applyGameTypeface(nameView);

            TextView statusView = new TextView(this.activity);
            String statusText;
            int statusTextColor;
            int statusFillColor;
            int statusStrokeColor;
            if (owned != 0) {
                statusText = "OWNED";
                statusTextColor = COLOR_TEXT_HIGHLIGHT;
                statusFillColor = -15717574;
                statusStrokeColor = -11552536;
            } else {
                statusText = "ADD";
                statusTextColor = COLOR_TEXT_SUBTLE;
                statusFillColor = -15065566;
                statusStrokeColor = -11379610;
            }
            statusView.setText(statusText);
            statusView.setTextColor(statusTextColor);
            statusView.setTextSize(8.5f);
            applyGameTypeface(statusView);
            statusView.setGravity(Gravity.CENTER);
            statusView.setSingleLine(true);
            statusView.setBackground(makeRoundBgR(statusFillColor, statusStrokeColor, 7));
            statusView.setPadding(dp(4), 0, dp(4), 0);

            LinearLayout.LayoutParams nameParams = new LinearLayout.LayoutParams(
                    0, ViewGroup.LayoutParams.WRAP_CONTENT, 1.0f);
            nameParams.gravity = Gravity.CENTER_VERTICAL;
            row.addView(nameView, nameParams);

            LinearLayout.LayoutParams statusParams = new LinearLayout.LayoutParams(dp(46), dp(18));
            statusParams.gravity = Gravity.CENTER_VERTICAL;
            row.addView(statusView, statusParams);

            LinearLayout.LayoutParams rowParams = new LinearLayout.LayoutParams(
                    ViewGroup.LayoutParams.MATCH_PARENT, dp(26));
            rowParams.setMargins(0, 0, 0, dp(2));
            content.addView(row, rowParams);
        }

        if (carCount > 0) {
            return;
        }
        TextView emptyView = new TextView(this.activity);
        emptyView.setText("No cars available (native unavailable?)");
        emptyView.setTextColor(COLOR_TEXT_SUBTLE);
        emptyView.setTextSize(11.0f);
        applyGameTypeface(emptyView);
        emptyView.setGravity(Gravity.CENTER);
        emptyView.setPadding(dp(6), dp(6), dp(6), dp(6));
        content.addView(emptyView);
    }

    private void showUpgradesTab() {
        this.resourceTab = 1;
        LinearLayout controls = this.resourceControls;
        if (controls == null) {
            return;
        }
        LinearLayout content = this.resourceContent;
        if (content == null) {
            return;
        }
        controls.removeAllViews();
        content.removeAllViews();
        styleTabButton(this.btnResCars, false);
        styleTabButton(this.btnResUpgrades, true);

        LinearLayout toolbar = makeRow();
        Button maxAll = makeCompactToolbarButton("MAX ALL");
        maxAll.setTag(-201);
        maxAll.setOnClickListener(this);
        stylePrimaryButton(maxAll);
        addCompactWeightedView(toolbar, maxAll, 0.82f, 2, 2);

        Button zeroAll = makeCompactToolbarButton("ZERO ALL");
        zeroAll.setTag(-202);
        zeroAll.setOnClickListener(this);
        addCompactWeightedView(toolbar, zeroAll, 0.88f, 2, 8);

        Button allCarsMax = makeCompactToolbarButton("ALL CARS MAX");
        allCarsMax.setTag(-203);
        allCarsMax.setOnClickListener(this);
        stylePrimaryButton(allCarsMax);
        addCompactWeightedView(toolbar, allCarsMax, 1.15f, 2, 2);

        Button allCarsZero = makeCompactToolbarButton("ALL CARS ZERO");
        allCarsZero.setTag(-204);
        allCarsZero.setOnClickListener(this);
        addCompactWeightedView(toolbar, allCarsZero, 1.22f, 2, 2);

        controls.addView(toolbar, makeToolbarParams());

        int upgradeCount = callNativeGetUpgradeCount();
        for (int i = 0; i < upgradeCount; i++) {
            String upgradeName = callNativeGetUpgradeName(i);
            if (upgradeName == null || upgradeName.length() == 0) {
                upgradeName = "Upgrade " + i;
            }
            int level = callNativeGetUpgradeLevel(i);

            LinearLayout row = new LinearLayout(this.activity);
            row.setOrientation(LinearLayout.HORIZONTAL);
            row.setGravity(Gravity.CENTER_VERTICAL);
            row.setBackground(makeGradientBg(-14408668, -16382458, -9800836, 7, 1));
            row.setPadding(dp(8), dp(1), dp(5), dp(1));

            String iconName = i >= UPG_ICON_NAMES.length ? "icon_upgrades" : UPG_ICON_NAMES[i];
            row.addView(makeAssetIcon(iconName, 17));

            TextView nameView = new TextView(this.activity);
            nameView.setText(upgradeName);
            nameView.setTextColor(COLOR_TEXT_LIGHT);
            nameView.setTextSize(11.0f);
            applyGameTypeface(nameView);
            nameView.setSingleLine(true);
            nameView.setEllipsize(TextUtils.TruncateAt.END);
            nameView.setGravity(Gravity.CENTER_VERTICAL);
            LinearLayout.LayoutParams nameParams = new LinearLayout.LayoutParams(
                    0, ViewGroup.LayoutParams.WRAP_CONTENT, 1.0f);
            nameParams.gravity = Gravity.CENTER_VERTICAL;
            row.addView(nameView, nameParams);

            TextView levelView = new TextView(this.activity);
            levelView.setText("LVL " + level + "/5");
            levelView.setTextColor(COLOR_TEXT_HIGHLIGHT);
            levelView.setTextSize(8.5f);
            applyGameTypeface(levelView);
            levelView.setGravity(Gravity.CENTER);
            levelView.setSingleLine(true);
            levelView.setPadding(0, 0, 0, 0);
            levelView.setBackground(makeRoundBgR(-15455174, -11552536, 7));
            LinearLayout.LayoutParams levelParams = new LinearLayout.LayoutParams(dp(50), dp(18));
            levelParams.gravity = Gravity.CENTER_VERTICAL;
            levelParams.setMargins(0, 0, dp(6), 0);
            row.addView(levelView, levelParams);

            Button maxButton = makeCompactButton("MAX", 10.0f, 4);
            maxButton.setTag(Integer.valueOf(i * 2));
            maxButton.setOnClickListener(this);
            stylePrimaryButton(maxButton);
            LinearLayout.LayoutParams maxParams = new LinearLayout.LayoutParams(dp(46), dp(21));
            maxParams.setMargins(0, 0, 0, 0);
            row.addView(maxButton, maxParams);

            Button zeroButton = makeCompactButton("0", 10.0f, 4);
            zeroButton.setTag(Integer.valueOf((i * 2) + 1));
            zeroButton.setOnClickListener(this);
            LinearLayout.LayoutParams zeroParams = new LinearLayout.LayoutParams(dp(34), dp(21));
            zeroParams.setMargins(dp(4), 0, 0, 0);
            row.addView(zeroButton, zeroParams);

            LinearLayout.LayoutParams rowParams = new LinearLayout.LayoutParams(
                    ViewGroup.LayoutParams.MATCH_PARENT, dp(26));
            rowParams.setMargins(0, 0, 0, dp(2));
            content.addView(row, rowParams);
        }

        if (upgradeCount > 0) {
            return;
        }
        TextView emptyView = new TextView(this.activity);
        emptyView.setText("No upgrades available (native unavailable?)");
        emptyView.setTextColor(COLOR_TEXT_SUBTLE);
        emptyView.setTextSize(12.0f);
        applyGameTypeface(emptyView);
        emptyView.setGravity(Gravity.CENTER);
        emptyView.setPadding(dp(8), dp(8), dp(8), dp(8));
        content.addView(emptyView);
    }

    @Override
    public void onClick(View view) {
        try {
            handleClick(view);
        } catch (Throwable t) {
            Log.e(TAG, "UI action failed", t);
        }
    }

    private void handleClick(View view) {
        if (view == null) {
            return;
        }
        if (view == this.floatingButton) {
            togglePanel();
            return;
        }
        if (view == this.btnCloseX) {
            hidePanel();
            return;
        }
        if (view == this.btnResources) {
            showResourcePanel();
            return;
        }
        if (view == this.btnInstantProgress) {
            showInstantResult(callNativeInstantProgress());
            return;
        }
        if (view == this.btnLanguage) {
            showLanguageDialog();
            return;
        }
        if (view == this.btnResCars) {
            showCarsTab();
            updateResourceStatus();
            return;
        }
        if (view == this.btnResUpgrades) {
            showUpgradesTab();
            updateResourceStatus();
            return;
        }
        if (view == this.btnResBack) {
            showMainPanel();
            return;
        }
        if (view == this.btnResClose) {
            hidePanel();
            return;
        }

        Object tag = view.getTag();
        if (tag instanceof Integer) {
            int index = ((Integer) tag).intValue() - 1000;
            if (index >= 0 && index < FLAG_COUNT && this.cbs != null) {
                CheckBox checkBox = this.cbs[index];
                boolean checked = !checkBox.isChecked();
                checkBox.setChecked(checked);
                callNativeSetFlag(IDS[index], checked ? 1 : 0);
                saveConfig();
                updateStatus();
                return;
            }
        }

        CheckBox[] checkBoxes = this.cbs;
        if (checkBoxes != null) {
            int length = checkBoxes.length;
            for (int i = 0; i < length; i++) {
                CheckBox checkBox = checkBoxes[i];
                if (view == checkBox) {
                    callNativeSetFlag(IDS[i], checkBox.isChecked() ? 1 : 0);
                    saveConfig();
                    updateStatus();
                    return;
                }
            }
        }

        Object tagObject = view.getTag();
        if (tagObject == null || !(tagObject instanceof Integer)) {
            return;
        }
        int tagValue = ((Integer) tagObject).intValue();

        if (this.resourceTab != 0) {
            if (tagValue >= 0) {
                int upgradeIndex = tagValue >> 1;
                if ((tagValue & 1) == 0) {
                    callNativeSetUpgradeLevel(upgradeIndex, 5);
                } else {
                    callNativeSetUpgradeLevel(upgradeIndex, 0);
                }
            } else if (tagValue == -201) {
                callNativeGiveAllUpgrades();
            } else if (tagValue == -202) {
                callNativeRevokeAllUpgrades();
            } else if (tagValue == -203) {
                callNativeGiveAllCarsUpgrades();
            } else if (tagValue == -204) {
                callNativeRevokeAllCarsUpgrades();
            } else {
                return;
            }
            showUpgradesTab();
            updateResourceStatus();
            return;
        }

        if (tagValue >= 0) {
            if (callNativeIsCarOwned(tagValue) == 0) {
                callNativeGiveCar(tagValue);
            } else {
                callNativeRevokeCar(tagValue);
            }
        } else if (tagValue == -101) {
            callNativeGiveAllCars();
        } else if (tagValue == -102) {
            callNativeRevokeAllCars();
        } else if (tagValue == -103) {
            if (this.carPage > 0) {
                this.carPage--;
            }
            showCarsTab();
            updateResourceStatus();
            return;
        } else if (tagValue == -104) {
            this.carPage++;
            showCarsTab();
            updateResourceStatus();
            return;
        } else {
            return;
        }
        showCarsTab();
        updateResourceStatus();
    }

    @Override
    public boolean onTouch(View view, MotionEvent event) {
        try {
            return handleTouch(view, event);
        } catch (Throwable t) {
            Log.w(TAG, "touch handling failed", t);
            return false;
        }
    }

    private int getDragWidth(View target) {
        int width = target.getWidth();
        if (width <= 0) {
            width = target.getMeasuredWidth();
        }
        if (width <= 0) {
            ViewGroup.LayoutParams params = target.getLayoutParams();
            if (params != null && params.width > 0) {
                width = params.width;
            }
        }
        if (width <= 0) {
            width = target == this.floatingButton ? dp(64) : dp(300);
        }
        return width;
    }

    private int getDragHeight(View target) {
        int height = target.getHeight();
        if (height <= 0) {
            height = target.getMeasuredHeight();
        }
        if (height <= 0) {
            ViewGroup.LayoutParams params = target.getLayoutParams();
            if (params != null && params.height > 0) {
                height = params.height;
            }
        }
        if (height <= 0) {
            height = target == this.floatingButton ? dp(50) : dp(300);
        }
        return height;
    }

    private boolean handleTouch(View view, MotionEvent event) {
        if (view == null || event == null) {
            return false;
        }
        View target;
        boolean isHeader = false;
        if (view == this.panelHeader) {
            target = this.panel;
            isHeader = true;
        } else if (view == this.resourceHeader) {
            target = this.resourcePanel;
            isHeader = true;
        } else {
            target = view;
        }
        if (target == null) {
            return false;
        }
        int action = event.getActionMasked();
        if (action == MotionEvent.ACTION_DOWN) {
            this.startX = target.getX();
            this.startY = target.getY();
            this.downRawX = event.getRawX();
            this.downRawY = event.getRawY();
            this.dragging = false;
            this.dragClampValid = false;
            Activity activity = this.activity;
            this.touchSlop = activity != null
                    ? ViewConfiguration.get(activity).getScaledTouchSlop()
                    : 8;
            if (activity != null) {
                DisplayMetrics metrics = activity.getResources().getDisplayMetrics();
                if (metrics != null) {
                    int targetWidth = getDragWidth(target);
                    int targetHeight = getDragHeight(target);
                    float maxX = metrics.widthPixels - targetWidth;
                    if (maxX < 0.0f) {
                        maxX = 0.0f;
                    }
                    float maxY = metrics.heightPixels - targetHeight;
                    if (maxY < 0.0f) {
                        maxY = 0.0f;
                    }
                    this.dragMaxX = maxX;
                    this.dragMaxY = maxY;
                    this.dragClampValid = true;
                }
            }
            return true;
        }
        if (action == MotionEvent.ACTION_MOVE) {
            float dx = event.getRawX() - this.downRawX;
            float dy = event.getRawY() - this.downRawY;
            if (!this.dragging) {
                if (Math.abs(dx) <= this.touchSlop && Math.abs(dy) <= this.touchSlop) {
                    return true;
                }
                this.dragging = true;
                if (isHeader) {
                    target.setLayerType(View.LAYER_TYPE_HARDWARE, null);
                }
            }
            float newX = this.startX + dx;
            float newY = this.startY + dy;
            if (this.dragClampValid) {
                if (newX < 0.0f) {
                    newX = 0.0f;
                }
                if (newX > this.dragMaxX) {
                    newX = this.dragMaxX;
                }
                if (newY < 0.0f) {
                    newY = 0.0f;
                }
                if (newY > this.dragMaxY) {
                    newY = this.dragMaxY;
                }
            }
            target.setX(newX);
            target.setY(newY);
            if (!isHeader) {
                positionPanelsBelowButton();
            }
            return true;
        }
        if (action == MotionEvent.ACTION_UP) {
            if (this.dragging && isHeader) {
                target.setLayerType(View.LAYER_TYPE_NONE, null);
            }
            if (!this.dragging && !isHeader) {
                view.performClick();
            }
            this.dragging = false;
            this.dragClampValid = false;
            return true;
        }
        if (action == MotionEvent.ACTION_CANCEL) {
            if (this.dragging && isHeader) {
                target.setLayerType(View.LAYER_TYPE_NONE, null);
            }
            this.dragging = false;
            this.dragClampValid = false;
            return true;
        }
        return false;
    }

    public static native void nativeInit();

    public static native void nativeSetFlag(int flag, int value);

    public static native int nativeGetFlag(int flag);

    public static native void nativeSetNumber(int index, int value);

    public static native int nativeGetCarCount();

    public static native String nativeGetCarName(int index);

    public static native int nativeIsCarOwned(int index);

    public static native void nativeGiveCar(int index);

    public static native void nativeRevokeCar(int index);

    public static native void nativeGiveAllCars();

    public static native void nativeRevokeAllCars();

    public static native int nativeGetUpgradeCount();

    public static native String nativeGetUpgradeName(int index);

    public static native int nativeGetUpgradeLevel(int index);

    public static native void nativeSetUpgradeLevel(int index, int level);

    public static native void nativeGiveAllUpgrades();

    public static native void nativeRevokeAllUpgrades();

    public static native void nativeGiveAllCarsUpgrades();

    public static native void nativeRevokeAllCarsUpgrades();

    public static native String nativeGetSelectedCarName();

    public static native int nativeInstantProgress();

    public static class LangListener implements DialogInterface.OnClickListener {
        public LangListener() {
        }

        @Override
        public void onClick(DialogInterface dialog, int which) {
            setLanguageByIndex(which);
            dialog.dismiss();
        }
    }
}
