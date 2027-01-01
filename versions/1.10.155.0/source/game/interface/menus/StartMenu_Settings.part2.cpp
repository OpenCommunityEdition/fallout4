#include "f4_common.h"
#include "Setting.h"

// @f4 0x140bc1160
// StartMenuBase::SendGameplayOptions   startmenu_settings.cpp:195
namespace f4m_140bc1170 {
struct MovieObjectInterface;

struct MovieValue {
    MovieObjectInterface* objectInterface;
    enum ValueType {
        Undefined = 0,
        Boolean = 2,
        UInt = 4,
        Number = 5,
        String = 6,
        DisplayObject = 10,
        ManagedBit = 0x40,
        TypeMask = 0x8f
    };
    ValueType type;
    union {
        bool boolean;
        uint32_t integer;
        double number;
        void* object;
        const char* text;
    } data;
    void* movie;

    bool IsDisplayObject() const { return (type & TypeMask) == DisplayObject; }
    bool IsManaged() const { return (type & ManagedBit) != 0; }
    void Release();
};

void Value_ObjectInterface_ObjectRelease(MovieObjectInterface*, MovieValue* reference, void* object);
bool Value_ObjectInterface_SetMember(MovieObjectInterface*, void* object, const char* name, MovieValue*, bool isDisplayObject);
bool Value_ObjectInterface_GetElement(MovieObjectInterface*, void* array, uint32_t index, MovieValue*);

inline void MovieValue::Release()
{
    if (IsManaged())
        Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
}

struct OptionList {
    MovieValue option;
    MovieValue property;

    void Read(const MovieValue* args, uint32_t index)
    {
        Value_ObjectInterface_GetElement(args->objectInterface, args->data.object, index, &option);
    }

    void Set(const char* name, const char* text)
    {
        property.objectInterface = nullptr;
        property.type = MovieValue::String;
        property.data.text = text;
        SetProperty(name);
    }

    void Get(const MovieValue* args, uint32_t index, uint32_t id)
    {
        Read(args, index);
        Set("ID", id);
    }

    void Set(const char* name, uint32_t number)
    {
        property.objectInterface = nullptr;
        property.type = MovieValue::UInt;
        property.data.integer = number;
        SetProperty(name);
    }

    void Set(const char* name, double number)
    {
        property.objectInterface = nullptr;
        property.type = MovieValue::Number;
        property.data.number = number;
        SetProperty(name);
    }

    void Set(const char* name, bool enabled)
    {
        property.objectInterface = nullptr;
        property.type = MovieValue::Boolean;
        property.data.boolean = enabled;
        SetProperty(name);
    }

