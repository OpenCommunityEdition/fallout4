#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "Setting.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// @f4 0x140bbb9c0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bbb9d0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bbb9d0

// @f4 0x140bbba10
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bbba20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bbba20

// @f4 0x140bbbf80
// StartMenuBase::AdvanceMovie   startmenubase.cpp:315
namespace f4m_140bbbf90 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound name)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, unsigned __int64 argCount,
            bool isDisplayObject);
    };

    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool Invoke(const char* name, Value* result, const Value* args, unsigned __int64 argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie;
}  // namespace GFx
}  // namespace Scaleform

// Fills the save and load lists of the menus.  src: PC_PDB_2019 (class name); layout src: reasoned
class UISaveLoadManager {
public:
    // src: PC_PDB_2019 (bound name)
    void UpdateSaveLoadListLoading(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value& list, bool force);
    uint8_t pad00[0x59];
    bool listLoading;             // +59
};
// The save and load manager.  src: PC_PDB_2019 (UISaveLoadManager* pinstanceS)
extern UISaveLoadManager* DAT_1459da208;
// Whether the game's audio is ready.  src: reasoned
extern bool Main_bGameDataLoaded;

class BSGFxShaderFXTarget;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: modding community (CommonLibF4 IMenu)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void ProcessMessage(void* message);
    // src: PC_PDB_2019 (bound name)
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;          // +20
    Scaleform::GFx::Movie* uiMovie;         // +40 (a BSTSmartPointer in the game)
    uint8_t pad48[0x98];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The base of the start and pause menus.  src: PC_PDB_2019 (class name and layout)
class StartMenuBase : public GameMenuBase {
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

protected:
    // src: PC_PDB_2019 (bound names)
    void UpdateRemapMode();
    void UpdateModManager();

public:
    uint8_t padE0[0x120];                         // +E0: the panels' shader targets, the difficulty shown
    Scaleform::GFx::Value SaveLoadPanelObj;      // +200
    bool GameDataReady;                          // +220
    bool bControlsChanged;                       // +221
};

// Advances the start or pause menu: tells the movie once that audio is available, keeps the save list loading,
// updates the control remapping, the movie and the mod manager.
// src: PC_PDB_2019 0x140bbbf90
void StartMenuBase::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    if (!GameDataReady && Main_bGameDataLoaded) {
        GameDataReady = true;
        menuObj.Invoke("SetAudioAvailable");
    }
    if (DAT_1459da208->listLoading) {
        DAT_1459da208->UpdateSaveLoadListLoading(*uiMovie, SaveLoadPanelObj, true);
    }
    UpdateRemapMode();
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
    UpdateModManager();
}
}   // namespace f4m_140bbbf90

