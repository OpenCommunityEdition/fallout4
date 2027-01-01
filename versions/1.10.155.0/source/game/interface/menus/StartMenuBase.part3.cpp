#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <new>

// @f4 0x140bbd510
// StartMenuBase::InitializeMovie   startmenubase.cpp:103
namespace f4m_140bbd520 {
// Main menu set-up: loads the "MainMenu" movie, reads its data version, sizes the black loading
// clip on 16:9 screens, binds every child clip and text field, then calls the movie's InitMenu.
// src: strings "MainMenu", "root1.Menu_mc", "InitMenu" in the executable

// A Scaleform value as the menu code uses it (facts only: field offsets and the managed flag).
struct ScaleformValue {
    ScaleformValue() : objectInterface(0), type(0) {}
    ScaleformValue(double v) : objectInterface(0), type(5) { data.number = v; }

    bool IsDisplayObject() const { return (type & 0x8f) == 0xa; }
    bool IsManaged() const { return (bool)((type >> 6) & 1); }

    void* objectInterface;
    uint32_t type;
    union {
        double number;
        uint32_t uintValue;
        void* object;
    } data;
    void* dataAux;
};

// Scaleform object interface calls (this = the value's object interface).
bool Value_ObjectInterface_GetMember(void* iface, void* data, const char* name, ScaleformValue* out, bool isDisplayObject);
bool Value_ObjectInterface_SetMember(void* iface, void* data, const char* name, const ScaleformValue* value, bool isDisplayObject);
bool Value_ObjectInterface_Invoke(void* iface, void* data, ScaleformValue* result, const char* name, const ScaleformValue* args, uint64_t argCount, bool isDisplayObject);
void Value_ObjectInterface_ObjectRelease(void* iface, ScaleformValue* value, void* data);

static inline bool GetMember(ScaleformValue* obj, const char* name, ScaleformValue* out)
{
    return Value_ObjectInterface_GetMember(obj->objectInterface, obj->data.object, name, out, obj->IsDisplayObject());
}

static inline bool SetMember(ScaleformValue* obj, const char* name, const ScaleformValue& value)
{
    return Value_ObjectInterface_SetMember(obj->objectInterface, obj->data.object, name, &value, obj->IsDisplayObject());
}

static inline void ReleaseValue(ScaleformValue* v)
{
    if (v->IsManaged())
        Value_ObjectInterface_ObjectRelease(v->objectInterface, v, v->data.object);
}

static inline void SetNumber(ScaleformValue* obj, const char* name, double number)
{
    ScaleformValue value(number);
    SetMember(obj, name, value);
    ReleaseValue(&value);
}

struct MenuClipArray : BSTArrayHeapAllocator, BSTArrayBase {
    void PushBack(void* clip)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, 8);
        new ((void**)data + index) void*(clip);
    }
};

extern void* DAT_1458de410;
extern uint32_t StartMenuBase_DLC_DataVersion;
extern uint32_t DAT_146541f68;
extern uint32_t DAT_146541f6c;
extern const float DAT_142d13540;
extern const float DAT_142c4caf0;
extern const double DAT_142d25fc0;
extern const double DAT_142d25fc8;
extern "C" const char DAT_142c7b714[];
extern "C" const char DAT_142d25a80[];

class MainMenu;

bool BSScaleformManager_LoadMovie(void* manager, MainMenu* menu, void** movie, const char* name, const char* root, int scaleMode, float depth);
void BSGFxObject_make_unique_ptr(void* buttonBar, void* movie, const char* root);
void StartMenuBase_SetUpPanelBackground(MainMenu* menu, void* clip);
void GameMenuBase_SetUpButtonBar(MainMenu* menu, void* buttonBar, const char* name, int count);