    void SetProperty(const char* name)
    {
        Value_ObjectInterface_SetMember(option.objectInterface, option.data.object, name, &property, option.IsDisplayObject());
        property.Release();
    }
};

inline float Normalize(float current, float min, float max)
{
    float result = (current - min) / (max - min);
    const float upperBound = 1.0f;
    if (result > 0.0f) {
        if (!(result < upperBound))
            return upperBound;
    } else {
        result = 0.0f;
    }
    return result;
}

extern bool DAT_143795de0, DAT_14379a678, DAT_14379a660, DAT_143846340;
extern bool DAT_1437825c8, DAT_1437825e0, DAT_1437825f8, DAT_143782610, DAT_14378e510;
extern float DAT_14379a6c0, DAT_14379a6a8, DAT_1437827a8, DAT_1437827c0;
extern float DAT_14379a6f0, DAT_14379a6d8, DAT_143782778, DAT_143782790;
extern float DAT_143789d08;
extern void* DAT_145a5f668;
bool BSInputDeviceManager_IsGamepadConnected(void*);
unsigned StartMenuBase_GetMenuDifficultyLevel(void*);

// Populates the gameplay settings shown in the options menu.
// src: difficulty guide text and autosave interval choices
void StartMenuBase_SendGameplayOptions(void* menu, const MovieValue* options)
{
    OptionList list;
    list.option.objectInterface = nullptr;
    list.option.type = MovieValue::Undefined;
    uint32_t difficulty = StartMenuBase_GetMenuDifficultyLevel(menu);
    list.Get(options, 0, 0);
    list.Set("value", difficulty);
    list.Set("defaultVal", 2.0);
    list.Set("guideText", DAT_143795de0 ? "$SettingDifficultyGuideText_HC" : "$SettingDifficultyGuideText");
    list.Set("difficultyUpdate", true);
    list.Get(options, 1, 1);
    list.Set("value", DAT_14379a678 ? 1.0 : 0.0);
    list.Set("defaultVal", 0.0);
    list.Get(options, 2, 2);
    if (BSInputDeviceManager_IsGamepadConnected(DAT_145a5f668)) {
        list.Set("value", double(Normalize(DAT_14379a6c0, DAT_1437827a8, DAT_1437827c0)));
        list.Set("defaultVal", double(Normalize(DAT_14379a6a8, DAT_1437827a8, DAT_1437827c0)));
    } else {
        list.Set("value", double(Normalize(DAT_14379a6f0, DAT_143782778, DAT_143782790)));
        list.Set("defaultVal", double(Normalize(DAT_14379a6d8, DAT_143782778, DAT_143782790)));
    }
    list.Get(options, 3, 3);
    list.Set("value", DAT_14379a660 ? 1.0 : 0.0);
    list.Set("defaultVal", 1.0);
    list.Get(options, 4, 4);
    list.Set("value", DAT_143846340 ? 1.0 : 0.0);
    list.Set("defaultVal", 1.0);

    bool allowSaving = difficulty != 6;
    list.Read(options, 5);
    if (allowSaving) {
        list.Set("ID", 5u);
        list.Set("value", DAT_1437825c8 ? 1.0 : 0.0);
        list.Set("defaultVal", 1.0);
    }
    list.Read(options, 6);
    if (allowSaving) {
        list.Set("ID", 6u);
        list.Set("value", DAT_1437825e0 ? 1.0 : 0.0);
        list.Set("defaultVal", 1.0);
    }
    list.Read(options, 7);
    if (allowSaving) {
        list.Set("ID", 7u);
        list.Set("value", DAT_1437825f8 ? 1.0 : 0.0);
        list.Set("defaultVal", 1.0);
    }
    list.Read(options, 8);
    if (allowSaving) {
        list.Set("ID", 8u);
        if (!DAT_143782610) list.Set("value", 6.0);
        else if (DAT_143789d08 == 5.0f) list.Set("value", 0.0);
        else if (DAT_143789d08 == 10.0f) list.Set("value", 1.0);
        else if (DAT_143789d08 == 15.0f) list.Set("value", 2.0);
        else if (DAT_143789d08 == 30.0f) list.Set("value", 3.0);
        else if (DAT_143789d08 == 45.0f) list.Set("value", 4.0);
        else if (DAT_143789d08 == 60.0f) list.Set("value", 5.0);
        list.Set("defaultVal", 1.0);
    }
    list.Get(options, 9, 9);
    list.Set("value", DAT_14378e510 ? 1.0 : 0.0);
    list.Set("defaultVal", 0.0);
    list.option.Release();
}
}   // namespace f4m_140bc1170

// @f4 0x140bc2030
// StartMenuBase::SendDisplayOptions   startmenu_settings.cpp:292
namespace f4m_140bc2040 {
struct MovieObjectInterface;
struct PipboySettings;

struct MovieValue {
    MovieObjectInterface* objectInterface;
    enum ValueType {
        Undefined = 0,
        Boolean = 2,
        UInt = 4,
        Number = 5,
        DisplayObject = 10,
        ManagedBit = 0x40,
        TypeMask = 0x8f
    };
    ValueType type;
    union {
        bool boolean;
        uint32_t integer;
        double number;
        void* object;
    } data;
    void* movie;

    bool IsDisplayObject() const { return (type & TypeMask) == DisplayObject; }
    bool IsManaged() const { return (type & ManagedBit) != 0; }
    void Release();
};

void Value_ObjectInterface_ObjectRelease(MovieObjectInterface*, MovieValue* reference, void* object);
bool Value_ObjectInterface_SetMember(MovieObjectInterface*, void* object, const char* name, MovieValue*, bool isDisplayObject);
bool Value_ObjectInterface_GetElement(MovieObjectInterface*, void* array, uint32_t index, MovieValue*);

inline void MovieValue::Release()
{
    if (IsManaged())
        Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
}

struct OptionList {
    MovieValue option;
    MovieValue property;