// @f4 0x140bbc040
// StartMenuBase::MapCodeObjectFunctions   startmenubase.cpp:253
namespace f4m_140bbc050 {
// Registers the start menu's script callbacks by name, each with its own index, then hands the menu on to one more
// setup step.

class StartMenuBase;

void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(StartMenuBase* menu, const char* name, uint32_t index);
void StartMenuBase_ModManager_MapCodeObjectFunctions(StartMenuBase* menu);

// src: RTTI (class name; this is its virtual function slot 2)
class StartMenuBase
{
public:
    void StartMenuBase_MapCodeObjectFunctions();
};

void StartMenuBase::StartMenuBase_MapCodeObjectFunctions()
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "onContinuePress", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "onNewPress", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "ContinueGame", 2);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "StartNewGame", 3);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "RegisterSaveLoadPanel", 4);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "PopulateSaveList", 6);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "PopulateLoadList", 8);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "InitialPopulateLoadList", 5);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "FinishSaveGame", 9);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "ShowContinueSecondPanel", 10);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "FinishLoadGame", 11);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "PrepSaveGameScreenshot", 12);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "onDisabledLoadPress", 14);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "requestLoadGame", 13);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "onQuitPress", 15);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "PlayOKSound", 16);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "PlayCancelSound", 17);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "PlayFocusSound", 18);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "DeleteSave", 19);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "SetBackgroundVisible", 20);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "RequestGameplayOptions", 21);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "RequestDisplayOptions", 22);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "RequestAudioOptions", 23);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "RequestInputMappings", 24);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "ResetControlsToDefaults", 25);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "StartRemapMode", 26);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "SaveSettings", 27);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "onSettingsValueChange", 28);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "onHUDColorUpdate", 29);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "onPipboyColorUpdate", 30);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "GetShowBethesdaNetOption", 31);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "GetShowCreationClubOption", 32);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "SetToMenu", 33);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "PopulateCharacterList", 7);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "SetCurrentCharacter", 34);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "IsMainMenuReady", 35);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "GetHasSavedGames", 36);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "GetCurrentCharacter", 37);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "HasMoreThanOneCharacter", 38);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "onFinishInit", 39);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "endModMusic", 40);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "AreModsLoaded", 41);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "UseMinimalModMenu", 42);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "EnterCreationClub", 43);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "onLoginScreenOpen", 44);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "onLoginScreenClose", 45);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "startEditText", 48);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "endEditText", 49);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "attemptLogin", 46);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "PopulateEULA", 47);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "createQuickAccount", 50);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "AcceptLegalDoc", 51);
    StartMenuBase_ModManager_MapCodeObjectFunctions(this);
}
}   // namespace f4m_140bbc050

// @f4 0x140bbccf0
// StartMenuBase::PreDisplay   startmenubase.cpp:334
namespace f4m_140bbcd00 {
void StartMenuBase_UpdateModManager_RenderLock();

void StartMenuBase_PreDisplay(void)
{
    StartMenuBase_UpdateModManager_RenderLock();
    return;
}
}   // namespace f4m_140bbcd00

// @f4 0x140bbcd00
// StartMenuBase::GetIsMenuReady   startmenubase.cpp:741
namespace f4m_140bbcd10 {
class PauseMenu;

bool StartMenuBase_GetIsMenuReady(const PauseMenu*)
{
    return true;
}
}   // namespace f4m_140bbcd10

// @f4 0x140bbcd10
// StartMenuBase::GetHasSavedGames   startmenubase.cpp:749
namespace f4m_140bbcd20 {
struct Manager_140bbcd20
{
    bool BGSSaveLoadManager_HasSaveGames() throw();
};

extern Manager_140bbcd20* pSaveLoadManager;

bool StartMenuBase_GetHasSavedGames()
{
    if (pSaveLoadManager && pSaveLoadManager->BGSSaveLoadManager_HasSaveGames())
        return true;
    return false;
}
}   // namespace f4m_140bbcd20

// @f4 0x140bbcd40
// StartMenuBase::OnSaveLoadPress   startmenubase.cpp:548
namespace f4m_140bbcd50 {
void UISaveLoadManager_SetSaveLoadListParams(char*);
void UISaveLoadManager_PerformSaveValidityChecks(char*, char*, uint32_t);
extern char StartMenuBase_PopulateSaveLoadList[];
extern char StartMenuBase_PopulateSaveLoadListForContinueCharacter[];
extern char* DAT_1459da208;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void StartMenuBase_OnSaveLoadPress(char* arg0, char* arg1, char* arg2, uint8_t arg3)
{
    char* value1 = DAT_1459da208;
    UISaveLoadManager_SetSaveLoadListParams(value1);
    char* value3 = DAT_1459da208;
    char* value4 = arg3 != 0 ? StartMenuBase_PopulateSaveLoadListForContinueCharacter : StartMenuBase_PopulateSaveLoadList;
    UISaveLoadManager_PerformSaveValidityChecks(value3, value4, 0);
}
}   // namespace f4m_140bbcd50

// @f4 0x140bbcd90
// StartMenuBase::PopulateSaveLoadList   startmenubase.cpp:556
namespace f4m_140bbcda0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_140bbcda0;

struct Object_140bbcda0
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x1b8];
    unsigned char m200; // +0x200
};