void BSGFxObject_make_unique_ptr_2(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_3(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_4(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_5(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_6(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_7(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_8(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_9(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_10(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_11(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_12(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_13(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_14(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_15(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_16(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_17(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_18(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_19(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_20(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_21(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_22(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_23(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_24(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_25(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_26(void** out, ScaleformValue* parent, const char* name);
void BSGFxObject_make_unique_ptr_27(void** out, ScaleformValue* parent, const char* name);

struct ButtonHintBarHolder {
    void* bar;
    uint8_t unk08[0x50];
};

class MainMenu {
public:
    virtual void Vf00();
    virtual void Vf01();
    virtual void Vf02();
    virtual void Vf03();
    virtual void Vf04();
    virtual void Vf05();
    virtual void Vf06();
    virtual void Vf07();
    virtual void Vf08();
    virtual void Vf09();
    virtual void Vf0A();
    virtual void Vf0B();
    virtual void Vf0C();
    virtual void Vf0D();
    virtual void Vf0E();
    virtual void Vf0F();
    virtual void Vf10();
    virtual void Vf11();
    virtual void Vf12();
    virtual void Vf13();
    virtual void Vf14();
    virtual void Vf15();
    virtual void Vf16();
    virtual void Vf17();
    virtual void OnMenuReady();

    void StartMenuBase_InitializeMovie();

    uint8_t unk08[0x18];
    ScaleformValue menuObj;        // 0x20
    void* uiMovie;                 // 0x40
    uint8_t unk48[0x28];
    MenuClipArray clips;           // 0x70
    ButtonHintBarHolder buttonHintBar; // 0x88
    void* mainPanel;               // 0xe0
    void* versionText;             // 0xe8
    void* mainPanelBackground;     // 0xf0
    void* loadPanelBackground;     // 0xf8
    void* loadPanelBrackets;       // 0x100
    void* saveLoadList;            // 0x108
    void* playerInfoText;          // 0x110
    void* confirmText;             // 0x118
    void* levelText;               // 0x120
    void* saveTimeText;            // 0x128
    void* locationText;            // 0x130
    void* levelMeter;              // 0x138
    void* modsLoadedText;          // 0x140
    void* settingsPanel;           // 0x148
    void* optionsList;             // 0x150
    void* dlcPanel;                // 0x158
    void* spinner;                 // 0x160
    void* colorReference;          // 0x168
    void* splashScreenText;        // 0x170
    void* controlsPanel;           // 0x178
    void* helpPanel;               // 0x180
    void* helpPanelBackground;     // 0x188
    void* gamerTag;                // 0x190
    void* gamerTagText;            // 0x198
    void* gamerIcon;               // 0x1a0
    void* bethesdaLogo;            // 0x1a8
    void* characterSelectList;     // 0x1b0
    void* remapPrompt;             // 0x1b8
    void* guideText;               // 0x1c0
    void* blackLoading;            // 0x1c8
    void* modManager;              // 0x1d0
    void* dlcImageSizer;           // 0x1d8
    void* dlcPanelBrackets;        // 0x1e0
    void* loginHolder;             // 0x1e8
    void* messageOfTheDay;         // 0x1f0
};

void MainMenu::StartMenuBase_InitializeMovie()
{
    if (!BSScaleformManager_LoadMovie(DAT_1458de410, this, &uiMovie, "MainMenu", "root1.Menu_mc", 1, 0.0f))
        return;

    ScaleformValue version;
    bool gotVersion = GetMember(&menuObj, "dataVersion", &version);
    StartMenuBase_DLC_DataVersion = gotVersion ? version.data.uintValue : StartMenuBase_DLC_DataVersion;

    float aspect = (float)DAT_146541f68 / (float)DAT_146541f6c;
    if (fabsf(DAT_142d13540 - aspect) <= DAT_142c4caf0) {
        ScaleformValue loading;
        if (GetMember(&menuObj, "BlackLoading_mc", &loading)) {
            SetNumber(&loading, "height", DAT_142d25fc0);
            SetNumber(&loading, DAT_142c7b714, DAT_142d25fc8);
        }
        ReleaseValue(&loading);
    }

    BSGFxObject_make_unique_ptr(&buttonHintBar, uiMovie, "root1.Menu_mc");

    BSGFxObject_make_unique_ptr_2(&mainPanel, &menuObj, "MainPanel_mc");
    clips.PushBack(mainPanel);
    BSGFxObject_make_unique_ptr_3(&mainPanelBackground, &menuObj, "MainPanel_mc.MainPanelBackground_mc");
    StartMenuBase_SetUpPanelBackground(this, mainPanelBackground);
    BSGFxObject_make_unique_ptr_4(&versionText, &menuObj, "VersionText_tf");
    clips.PushBack(versionText);
    BSGFxObject_make_unique_ptr_5(&loadPanelBackground, &menuObj, "BackgroundAndBrackets_mc.LoadPanelBackground_mc");
    StartMenuBase_SetUpPanelBackground(this, loadPanelBackground);
    BSGFxObject_make_unique_ptr_6(&loadPanelBrackets, &menuObj, "BackgroundAndBrackets_mc.LoadPanelBrackets_mc");
    clips.PushBack(loadPanelBrackets);
    BSGFxObject_make_unique_ptr_7(&saveLoadList, &menuObj, "SaveLoadHolder_mc.Panel_mc.List_mc");
    clips.PushBack(saveLoadList);
    BSGFxObject_make_unique_ptr_8(&playerInfoText, &menuObj, "SaveLoadHolder_mc.Panel_mc.PlayerInfo_tf");
    clips.PushBack(playerInfoText);
    BSGFxObject_make_unique_ptr_9(&confirmText, &menuObj, "ConfirmPanel_mc.Text_mc.TextPulse_mc.textField");
    clips.PushBack(confirmText);
    BSGFxObject_make_unique_ptr_10(&levelText, &menuObj, "SaveLoadHolder_mc.Panel_mc.LevelText_tf");
    clips.PushBack(levelText);
    BSGFxObject_make_unique_ptr_11(&saveTimeText, &menuObj, "SaveLoadHolder_mc.Panel_mc.SaveTime_tf");
    clips.PushBack(saveTimeText);
    BSGFxObject_make_unique_ptr_12(&locationText, &menuObj, "SaveLoadHolder_mc.Panel_mc.LocationText_tf");
    clips.PushBack(locationText);
    BSGFxObject_make_unique_ptr_8(&levelMeter, &menuObj, "SaveLoadHolder_mc.Panel_mc.LevelMeter_mc");
    clips.PushBack(levelMeter);
    if (StartMenuBase_DLC_DataVersion >= 7) {
        BSGFxObject_make_unique_ptr_8(&modsLoadedText, &menuObj, "SaveLoadHolder_mc.Panel_mc.ModsLoaded_tf");
        clips.PushBack(modsLoadedText);
    }
    BSGFxObject_make_unique_ptr_13(&settingsPanel, &menuObj, "SettingsPanel_mc");
    clips.PushBack(settingsPanel);
    if (StartMenuBase_DLC_DataVersion >= 2) {
        BSGFxObject_make_unique_ptr_14(&dlcPanel, &menuObj, "DLCPanel_mc");
        clips.PushBack(dlcPanel);
    }
    BSGFxObject_make_unique_ptr_15(&optionsList, &menuObj, "OptionsPanel_mc.Fader_mc.List_mc");
    clips.PushBack(optionsList);
    BSGFxObject_make_unique_ptr_16(&spinner, &menuObj, "Spinner_mc");
    clips.PushBack(spinner);
    BSGFxObject_make_unique_ptr_17(&colorReference, &menuObj, "ColorReference_mc");
    clips.PushBack(colorReference);
    BSGFxObject_make_unique_ptr_18(&splashScreenText, &menuObj, "SplashScreenText_tf");
    clips.PushBack(splashScreenText);
    BSGFxObject_make_unique_ptr_13(&controlsPanel, &menuObj, "ControlsPanel_mc");
    clips.PushBack(controlsPanel);
    BSGFxObject_make_unique_ptr_19(&helpPanel, &menuObj, DAT_142d25a80);
    StartMenuBase_SetUpPanelBackground(this, helpPanel);
    BSGFxObject_make_unique_ptr_20(&helpPanelBackground, &menuObj, "HelpPanel_mc.background_mc");
    StartMenuBase_SetUpPanelBackground(this, helpPanelBackground);
    BSGFxObject_make_unique_ptr_14(&gamerTag, &menuObj, "GamerTag_mc");
    clips.PushBack(gamerTag);
    BSGFxObject_make_unique_ptr_21(&gamerTagText, &menuObj, "GamerTag_mc.GamerTagText_tf");
    clips.PushBack(gamerTagText);
    BSGFxObject_make_unique_ptr_2(&gamerIcon, &menuObj, "GamerIcon_mc");
    clips.PushBack(gamerIcon);
    BSGFxObject_make_unique_ptr_22(&bethesdaLogo, &menuObj, "BethesdaLogo_mc");
    clips.PushBack(bethesdaLogo);
    BSGFxObject_make_unique_ptr_23(&characterSelectList, &menuObj, "CharacterSelectList_mc");
    clips.PushBack(characterSelectList);
    BSGFxObject_make_unique_ptr_4(&remapPrompt, &menuObj, "RemapPrompt_mc");
    clips.PushBack(remapPrompt);
    BSGFxObject_make_unique_ptr_24(&guideText, &menuObj, "OptionsPanel_mc.GuideText_tf");
    clips.PushBack(guideText);
    BSGFxObject_make_unique_ptr_22(&blackLoading, &menuObj, "BlackLoading_mc");
    clips.PushBack(blackLoading);
    if (StartMenuBase_DLC_DataVersion >= 4) {
        BSGFxObject_make_unique_ptr_13(&dlcImageSizer, &menuObj, "DLCImageSizer_mc");
        clips.PushBack(dlcImageSizer);
        BSGFxObject_make_unique_ptr_25(&dlcPanelBrackets, &menuObj, "BackgroundAndBrackets_mc.DLCPanelBrackets_mc");
        clips.PushBack(dlcPanelBrackets);
    }
    if (StartMenuBase_DLC_DataVersion >= 3) {
        BSGFxObject_make_unique_ptr_26(&modManager, &menuObj, "ModManager_mc");
        clips.PushBack(modManager);
    }
    BSGFxObject_make_unique_ptr_4(&loginHolder, &menuObj, "LoginHolder_mc");
    clips.PushBack(loginHolder);
    BSGFxObject_make_unique_ptr_27(&messageOfTheDay, &menuObj, "MessageOfTheDay_mc");
    clips.PushBack(messageOfTheDay);

    GameMenuBase_SetUpButtonBar(this, buttonHintBar.bar, "ButtonHintBar_mc", 3);
    OnMenuReady();
    Value_ObjectInterface_Invoke(menuObj.objectInterface, menuObj.data.object, 0, "InitMenu", 0, 0, menuObj.IsDisplayObject());
    ReleaseValue(&version);
}
}   // namespace f4m_140bbd520