    void Get(const MovieValue* args, uint32_t index, uint32_t id)
    {
        Value_ObjectInterface_GetElement(args->objectInterface, args->data.object, index, &option);
        Set("ID", id);
    }

    void Set(const char* name, uint32_t number)
    {
        property.objectInterface = nullptr;
        property.type = MovieValue::UInt;
        property.data.integer = number;
        SetProperty(name);
    }

    void Set(const char* name, double number)
    {
        property.objectInterface = nullptr;
        property.type = MovieValue::Number;
        property.data.number = number;
        SetProperty(name);
    }

    void Set(const char* name, bool enabled)
    {
        property.objectInterface = nullptr;
        property.type = MovieValue::Boolean;
        property.data.boolean = enabled;
        SetProperty(name);
    }

    void SetProperty(const char* name)
    {
        Value_ObjectInterface_SetMember(option.objectInterface, option.data.object, name, &property, option.IsDisplayObject());
        property.Release();
    }

};

extern float DAT_1436d4d50, DAT_1437826d0, DAT_1437826e8;
extern float DAT_1436d4d68, DAT_1437826a0, DAT_1437826b8;
extern float DAT_1436d4d80, DAT_143782640, DAT_143782658;
extern float DAT_1436d8b68, DAT_1436d8b08, DAT_1436d8b20;
extern bool DAT_143782760, DAT_143796150, DAT_1437825b0;
extern float DAT_143782628;
extern int32_t DAT_143806738, DAT_143806750, DAT_143806768;
extern float DAT_1438ca440, DAT_1438ca458, DAT_1438ca470;
extern PipboySettings* DAT_1458d0ae0;

bool SubtitleManager_GetDialogueSubtitlesEnabled(PipboySettings*);
bool SubtitleManager_GetGeneralSubtitlesEnabled(PipboySettings*);
uint32_t nsHUDActiveEffects_GetCurrentSetting();
uint32_t nsHUDActiveEffects_GetDefaultSetting();

inline float Normalize(float current, float min, float max)
{
    float result = (current - min) / (max - min);
    const float upperBound = 1.0f;
    if (result > 0.0f) {
        if (!(result < upperBound))
            return upperBound;
    } else {
        result = 0.0f;
    }
    return result;
}

void StartMenuBase_SendDisplayOptions(void*, const MovieValue* options)
{
    OptionList list;
    list.option.objectInterface = nullptr;
    list.option.type = MovieValue::Undefined;

    list.Get(options, 0, 10);
    list.Set("value", static_cast<double>(Normalize(DAT_1436d4d50, DAT_1437826d0, DAT_1437826e8)));
    list.Set("defaultVal", 0.3077);
    list.Get(options, 1, 11);
    list.Set("value", static_cast<double>(Normalize(DAT_1436d4d68, DAT_1437826a0, DAT_1437826b8)));
    list.Set("defaultVal", 0.2857);
    list.Get(options, 2, 12);
    list.Set("value", static_cast<double>(Normalize(DAT_1436d4d80, DAT_143782640, DAT_143782658)));
    list.Set("defaultVal", 0.3571);
    list.Get(options, 3, 13);
    list.Set("value", static_cast<double>(Normalize(DAT_1436d8b68, DAT_1436d8b08, DAT_1436d8b20)));
    list.Set("defaultVal", 0.53);

    list.Get(options, 4, 14);
    list.Set("value", static_cast<double>(DAT_143782760 ? 1.0 : 0.0));
    list.Set("defaultVal", 1.0);
    list.Get(options, 5, 15);
    list.Set("value", static_cast<double>(DAT_143796150 ? 1.0 : 0.0));
    list.Set("defaultVal", 1.0);
    list.Get(options, 6, 16);
    list.Set("value", static_cast<double>(SubtitleManager_GetDialogueSubtitlesEnabled(DAT_1458d0ae0) ? 1.0 : 0.0));
    list.Set("defaultVal", 0.0);
    list.Get(options, 7, 17);
    list.Set("value", static_cast<double>(SubtitleManager_GetGeneralSubtitlesEnabled(DAT_1458d0ae0) ? 1.0 : 0.0));
    list.Set("defaultVal", 0.0);
    list.Get(options, 8, 18);
    list.Set("value", static_cast<double>(DAT_1437825b0 ? 1.0 : 0.0));
    list.Set("defaultVal", 1.0);
    list.Get(options, 9, 19);
    list.Set("value", nsHUDActiveEffects_GetCurrentSetting());
    list.Set("defaultVal", nsHUDActiveEffects_GetDefaultSetting());
    list.Get(options, 10, 20);
    list.Set("value", static_cast<double>(DAT_143782628));
    list.Set("defaultVal", 1.0);

    const float channelScale = 1.0f / 255.0f;
    list.Get(options, 11, 21);
    list.Set("value", static_cast<double>(DAT_143806738 * channelScale));
    list.Set("defaultVal", static_cast<double>(18.0 / 255.0));
    list.Set("hudColorUpdate", true);
    list.Get(options, 12, 22);
    list.Set("value", static_cast<double>(DAT_143806750 * channelScale));
    list.Set("defaultVal", 1.0);
    list.Set("hudColorUpdate", true);
    list.Get(options, 13, 23);
    list.Set("value", static_cast<double>(DAT_143806768 * channelScale));
    list.Set("defaultVal", static_cast<double>(21.0 / 255.0));
    list.Set("hudColorUpdate", true);

    list.Get(options, 14, 24);
    list.Set("value", static_cast<double>(DAT_1438ca440));
    list.Set("defaultVal", static_cast<double>(0.08f));
    list.Set("pipboyColorUpdate", true);
    list.Get(options, 15, 25);
    list.Set("value", static_cast<double>(DAT_1438ca458));
    list.Set("defaultVal", 1.0);
    list.Set("pipboyColorUpdate", true);
    list.Get(options, 16, 26);
    list.Set("value", static_cast<double>(DAT_1438ca470));
    list.Set("defaultVal", static_cast<double>(0.09f));
    list.Set("pipboyColorUpdate", true);

    list.option.Release();
}
}   // namespace f4m_140bc2040