extern Object_140bbcda0* StartMenuBase_pMenu_S;
extern void* DAT_1459da208;
void UISaveLoadManager_StartSaveLoadListLoading(void*, void*, void*, int);

void StartMenuBase_PopulateSaveLoadList_2()
{
    UISaveLoadManager_StartSaveLoadListLoading(DAT_1459da208, StartMenuBase_pMenu_S->m40, &StartMenuBase_pMenu_S->m200, 0);
}
}   // namespace f4m_140bbcda0

// @f4 0x140bbcdc0
// StartMenuBase::PopulateSaveLoadListForContinueCharacter   startmenubase.cpp:563
namespace f4m_140bbcdd0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_140bbcdd0;

struct Object_140bbcdd0
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x1b8];
    unsigned char m200; // +0x200
};

extern Object_140bbcdd0* StartMenuBase_pMenu_S;
extern void* DAT_1459da208;
void UISaveLoadManager_StartSaveLoadListLoading(void*, void*, void*, unsigned char);

void StartMenuBase_PopulateSaveLoadListForContinueCharacter_2()
{
    UISaveLoadManager_StartSaveLoadListLoading(DAT_1459da208, StartMenuBase_pMenu_S->m40, &StartMenuBase_pMenu_S->m200, 1);
}
}   // namespace f4m_140bbcdd0

// @f4 0x140bbcdf0
// StartMenuBase::PrepSaveGameScreenshot   startmenubase.cpp:644
namespace f4m_140bbce00 {
uint8_t UISaveLoadManager_PrepSaveGameScreenshot(char*, char*, char*, uint32_t);
void Value_ObjectInterface_Invoke(char*, char*, uint32_t, const char*, char*, char*, uint8_t);
extern char* DAT_1459da208;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void StartMenuBase_PrepSaveGameScreenshot(char* arg0, char* arg1, char* arg2)
{
    char* value1 = DAT_1459da208;
    uint8_t result2 = UISaveLoadManager_PrepSaveGameScreenshot(value1, arg1, arg2, 0);
    if (result2 != 0) {
        uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0x208));
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x210));
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x200));
        uint32_t value6 = value3 & 0x8f;
        bool value7 = value6 == 0xA;
        Value_ObjectInterface_Invoke(value5, value4, 0, "ShowScreenshot", 0, 0, value7);
    }
}
}   // namespace f4m_140bbce00

// @f4 0x140bbce60
// StartMenuBase::CheckForValidSavedGame   startmenubase.cpp:569
namespace f4m_140bbce70 {
// A Scaleform value (type in the low bits of the flags).  src: modding community (GFx::Value)
struct GFxValue {
    bool IsObject() const { return (type & 0x8f) == 0xa; }

    void* objectInterface;
    uint32_t type;
    uint32_t unk0c;
    void* data;
};

struct SaveLoadManager;
struct MessageQueue;
extern SaveLoadManager* DAT_1459da208;
extern MessageQueue* DAT_1458d0ae8;
extern void* DAT_14372ea38;
extern char DAT_142c4bb83[];

bool UISaveLoadManager_IsSaveValid(SaveLoadManager* manager, uint32_t saveId);
void MessageMenuManager_CreateOKMessage(MessageQueue* queue, const char* menu, void* data, void* extra, uint32_t message, bool flag);
void Value_ObjectInterface_Invoke(void* objectInterface, void* data, void* result, const char* method, void* arguments, void* argumentCount, bool isObject);

// Asks the menu to confirm loading the save, or shows the default message when it cannot be loaded.
void StartMenuBase_CheckForValidSavedGame(void* unused, GFxValue* menu, uint32_t saveId) {
    if (!UISaveLoadManager_IsSaveValid(DAT_1459da208, saveId)) {
        MessageMenuManager_CreateOKMessage(DAT_1458d0ae8, DAT_142c4bb83, DAT_14372ea38, 0, 6, false);
        return;
    }
    Value_ObjectInterface_Invoke(menu->objectInterface, menu->data, 0, "onOKToLoadConfirm", 0, 0, menu->IsObject());
}
}   // namespace f4m_140bbce70

// @f4 0x140bbcf00
// StartMenuBase::ShouldHandleEvent   startmenubase.cpp:768
namespace f4m_140bbcf10 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual Object2* vf2();
};

struct Object2
{
    void* m0; // +0x0
};

extern int DAT_145a67128;
extern void* DAT_145a67120;
void* BSFixedString_ctor(void*, const char*);
unsigned char IMenu_ShouldHandleEvent(void*, void*);
void* atexit_f(void (*)());
void QRightStick_2_destroy_RightStickStr();

bool StartMenuBase_ShouldHandleEvent(void* apArg1, Object* apArg2)
{
    unsigned char result = IMenu_ShouldHandleEvent(apArg1, apArg2);
    if (result == 0)
    {
        if ((DAT_145a67128 & 1) == 0)
        {
            DAT_145a67128 = DAT_145a67128 | 1;
            BSFixedString_ctor(&DAT_145a67120, "RightStick");
            atexit_f(QRightStick_2_destroy_RightStickStr);
        }
        Object2* result4 = (Object2*)apArg2->vf2();
        if ((void*)result4->m0 != (void*)DAT_145a67120)
        {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_140bbcf10

// @f4 0x140bbcf70
// StartMenuBase::HandleEvent   startmenubase.cpp:775
namespace f4m_140bbcf80 {
extern "C" void StartMenuBase_OnRightStickInput(void* self, float xmm1, float xmm2);

struct FUN_140b46d10_Struct {
    uint8_t unk00[0x24];
    uint32_t unk24;
    uint8_t unk28[0x08];
    uint32_t unk30;
    uint8_t unk34[0x04];
    float unk38;
    float unk3c;
};

extern "C" void StartMenuBase_HandleEvent(void* self, FUN_140b46d10_Struct* obj)
{
    if (obj->unk30 == 0xC) {
        float f1 = obj->unk38;
        float f2 = obj->unk3c;
        StartMenuBase_OnRightStickInput(reinterpret_cast<uint8_t*>(self) - 0x10, f1, f2);
    }
    obj->unk24 = 2;
}
}   // namespace f4m_140bbcf80

// @f4 0x140bbd0d0
// StartMenuBase::QuitToDesktop   startmenubase.cpp:689
namespace f4m_140bbd0e0 {
extern void* appMain;
void Main_RequestQuitGame(void*);

void StartMenuBase_QuitToDesktop()
{
    Main_RequestQuitGame(appMain);
}
}   // namespace f4m_140bbd0e0

// @f4 0x140bbd0f0
// StartMenuBase::SaveSettings   startmenubase.cpp:651
namespace f4m_140bbd100 {
extern "C" __declspec(dllimport) int strcpy_s(char* dst, size_t size, const char* src);

class BSInputDeviceManager
{
public:
    void ProcessGamepadEnabledChange();
};
extern BSInputDeviceManager* DAT_145a5f668;   // BSInputDeviceManager::pInstance

namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, uint64_t aArgCount, bool abIsDisplayObject);
    };

    enum { VTC_TypeMask = 0x8F, VT_DisplayObject = 0x0A };

    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }

    bool Invoke(const char* apName)
    {
        return pObjectInterface->Invoke(mValue, 0, apName, 0, 0, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    void* mValue;
};
}
}

class GameMenuBase
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual void SaveMenuSettings();

    char pad08[0x18];
    Scaleform::GFx::Value menuObj;   // 0x20
};

class StartMenuBase : public GameMenuBase
{
public:
    void SaveSettings();

protected:
    void SaveControls();

    char pad38[0x221 - 0x38];
public:
    bool bControlsChanged;
};

// Accessors for the protected parts of the INI preference collection.
struct INIPrefAccess : SettingT<INIPrefSettingCollection>
{
    static INIPrefSettingCollection* Get()
    {
        InitCollection();
        return pCollection;
    }
};