// @f4 0x140bc3900
// StartMenuBase::OnSettingsValueChange   startmenu_settings.cpp:429
namespace f4m_140bc3910 {
class BSInputDeviceManager {
public:
    char pad[0x33];
    bool bGamepadFlagA;
    bool bGamepadFlagB;
};
class BSAudio;
class BSAudioManager {
public:
    void SetMasterVolume(float afNewVol);
};
class BSISoundCategory;
class BSSoundCategoryHandle {
public:
    void SetVolume(float afVolume);
    unsigned long long h;
};
class TESForm {
public:
    static TESForm *GetFormByNumericID(unsigned int aiSearchID);
    char pad[0x1a];
    unsigned char formType;
    char pad2[0x30 - 0x1b];
    char category[8];
};
enum DifficultyLevel { DL_0 };
class PlayerCharacter {
public:
    DifficultyLevel ConstrainDifficultyLevel(DifficultyLevel aDifficulty) const;
};
namespace SettingHandlerMap { void SettingUpdated(const Setting &arSetting); }
namespace Rumble { void SetRumble(bool abOn); }
namespace SendHUDMessage { void UpdateHUDOpacity(); }
class TES { public: static void InitFadeOutMultipliers(); };
class BGSGrassManager { public: void UpdateGrassRadius(); };
void UpdateMeshLODFadeSettings();
namespace BSAudioUtil { float AudioSliderToVolume(float f); }
namespace TESAudio { SettingT<INIPrefSettingCollection> &QMasterAudioVolumeSetting(); }
extern bool BSInputDeviceManager_IsGamepadConnected(BSInputDeviceManager const *self);
extern BSAudio &BSAudioManager_QInstance();
extern void BSSoundCategoryHandle_ctor(BSSoundCategoryHandle *self, BSISoundCategory *p);
extern void nsHUDActiveEffects_UpdateSetting(long long a);
extern void SubtitleManager_SetDialogueSubtitlesEnabled(void *o, bool b);
extern void SubtitleManager_SetGeneralSubtitlesEnabled(void *o, bool b);

extern BSInputDeviceManager *DAT_145a5f668;
extern PlayerCharacter *pPlayer;
extern BGSGrassManager *DAT_1458d0a98;
extern void *DAT_1458d0ae0;
extern bool DAT_143846340;

extern SettingT<INIPrefSettingCollection> bInvertYValues_G;
extern SettingT<INIPrefSettingCollection> fGamepadHeadingSensitivity_G;
extern SettingT<INIPrefSettingCollection> fMouseHeadingSensitivity_G;
extern SettingT<INIPrefSettingCollection> bGamePadRumble_G;
extern SettingT<INIPrefSettingCollection> bShowFloatingQuestMarkers;
extern SettingT<INIPrefSettingCollection> bSaveOnRest;
extern SettingT<INIPrefSettingCollection> bSaveOnWait;
extern SettingT<INIPrefSettingCollection> bSaveOnTravel;
extern SettingT<INIPrefSettingCollection> fAutosaveEveryXMins;
extern SettingT<INIPrefSettingCollection> bSaveOnPause;
extern SettingT<INIPrefSettingCollection> bPipboyCompanionEnabled;
extern SettingT<INIPrefSettingCollection> fHUDOpacity;
extern SettingT<INIPrefSettingCollection> iHUDColorR;
extern SettingT<INIPrefSettingCollection> iHUDColorG;
extern SettingT<INIPrefSettingCollection> iHUDColorB;
extern SettingT<INIPrefSettingCollection> fModMenuEffectColorR;
extern SettingT<INIPrefSettingCollection> fModMenuEffectColorG;
extern SettingT<INIPrefSettingCollection> fModMenuEffectColorB;
extern SettingT<INIPrefSettingCollection> fModMenuEffectHighlightColorR;
extern SettingT<INIPrefSettingCollection> fModMenuEffectHighlightColorG;
extern SettingT<INIPrefSettingCollection> fModMenuEffectHighlightColorB;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorR;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorG;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorB;
extern SettingT<INIPrefSettingCollection> fLODFadeOutMultActors;
extern SettingT<INIPrefSettingCollection> fLODFadeOutMultItems;
extern SettingT<INIPrefSettingCollection> fLODFadeOutMultObjects;
extern SettingT<INIPrefSettingCollection> fMeshLODFadeScalar;
extern SettingT<INIPrefSettingCollection> fGrassStartFadeDistance;
extern SettingT<INIPrefSettingCollection> bCrosshairEnabled;
extern SettingT<INIPrefSettingCollection> bDialogueCameraEnable;
extern float DAT_1437827c0, DAT_1437827a8, DAT_143782790, DAT_143782778;
extern float DAT_1437826e8, DAT_1437826d0, DAT_1437826b8, DAT_1437826a0;
extern float DAT_143782658, DAT_143782640, DAT_143782688, DAT_143782670;
extern float DAT_1436d8b20, DAT_1436d8b08, DAT_1436d8b68;
extern float DAT_1436d4d50, DAT_1436d4d68, DAT_1436d4d80, DAT_1438c4f48;
extern float DAT_1438ca2c8, DAT_1438ca310, DAT_1438ca2e0, DAT_1438ca328, DAT_1438ca2f8, DAT_1438ca340;
extern float DAT_1438ca440, DAT_1438ca458, DAT_1438ca470;
extern float DAT_143782628, DAT_14379a6c0, DAT_14379a6f0, DAT_143789d08;
extern int DAT_143806738, DAT_143806750, DAT_143806768;
extern bool DAT_14379a678, DAT_14379a660, DAT_1437825b0, DAT_1437825c8, DAT_1437825e0, DAT_1437825f8, DAT_143782610, DAT_14378e510, DAT_143782760, DAT_143796150;

class GameMenuBase { public: virtual ~GameMenuBase(); char base[0x1f0]; };
class StartMenuBase : public GameMenuBase {
public:
    DifficultyLevel CurrentDisplayDifficultyLevel;
    bool difficultyEngaged;
protected:
    void OnSettingsValueChange(unsigned int auiSettingID, double adNewValue);
};

// src: PC_PDB_2019 0x140bc3910
void StartMenuBase::OnSettingsValueChange(unsigned int auiSettingID, double adNewValue) {
    switch (auiSettingID) {
    case 1:
        { bool b = adNewValue == 1.0; DAT_14379a678 = b; }
        SettingHandlerMap::SettingUpdated(bInvertYValues_G);
        break;
    case 2: {
        if (BSInputDeviceManager_IsGamepadConnected(DAT_145a5f668)) {
            DAT_14379a6c0 = (DAT_1437827c0 - DAT_1437827a8) * (float)adNewValue + DAT_1437827a8;
            SettingHandlerMap::SettingUpdated(fGamepadHeadingSensitivity_G);
        } else {
            DAT_14379a6f0 = (DAT_143782790 - DAT_143782778) * (float)adNewValue + DAT_143782778;
            SettingHandlerMap::SettingUpdated(fMouseHeadingSensitivity_G);
        }
        break;
    }
    case 3:
        { bool b = adNewValue == 1.0; DAT_14379a660 = b; }
        SettingHandlerMap::SettingUpdated(bGamePadRumble_G);
        if (DAT_143846340 && DAT_14379a660) Rumble::SetRumble(true);
        else Rumble::SetRumble(false);
        break;
    case 4: {
        bool b = adNewValue == 1.0;
        BSInputDeviceManager *m = DAT_145a5f668;
        m->bGamepadFlagA = b;
        m->bGamepadFlagB = true;
        if (adNewValue == 1.0) Rumble::SetRumble(DAT_14379a660);
        else Rumble::SetRumble(false);
        break;
    }
    case 0:
        CurrentDisplayDifficultyLevel = pPlayer->ConstrainDifficultyLevel((DifficultyLevel)(int)adNewValue);
        if (!difficultyEngaged) difficultyEngaged = true;
        break;
    case 18:
        { bool b = adNewValue == 1.0; DAT_1437825b0 = b; }
        SettingHandlerMap::SettingUpdated(bShowFloatingQuestMarkers);
        break;
    case 19:
        nsHUDActiveEffects_UpdateSetting((long long)adNewValue);
        break;
    case 5:
        { bool b = adNewValue == 1.0; DAT_1437825c8 = b; }
        SettingHandlerMap::SettingUpdated(bSaveOnRest);
        break;
    case 6:
        { bool b = adNewValue == 1.0; DAT_1437825e0 = b; }
        SettingHandlerMap::SettingUpdated(bSaveOnWait);
        break;
    case 7:
        { bool b = adNewValue == 1.0; DAT_1437825f8 = b; }
        SettingHandlerMap::SettingUpdated(bSaveOnTravel);
        break;
    case 8:
        if (adNewValue == 0.0) DAT_143789d08 = 5.0f;
        else if (adNewValue == 1.0) DAT_143789d08 = 10.0f;
        else if (adNewValue == 2.0) DAT_143789d08 = 15.0f;
        else if (adNewValue == 3.0) DAT_143789d08 = 30.0f;
        else if (adNewValue == 4.0) DAT_143789d08 = 45.0f;
        else if (adNewValue == 5.0) DAT_143789d08 = 60.0f;
        else goto skip8;
        SettingHandlerMap::SettingUpdated(fAutosaveEveryXMins);
    skip8:
        DAT_143782610 = adNewValue < 6.0;
        SettingHandlerMap::SettingUpdated(bSaveOnPause);
        break;
    case 9:
        { bool b = adNewValue == 1.0; DAT_14378e510 = b; }
        SettingHandlerMap::SettingUpdated(bPipboyCompanionEnabled);
        break;
    case 20:
        DAT_143782628 = (float)adNewValue;
        SettingHandlerMap::SettingUpdated(fHUDOpacity);
        SendHUDMessage::UpdateHUDOpacity();
        break;
    case 21: {
        double v = adNewValue;
        if (v > 1.0) v = 1.0;
        else if (v < 0.005) v = 0.005;
        DAT_143806738 = (int)(v * 255.0);
        SettingHandlerMap::SettingUpdated(iHUDColorR);
        DAT_1438ca2c8 = (float)v;
        SettingHandlerMap::SettingUpdated(fModMenuEffectColorR);
        DAT_1438ca310 = (float)v;
        SettingHandlerMap::SettingUpdated(fModMenuEffectHighlightColorR);
        break;
    }
    case 22: {
        double v = adNewValue;
        if (v > 1.0) v = 1.0;
        else if (v < 0.005) v = 0.005;
        DAT_143806750 = (int)(v * 255.0);
        SettingHandlerMap::SettingUpdated(iHUDColorG);
        DAT_1438ca2e0 = (float)v;
        SettingHandlerMap::SettingUpdated(fModMenuEffectColorG);
        DAT_1438ca328 = (float)v;
        SettingHandlerMap::SettingUpdated(fModMenuEffectHighlightColorG);
        break;
    }
    case 23: {
        double v = adNewValue;
        if (v > 1.0) v = 1.0;
        else if (v < 0.005) v = 0.005;
        DAT_143806768 = (int)(v * 255.0);
        SettingHandlerMap::SettingUpdated(iHUDColorB);
        DAT_1438ca2f8 = (float)v;
        SettingHandlerMap::SettingUpdated(fModMenuEffectColorB);
        DAT_1438ca340 = (float)v;
        SettingHandlerMap::SettingUpdated(fModMenuEffectHighlightColorB);
        break;
    }
    case 24: {
        double v = adNewValue;
        if (v > 1.0) v = 1.0;
        else if (v < 0.005) v = 0.005;
        DAT_1438ca440 = (float)v;
        SettingHandlerMap::SettingUpdated(fPipboyEffectColorR);
        break;
    }
    case 25: {
        double v = adNewValue;
        if (v > 1.0) v = 1.0;
        else if (v < 0.005) v = 0.005;
        DAT_1438ca458 = (float)v;
        SettingHandlerMap::SettingUpdated(fPipboyEffectColorG);
        break;
    }
    case 26: {
        double v = adNewValue;
        if (v > 1.0) v = 1.0;
        else if (v < 0.005) v = 0.005;
        DAT_1438ca470 = (float)v;
        SettingHandlerMap::SettingUpdated(fPipboyEffectColorB);
        break;
    }
    case 10:
        DAT_1436d4d50 = (DAT_1437826e8 - DAT_1437826d0) * (float)adNewValue + DAT_1437826d0;
        SettingHandlerMap::SettingUpdated(fLODFadeOutMultActors);
        TES::InitFadeOutMultipliers();
        break;
    case 11:
        DAT_1436d4d68 = (DAT_1437826b8 - DAT_1437826a0) * (float)adNewValue + DAT_1437826a0;
        SettingHandlerMap::SettingUpdated(fLODFadeOutMultItems);
        TES::InitFadeOutMultipliers();
        break;
    case 12: {
        float f = (float)adNewValue;
        DAT_1436d4d80 = (DAT_143782658 - DAT_143782640) * f + DAT_143782640;
        SettingHandlerMap::SettingUpdated(fLODFadeOutMultObjects);
        TES::InitFadeOutMultipliers();
        DAT_1438c4f48 = (DAT_143782688 - DAT_143782670) * f + DAT_143782670;
        SettingHandlerMap::SettingUpdated(fMeshLODFadeScalar);
        UpdateMeshLODFadeSettings();
        break;
    }
    case 13:
        DAT_1436d8b68 = (DAT_1436d8b20 - DAT_1436d8b08) * (float)adNewValue + DAT_1436d8b08;
        SettingHandlerMap::SettingUpdated(fGrassStartFadeDistance);
        DAT_1458d0a98->UpdateGrassRadius();
        break;
    case 14:
        { bool b = adNewValue == 1.0; DAT_143782760 = b; }
        SettingHandlerMap::SettingUpdated(bCrosshairEnabled);
        break;
    case 15:
        { bool b = adNewValue == 1.0; DAT_143796150 = b; }
        SettingHandlerMap::SettingUpdated(bDialogueCameraEnable);
        break;
    case 16:
        SubtitleManager_SetDialogueSubtitlesEnabled(DAT_1458d0ae0, adNewValue == 1.0);
        break;
    case 17:
        SubtitleManager_SetGeneralSubtitlesEnabled(DAT_1458d0ae0, adNewValue == 1.0);
        break;
    case 27: {
        float vol = BSAudioUtil::AudioSliderToVolume((float)adNewValue);
        ((BSAudioManager *)&BSAudioManager_QInstance())->SetMasterVolume(vol);
        TESAudio::QMasterAudioVolumeSetting().uValue.f = vol;
        break;
    }
    default: {
        TESForm *form = TESForm::GetFormByNumericID(auiSettingID);
        if (form && form->formType == 0x86) {
            BSSoundCategoryHandle h;
            BSSoundCategoryHandle_ctor(&h, (BSISoundCategory *)form->category);
            h.SetVolume(BSAudioUtil::AudioSliderToVolume((float)adNewValue));
        }
        break;
    }
    }
}
}   // namespace f4m_140bc3910