struct INIPrefWriter : INIPrefSettingCollection
{
    void WriteAll() { WriteSettings(); }
};

// SettingCollection::WriteSettingsToFile (0x140551a40), inlined here by the whole-program optimizer.
static void WriteSettingsToFile(INIPrefSettingCollection* apCollection, const char* apFile)
{
    if (apFile)
    {
        if (apFile != apCollection->pSettingFile)
            strcpy_s(apCollection->pSettingFile, 0x104, apFile);
    }
    else
        apCollection->pSettingFile[0] = 0;
    if (apCollection->Open(true))
    {
        static_cast<INIPrefWriter*>(apCollection)->WriteAll();
        apCollection->Close();
    }
}

extern const char DAT_142d21618[];   // "onSettingsSaved"

// src: PC_PDB_2019 0x140bbd100
void StartMenuBase::SaveSettings()
{
    DAT_145a5f668->ProcessGamepadEnabledChange();
    SaveMenuSettings();
    WriteSettingsToFile(INIPrefAccess::Get(), INIPrefAccess::Get()->pSettingFile);
    if (bControlsChanged)
        SaveControls();
    menuObj.Invoke(DAT_142d21618);
}
}   // namespace f4m_140bbd100

// @f4 0x140bbd1d0
// StartMenuBase::GetMenuDifficultyLevel   startmenubase.cpp:757
namespace f4m_140bbd1e0 {
enum DifficultyLevel : int;

class PlayerCharacter {
public:
    DifficultyLevel GetDifficultyLevel() const;
};

extern PlayerCharacter* pPlayer;

class StartMenuBase {
protected:
    DifficultyLevel GetMenuDifficultyLevel();

private:
    struct CachedDifficulty {
        DifficultyLevel value;
        bool valid;

        void Set(DifficultyLevel level)
        {
            if (valid) {
                value = level;
            } else {
                value = level;
                valid = true;
            }
        }
    };

    char unknown00[0x1f8];
    CachedDifficulty menuDifficulty;
};

// src: PC_PDB_2019 0x140bbd1e0
DifficultyLevel StartMenuBase::GetMenuDifficultyLevel()
{
    if (!menuDifficulty.valid)
        menuDifficulty.Set(pPlayer->GetDifficultyLevel());
    return menuDifficulty.value;
}
}   // namespace f4m_140bbd1e0

// @f4 0x140bbd230
// StartMenuBase::SetMenuColor   startmenubase.cpp:594
namespace f4m_140bbd240 {
struct MenuColorTarget;
extern const float NiColor_WHITE[3];
extern uint32_t StartMenuBase_DLC_DataVersion;  // Menu movie data version.

void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(MenuColorTarget* target, unsigned color, float amount);
void BSGFxShaderFXTarget_CreateAndSetFiltersToColor(MenuColorTarget* target, const float* rgb, float amount);
void BSGFxShaderFXTarget_EnableShadedBackground(MenuColorTarget* target, unsigned mode, float amount);

struct PauseMenu {
    uint8_t unknown00[0x90];
    MenuColorTarget* primaryTarget;
    uint8_t unknown98[0x48];
    MenuColorTarget* mainPanel;
    MenuColorTarget* versionText;
    MenuColorTarget* mainPanelBackground;
    MenuColorTarget* loadPanelBackground;
    MenuColorTarget* loadPanelBrackets;
    MenuColorTarget* saveList;
    MenuColorTarget* playerInfo;
    MenuColorTarget* confirmText;
    MenuColorTarget* levelText;
    MenuColorTarget* saveTime;
    MenuColorTarget* locationText;
    MenuColorTarget* levelMeter;
    MenuColorTarget* modsLoaded;
    MenuColorTarget* settingsPanel;
    MenuColorTarget* optionsList;
    MenuColorTarget* dlcPanel;
    MenuColorTarget* spinner;
    MenuColorTarget* colorReference;
    MenuColorTarget* splashScreenText;
    MenuColorTarget* controlsPanel;
    MenuColorTarget* unknown180;
    MenuColorTarget* helpBackground;
    MenuColorTarget* gamerTag;
    MenuColorTarget* gamerTagText;
    MenuColorTarget* gamerIcon;
    MenuColorTarget* bethesdaLogo;
    MenuColorTarget* characterSelectList;
    MenuColorTarget* remapPrompt;
    MenuColorTarget* guideText;
    MenuColorTarget* blackLoading;
    MenuColorTarget* modManager;
    MenuColorTarget* dlcImageSizer;
    MenuColorTarget* dlcPanelBrackets;
    MenuColorTarget* loginHolder;
    MenuColorTarget* messageOfTheDay;

    void UpdateTargetColors();
};

// src: PauseMenu RTTI and the movie clip names bound during menu initialization.
void PauseMenu::UpdateTargetColors() {
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(mainPanel, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(versionText, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(loadPanelBrackets, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(saveList, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(playerInfo, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(confirmText, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(levelText, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(saveTime, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(locationText, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(levelMeter, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(settingsPanel, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(optionsList, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(spinner, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(colorReference, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(splashScreenText, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(controlsPanel, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(primaryTarget, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(gamerTag, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToColor(gamerIcon, NiColor_WHITE, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(bethesdaLogo, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(characterSelectList, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(remapPrompt, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(guideText, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToColor(blackLoading, NiColor_WHITE, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToColor(loginHolder, NiColor_WHITE, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(messageOfTheDay, 3, 1.0f);

    if (StartMenuBase_DLC_DataVersion >= 4) {
        BSGFxShaderFXTarget_CreateAndSetFiltersToColor(dlcImageSizer, NiColor_WHITE, 1.0f);
        BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(dlcPanelBrackets, 3, 1.0f);
    }
    BSGFxShaderFXTarget_EnableShadedBackground(loadPanelBackground, 2, 1.0f);
    if (StartMenuBase_DLC_DataVersion >= 2)
        BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(dlcPanel, 3, 1.0f);
    if (StartMenuBase_DLC_DataVersion >= 3)
        BSGFxShaderFXTarget_CreateAndSetFiltersToColor(modManager, NiColor_WHITE, 1.0f);
    if (StartMenuBase_DLC_DataVersion >= 7)
        BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(modsLoaded, 3, 1.0f);
}
}   // namespace f4m_140bbd240

// @f4 0x140bbe210
// StartMenuBase::SetUpPanelBackground   startmenubase.cpp:94
namespace f4m_140bbe220 {
// StartMenuBase_SetUpPanelBackground: registers a movie clip: appends it to the clip list, sets its property 2 to
// the default value and resets its state.

struct MovieClip
{
    void BSGFxShaderFXTarget_EnableShadedBackground(unsigned int a_property, float a_value);
    void BSGFxShaderFXTarget_SetBackgroundEnabled(bool a_flag);
};

extern float DAT_142c48d60;

struct ClipList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ClipRegistry
{
    void StartMenuBase_SetUpPanelBackground(MovieClip* a_clip);

    unsigned char pad00[0x70];
    ClipList clips;
};

void ClipRegistry::StartMenuBase_SetUpPanelBackground(MovieClip* a_clip)
{
    {
        ClipList* list = &clips;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&list->allocator);
        uint32_t index = list->base.AddUninitialized(functor, list->allocator.capacity, sizeof(MovieClip*));
        new (static_cast<MovieClip**>(list->allocator.data) + index) MovieClip*(a_clip);
    }
    a_clip->BSGFxShaderFXTarget_EnableShadedBackground(2, DAT_142c48d60);
    a_clip->BSGFxShaderFXTarget_SetBackgroundEnabled(false);
}
}   // namespace f4m_140bbe220

// @f4 0x140bbe2a0
// <lambda_c80e109bcd6777220292b07780a22f28>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bbe2b0 {
extern unsigned __int64 DAT_1438ccfd8;

extern "C" void BSResource_Streamer_RescheduleEntry_2(unsigned __int64 aStreamer, void* aEntry, unsigned int aEntryIndex);

// src: PDB 1.10.155 <lambda_c80e109bcd6777220292b07780a22f28>::operator()
// Reschedules the streamer entry currently held for a handle, then returns false.
bool lambda_c80e109b_op_call(const unsigned int* aHandle, void** aEntrySlot)
{
    void* entry = *aEntrySlot;
    if (entry != nullptr)
    {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, entry, (unsigned int)*aHandle);
    }
    return false;
}
}   // namespace f4m_140bbe2b0

// @f4 0x140bbe320
// <lambda_043eda48be15217543e3e80137f3372e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bbe330 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_043eda48_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bbe330

// @f4 0x140bbe3b0
// <lambda_1732baeb09e860b3bb7ca5b62e6c1594>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bbe3c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_1732baeb_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140bbe3c0

// @f4 0x140bbe3d0
// <lambda_1732baeb09e860b3bb7ca5b62e6c1594>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bbe3e0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_1732baeb(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140bbe3e0

// @f4 0x140bbe420
// <lambda_294138917239f5ec15beec955fe13641>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bbe430 {
// A reference-counted engine object: the heap block, the count and the state
// bits packed above them.  The state word is shared with other threads, so it
// is read through a volatile view.  src: reasoned name
struct RefObject {
    void* data;              // 0x00
    int32_t count;           // 0x08
    volatile uint32_t flags; // 0x0c
};

extern unsigned char* DAT_1438ccfd0;
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_2(void* manager, RefObject* object);

// Releases one reference when the object is idle, then reports success.  src: reasoned name
bool RefObject_Release(bool* unused, RefObject** objectPtr)
{
    RefObject* object = *objectPtr;
    unsigned char* manager = DAT_1438ccfd0;
    uint32_t state = object->flags & 0x70000000;
    if ((state + 0xf0000000) & 0xefffffff)
        return true;
    BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, object);
    (void)object->flags;
    return true;
}
}   // namespace f4m_140bbe430

// @f4 0x140bbe470
// <lambda_294138917239f5ec15beec955fe13641>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bbe480 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_29413891(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bbe480

// @f4 0x140bbe4d0
// BSTGlobalEvent::Notify<ColorUpdateEvent>   bstglobalevent.h:86
namespace f4m_140bbe4e0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a64308;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a644e0;
Owner* BSTGlobalEvent_EventSource_ctor(Pool* pool, Part* part);
void BSTEventSource_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify(Item* item)
{
    if (!DAT_145a64308)
        DAT_145a64308 = BSTGlobalEvent_EventSource_ctor(&DAT_145a644e0, &DAT_1458cec18->part);
    BSTEventSource_Notify(&DAT_145a64308->part, item);
}
}   // namespace f4m_140bbe4e0

// @f4 0x140bbe520
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [17]>   bsgfxobject.h:91
namespace f4m_140bbe530 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140bbe530

// @f4 0x140bbe5e0
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [18]>   bsgfxobject.h:91
namespace f4m_140bbe5f0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_2(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140bbe5f0

// @f4 0x140bbe6a0
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [19]>   bsgfxobject.h:91
namespace f4m_140bbe6b0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_3(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140bbe6b0

// @f4 0x140bbe760
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [20]>   bsgfxobject.h:91
namespace f4m_140bbe770 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_4(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140bbe770

// @f4 0x140bbe820
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [23]>   bsgfxobject.h:91
namespace f4m_140bbe830 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_5(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140bbe830

// @f4 0x140bbe8e0
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [27]>   bsgfxobject.h:91
namespace f4m_140bbe8f0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_6(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140bbe8f0

// @f4 0x140bbe9a0
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [28]>   bsgfxobject.h:91
namespace f4m_140bbe9b0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_7(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140bbe9b0

// @f4 0x140bbea60
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [29]>   bsgfxobject.h:91
namespace f4m_140bbea70 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_8(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140bbea70

// @f4 0x140bbeb20
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [35]>   bsgfxobject.h:91
namespace f4m_140bbeb30 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_9(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140bbeb30

// @f4 0x140bbebe0
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [39]>   bsgfxobject.h:91
namespace f4m_140bbebf0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_10(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140bbebf0

// @f4 0x140bbeca0
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [40]>   bsgfxobject.h:91
namespace f4m_140bbecb0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_11(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140bbecb0

// @f4 0x140bbed60
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [41]>   bsgfxobject.h:91
namespace f4m_140bbed70 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_12(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140bbed70

// @f4 0x140bbee20
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [47]>   bsgfxobject.h:91
namespace f4m_140bbee30 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_13(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140bbee30

// @f4 0x140bbeee0
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [57]>   bsgfxobject.h:91
namespace f4m_140bbeef0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_14(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140bbeef0

// @f4 0x140bbefa0
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [12]>   bsgfxobject.h:91
namespace f4m_140bbefb0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_15(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140bbefb0

// @f4 0x140bbf060
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [14]>   bsgfxobject.h:91
namespace f4m_140bbf070 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_16(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140bbf070

// @f4 0x140bbf120
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [15]>   bsgfxobject.h:91
namespace f4m_140bbf130 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_17(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140bbf130

// @f4 0x140bbf290
// StartMenuBase::`scalar deleting destructor'
namespace f4m_140bbf2a0 {
extern "C" void StartMenuBase_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *StartMenuBase_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::StartMenuBase_scalar_deleting_destructor(unsigned int flag)
{
    StartMenuBase_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140bbf2a0

// @f4 0x140bbf310
// BSTEventSource<ColorUpdateEvent>::Notify   bstevent.h:207
namespace f4m_140bbf320 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140bbf320Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140bbf320Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140bbf320;
class Unknown140bbf320;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140bbf320 {
public:
    virtual ~UnknownSink140bbf320();
    virtual int ProcessEvent(const UnknownEvent140bbf320* event, Unknown140bbf320* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140bbf320 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140bbf320*> sinks;
    BSTArray<UnknownSink140bbf320*> pendingRegisters;
    BSTArray<UnknownSink140bbf320*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140bbf320* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140bbf320::BSTEventSource_Notify(const UnknownEvent140bbf320* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140bbf320

// @f4 0x142a8aa80
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a8aa90 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a8aa90

// @f4 0x142a8aab0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a8aac0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a8aac0

// @f4 0x142a8aac0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a8aad0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8aad0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a8aad0

// @f4 0x142a8ab10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a8ab20 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a8ab20

// @f4 0x142a8ab20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a8ab30 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a8ab30

// @f4 0x142a8ab30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a8ab40 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a8ab40

// @f4 0x142a8ab40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a8ab50 {
extern float DEG_1_f;
extern float DEG_15_f;

// Static initializer: derives a scaled value from another static float.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a8ab50

// @f4 0x142a8ab60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a8ab70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a8ab70

// @f4 0x142a8ab80
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a8ab90 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a8ab90

// @f4 0x142a8ab90
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a8aba0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a8aba0

// @f4 0x142a8abb0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a8abc0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a8abc0

// @f4 0x142a8abd0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a8abe0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a8abe0

// @f4 0x142a8abf0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a8ac00 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a8ac00

// @f4 0x142a8ae50
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a8ae60 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a68b34;
extern float DAT_145a68b38;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a68b34 = fBS2HkScaleSC_f;
    DAT_145a68b38 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a8ae60

// @f4 0x142a8ae80
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a8ae90 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a68b24;
extern float DAT_145a68b28;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a68b24 = fHk2BSScaleSC;
    DAT_145a68b28 = fHk2BSScaleSC;
}
}   // namespace f4m_142a8ae90

// @f4 0x142bd00a0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd00b0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bd00b0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd00b0

// @f4 0x142bd0100
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd0110 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd0110

// @f4 0x142bd0110
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd0120 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd0120

// @f4 0x142bd0120
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd0130 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd0130
