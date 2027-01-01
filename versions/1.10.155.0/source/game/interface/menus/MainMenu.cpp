#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"
#include <stdio.h>
#include "MemoryManager.h"
#include <functional>
#include <vector>
#include <string.h>
#include <memory>
#include <xutility>
#include "BSFixedString.h"

// @f4 0x14129fe80
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14129fe90 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14129fe90

// @f4 0x14129fed0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14129fee0 {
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
}   // namespace f4m_14129fee0

// @f4 0x1412a05b0
// MainMenu::~MainMenu   mainmenu.cpp:1338
namespace f4m_1412a05c0 {
struct MenuResource;
struct MenuResourceBinding
{
    MenuResource* resource;
    void* resourceSource;
    const char* resourceName;
};

struct MenuEventDispatcher;
struct MenuOpenCloseSink
{
    const void* vtable;
};

struct MenuEventRegistry;
struct MenuServices;
struct MenuCatalog;
struct MenuItemTable;

extern const void* DAT_142d8ad48;
extern const void* DAT_142d8ae18;
extern const void* DAT_142d8ae68;
extern const void* DAT_142cb9d28;
extern MenuServices* pMoviePlayer;
extern MenuCatalog* DAT_145a5f890;
extern MenuEventRegistry* DAT_1458d0898;

void LoginFunctions_Cleanup();
void MoviePlayer_Stop(MenuServices* services);
void AppResourceCaching_Pause();
void BackgroundScreenModel_Hide(MenuCatalog* catalog);
void BSScaleformExternalTexture_SetTexture(MenuResourceBinding* binding, MenuResource* resource);
void BSTEventSource_UnregisterSink(MenuEventDispatcher* dispatcher, MenuOpenCloseSink* sink);
void BSScaleformExternalTexture_dtor(MenuResourceBinding* binding);
void BSTScatterTableBase_dtor(MenuItemTable* items);

struct MainMenu
{
    const void* vtable;
    void* referenceState;
    const void* inputHandlerVtable;

    MenuOpenCloseSink* OpenCloseSink() { return reinterpret_cast<MenuOpenCloseSink*>(Bytes() + 0x228); }
    MenuItemTable* Items() { return reinterpret_cast<MenuItemTable*>(Bytes() + 0x240); }
    MenuResourceBinding* Bindings() { return reinterpret_cast<MenuResourceBinding*>(Bytes() + 0x280); }

    void MainMenu_dtor();

private:
    char* Bytes() { return reinterpret_cast<char*>(this); }
};

void StartMenuBase_dtor(MainMenu* menu);

void MainMenu::MainMenu_dtor()
{
    vtable = &DAT_142d8ad48;
    inputHandlerVtable = &DAT_142d8ae18;
    OpenCloseSink()->vtable = &DAT_142d8ae68;

    LoginFunctions_Cleanup();
    if (pMoviePlayer)
        MoviePlayer_Stop(pMoviePlayer);
    AppResourceCaching_Pause();
    BackgroundScreenModel_Hide(DAT_145a5f890);

    BSScaleformExternalTexture_SetTexture(Bindings(), 0);
    MenuEventDispatcher* dispatcher =
        reinterpret_cast<MenuEventDispatcher*>(reinterpret_cast<char*>(DAT_1458d0898) + 0x18);
    BSTEventSource_UnregisterSink(dispatcher, OpenCloseSink());

    const int childBindingCount = 14;
    MenuResourceBinding* binding = Bindings() + 1 + childBindingCount;
    for (int remaining = childBindingCount - 1; remaining >= 0; --remaining)
        BSScaleformExternalTexture_dtor(--binding);

    BSScaleformExternalTexture_dtor(Bindings());
    BSTScatterTableBase_dtor(Items());
    OpenCloseSink()->vtable = &DAT_142cb9d28;
    StartMenuBase_dtor(this);
}
}   // namespace f4m_1412a05c0

// @f4 0x1412a06b0
// MainMenu::MapCodeObjectFunctions   mainmenu.cpp:1845
namespace f4m_1412a06c0 {
void StartMenuBase_MapCodeObjectFunctions();
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(char*, const char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MainMenu_MapCodeObjectFunctions(char* arg0)
{
    StartMenuBase_MapCodeObjectFunctions();
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "ShowCreditMenu", 0x35);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "ShowChangeUser", 0x36);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "ShowPlatformHelp", 0x37);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "IsDLCReady", 0x39);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "PopulateDLCList", 0x3A);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "PurchaseDLC", 0x3B);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "DeleteDLC", 0x3C);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "ReturnFromDLC", 0x3D);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "InitLoginObject", 0x3E);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "CClubBlockedByPermissions", 0x3F);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "CClubBlockedByBnet", 0x40);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "ModsBlockedByBnet", 0x41);
}
}   // namespace f4m_1412a06c0

// @f4 0x1412a0e10
// MainMenu::AdvanceMovie   mainmenu.cpp:1400
namespace f4m_1412a0e20 {
// A Bink movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie plays.  src: PC_PDB_2019 (struct name); layout src: reasoned (32 bytes, flags at +18)
    struct PlaybackSettings {
        // Movie::PlaybackSettings::Create  // src: PC_PDB_2019 0x142483730
        static PlaybackSettings Movie_PlaybackSettings_Create(char* name, unsigned char type, char* suffix, unsigned int language);

        uint64_t unknown00[3];
        uint8_t unknownFlag0 : 1;
        uint8_t bLoop : 1;          // src: reasoned
        uint8_t unknownFlag2 : 1;
        uint8_t bSkippable : 1;     // src: reasoned
        uint8_t unknownFlags : 4;
        uint8_t pad19[7];
    };
};

// A movie being played.  src: reasoned (the state at +30)
struct PlayingMovie {
    uint8_t pad00[0x30];
    int state;                      // +30, 2 while it plays
};

// Plays Bink movies.  src: PC_PDB_2019 (class name); layout src: reasoned (the playing movie at +18)
class MoviePlayer {
public:
    // src: PC_PDB_2019 (bound name)
    bool PlayBackground(const Movie::PlaybackSettings& settings);

    uint8_t pad00[0x18];
    PlayingMovie* currentMovie;     // +18
};
// The movie player.  src: reasoned
extern MoviePlayer* pMoviePlayer;

// System information.  src: PC_PDB_2019 (class name); layout src: reasoned (a flag at +E4)
class BSSystemUtility {
public:
    // src: PC_PDB_2019 (bound name)
    static BSSystemUtility& QInstance();
    uint8_t pad00[0xe4];
    bool unknownE4;                 // +E4
};

// A sound category.  src: PC_PDB_2019 (class name)
class BSISoundCategory {
public:
    virtual ~BSISoundCategory();
};
// A form.  src: PC_PDB_2019 (class name); layout src: reasoned (0x20 bytes)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x18];
};
// A form's name.  src: PC_PDB_2019 (class name); layout src: reasoned (0x10 bytes)
class TESFullName {
public:
    virtual ~TESFullName();
    const char* fullName;
};
// A sound category form.  src: PC_PDB_2019 (class name); bases src: reasoned (the category at +30)
class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory {
};
// The game's audio.  src: PC_PDB_2019 (namespace name)
namespace BGSAudio {
    // BGSAudio::QMasterSoundCategory  // src: PC_PDB_2019 0x14082fc20
    BGSSoundCategory* BGSAudio_QMasterSoundCategory();
}

// A handle on a playing sound.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BSSoundHandle {
public:
    // BSSoundHandle::IsValid  // src: PC_PDB_2019 0x141ac81f0
    bool BSSoundHandle_IsValid() const;
    // src: PC_PDB_2019 (bound name)
    void SetSoundCategory(const BSISoundCategory* category, unsigned short fadeTime);

    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};
// The main menu's music.  src: reasoned
extern BSSoundHandle nsMainMenu_hMainMenuMusicHandle;
// The music's category was set.  src: reasoned
extern bool nsMainMenu_MusicCategoryApplied;

// src: PC_PDB_2019 (bound names)
extern SettingT<INISettingCollection> uMainMenuDelayBeforeAllowSkip;
extern SettingT<INISettingCollection> bTEMPEnableMainMenuBink;
extern SettingT<INISettingCollection> bPlayMainMenuMusic;

// The main menu's music.  src: PC_PDB_2019 (namespace name)
namespace nsMainMenu {
    // src: PC_PDB_2019 (bound name)
    void TriggerMainMenuMusic();
}
// The Bethesda.net login.  src: PC_PDB_2019 (namespace name)
namespace LoginFunctions {
    // src: PC_PDB_2019 (bound name)
    void Update();
}
// The game's main loop.  src: PC_PDB_2019 (class name)
class Main {
public:
    // src: PC_PDB_2019 (bound name)
    static bool GetCanLoad();
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void ProcessMessage();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText();
    virtual void SetIsTopButtonBar(bool isTopButtonBar);
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool pauseMenuShowing);
    virtual bool CanHandleWhenDisabled();
    virtual bool OnButtonEventRelease();
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The base of the main and pause menus.  src: PC_PDB_2019 (class name and virtual order)
class StartMenuBase : public GameMenuBase {
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void DoLoadGame(int saveIndex);

    uint8_t pad08[0x218];
    bool unknown220;                 // +220, src: reasoned
    uint8_t pad221[7];
};

struct MenuOpenCloseEvent;

// A receiver of one event type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// The main menu.  src: PC_PDB_2019 (class name and layout)
class MainMenu : public StartMenuBase, public BSTEventSink<MenuOpenCloseEvent> {
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

protected:
    // src: PC_PDB_2019 (bound names)
    void StartNewGame();
    void ContinueLastSavedGame();

private:
    void InvokeSetAllowSkip(bool allowSkip, bool binkPlaying);
    void ShowMenu();

public:
    uint8_t pad230[0x38];
    unsigned __int64 CreationTime;   // +268
    int iQueuedLoadIndex;            // +270
    bool bChoseContinue;             // +274
    bool bQueueStartNewGame;         // +275
    bool bQueueContinueGame;         // +276
    bool bCreditScreen;              // +277
    bool UserEngaged;                // +278
    bool bMainBinkShown;             // +279
    bool bAllowSkip;                 // +27A
};

// Advances the main menu: lets the intro be skipped after a delay, starts the looping background movie and the music,
// then starts a pending load, new game or continue, and sets the music's sound category once.
// src: PC_PDB_2019 0x1412a0e20
void MainMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    StartMenuBase::AdvanceMovie(afTimeDelta, auiTime);
    if (CreationTime == 0) {
        CreationTime = auiTime;
    } else if (!BSSystemUtility::QInstance().unknownE4 && !bAllowSkip
               && auiTime - CreationTime >= uMainMenuDelayBeforeAllowSkip.uValue.u) {
        bAllowSkip = true;
        InvokeSetAllowSkip(true, bMainBinkShown);
    }
    if (bTEMPEnableMainMenuBink.uValue.b
        && !(pMoviePlayer->currentMovie && pMoviePlayer->currentMovie->state == 2) && !bMainBinkShown) {
        Movie::PlaybackSettings settings;
        settings = Movie::PlaybackSettings::Movie_PlaybackSettings_Create(const_cast<char*>("MainMenuLoop.bk2"), 0x30, 0, 1);
        settings.bLoop = 1;
        settings.unknownFlag2 = 1;
        pMoviePlayer->PlayBackground(settings);
        bMainBinkShown = true;
        if (!BSSystemUtility::QInstance().unknownE4) {
            InvokeSetAllowSkip(true, true);
        }
    }
    if (bMainBinkShown && bPlayMainMenuMusic.uValue.b && !nsMainMenu_hMainMenuMusicHandle.BSSoundHandle_IsValid()) {
        nsMainMenu::TriggerMainMenuMusic();
    }
    LoginFunctions::Update();
    if (Main::GetCanLoad()) {
        if (iQueuedLoadIndex >= 0) {
            DoLoadGame(iQueuedLoadIndex);
            iQueuedLoadIndex = -1;
            ShowMenu();
        } else if (bQueueStartNewGame) {
            bQueueStartNewGame = false;
            StartNewGame();
        } else if (bQueueContinueGame) {
            bQueueContinueGame = false;
            ContinueLastSavedGame();
        }
    }
    if (unknown220 && !nsMainMenu_MusicCategoryApplied) {
        nsMainMenu_hMainMenuMusicHandle.SetSoundCategory(BGSAudio::BGSAudio_QMasterSoundCategory(), 1000);
        nsMainMenu_MusicCategoryApplied = true;
    }
}
}   // namespace f4m_1412a0e20

// @f4 0x1412a1ca0
// MainMenu::OpenMainMenu   mainmenu.cpp:2368
namespace f4m_1412a1cb0 {
extern "C" uint8_t nsMainMenu_bInitialLoad;
extern "C" uint8_t LoadingMenu_bLoadingToMainMenu_S;
extern "C" void* StartMenuBase_pMenu_S;
extern "C" void* DAT_1458d0ac8;
extern "C" void* InterfaceStrings_QMainMenu();
extern "C" void UIMessageQueue_AddMessage(void* a, void* b, uint32_t c);

extern "C" void MainMenu_OpenMainMenu(uint8_t value)
{
    nsMainMenu_bInitialLoad = value;
    if (StartMenuBase_pMenu_S == nullptr) {
        void* rbx = DAT_1458d0ac8;
        void* rax = InterfaceStrings_QMainMenu();
        UIMessageQueue_AddMessage(rbx, rax, 1);
        LoadingMenu_bLoadingToMainMenu_S = 1;
    }
}
}   // namespace f4m_1412a1cb0

// @f4 0x1412a1cf0
// MainMenu::OpenMainMenuAfterInstallScreen   mainmenu.cpp:2381
namespace f4m_1412a1d00 {
extern bool nsMainMenu_bInitialLoad;
extern uint8_t MainMenu_bShowIntroBink;
extern void* DAT_1458d0ac8;
extern void* StartMenuBase_pMenu_S;
extern bool LoadingMenu_bLoadingToMainMenu_S;

void* InterfaceStrings_QMainMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void MainMenu_OpenMainMenuAfterInstallScreen()
{
    nsMainMenu_bInitialLoad = true;
    MainMenu_bShowIntroBink = 0;
    if (StartMenuBase_pMenu_S == 0) {
        void* value = DAT_1458d0ac8;
        UIMessageQueue_AddMessage(value, InterfaceStrings_QMainMenu(), 1);
        LoadingMenu_bLoadingToMainMenu_S = true;
    }
}
}   // namespace f4m_1412a1d00

// @f4 0x1412a1d50
// MainMenu::ProcessEvent   mainmenu.cpp:2541
namespace f4m_1412a1d60 {
class BSFixedString;
class BSSoundHandle;
class BSSystemUtility;
class MainMenu;
namespace BSPlatform {
class BSBethesdaPlatform;
namespace BizInt {
enum ClientTrackingEventType {};
}
}
namespace Scaleform {
namespace GFx {
class Value;
}
}
namespace InterfaceStrings { BSFixedString const & QConsoleNativeUIMenu(); }
namespace InterfaceStrings { BSFixedString const & QCreationClubMenu(); }
uint32_t MainMenu_ProcessEvent(uint8_t *self,uint8_t *a1,uint8_t *a2);
namespace BSPlatform {
class BSBethesdaPlatform {
public:
    void SubmitBizIntClientTrackingEvent(BSPlatform::BizInt::ClientTrackingEventType);
};
}
namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface;
    class ObjectInterface {
    public:
        bool Invoke(void *, Scaleform::GFx::Value *, char const *, Scaleform::GFx::Value const *, unsigned __int64, bool);
    };
};
}
}
class BSSoundHandle {
public:
    bool FadeOutAndRelease(unsigned short);
};
class BSSystemUtility {
public:
    static BSSystemUtility & QInstance();
    bool GetUserSignedIn() const;
};
class MainMenu {
    friend uint32_t MainMenu_ProcessEvent(uint8_t *self,uint8_t *a1,uint8_t *a2);
public:
    void UpdateDLCList(bool);
protected:
    void ShowGamerTagAndIcon(bool);
    void EnableModManagerMusic(bool);
};

extern uint8_t * DAT_143808a30;
extern uint16_t DAT_143808a48;
extern uint16_t DAT_143808a60;
extern uint8_t nsMainMenu_hMainMenuMusicHandle;
extern uint8_t * DAT_145a679f0;
extern uint8_t nsMainMenu_MusicCategoryApplied;
extern uint16_t nsMainMenu_MainMusicAttenuation;
extern uint8_t nsMainMenu_strMainMenuMusicFilename;
bool BSStringT_Set(uint8_t *, char *, uint64_t);

uint32_t MainMenu_ProcessEvent(uint8_t *self,uint8_t *a1,uint8_t *a2)
{
    uint8_t MVar1;
    bool v2;
    uint8_t *v3;
    uint8_t *this_00;

    v3 = ((uint8_t *)&(InterfaceStrings::QConsoleNativeUIMenu()));
    if (*(int64_t *)a1 == *(int64_t *)v3) {
        MVar1 = *(uint8_t *)(a1 + 8);
        self[0x54] = MVar1;
        if (MVar1 == (uint8_t)0x0) {
            ((MainMenu *)(self + -0x228))->UpdateDLCList(false);
            return 0;
        }
    }
    else {
        v3 = ((uint8_t *)&(InterfaceStrings::QCreationClubMenu()));
        if (*(int64_t *)a1 == *(int64_t *)v3) {
            if ((a1[8] != (uint8_t)0x0) && (((MainMenu *)(self + -0x228))->EnableModManagerMusic(true), a1[8] != (uint8_t)0x0)) {
                return 0;
            }
            this_00 = ((uint8_t *)&(BSSystemUtility::QInstance()));
            v2 = ((BSSystemUtility *)(this_00))->GetUserSignedIn();
            if (v2) {
                ((MainMenu *)(self + -0x228))->ShowGamerTagAndIcon(true);
                ((Scaleform::GFx::Value::ObjectInterface *)(*(uint8_t **)(self + -0x208)))->Invoke((void *)(*(uint8_t **)(self + -0x1f8)), (Scaleform::GFx::Value *)((uint8_t *)0x0), (char const *)("ReturnToMainState"), (Scaleform::GFx::Value const *)((uint8_t *)0x0), 0, (*(uint32_t *)(self + -0x200) & 0x8f) == 10);
            }
            ((BSSoundHandle *)((uint8_t *)&nsMainMenu_hMainMenuMusicHandle))->FadeOutAndRelease(DAT_143808a48);
            nsMainMenu_MusicCategoryApplied = 0;
            BSStringT_Set((uint8_t *)&nsMainMenu_strMainMenuMusicFilename, (char *)(DAT_143808a30),0);
            nsMainMenu_MainMusicAttenuation = DAT_143808a60;
            ((BSPlatform::BSBethesdaPlatform *)(DAT_145a679f0))->SubmitBizIntClientTrackingEvent((BSPlatform::BizInt::ClientTrackingEventType)(0));
        }
    }
    return 0;
}
}   // namespace f4m_1412a1d60

// @f4 0x1412a1e90
// MainMenu::UpdateDLCList   mainmenu.cpp:2571
namespace f4m_1412a1ea0 {
struct MovieValue {
    void* data;
    uint32_t type;
    bool NeedsRelease() const { return ((type >> 6) & 1) != 0; }
};

struct CallTarget {
    char pad[0x20];
    void* movie;
    uint32_t flags;
    char pad2[4];
    void* object;
};

union ArgSlot {
    uint8_t flag;
    uint64_t raw;
    uint64_t wide[2];
};

void Value_ObjectInterface_Invoke(void* movie, void* object, void* unused, const char* name, MovieValue* result, uint64_t argc, bool isBool);
void Value_ObjectInterface_ObjectRelease(void* data, MovieValue* value, uint64_t arg);

// Calls the "updateDLCList" movie method with the given flag.
void MainMenu_UpdateDLCList(CallTarget* self, bool flag)
{
    ArgSlot arg;
    arg.flag = flag;
    MovieValue result;
    result.data = 0;
    result.type = 2;
    bool isBool = (self->flags & 0x8f) == 10;
    Value_ObjectInterface_Invoke(self->movie, self->object, 0, "updateDLCList", &result, 1, isBool);
    if (result.NeedsRelease()) {
        Value_ObjectInterface_ObjectRelease(result.data, &result, arg.raw);
    }
}
}   // namespace f4m_1412a1ea0

// @f4 0x1412a2270
// MainMenu::DoLoadGame   mainmenu.cpp:2343
namespace f4m_1412a2280 {
struct Object;

struct Object
{
	char pad00[0x230];
	unsigned int u230;
};

extern unsigned __int64 DAT_1459da208;
void AppResourceCaching_Pause();
void Main_DoBeforeNewOrLoad();
void UISaveLoadManager_LoadSavedGame(unsigned __int64, unsigned int);

void MainMenu_DoLoadGame(Object* apThis, unsigned int auiArg1)
{
	AppResourceCaching_Pause();
	apThis->u230 = 3;
	Main_DoBeforeNewOrLoad();
	UISaveLoadManager_LoadSavedGame(DAT_1459da208, (unsigned int)auiArg1);
}
}   // namespace f4m_1412a2280

// @f4 0x1412a22c0
// MainMenu::GetIsMenuReady   mainmenu.cpp:2455
namespace f4m_1412a22d0 {
extern uint8_t nsMainMenu_MenuReadyForInput;

uint32_t MainMenu_GetIsMenuReady()
{
    return nsMainMenu_MenuReadyForInput;
}
}   // namespace f4m_1412a22d0

// @f4 0x1412a22d0
// MainMenu::CreateContinueConfirmation   mainmenu.cpp:2313
namespace f4m_1412a22e0 {
void Value_ObjectInterface_Invoke(char*, char*, uint32_t, const char*, char*, char*, uint8_t);
extern char* StartMenuBase_pMenu_S;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MainMenu_CreateContinueConfirmation()
{
    char* value1 = StartMenuBase_pMenu_S;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((value1 + 0x28));
    char* value3 = *reinterpret_cast<char**>((value1 + 0x30));
    char* value4 = *reinterpret_cast<char**>((value1 + 0x20));
    uint32_t value5 = value2 & 0x8f;
    bool value6 = value5 == 0xA;
    Value_ObjectInterface_Invoke(value4, value3, 0, "ConfirmContinue", 0, 0, value6);
}
}   // namespace f4m_1412a22e0

// @f4 0x1412a2320
// MainMenu::ContinueLastSavedGame   mainmenu.cpp:2320
namespace f4m_1412a2330 {
struct Object;

struct Object
{
	char pad00[0x230];
	unsigned int u230;
	char pad234[0x40];
	unsigned char u274;
};

extern unsigned __int64 DAT_1459da208;
extern unsigned char Main_bGameSystemsShouldUpdate;
unsigned char UISaveLoadManager_ContinueLastSavedGame(unsigned __int64);
void AppResourceCaching_Pause();
unsigned __int64 Main_DoBeforeNewOrLoad();
unsigned __int64 InterfaceStrings_QRefreshMenu();
unsigned __int64 InterfaceStrings_QMainMenu();
void BSUIMessageData_SendUIStringBoolMessage(unsigned __int64, unsigned int, unsigned __int64, unsigned char);
void UISaveLoadManager_ResetSaveList(unsigned __int64);

void MainMenu_ContinueLastSavedGame(Object* apThis)
{
	apThis->u274 = 1;
	unsigned char r0 = UISaveLoadManager_ContinueLastSavedGame(DAT_1459da208);
	if ((unsigned char)r0)
	{
	apThis->u230 = 2;
	AppResourceCaching_Pause();
	unsigned __int64 r2 = Main_DoBeforeNewOrLoad();
	unsigned __int64 v0 = r2;
	Main_bGameSystemsShouldUpdate = 1;
	return;
	}
	unsigned __int64 r3 = InterfaceStrings_QRefreshMenu();
	unsigned __int64 v1 = r3;
	unsigned __int64 r4 = InterfaceStrings_QMainMenu();
	BSUIMessageData_SendUIStringBoolMessage(r4, 0, v1, 1);
	UISaveLoadManager_ResetSaveList(DAT_1459da208);
}
}   // namespace f4m_1412a2330

// @f4 0x1412a23d0
// MainMenu::StartNewGame   mainmenu.cpp:2265
namespace f4m_1412a23e0 {
struct Form_1412a23e0 {
    uint8_t unk00[0x1a];
    uint8_t type;                   // 0x1a
};

struct Player_1412a23e0 {
    uint8_t unk000[0xe02];
    uint8_t unkE02Bits0 : 6;
    bool flagged : 1;               // bit 6 of 0xE02
    uint8_t unkE02Bit7 : 1;
};

struct Screen_1412a23e0 {
    uint8_t unk000[0x230];
    uint32_t state;                 // 0x230
};

extern const char* DAT_143808a00;
extern const char DAT_142d8b408[];
extern uint8_t Main_bGameSystemsShouldUpdate;
extern uint8_t EyeTrackingService_bLookAtCamera;
extern uint8_t MainMenu_bNewGameSelected;
extern void* DAT_1458cf080;
extern Player_1412a23e0* pPlayer;
extern void* pSaveLoadManager;

void Main_DoBeforeNewOrLoad(Screen_1412a23e0* screen);
Form_1412a23e0* TESForm_GetFormByNumericID(uint32_t formId);
bool TESQuest_EnsureQuestStarted(Form_1412a23e0* form, uint8_t* flag, bool option);
bool TESDataHandler_CheckModsLoaded(void* manager, void* unused);
void BGSSaveLoadManager_CreateNewPlayerID(void* object);
void SendHUDMessage_ShowHUD();

void MainMenu_StartNewGame(Screen_1412a23e0* screen)
{
    Main_DoBeforeNewOrLoad(screen);
    Main_bGameSystemsShouldUpdate = 1;
    uint32_t formId = 0;
    sscanf_s(DAT_143808a00, DAT_142d8b408, &formId);
    Form_1412a23e0* form = TESForm_GetFormByNumericID(formId);
    if (form && form->type == 0x50) {
        uint8_t flag = 0;
        if (TESQuest_EnsureQuestStarted(form, &flag, true)) {
            Player_1412a23e0* player = pPlayer;
            player->flagged = TESDataHandler_CheckModsLoaded(DAT_1458cf080, 0);
            BGSSaveLoadManager_CreateNewPlayerID(pSaveLoadManager);
            SendHUDMessage_ShowHUD();
            screen->state = 1;
        }
    }
    MainMenu_bNewGameSelected = 1;
    EyeTrackingService_bLookAtCamera = 1;
}
}   // namespace f4m_1412a23e0

// @f4 0x1412a24c0
// MainMenu::ShowGamerTagAndIcon   mainmenu.cpp:1820
namespace f4m_1412a24d0 {
void Value_ObjectInterface_ObjectAddRef(void* pInterface, void* pValue, void* pData);
void Value_ObjectInterface_ObjectRelease(void* pInterface, void* pValue, void* pData);

// Scaleform::GFx::Value (engine layout): object interface, value type, string/number
// storage and auxiliary data.
class GFxValue
{
public:
    enum ValueType
    {
        kUndefined,
        kNull,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kString,
        kStringW,
        kObject,
        kArray,
        kDisplayObject,
        kClosure,
        kOrphanedBit = 1 << 5,
        kManagedBit = 1 << 6,
        kConvertBit = 1 << 7,
        kTypeMask = kConvertBit | 0x0F
    };

    union ValueUnion
    {
        const char* pString;
        void* pStringManaged;
        void* data;
    };

    GFxValue() : pObjectInterface(nullptr), Type(kUndefined) { mValue.data = nullptr; }

    void* pObjectInterface;
    unsigned int Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

struct BSScaleformExternalTexture
{
    unsigned char reserved[0x18];
};

class MainMenu
{
public:
    unsigned char reserved00[0x20];
    GFxValue MenuObj;
    unsigned char reserved40[0x240];
    BSScaleformExternalTexture GamerIconTexture;
    unsigned char reserved298[0x150];

protected:
    void ShowGamerTagAndIcon(bool abShow);  // src: PC_PDB_2019 0x1412a24d0
};

struct BSSystemUtility;

struct AutoScrapBuffer
{
    void* pPtr;
};

class BSFixedString
{
public:
    const char* pString;
};

struct NiTexture
{
    unsigned char reserved[0x38];
    void* pRendererTexture;
};

extern const char DAT_142c4bb83[];
extern const char DAT_142d8b248[];
extern const char* DAT_143808ad8;
extern unsigned char BSGraphics_gRenderer[];

BSSystemUtility* BSSystemUtility_QInstance();
void MemoryManager_AutoScrapBuffer_ctor(AutoScrapBuffer* buffer);
void MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* buffer);
BSFixedString* BSFixedString_ctor(BSFixedString* name, const char* text);
void BSFixedString_dtor(BSFixedString* name);
NiTexture* NiTexture_CreateEmpty(BSFixedString* name, bool a2, bool a3);
void* BSGraphics_Renderer_CreateTextureFromBuffer(void* renderer, int width, int height, const void* pixels, bool a5, bool a6,
                    int usage, int format, bool a9);
void Value_ObjectInterface_Invoke(void* pInterface, void* pData, void* pResult, const char* pName,
                   const GFxValue* pArgs, unsigned __int64 numArgs, bool isDisplayObject);
void BSScaleformExternalTexture_SetTexture(BSScaleformExternalTexture* texture, NiTexture* source);
void BSSystemUtility_GetUserNameA(BSSystemUtility* utility, char* name, unsigned int capacity);
bool BSSystemUtility_GetUserIcon(BSSystemUtility* utility, AutoScrapBuffer* pixels, int* width, int* height);

void MainMenu::ShowGamerTagAndIcon(bool abShow)
{
    GFxValue GamerTagParams;

    GamerTagParams.mValue.pString = DAT_142c4bb83;
    GamerTagParams.pObjectInterface = nullptr;
    GamerTagParams.Type = GFxValue::kString;
    if (abShow) {
        char cGamerTag[0x100];

        BSSystemUtility_GetUserNameA(BSSystemUtility_QInstance(), cGamerTag, 0x100);

        GFxValue val;
        val.Type = GFxValue::kString;
        val.pObjectInterface = nullptr;
        val.mValue.pString = cGamerTag;

        if (((unsigned char)(GamerTagParams.Type >> 6) & 1) != 0) {
            Value_ObjectInterface_ObjectRelease(GamerTagParams.pObjectInterface, &GamerTagParams,
                          GamerTagParams.mValue.data);
            GamerTagParams.pObjectInterface = nullptr;
        }
        GamerTagParams.Type = val.Type;
        GamerTagParams.mValue = val.mValue;
        GamerTagParams.DataAux = val.DataAux;
        if (((unsigned char)(val.Type >> 6) & 1) != 0) {
            GamerTagParams.pObjectInterface = val.pObjectInterface;
            Value_ObjectInterface_ObjectAddRef(GamerTagParams.pObjectInterface, &GamerTagParams,
                          GamerTagParams.mValue.data);
        }
        if (((unsigned char)(val.Type >> 6) & 1) != 0)
            Value_ObjectInterface_ObjectRelease(val.pObjectInterface, &val, val.mValue.data);

        int width = 0;
        int height = 0;
        AutoScrapBuffer image;
        MemoryManager_AutoScrapBuffer_ctor(&image);
        if (BSSystemUtility_GetUserIcon(BSSystemUtility_QInstance(), &image, &width, &height)) {
            BSFixedString textureName;
            BSFixedString* name = BSFixedString_ctor(&textureName, DAT_143808ad8);
            NiTexture* texture = NiTexture_CreateEmpty(name, false, false);
            BSFixedString_dtor(&textureName);
            texture->pRendererTexture = BSGraphics_Renderer_CreateTextureFromBuffer(
                BSGraphics_gRenderer, width, height, image.pPtr, false, false, 0, 0x1C, false);
            BSScaleformExternalTexture_SetTexture(&this->GamerIconTexture, texture);
        }
        MemoryManager_AutoScrapBuffer_dtor(&image);
    }

    Value_ObjectInterface_Invoke(this->MenuObj.pObjectInterface, this->MenuObj.mValue.pStringManaged, nullptr,
                  DAT_142d8b248, &GamerTagParams, 1,
                  (this->MenuObj.Type & GFxValue::kTypeMask) == GFxValue::kDisplayObject);

    if (((unsigned char)(GamerTagParams.Type >> 6) & 1) != 0)
        Value_ObjectInterface_ObjectRelease(GamerTagParams.pObjectInterface, &GamerTagParams,
                      GamerTagParams.mValue.data);
}
}   // namespace f4m_1412a24d0

// @f4 0x1412a26e0
// MainMenu::UserValidatedCB   mainmenu.cpp:1491
namespace f4m_1412a26f0 {
char* InterfaceStrings_QMainMenu();
void BSUIMessageData_SendUIStringBoolMessage(char*, uint32_t, char*, uint8_t);
extern char MainMenu_ValidateUserFinishedFS[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MainMenu_UserValidatedCB(uint8_t arg0)
{
    char* result1 = InterfaceStrings_QMainMenu();
    BSUIMessageData_SendUIStringBoolMessage(result1, 6, MainMenu_ValidateUserFinishedFS, arg0);
}
}   // namespace f4m_1412a26f0

// @f4 0x1412a2720
// MainMenu::LoadSavesCB   mainmenu.cpp:1498
namespace f4m_1412a2730 {
char* InterfaceStrings_QMainMenu();
void BSUIMessageData_SendUIStringBoolMessage(char*, uint32_t, char*, uint8_t);
extern char MainMenu_LoadSaveListFinishedFS[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MainMenu_LoadSavesCB(uint8_t arg0)
{
    char* result1 = InterfaceStrings_QMainMenu();
    BSUIMessageData_SendUIStringBoolMessage(result1, 6, MainMenu_LoadSaveListFinishedFS, arg0);
}
}   // namespace f4m_1412a2730

// @f4 0x1412a2760
// MainMenu::SaveSettings_Derived   mainmenu.cpp:2527
namespace f4m_1412a2770 {
void PlayerCharacter_SetDifficultyLevel(char*, uint32_t, uint32_t, uint32_t);
extern char* pPlayer;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MainMenu_SaveSettings_Derived(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x1FC));
    if (value1 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x1F8));
        char* value3 = pPlayer;
        PlayerCharacter_SetDifficultyLevel(value3, value2, 0, 0);
        uint8_t value5 = *reinterpret_cast<uint8_t*>((arg0 + 0x1FC));
        if (value5 != 0) {
            *reinterpret_cast<uint8_t*>((arg0 + 0x1FC)) = 0;
        }
    }
}
}   // namespace f4m_1412a2770

// @f4 0x1412a27b0
// MainMenu::EnableModManagerMusic   mainmenu.cpp:2578
namespace f4m_1412a27c0 {
struct BSSoundHandle140000000
{
    uint8_t data[0x10];
};

struct BSString140000000
{
    uint8_t data[0x10];
};

struct MainMenuMusicPlatform140000000
{
    uint8_t data[0x10];
};

struct MainMenu140000000
{
    uint8_t data[0x1000];
};

extern BSSoundHandle140000000 nsMainMenu_hMainMenuMusicHandle;
extern uint16_t DAT_143808a48;
extern uint8_t nsMainMenu_MusicCategoryApplied;
extern BSString140000000 nsMainMenu_strMainMenuMusicFilename;
extern uint16_t nsMainMenu_MainMusicAttenuation;
extern uint16_t DAT_143808a78;
extern const char* DAT_143808a30;
extern uint16_t DAT_143808a60;
extern MainMenuMusicPlatform140000000* DAT_145a679f0;
extern uint8_t DAT_140000000[];

extern "C" bool BSSoundHandle_FadeOutAndRelease(void* handle, uint16_t sound);
extern "C" uint32_t BSRandom_UnsignedInt(uint32_t minValue, uint32_t maxValue);
extern "C" bool BSStringT_Set(void* target, const char* value, size_t length);
extern "C" void* BSStringT_op_add(void* target, const char* value);
extern "C" void BSPlatform_BSBethesdaPlatform_SubmitBizIntClientTrackingEvent(void* platform, uint32_t eventType);

class MainMenu
{
public:
    void EnableModManagerMusic(bool abEnable);
};

// src: PC_PDB_2019 0x1412a27c0
void MainMenu::EnableModManagerMusic(bool abEnable)
{
    bool enabled = abEnable;
    BSSoundHandle_FadeOutAndRelease(&nsMainMenu_hMainMenuMusicHandle, DAT_143808a48);
    nsMainMenu_MusicCategoryApplied = 0;
    if (enabled)
    {
        uint32_t index = BSRandom_UnsignedInt(0, 13);
        BSStringT_Set(&nsMainMenu_strMainMenuMusicFilename, "\\Data\\Music\\", 0);
        switch (index)
        {
        case 0:
            BSStringT_op_add(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Coast_Day_01.xwm");
            break;
        case 1:
            BSStringT_op_add(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Coast_Day_02.xwm");
            break;
        case 2:
            BSStringT_op_add(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Coast_Day_03.xwm");
            break;
        case 3:
            BSStringT_op_add(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Day_01.xwm");
            break;
        case 4:
            BSStringT_op_add(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Day_02.xwm");
            break;
        case 5:
            BSStringT_op_add(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Day_03.xwm");
            break;
        case 6:
            BSStringT_op_add(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Day_04.xwm");
            break;
        case 7:
            BSStringT_op_add(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Foothills_Day_01.xwm");
            break;
        case 8:
            BSStringT_op_add(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Foothills_Day_02.xwm");
            break;
        case 9:
            BSStringT_op_add(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Night_01.xwm");
            break;
        case 10:
            BSStringT_op_add(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Night_02.xwm");
            break;
        case 11:
            BSStringT_op_add(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Urban_Day_01.xwm");
            break;
        case 12:
            BSStringT_op_add(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Urban_Day_02.xwm");
            break;
        case 13:
            BSStringT_op_add(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Urban_Day_03.xwm");
            break;
        }
    }
    else
    {
        BSStringT_Set(&nsMainMenu_strMainMenuMusicFilename, DAT_143808a30, 0);
        uint16_t disabledValue = DAT_143808a60;
        MainMenuMusicPlatform140000000* platform = DAT_145a679f0;
        nsMainMenu_MainMusicAttenuation = disabledValue;
        BSPlatform_BSBethesdaPlatform_SubmitBizIntClientTrackingEvent(platform, 0);
        return;
    }
    nsMainMenu_MainMusicAttenuation = DAT_143808a78;
}
}   // namespace f4m_1412a27c0

// @f4 0x1412a2930
// MainMenu::CheckSaveDevice   mainmenu.cpp:2181
namespace f4m_1412a2940 {
// src: PC_PDB_2019 0x1412a2940 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_1458d0ae8;
extern uint64_t DAT_1459da208;
extern uint64_t pSaveLoadManager;
extern uint8_t DAT_142c4bb83[];
extern uint8_t DAT_142d8b108[];
extern uint8_t DAT_142d8b378[];
extern uint8_t DAT_142d8b390[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
int32_t UISaveLoadManager_CanSaveOnCurrentDevice(uint8_t*);
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void BGSSaveLoadManager_ConvertSaveGames(uint8_t*);
void MessageMenuManager_CreateOKMessage(uint8_t*, uint8_t*, uint8_t*, uint8_t*, int32_t, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

bool MainMenu_CheckSaveDevice()
{
    uint8_t* v0;
    int32_t r0;
    uint8_t* r1;
    r0 = UISaveLoadManager_CanSaveOnCurrentDevice((uint8_t*)DAT_1459da208);
    if (((uint32_t)r0 == 1)) {
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
        }
        r1 = MemoryManager_Allocate(DAT_1438cc980, (uint64_t)(0 + 0x10), 0, false);
        if (((uint64_t)r1 != (uint64_t)0)) {
            *(uint32_t*)(r1 + 0x8) = 0;
            *(uint64_t*)(r1) = (uint64_t)DAT_142d8b108;
            v0 = r1;
        } else {
            v0 = 0;
        }
        MessageMenuManager_CreateOKMessage((uint8_t*)DAT_1458d0ae8, DAT_142c4bb83, DAT_142d8b378, v0, 6, false);
        return false;
    } else {
        if (((uint32_t)r0 == 2)) {
            MessageMenuManager_CreateOKMessage((uint8_t*)DAT_1458d0ae8, DAT_142c4bb83, DAT_142d8b390, 0, 6, false);
        }
        BGSSaveLoadManager_ConvertSaveGames((uint8_t*)pSaveLoadManager);
        return true;
    }
}
}   // namespace f4m_1412a2940

// @f4 0x1412a2a10
// MainMenu::RefreshUser   mainmenu.cpp:2463
namespace f4m_1412a2a20 {
extern void* DAT_145a5f668;

void lambda_2018f1bf();
void* BSSystemUtility_QInstance();
void* BSInputDeviceManager_QGamepad(void*);
void BSSystemUtility_DisplaySelectUserDialogAsync(void*, void (*)());
uint8_t BSSystemUtility_SetUserFromController(void*, void*);

void MainMenu_RefreshUser()
{
    if (BSSystemUtility_SetUserFromController(BSSystemUtility_QInstance(), BSInputDeviceManager_QGamepad(DAT_145a5f668)) == 0) {
        BSSystemUtility_DisplaySelectUserDialogAsync(BSSystemUtility_QInstance(), lambda_2018f1bf);
    }
}
}   // namespace f4m_1412a2a20

// @f4 0x1412a2a60
// MainMenu::ShowEngagementPrompt   mainmenu.cpp:2481
namespace f4m_1412a2a70 {
// src: PC_PDB_2019 0x1412a2a70
extern __declspec(thread) unsigned int etMemContextS; // the calling thread's current memory context
extern bool nsMainMenu_MenuReadyForInput;

struct MemoryContextScope_1412a2a70
{
    MemoryContextScope_1412a2a70(unsigned int context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope_1412a2a70() { etMemContextS = previous; }
    unsigned int previous;
};

namespace Scaleform { namespace GFx {

class Value
{
public:
    enum ValueType { VT_DisplayObject = 10, VT_TypeMask = 0x8F };
    class ObjectInterface
    {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj) throw();
    };
    union ValueUnion { void* pData; };
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    ValueUnion mValue;
    void* DataAux;

    bool IsDisplayObject() const { return (Type & VT_TypeMask) == VT_DisplayObject; }
    bool Invoke(const char* name, Value* presult = 0)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, 0, 0, IsDisplayObject());
    }
};

}}

class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance() throw();
    char pad[0xe4];
    bool bShowingEngagementPrompt; // +0xe4
};

class MainMenu
{
public:
    char pad00[0x20];
    Scaleform::GFx::Value MenuObj;   // +0x20
    char pad40[0x27a - 0x40];
    bool bAllowSkip;                 // +0x27a
    char pad27b[2];
    bool bShowingEngagementPrompt;   // +0x27d
private:
    void InvokeSetAllowSkip(bool abAllowSkip, bool abForce) throw();
    void ShowEngagementPrompt();
};

void MainMenu::ShowEngagementPrompt()
{
    MemoryContextScope_1412a2a70 scope(0x44);
    bShowingEngagementPrompt = true;
    BSSystemUtility::QInstance().bShowingEngagementPrompt = false;
    nsMainMenu_MenuReadyForInput = false;
    MenuObj.Invoke("SetToSplashScreen");
    InvokeSetAllowSkip(bAllowSkip, true);
}
}   // namespace f4m_1412a2a70

// @f4 0x1412a2d20
// <lambda_27ab0f2ec97908dec4203701ba08d4c4>::operator()   bgsbasealias.h:166
namespace f4m_1412a2d30 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_27ab0f2e_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1412a2d30

// @f4 0x1412a2d50
// <lambda_27ab0f2ec97908dec4203701ba08d4c4>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1412a2d60 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_27ab0f2e(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1412a2d60

// @f4 0x1412a2d80
// nsMainMenu::ApplyMainMenuMusicCategory   mainmenu.cpp:275
namespace f4m_1412a2d90 {
extern "C" void* BGSAudio_QMasterSoundCategory();
extern "C" void BSSoundHandle_SetSoundCategory(void* a, void* b, uint32_t c);
extern "C" char nsMainMenu_hMainMenuMusicHandle;
extern "C" uint8_t nsMainMenu_MusicCategoryApplied;

extern "C" void nsMainMenu_ApplyMainMenuMusicCategory()
{
    void* p = BGSAudio_QMasterSoundCategory();
    void* rdx = (p != nullptr) ? reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(p) + 0x30) : nullptr;
    BSSoundHandle_SetSoundCategory(&nsMainMenu_hMainMenuMusicHandle, rdx, 0x3E8);
    nsMainMenu_MusicCategoryApplied = 1;
}
}   // namespace f4m_1412a2d90

// @f4 0x1412a2dc0
// LoginFunctions::BeginLogin   mainmenu.cpp:438
namespace f4m_1412a2dd0 {
namespace Scaleform
{
	namespace GFx
	{
		class Value  // src: RTTI
		{
		public:
			class ObjectInterface  // src: RTTI
			{
			public:
				bool Invoke(void* a_data, Value* a_result, const char* a_name, const Value* a_args, uint64_t a_numArgs, bool a_isDisplayObject);
			};

			bool IsDisplayObject() const { return (type & 0x8F) == 10; }

			bool Invoke(const char* a_name)
			{
				return objectInterface->Invoke(data, 0, a_name, 0, 0, IsDisplayObject());
			}

			ObjectInterface* objectInterface;  // 00
			uint32_t         type;             // 08
			uint32_t         pad0C;            // 0C
			void*            data;             // 10
		};
	}
}

namespace BSPlatform
{
	enum BNetResult
	{
	};

	class BSBethesdaPlatform  // src: RTTI
	{
	public:
		bool IsLoggedIn(bool a_check) const;
		BNetResult Logout();
	};
}

class BSSystemUtility  // src: RTTI
{
public:
	static BSSystemUtility& QInstance();
	void AuthenticateUser();

	uint8_t unk00[0xA8];
	void    (*authCallback)(int32_t a_result);  // A8
};

namespace LoginFunctions
{
	void ShowSpinnerText(const char* a_text);
	void SteamAuthLoginCallback(int32_t a_result);
}

extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;
extern Scaleform::GFx::Value LoginFunctions_ManagerObj;  // login menu movie root
extern bool LoginFunctions_bNeedEula;
extern bool LoginFunctions_bLoginNeedsLink;
extern bool LoginFunctions_bHasOpenedLogin;

void LoginFunctions_BeginLogin()
{
	LoginFunctions_bNeedEula = false;
	LoginFunctions_bLoginNeedsLink = true;
	LoginFunctions_bHasOpenedLogin = true;
	if (DAT_145a679f0->IsLoggedIn(true)) {
		LoginFunctions_ManagerObj.Invoke("OnLoginSuccess");
	} else {
		LoginFunctions_ManagerObj.Invoke("EnterLoginState");
		DAT_145a679f0->Logout();
		LoginFunctions::ShowSpinnerText("$Logging you in...");
		BSSystemUtility::QInstance().authCallback = LoginFunctions::SteamAuthLoginCallback;
		BSSystemUtility::QInstance().AuthenticateUser();
	}
}
}   // namespace f4m_1412a2dd0

// @f4 0x1412a2ea0
// LoginFunctions::PopulateEmailCallback   mainmenu.cpp:455
namespace f4m_1412a2eb0 {
void LoginFunctions_PopulateEmail(void*, void*, void*);
void LoginFunctions_RequestEulaDocs();

void LoginFunctions_PopulateEmailCallback(int apArg1, void* apArg2, void* apArg3)
{
    if (apArg1 == 0)
    {
        LoginFunctions_PopulateEmail(apArg3, apArg2, apArg3);
    }
    LoginFunctions_RequestEulaDocs();
}
}   // namespace f4m_1412a2eb0

// @f4 0x1412a2ec0
// LoginFunctions::PopulateEmail   mainmenu.cpp:466
namespace f4m_1412a2ed0 {
// src: PC_PDB_2019 0x1412a2ed0
// LoginFunctions::PopulateEmail(char const* apEmail)

struct NameParts_1412a2ed0 {
    uint16_t length;
    uint16_t flags;
};

struct ParsedName_1412a2ed0 {
    char* text;
    union {
        uint32_t packed;
        NameParts_1412a2ed0 parts;
    };
};

struct ParseResult_1412a2ed0 {
    void* first;
    uint32_t flags;
    void* third;
};

union ShiftedFlags_1412a2ed0 {
    uint32_t value;
    uint8_t bytes[4];
};

struct ParserContext_1412a2ed0 {
    uint64_t unk00;
    void* handler;
};

extern char DAT_142c4bb83;
extern char* LoginFunctions_strDefaultEmail;
extern uint16_t DAT_145adc190;
extern uint16_t DAT_145adc192;
extern ParserContext_1412a2ed0* LoginFunctions_LoginObj;
extern uint32_t DAT_145adc130;
extern void* DAT_145adc138;
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSStringT_Set_2(ParsedName_1412a2ed0* output, void const* input, bool flag);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);
void UIUtils_CreateManagedString(void* handler, ParseResult_1412a2ed0* result, const char* name);
void Value_ObjectInterface_SetMember(ParserContext_1412a2ed0* context, void* data, const char* defaultName, ParseResult_1412a2ed0* result, bool isDefault);
void Value_ObjectInterface_ObjectRelease(void* first, ParseResult_1412a2ed0* result, void* third);

namespace LoginFunctions {
void PopulateEmail(char const* apEmail)
{
    ParsedName_1412a2ed0 parsed;
    parsed.text = nullptr;
    parsed.packed = 0;

    BSStringT_Set_2(&parsed, apEmail, false);

    uint16_t first = parsed.parts.length;
    char* previous = LoginFunctions_strDefaultEmail;
    char* text = parsed.text;
    LoginFunctions_strDefaultEmail = text;
    DAT_145adc190 = first;
    uint16_t second = parsed.parts.flags;
    DAT_145adc192 = second;

    if (previous != nullptr)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, previous, false);
    }

    ParseResult_1412a2ed0 result;
    result.first = nullptr;
    result.flags = 0;

    UIUtils_CreateManagedString(LoginFunctions_LoginObj->handler, &result,
                  LoginFunctions_strDefaultEmail != nullptr ? LoginFunctions_strDefaultEmail : &DAT_142c4bb83);

    Value_ObjectInterface_SetMember(LoginFunctions_LoginObj, DAT_145adc138, "DefaultEmail", &result, (DAT_145adc130 & 0x8f) == 0xa);

    ShiftedFlags_1412a2ed0 shifted;
    shifted.value = result.flags >> 6;
    if ((shifted.bytes[0] & 1) != 0)
        Value_ObjectInterface_ObjectRelease(result.first, &result, result.third);
}
}
}   // namespace f4m_1412a2ed0

// @f4 0x1412a2fe0
// LoginFunctions::OnLoginFinished   mainmenu.cpp:496
namespace f4m_1412a2ff0 {
extern void* LoginFunctions_ManagerObj;
extern uint32_t DAT_145adc110;
extern void* DAT_145adc118;

void Value_ObjectInterface_Invoke(void*, void*, int, const char*, int64_t, int64_t, bool);

void LoginFunctions_OnLoginFinished()
{
    Value_ObjectInterface_Invoke(LoginFunctions_ManagerObj, DAT_145adc118, 0, "OnLoginSuccess", 0, 0, (DAT_145adc110 & 143) == 10);
}
}   // namespace f4m_1412a2ff0

// @f4 0x1412a3030
// LoginFunctions::DoLinkedLogin   mainmenu.cpp:475
namespace f4m_1412a3040 {
extern "C" void* DAT_145a679f0;
extern "C" void BSPlatform_BSBethesdaPlatform_Logout(void* self);
extern "C" void LoginFunctions_ShowSpinnerText(const char* text);
extern "C" void* BSSystemUtility_QInstance();
extern "C" void LoginFunctions_SteamAuthLoginCallback();
extern "C" void BSSystemUtility_AuthenticateUser(void* self);

extern "C" void LoginFunctions_DoLinkedLogin()
{
    BSPlatform_BSBethesdaPlatform_Logout(DAT_145a679f0);
    LoginFunctions_ShowSpinnerText("$Logging you in...");
    void* obj = BSSystemUtility_QInstance();
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xA8) = reinterpret_cast<void*>(&LoginFunctions_SteamAuthLoginCallback);
    void* obj2 = BSSystemUtility_QInstance();
    BSSystemUtility_AuthenticateUser(obj2);
}
}   // namespace f4m_1412a3040

// @f4 0x1412a3080
// LoginFunctions::LinkedLoginCallback   mainmenu.cpp:502
namespace f4m_1412a3090 {
extern int DAT_145adc110;
extern void* DAT_145adc118;
extern void* LoginFunctions_ManagerObj;
extern uint8_t LoginFunctions_bIsAccountLinked;
extern uint8_t LoginFunctions_bAutoAcceptEula;
extern uint8_t LoginFunctions_bDoUnamePassLoginAfterEula;
extern void* DAT_143808b20;

void Value_ObjectInterface_Invoke(void* a, void* b, int c, const char* name, void* d, void* e, uint8_t f);
void LoginFunctions_RequestEulaDocs();
void LoginFunctions_ReturnToLoginAfterFailure();
void LoginFunctions_PopulateEmail(void* a);

void LoginFunctions_LinkedLoginCallback(int code)
{
    if (code == 0)
    {
        int flags = DAT_145adc110;
        void* arg2 = DAT_145adc118;
        void* arg1 = LoginFunctions_ManagerObj;
        uint8_t match = (flags & 0x8f) == 0xa;
        LoginFunctions_bIsAccountLinked = 1;
        Value_ObjectInterface_Invoke(arg1, arg2, 0, "OnLoginSuccess", 0, 0, match);
        return;
    }

    if (code == 0x6e)
    {
        LoginFunctions_bAutoAcceptEula = 0;
        LoginFunctions_bDoUnamePassLoginAfterEula = 0;
        LoginFunctions_RequestEulaDocs();
        return;
    }

    unsigned int diff = (unsigned int)(code - 0x6b);
    if (diff > 1)
    {
        LoginFunctions_ReturnToLoginAfterFailure();
        return;
    }

    void* arg = DAT_143808b20;
    LoginFunctions_bAutoAcceptEula = 1;
    LoginFunctions_bIsAccountLinked = 0;
    LoginFunctions_PopulateEmail(arg);
    LoginFunctions_RequestEulaDocs();
}
}   // namespace f4m_1412a3090

// @f4 0x1412a32d0
// LoginFunctions::SteamAuthLinkCallback   mainmenu.cpp:588
namespace f4m_1412a32e0 {
extern "C" void* BSSystemUtility_QInstance();
extern "C" void BSPlatform_BSBethesdaPlatform_LinkSteamAsync(void* owner, void* result, uint64_t value, void* callback);
extern "C" void Value_ObjectInterface_Invoke(void* context, void* source, uint64_t mode, const char* action, void* args, uint64_t count, bool flag);
extern "C" void Value_ObjectInterface_ObjectRelease(void* object, void* arg, void* name);

extern void* DAT_145a679f0;
extern uint8_t LoginFunctions_bLoginNeedsLink;
extern void* LoginFunctions_LoginObj;
extern void* DAT_145adc138;
extern uint32_t DAT_145adc130;
extern uint8_t DAT_142d200d8;
extern uint8_t LoginFunctions_FirstPartyLinkCallback;
extern char DAT_142d1f650[];
extern char DAT_142d1f668[];

struct AuthResult_1412a32e0
{
    uint8_t valid;
};

struct AuthProviderVtable_1412a32e0
{
    void* unk00;
    void (__fastcall *GetAuth)(void* provider, AuthResult_1412a32e0** result, uint64_t* size);
};

struct AuthProvider_1412a32e0
{
    AuthProviderVtable_1412a32e0* vtable;
};

struct AuthCallback_1412a32e0
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    AuthCallback_1412a32e0* unk18;
};

struct LogArg_1412a32e0
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
};

union Storage_1412a32e0
{
    AuthCallback_1412a32e0 callback;
    LogArg_1412a32e0 args[2];
};

class LoginFunctions
{
public:
    static void SteamAuthLinkCallback(int __formal);
};

// src: PC_PDB_2019 0x1412a32e0
void LoginFunctions::SteamAuthLinkCallback(int)
{
    Storage_1412a32e0 storage;
    AuthProvider_1412a32e0* provider = (AuthProvider_1412a32e0*)BSSystemUtility_QInstance();
    AuthResult_1412a32e0* strAuthID;
    uint64_t AuthIDSize;

    provider->vtable->GetAuth(provider, &strAuthID, &AuthIDSize);

    if (strAuthID && strAuthID->valid)
    {
        storage.callback.unk00 = &DAT_142d200d8;
        storage.callback.unk08 = &LoginFunctions_FirstPartyLinkCallback;
        storage.callback.unk18 = &storage.callback;
        BSPlatform_BSBethesdaPlatform_LinkSteamAsync(DAT_145a679f0, strAuthID, AuthIDSize, &storage.callback);
        return;
    }

    if (!LoginFunctions_bLoginNeedsLink)
        return;

    LogArg_1412a32e0* args = storage.args;
    args[1].unk10 = DAT_142d1f650;
    args[1].unk18 = args[0].unk18;
    bool flag = (DAT_145adc130 & 0x8f) == 0xa;
    args[1].unk08 = 6;
    args[0].unk00 = 0;
    args[0].unk08 = 0;
    args[1].unk00 = 0;

    Value_ObjectInterface_Invoke(LoginFunctions_LoginObj, DAT_145adc138, 0, DAT_142d1f668, args, 2, flag);

    LogArg_1412a32e0* current = args + 2;
    int count = 1;
    do
    {
        uint32_t bits = current[-1].unk08;
        --current;
        if ((uint8_t)(bits >> 6) & 1)
        {
            Value_ObjectInterface_ObjectRelease(current->unk00, current, current->unk10);
            current->unk00 = 0;
        }
        current->unk08 = 0;
        --count;
    } while (count >= 0);
}
}   // namespace f4m_1412a32e0

// @f4 0x1412a3440
// LoginFunctions::MessageOfTheDayCallback   mainmenu.cpp:701
namespace f4m_1412a3450 {
struct MovieContext;

struct MovieObjectInterface {
    const void* dispatch;
    MovieContext* context;
};

struct MovieValue {
    MovieObjectInterface* interface;
    uint32_t type;
    void* data;

    MovieValue() : interface(nullptr), type(0) {}
};

extern MovieValue LoginFunctions_ManagerObj;

void UIUtils_CreateManagedString(MovieContext*, MovieValue*);
bool Value_ObjectInterface_Invoke(MovieObjectInterface*, void*, MovieValue*, const char*,
                   const MovieValue*, size_t, bool);
void Value_ObjectInterface_ObjectRelease(MovieObjectInterface*, MovieValue*, void*);

void LoginFunctions_MessageOfTheDayCallback(int32_t status)
{
    if (status == 0 && ((LoginFunctions_ManagerObj.type & 0x8fu) - 8u) <= 3u) {
        MovieValue message;
        UIUtils_CreateManagedString(LoginFunctions_ManagerObj.interface->context, &message);
        Value_ObjectInterface_Invoke(LoginFunctions_ManagerObj.interface, LoginFunctions_ManagerObj.data, nullptr,
                       "SetMotd", &message, 1, (LoginFunctions_ManagerObj.type & 0x8f) == 10);

        if (static_cast<uint8_t>(message.type >> 6) & 1) {
            Value_ObjectInterface_ObjectRelease(message.interface, &message, message.data);
        }
    }
}
}   // namespace f4m_1412a3450

// @f4 0x1412a3500
// LoginFunctions::GetMessageOfTheDay   mainmenu.cpp:715
namespace f4m_1412a3510 {
extern "C" void* DAT_145a679f0;
extern "C" void* DAT_142d201d8;
extern "C" void LoginFunctions_MessageOfTheDayCallback();
extern "C" void BSPlatform_BSBethesdaPlatform_GetMOTDAsync(void* self, void* func);

struct FuncImpl_1412a3510 {
    void* vtable;
    void* callable;
    uint64_t unk10;
    void* self;
};

extern "C" void LoginFunctions_GetMessageOfTheDay()
{
    void* self = DAT_145a679f0;
    FuncImpl_1412a3510 impl;
    impl.vtable = &DAT_142d201d8;
    impl.callable = reinterpret_cast<void*>(&LoginFunctions_MessageOfTheDayCallback);
    impl.self = &impl;
    BSPlatform_BSBethesdaPlatform_GetMOTDAsync(self, &impl);
}
}   // namespace f4m_1412a3510

// @f4 0x1412a3550
// LoginFunctions::GetBnetServerStatus   mainmenu.cpp:740
namespace f4m_1412a3560 {
void BSPlatform_BSBethesdaPlatform_GetExternalServerStatusAsync(char*, void*);
extern char LoginFunctions_BnetServerStatusCallback[];
extern char DAT_142d8b658[];
extern char* DAT_145a679f0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void LoginFunctions_GetBnetServerStatus()
{
    struct Local20 {
        char* f0;
        char* f8;
        uint64_t unused10;
        void* f18;
    };
    Local20 out1;
    char* value1 = DAT_145a679f0;
    out1.f0 = DAT_142d8b658;
    out1.f8 = LoginFunctions_BnetServerStatusCallback;
    out1.f18 = &out1;
    BSPlatform_BSBethesdaPlatform_GetExternalServerStatusAsync(value1, &out1);
}
}   // namespace f4m_1412a3560

// @f4 0x1412a35a0
// LoginFunctions::BasicAuthCallback   mainmenu.cpp:679
namespace f4m_1412a35b0 {
void BSPlatform_BSBethesdaPlatform_GetMOTDAsync(char*, void*);
void BSPlatform_BSBethesdaPlatform_GetExternalServerStatusAsync(char*, void*);
extern char LoginFunctions_MessageOfTheDayCallback_2[];
extern char LoginFunctions_BnetServerStatusCallback[];
extern char DAT_142d201d8[];
extern char DAT_142d8b658[];
extern char* DAT_145a679f0;
extern uint32_t LoginFunctions_iAuthResult;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void LoginFunctions_BasicAuthCallback(uint32_t arg0)
{
    struct Local20 {
        char* f0;
        char* f8;
        uint64_t unused10;
        void* f18;
    };
    Local20 out1;
    LoginFunctions_iAuthResult = arg0;
    char* value1 = DAT_145a679f0;
    out1.f0 = DAT_142d201d8;
    out1.f8 = LoginFunctions_MessageOfTheDayCallback_2;
    out1.f18 = &out1;
    BSPlatform_BSBethesdaPlatform_GetMOTDAsync(value1, &out1);
    char* value3 = DAT_145a679f0;
    out1.f0 = DAT_142d8b658;
    out1.f8 = LoginFunctions_BnetServerStatusCallback;
    out1.f18 = &out1;
    BSPlatform_BSBethesdaPlatform_GetExternalServerStatusAsync(value3, &out1);
}
}   // namespace f4m_1412a35b0

// @f4 0x1412a3640
// LoginFunctions::FirstPartyLinkCallback   mainmenu.cpp:794
namespace f4m_1412a3650 {
namespace BSPlatform {
enum BNetResult : int;
}
namespace LoginFunctions {
void PopulateEULA();
}
extern bool LoginFunctions_bNeedEula;      // the license text has to be shown
extern bool LoginFunctions_bAutoAcceptEula;      // the login has to be repeated
extern bool LoginFunctions_bIsAccountLinked;      // the Steam account is linked
void LoginFunctions_DoLinkedLogin();           // logs out and in again

// Called when linking the Steam account ends; result 0 is success.
void LoginFunctions_FirstPartyLinkCallback_2(BSPlatform::BNetResult result)
{
    if (result == 0)
    {
        LoginFunctions_bIsAccountLinked = true;
        if (LoginFunctions_bNeedEula)
            LoginFunctions::PopulateEULA();
        else if (LoginFunctions_bAutoAcceptEula)
            LoginFunctions_DoLinkedLogin();
    }
}
}   // namespace f4m_1412a3650

// @f4 0x1412a3670
// LoginFunctions::RequestEulaDocs   mainmenu.cpp:810
namespace f4m_1412a3680 {
extern const void* DAT_142d8b698[];

struct LegalDocumentsCallback
{
    const void* const* vtable;
    void* unk08;
    void* unk10;
    LegalDocumentsCallback* impl;

    LegalDocumentsCallback() : vtable(DAT_142d8b698) { impl = this; }
    LegalDocumentsCallback(const LegalDocumentsCallback& other);
};

struct PlatformLegalService
{
    void BSPlatform_BSBethesdaPlatform_GetLegalDocumentsListAsync(bool required, LegalDocumentsCallback callback);
};

extern PlatformLegalService* DAT_145a679f0;
extern uint64_t DAT_145b5b6d8;
extern bool LoginFunctions_bIsDownloadingEULA;
extern bool LoginFunctions_bNeedEula;
extern float LoginFunctions_fEULATimeStamp;
extern const float DAT_142c4b194;

void LoginFunctions_ShowSpinnerText(const char* text);

void LoginFunctions_RequestEulaDocs()
{
    LoginFunctions_ShowSpinnerText("$Loading EULA...");
    DAT_145a679f0->BSPlatform_BSBethesdaPlatform_GetLegalDocumentsListAsync(true, LegalDocumentsCallback());
    LoginFunctions_bIsDownloadingEULA = true;
    LoginFunctions_fEULATimeStamp = DAT_145b5b6d8 * DAT_142c4b194;
    LoginFunctions_bNeedEula = false;
}
}   // namespace f4m_1412a3680

// @f4 0x1412a39b0
// LoginFunctions::EnterEulaScreen   mainmenu.cpp:863
#pragma push_macro("EulaArray_140b6be60")
#pragma push_macro("ObjectInterface_140b6be60")
#pragma push_macro("Value_140b6be60")
namespace f4m_1412a39c0 {
// addr: 0x140b6be60
// src: RTTI, PC_PDB_2019 0x140b6be60

#define Value_140b6be60 Value
#define ObjectInterface_140b6be60 ObjectInterface
#define EulaArray_140b6be60 EulaArray

namespace Scaleform {
namespace GFx {
class Value_140b6be60 {
public:
    class ObjectInterface_140b6be60 {
    public:
        bool Invoke(void* data, Value_140b6be60* result, const char* name, const Value_140b6be60* args, size_t argCount, bool isDisplayObject);
    };

    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    bool Invoke(const char* name) { return pObjectInterface->Invoke(pData, 0, name, 0, 0, IsDisplayObject()); }

    ObjectInterface_140b6be60* pObjectInterface;
    uint32_t Type;
    void* pData;
};
}
}

// BSTArrayBase::SetAllocSize
bool BSTArrayBase_SetAllocSize(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

extern uint32_t DAT_145adc158;
extern Scaleform::GFx::Value_140b6be60 LoginFunctions_LoginObj;

struct EulaArray_140b6be60 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    void AddZeros(uint32_t n)
    {
        uint32_t newSize = base.size + n;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        if (BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newSize, 1)) {
            char* text = static_cast<char*>(alloc.data) + base.size;
            for (uint32_t i = 0; i < n; ++i)
                new (&text[i]) char();
            base.size += n;
        }
    }
};
extern EulaArray_140b6be60 LoginFunctions_DocsAcceptedA;

namespace ModManager {
void LoginFunctions_EnterEulaScreen();
}

void ModManager::LoginFunctions_EnterEulaScreen()
{
    if (LoginFunctions_DocsAcceptedA.alloc.data) {
        LoginFunctions_DocsAcceptedA.alloc.Deallocate();
        LoginFunctions_DocsAcceptedA.base.size = 0;
    }
    LoginFunctions_DocsAcceptedA.AddZeros(DAT_145adc158);
    LoginFunctions_LoginObj.Invoke("onEULAPopulated");
}
}   // namespace f4m_1412a39c0
#pragma pop_macro("EulaArray_140b6be60")
#pragma pop_macro("ObjectInterface_140b6be60")
#pragma pop_macro("Value_140b6be60")

// @f4 0x1412a3ab0
// LoginFunctions::AcceptLegalDocument   mainmenu.cpp:870
namespace f4m_1412a3ac0 {
void BSPlatform_BSBethesdaPlatform_AcceptLegalDocumentAsync(char*, uint32_t, void*);
extern char DAT_142d8b6d8[];
extern char* DAT_145a679f0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void LoginFunctions_AcceptLegalDocument(uint32_t arg0)
{
    struct Local20 {
        char* f0;
        uint32_t f8;
        uint32_t unusedC;
        uint64_t unused10;
        void* f18;
    };
    Local20 out1;
    out1.f8 = arg0;
    char* value1 = DAT_145a679f0;
    out1.f0 = DAT_142d8b6d8;
    out1.f18 = &out1;
    BSPlatform_BSBethesdaPlatform_AcceptLegalDocumentAsync(value1, arg0, &out1);
}
}   // namespace f4m_1412a3ac0

// @f4 0x1412a3af0
// LoginFunctions::LinkAccount   mainmenu.cpp:926
namespace f4m_1412a3b00 {
void* BSSystemUtility_QInstance();
void LoginFunctions_SteamAuthLinkCallback();
void BSSystemUtility_AuthenticateUser(void* object);

struct Object
{
    uint8_t unknown000[0xa8];
    void* handler;
};

void LoginFunctions_LinkAccount()
{
    Object* first = static_cast<Object*>(BSSystemUtility_QInstance());
    first->handler = LoginFunctions_SteamAuthLinkCallback;
    Object* second = static_cast<Object*>(BSSystemUtility_QInstance());
    BSSystemUtility_AuthenticateUser(second);
}
}   // namespace f4m_1412a3b00

// @f4 0x1412a3b20
// LoginFunctions::DoStandardLogin   mainmenu.cpp:941
namespace f4m_1412a3b30 {
namespace Scaleform { namespace GFx {
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool Invoke(void* pObject, Value* pRetVal, const char* pMethodName,
                    const Value* pArgs, unsigned __int64 uiNumArgs, bool abArg);
        void ObjectRelease(Value* pValue, void* pData);
    };

    ObjectInterface* m_pInterface;   // 0x00
    unsigned int m_uiType;           // 0x08
    char m_pad00c[4];                // 0x0c
    void* m_pData;                   // 0x10
};
}}

extern "C" Scaleform::GFx::Value::ObjectInterface* LoginFunctions_LoginObj;
extern "C" void* DAT_145adc138;
extern "C" unsigned int DAT_145adc130;
extern "C" void* DAT_14377fe90;

namespace LoginFunctions
{
    // src: PC_PDB_2019 0x1412a3b30
    void DoStandardLogin(bool gotoQuickAccounts)
    {
        if (gotoQuickAccounts)
        {
            LoginFunctions_LoginObj->Invoke(DAT_145adc138, NULL, "ShowNewAccountPage", NULL, 0,
                                  (DAT_145adc130 & 0x8f) == 0xa);
            return;
        }

        Scaleform::GFx::Value usernameVal;
        usernameVal.m_pInterface = NULL;
        usernameVal.m_uiType = 6;
        usernameVal.m_pData = DAT_14377fe90;

        LoginFunctions_LoginObj->Invoke(DAT_145adc138, NULL, "ShowLoginScreen", &usernameVal, 1,
                              (DAT_145adc130 & 0x8f) == 0xa);

        const bool bNeedsRelease = ((usernameVal.m_uiType >> 6) & 1) != 0;
        if (bNeedsRelease)
            usernameVal.m_pInterface->ObjectRelease(&usernameVal, usernameVal.m_pData);
    }
}
}   // namespace f4m_1412a3b30

// @f4 0x1412a3bf0
// LoginFunctions::CreateQuickAccount   mainmenu.cpp:961
namespace f4m_1412a3c00 {
#define BSTARRAY_SPECIAL_MEMBERS


// src: PC_PDB_2019 0x1400030d0
inline void* operator new(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

// src: PC_PDB_2019
namespace Scaleform {
namespace GFx {
class Value {
public:
    enum ValueType : uint32_t {
        VT_DisplayObject = 10,
        VTF_Managed = 1 << 6,
        VTF_TypeMask = 0x8F
    };

    class ObjectInterface {
    public:
        void ObjectAddRef(Value* value, void* object);
        void ObjectRelease(Value* value, void* object);
        bool Invoke(void* object, Value* result, const char* name, const Value* args,
                    uint64_t numArgs, bool displayObject);
    };

    union ValueUnion {
        void* pObject;
        const char* pString;
        const char** pStringManaged;
    };

    // Q14: Placement construction follows the native callback lifetime.
    __declspec(nothrow) Value(const Value& other)
        : pObjectInterface(nullptr), Type(other.Type), mValue(other.mValue), DataAux(other.DataAux)
    {
        if (other.IsManaged()) {
            pObjectInterface = other.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue.pObject);
        }
    }

    ~Value()
    {
        if (IsManaged())
            pObjectInterface->ObjectRelease(this, mValue.pObject);
    }

    const char* GetString() const
    {
        return IsManaged() ? *mValue.pStringManaged : mValue.pString;
    }

    bool Invoke(const char* name, Value* result = nullptr, const Value* args = nullptr,
                uint64_t numArgs = 0) const
    {
        return pObjectInterface->Invoke(mValue.pObject, result, name, args, numArgs,
                                        (Type & VTF_TypeMask) == VT_DisplayObject);
    }

private:
    bool IsManaged() const
    {
        return ((Type >> 6) & 1) != 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}
}

// src: PC_PDB_2019 for the string and its memory policy
class DynamicMemoryManagementPol;

template <class CharT, int MaxSize, class MemoryPolicy>
class BSStringT {
public:
    bool Set(const CharT* text, uint64_t length = 0);

    // Q14: Explicit member cleanup keeps the string release in the account caller.
    __declspec(nothrow) ~BSStringT()
    {
        CharT* data = pData;
        if (data) {
            MemoryManager::Instance().Deallocate(data, false);
            pData = nullptr;
        }
    }

private:
    CharT* pData;
    uint16_t length;
    uint16_t capacity;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 for the array type and bases
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // Q14: Explicit member cleanup keeps the array release in the account caller.
    __declspec(nothrow) ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }

    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

// src: PC_PDB_2019 for the platform types and methods
namespace BSPlatform {

// src: RTTI for the quick-account callback's heap object
struct QuickAccountCallbackVTable;
}

extern const BSPlatform::QuickAccountCallbackVTable DAT_142d8b718;

namespace BSPlatform {
enum BNetResult : int {
    BNetSuccess = 0
};

// src: reasoned layout from the account constructor, cleanup and accepted document ID
class BSBNetAccountInfo {
public:
    // Q14: The caller constructs the account in aligned storage.
    __declspec(nothrow) BSBNetAccountInfo();
    ~BSBNetAccountInfo() {}
    void AcceptLegalDocument(int documentId);

    BSString emailAddress;
    BSString password;
    bool newsChecked;
    bool coppaChecked;
    BSTArray<int> acceptedLegalDocuments;
};

// src: reasoned layout from the legal document stride and ID
class BSLegalDocument {
public:
    int documentId;
    int documentType;
    BSString name;
    BSString version;
    BSString url;
    uint64_t timestamp;
};

class BSBethesdaPlatform {
public:
    BNetResult Logout();
};

typedef std::function<void(BNetResult, uint64_t)> QuickAccountFunction;

// src: RTTI for the heap-stored callback and its allocator
struct QuickAccountClosure {
    // Q14: In-place construction of the callback uses the native dispatch table.
    __declspec(nothrow) explicit QuickAccountClosure(const Scaleform::GFx::Value& email)
        : dispatch(&DAT_142d8b718), emailAddress(email)
    {}

    const QuickAccountCallbackVTable* dispatch;
    Scaleform::GFx::Value emailAddress;
    std::allocator<QuickAccountFunction> allocator;
};

// src: reasoned layout for the platform's by-value callback argument
struct QuickAccountArgument {
    std::aligned_storage<24, 8>::type inlineStorage;
    QuickAccountClosure* closure;
};
}

// src: PC_PDB_2019 for the async call and its by-value callback parameter
uint64_t BSPlatform_BSBethesdaPlatform_CreateQuickAccountAsync(BSPlatform::BSBethesdaPlatform* platform,
                       const BSPlatform::BSBNetAccountInfo& accountInfo,
                       BSPlatform::QuickAccountArgument& completion);

extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;
extern BSTArray<BSPlatform::BSLegalDocument> LoginFunctions_LegalDocsA;
extern Scaleform::GFx::Value LoginFunctions_ManagerObj;

namespace LoginFunctions {
void ShowSpinnerText(const char* text);
// src: PC_PDB_2019 0x1412a3c00
void CreateQuickAccount(Scaleform::GFx::Value& astrEmailAddress, bool aCoppaChecked,
                        bool aNewsChecked)
{
    DAT_145a679f0->Logout();
    ShowSpinnerText("$Creating quick account...");

    std::aligned_storage<sizeof(BSPlatform::BSBNetAccountInfo),
                         __alignof(BSPlatform::BSBNetAccountInfo)>::type accountStorage;
    new (&accountStorage) BSPlatform::BSBNetAccountInfo;
    BSPlatform::BSBNetAccountInfo& quickAcctInfo =
        reinterpret_cast<BSPlatform::BSBNetAccountInfo&>(accountStorage);
    quickAcctInfo.emailAddress.Set(astrEmailAddress.GetString());
    quickAcctInfo.coppaChecked = aCoppaChecked;
    quickAcctInfo.newsChecked = aNewsChecked;

    for (uint32_t index = 0; index < LoginFunctions_LegalDocsA.size; ++index)
        quickAcctInfo.AcceptLegalDocument(LoginFunctions_LegalDocsA[index].documentId);

    uint64_t requestId;
    {
        std::aligned_storage<sizeof(Scaleform::GFx::Value),
                             __alignof(Scaleform::GFx::Value)>::type emailStorage;
        new (&emailStorage) Scaleform::GFx::Value(astrEmailAddress);
        Scaleform::GFx::Value& callbackEmail =
            reinterpret_cast<Scaleform::GFx::Value&>(emailStorage);
        std::allocator<BSPlatform::QuickAccountClosure> allocator;
        BSPlatform::QuickAccountClosure* closure = allocator.allocate(1);
        new (closure) BSPlatform::QuickAccountClosure(callbackEmail);

        // The native call takes ownership of the heap-stored callback.
        BSPlatform::QuickAccountArgument completion;
        completion.closure = closure;
        requestId = BSPlatform_BSBethesdaPlatform_CreateQuickAccountAsync(DAT_145a679f0, quickAcctInfo, completion);
        callbackEmail.~Value();
    }

    if (requestId == UINT64_MAX)
        LoginFunctions_ManagerObj.Invoke("OnLoginSuccess");

    quickAcctInfo.acceptedLegalDocuments.~BSTArray();
    quickAcctInfo.password.~BSString();
    quickAcctInfo.emailAddress.~BSString();
}
}
}   // namespace f4m_1412a3c00

// @f4 0x1412a4050
// LoginFunctions::LoginCallback   mainmenu.cpp:1050
namespace f4m_1412a4060 {
extern "C" void* BSSystemUtility_QInstance();
extern "C" void BSSystemUtility_AuthenticateUser(void* self);
extern "C" void Value_ObjectInterface_Invoke(void* a, void* b, void* c, const char* name, void* d, void* e, uint8_t f);
extern "C" void LoginFunctions_SteamAuthLinkCallback();
extern "C" void LoginFunctions_EnterEulaScreen();
extern "C" void LoginFunctions_ReturnToLoginAfterFailure();

extern "C" uint8_t LoginFunctions_bLoginNeedsLink;
extern "C" uint8_t LoginFunctions_bAutoAcceptEula;
extern "C" uint8_t LoginFunctions_bDoUnamePassLoginAfterEula;
extern "C" uint32_t DAT_145adc110;
extern "C" void* DAT_145adc118;
extern "C" void* LoginFunctions_ManagerObj;

extern "C" void LoginFunctions_LoginCallback(int mode)
{
    if (mode == 0) {
        if (LoginFunctions_bLoginNeedsLink != 0) {
            LoginFunctions_bLoginNeedsLink = 0;
            void* p = BSSystemUtility_QInstance();
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0xa8) = reinterpret_cast<void*>(&LoginFunctions_SteamAuthLinkCallback);
            void* q = BSSystemUtility_QInstance();
            BSSystemUtility_AuthenticateUser(q);
        }
        uint32_t flags = DAT_145adc110 & 0x8f;
        void* rdx = DAT_145adc118;
        void* rcx = LoginFunctions_ManagerObj;
        uint8_t al = (flags == 0xa) ? 1 : 0;
        Value_ObjectInterface_Invoke(rcx, rdx, nullptr, "OnLoginSuccess", nullptr, nullptr, al);
        return;
    }
    if (mode == 0x6e) {
        LoginFunctions_bAutoAcceptEula = 0;
        LoginFunctions_bLoginNeedsLink = 0;
        LoginFunctions_bDoUnamePassLoginAfterEula = 1;
        void* p = BSSystemUtility_QInstance();
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0xa8) = reinterpret_cast<void*>(&LoginFunctions_SteamAuthLinkCallback);
        void* q = BSSystemUtility_QInstance();
        BSSystemUtility_AuthenticateUser(q);
        LoginFunctions_EnterEulaScreen();
        return;
    }
    LoginFunctions_ReturnToLoginAfterFailure();
}
}   // namespace f4m_1412a4060

// @f4 0x1412a4120
// LoginFunctions::LinkFirstPartyToBnet   mainmenu.cpp:1075
namespace f4m_1412a4130 {
struct Manager_1412a4130
{
    char pad[0xa8];
    void (*callback)();         // 0xa8
};

extern void* DAT_145a679f0;
extern uint8_t LoginFunctions_bIsAccountLinked;

void BSPlatform_BSBethesdaPlatform_Logout(void* object);
void LoginFunctions_ShowSpinnerText(const char* text);
Manager_1412a4130* BSSystemUtility_QInstance();
void BSSystemUtility_AuthenticateUser(Manager_1412a4130* manager);
void LoginFunctions_SteamAuthLoginCallback();
void LoginFunctions_ReturnToLoginAfterFailure(int code);

void LoginFunctions_LinkFirstPartyToBnet(int code)
{
    if (code == 0)
    {
        LoginFunctions_bIsAccountLinked = 1;
        BSPlatform_BSBethesdaPlatform_Logout(DAT_145a679f0);
        LoginFunctions_ShowSpinnerText("$Logging you in...");
        BSSystemUtility_QInstance()->callback = LoginFunctions_SteamAuthLoginCallback;
        BSSystemUtility_AuthenticateUser(BSSystemUtility_QInstance());
    }
    else
    {
        LoginFunctions_ReturnToLoginAfterFailure(code);
    }
}
}   // namespace f4m_1412a4130

// @f4 0x1412a4310
// LoginFunctions::ReturnToLoginAfterFailure   mainmenu.cpp:1105
namespace f4m_1412a4320 {
struct MenuValueInterface
{
    bool Value_ObjectInterface_Invoke(void* object, void* result, const char* method, const void* args, uint64_t count, bool isDisplayObject) throw();
};

struct StoredValue {
    void* owner;
    uint32_t type;
    void* payload;
    bool IsManaged() const { return ((type >> 6) & 1) == 1; }
};

struct UiManager;

extern MenuValueInterface* LoginFunctions_ManagerObj;
extern uint32_t DAT_145adc110;
extern void* DAT_145adc118;
extern MenuValueInterface* LoginFunctions_LoginObj;
extern uint32_t DAT_145adc130;
extern void* DAT_145adc138;
extern UiManager* DAT_145a679f0;
extern const char DAT_142d8b178[];

const char* BSPlatform_BSBethesdaPlatform_GetBNetResultString(int menuId);
void BSPlatform_BSBethesdaPlatform_LogClientErrorToBNet(unsigned int a, unsigned int b, long long menuId, const void* bindings, const char* name);
int BSPlatform_BSBethesdaPlatform_Logout(UiManager* manager);
void Value_ObjectInterface_ObjectRelease(void* owner, StoredValue* value, const void* payload);

void LoginFunctions_ReturnToLoginAfterFailure(int menuId)
{
    const char* name = BSPlatform_BSBethesdaPlatform_GetBNetResultString(menuId);
    BSPlatform_BSBethesdaPlatform_LogClientErrorToBNet(0, 0, menuId, DAT_142d8b178, name);
    LoginFunctions_ManagerObj->Value_ObjectInterface_Invoke(DAT_145adc118, 0, "BackToLogin", 0, 0, (DAT_145adc110 & 0x8f) == 10);
    StoredValue arg = {0, 6, const_cast<char*>(name)};
    LoginFunctions_LoginObj->Value_ObjectInterface_Invoke(DAT_145adc138, 0, "ShowLoginScreen_AfterFailure", &arg, 1, (DAT_145adc130 & 0x8f) == 10);
    BSPlatform_BSBethesdaPlatform_Logout(DAT_145a679f0);
    if (arg.IsManaged())
        Value_ObjectInterface_ObjectRelease(arg.owner, &arg, arg.payload);
}
}   // namespace f4m_1412a4320

// @f4 0x1412a4410
// LoginFunctions::VirtualKeyboardDone   mainmenu.cpp:1139
namespace f4m_1412a4420 {
extern unsigned char LoginFunctions_bUsingVirtualKeyboard;
extern unsigned char LoginFunctions_strEnteredText[];
void BSStringT_Set_2(void*, void*, int);

void LoginFunctions_VirtualKeyboardDone(void* apArg1, void* apArg2)
{
    BSStringT_Set_2(LoginFunctions_strEnteredText, apArg2, 0);
    LoginFunctions_bUsingVirtualKeyboard = 1;
}
}   // namespace f4m_1412a4420

// @f4 0x1412a4440
// LoginFunctions::Update   mainmenu.cpp:1146
namespace f4m_1412a4450 {
struct MovieObjectInterface;

struct MovieValue
{
    MovieObjectInterface* interface;
    uint32_t type;
    union
    {
        const char* text;
        bool boolean;
        void* managedData;
    };

    explicit MovieValue(const char* value) : interface(0), type(6), text(value) {}
    explicit MovieValue(bool value) : interface(0), type(2), boolean(value) {}

    void Release();
};

extern MovieValue LoginFunctions_ManagerObj;
extern MovieValue LoginFunctions_LoginObj;
extern bool LoginFunctions_bUsingVirtualKeyboard;
extern const char* LoginFunctions_strEnteredText;
extern bool LoginFunctions_bUpdateCreationClubAvailability;
extern bool LoginFunctions_bCreationClubAvailable;

bool Value_ObjectInterface_Invoke(MovieObjectInterface* interface, void* object, MovieValue* result,
                   const char* method, const MovieValue* arguments, size_t count,
                   bool displayObject);
void Value_ObjectInterface_ObjectRelease(MovieObjectInterface* interface, MovieValue* value, void* data);

inline void MovieValue::Release()
{
    if (static_cast<uint8_t>(type >> 6) & 1)
    {
        Value_ObjectInterface_ObjectRelease(interface, this, managedData);
    }
}

inline void Invoke(const MovieValue& receiver, const char* method, const MovieValue& argument)
{
    Value_ObjectInterface_Invoke(receiver.interface, receiver.managedData, 0, method, &argument, 1,
                   (receiver.type & 0x8f) == 10);
}

void LoginFunctions_Update()
{
    if (LoginFunctions_bUsingVirtualKeyboard)
    {
        const char* textBuffer = "";
        if (LoginFunctions_strEnteredText)
        {
            textBuffer = LoginFunctions_strEnteredText;
        }
        MovieValue text(textBuffer);
        Invoke(LoginFunctions_ManagerObj, "onVKBTextEntered", text);
        Invoke(LoginFunctions_LoginObj, "onVKBTextEntered", text);
        LoginFunctions_bUsingVirtualKeyboard = false;
        text.Release();
    }
    if (LoginFunctions_bUpdateCreationClubAvailability)
    {
        MovieValue access(LoginFunctions_bCreationClubAvailable);
        Invoke(LoginFunctions_ManagerObj, "SetCreationClubAccess", access);
        LoginFunctions_bUpdateCreationClubAvailability = false;
        access.Release();
    }
}
}   // namespace f4m_1412a4450

// @f4 0x1412a46f0
// <lambda_c917cf2a8d406fbb5d624e085c76a3e1>::operator()   mainmenu.cpp:813
namespace f4m_1412a4700 {
extern unsigned char LoginFunctions_LegalDocsA[];

void BSTArray_CopyTo(void*, void*);
void LoginFunctions_PopulateEULA();

void lambda_c917cf2a_op_call(void*, uint32_t value2, void*, void* object)
{
    BSTArray_CopyTo(object, LoginFunctions_LegalDocsA);
    if (value2 == 0) {
        LoginFunctions_PopulateEULA();
    }
}
}   // namespace f4m_1412a4700

// @f4 0x1412a4730
// <lambda_c917cf2a8d406fbb5d624e085c76a3e1>::<helper_func_cdecl>   mainmenu.cpp:818
namespace f4m_1412a4740 {
extern unsigned char LoginFunctions_LegalDocsA[];

void BSTArray_CopyTo(void*, void*);
void LoginFunctions_PopulateEULA();

void lambda_c917cf2a_f(uint32_t value, void*, void* object)
{
    BSTArray_CopyTo(object, LoginFunctions_LegalDocsA);
    if (value == 0) {
        LoginFunctions_PopulateEULA();
    }
}
}   // namespace f4m_1412a4740

// @f4 0x1412a49a0
// <lambda_6d4359260f667c5c02878b9918893e31>::<lambda_6d4359260f667c5c02878b9918893e31>   mainmenu.cpp:1006
namespace f4m_1412a49b0 {
extern "C" void __fastcall Value_ObjectInterface_ObjectAddRef(void* p, void* dst, uint64_t f10);

struct _1412a49b0_Tail {
    uint64_t f10;
    uint64_t f18;
};

struct _1412a49b0_Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    _1412a49b0_Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    _1412a49b0_Obj(const _1412a49b0_Obj& o);
};

_1412a49b0_Obj::_1412a49b0_Obj(const _1412a49b0_Obj& o) {
    ptr = 0;
    flags = o.flags;
    tail = o.tail;
    if (o.IsOwned()) {
        void* p = o.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        Value_ObjectInterface_ObjectAddRef(p, this, a3);
    }
}
}   // namespace f4m_1412a49b0

// @f4 0x1412a4ce0
// LoginFunctions::Cleanup   mainmenu.cpp:1165
namespace f4m_1412a4cf0 {
extern unsigned int DAT_145adc110;
extern unsigned __int64 DAT_145adc118;
extern unsigned __int64 LoginFunctions_ManagerObj;
extern unsigned int DAT_145adc130;
extern unsigned __int64 DAT_145adc138;
extern unsigned __int64 LoginFunctions_LoginObj;
void Value_ObjectInterface_ObjectRelease(unsigned __int64, void*, unsigned __int64);

void LoginFunctions_Cleanup()
{
	if (((unsigned char)(DAT_145adc110 >> 6) & 1))
	{
	Value_ObjectInterface_ObjectRelease(LoginFunctions_ManagerObj, &LoginFunctions_ManagerObj, DAT_145adc118);
	LoginFunctions_ManagerObj = 0;
	}
	unsigned int v0 = DAT_145adc130;
	DAT_145adc110 = 1;
	if (((unsigned char)(v0 >> 6) & 1))
	{
	Value_ObjectInterface_ObjectRelease(LoginFunctions_LoginObj, &LoginFunctions_LoginObj, DAT_145adc138);
	LoginFunctions_LoginObj = 0;
	}
	DAT_145adc130 = 1;
}
}   // namespace f4m_1412a4cf0

// @f4 0x1412a4d70
// <lambda_c9ce6a585e26deaeab949d87d79953e1>::operator()   mainmenu.cpp:1601
namespace f4m_1412a4d80 {
char* InterfaceStrings_QMainMenu();
void BSUIMessageData_SendUIStringBoolMessage(char*, uint32_t, char*, uint8_t);
extern char MainMenu_LoadSaveListFinishedFS[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void lambda_c9ce6a58_op_call(char* arg0, uint8_t arg1)
{
    char* result1 = InterfaceStrings_QMainMenu();
    BSUIMessageData_SendUIStringBoolMessage(result1, 6, MainMenu_LoadSaveListFinishedFS, arg1);
}
}   // namespace f4m_1412a4d80

// @f4 0x1412a4db0
// <lambda_c9ce6a585e26deaeab949d87d79953e1>::<helper_func_cdecl>   mainmenu.cpp:1603
namespace f4m_1412a4dc0 {
// The menu object the call returns.  src: reasoned name
extern "C" void* InterfaceStrings_QMainMenu();

// Registers the table entry for the menu.  src: reasoned name
extern "C" void BSUIMessageData_SendUIStringBoolMessage(void* menu, int32_t type, void* table, uint8_t flag);

// The table the entry is registered in.  src: reasoned name
extern "C" uint8_t MainMenu_LoadSaveListFinishedFS[];

// Registers the menu in the given table, forwarding the flag.  src: reasoned name
void lambda_c9ce6a58(uint8_t flag)
{
    BSUIMessageData_SendUIStringBoolMessage(InterfaceStrings_QMainMenu(), 6, MainMenu_LoadSaveListFinishedFS, flag);
}
}   // namespace f4m_1412a4dc0

// @f4 0x1412a4e00
// <lambda_c4414c9f09a420b122d91443b1d39733>::operator()   mainmenu.cpp:1641
namespace f4m_1412a4e10 {
struct Result1;

struct Result1
{
	void** pVtable;
	unsigned int u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_1458d0ae8;
extern char DAT_142c4bb83[];
extern char DAT_142d216d8[];
extern void* DAT_142d8b120[];
void MemoryManager_UpdateInitState(void*, void*);
void MessageMenuManager_CreateOKMessage(unsigned __int64, void*, void*, Result1*, unsigned int, unsigned char);

void lambda_c4414c9f_op_call()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->u8 = 0;
	r1->pVtable = DAT_142d8b120;
	}
	MessageMenuManager_CreateOKMessage(DAT_1458d0ae8, DAT_142c4bb83, DAT_142d216d8, r1, 6, 0);
}
}   // namespace f4m_1412a4e10

// @f4 0x1412a4eb0
// <lambda_2018f1bf66c9e175b0b53e72ab19da69>::operator()   mainmenu.cpp:2469
namespace f4m_1412a4ec0 {
extern unsigned char MainMenu_ValidateUserFinishedFS[];

void* InterfaceStrings_QMainMenu();
void BSUIMessageData_SendUIStringBoolMessage(void*, int, void*, int);

void lambda_2018f1bf_op_call(void*, uint8_t value2)
{
    if (value2 == 0) {
        BSUIMessageData_SendUIStringBoolMessage(InterfaceStrings_QMainMenu(), 6, MainMenu_ValidateUserFinishedFS, 0);
    }
}
}   // namespace f4m_1412a4ec0

// @f4 0x1412a4ef0
// <lambda_2018f1bf66c9e175b0b53e72ab19da69>::<helper_func_cdecl>   mainmenu.cpp:2475
namespace f4m_1412a4f00 {
extern unsigned char MainMenu_ValidateUserFinishedFS[];

void* InterfaceStrings_QMainMenu();
void BSUIMessageData_SendUIStringBoolMessage(void*, int, void*, int);

void lambda_2018f1bf(uint8_t value)
{
    if (value == 0) {
        BSUIMessageData_SendUIStringBoolMessage(InterfaceStrings_QMainMenu(), 6, MainMenu_ValidateUserFinishedFS, 0);
    }
}
}   // namespace f4m_1412a4f00

// @f4 0x1412a4f50
// <lambda_f8de4c7a422493d80fd53aed9e972967>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412a4f60 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_f8de4c7a_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1412a4f60

// @f4 0x1412a4fd0
// <lambda_d0b6555d26d0e8e94b85ae49951c22d2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412a4fe0 {
struct Resource;
struct ResourceRegistry;

struct ResourceManager
{
    uint8_t managerState[0x200];
    uint8_t registryStorage;
};

struct ResourceVisitor
{
    uint32_t category;
};

extern ResourceManager* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(ResourceRegistry* registry, Resource* resource, uint32_t category);

bool lambda_d0b6555d_op_call(const ResourceVisitor* visitor, Resource* const* entry)
{
    Resource* resource = *entry;
    if (resource)
    {
        ResourceRegistry* registry = reinterpret_cast<ResourceRegistry*>(&DAT_1438ccfd0->registryStorage);
        BSResource_Streamer_RescheduleEntry_3(registry, resource, visitor->category);
    }
    return false;
}
}   // namespace f4m_1412a4fe0

// @f4 0x1412a5060
// <lambda_66327069a23ffd1a357952989b44591e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412a5070 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_66327069_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412a5070

// @f4 0x1412a5080
// <lambda_66327069a23ffd1a357952989b44591e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412a5090 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_66327069(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412a5090

// @f4 0x1412a50d0
// <lambda_5e6c7bce8395bbd3161bd06eac43779e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412a50e0 {
struct Object_1412a50e0
{
    char pad00[0xC];
    volatile uint32_t flags;        // 0x0C
};

struct Manager_1412a50e0
{
    char pad00[0x100];
    char queue[1];                  // 0x100
};

extern Manager_1412a50e0* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* queue, Object_1412a50e0* object);

bool lambda_5e6c7bce_op_call(void* unused, Object_1412a50e0** object)
{
    Object_1412a50e0* obj = *object;
    Manager_1412a50e0* manager = DAT_1438ccfd0;
uint32_t s = obj->flags & 0x70000000; if (s == 0x10000000 || s == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->queue, obj);
        obj->flags;
    }
    return true;
}
}   // namespace f4m_1412a50e0

// @f4 0x1412a5120
// <lambda_5e6c7bce8395bbd3161bd06eac43779e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412a5130 {
struct QueuedEntryState
{
    char pad00[0xc];
    volatile unsigned int flags;
};

struct EntryQueueOwner
{
    char pad000[0x100];
    char queue[8];
};

extern EntryQueueOwner* DAT_1438ccfd0;
void BSResource_EntryDBBase_ForceLoadEntry_2(void* queue, QueuedEntryState* entry);

// Queues the entry when it is in state 1 or 2.
bool lambda_5e6c7bce(QueuedEntryState** entryRef)
{
    EntryQueueOwner* owner = DAT_1438ccfd0;
    QueuedEntryState* entry = *entryRef;
    unsigned int state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(owner->queue, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412a5130

// @f4 0x1412a51d0
// std::_Func_impl<std::_Callable_obj<<lambda_6d4359260f667c5c02878b9918893e31>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1412a51e0 {
// The callable as the source holds it: the flags and two pointers.  src: reasoned name
struct SourceCallable {
    volatile uint32_t flags;  // 0x00
    void* field10;   // 0x08
    void* field18;   // 0x10
};

// The source the implementation object is built from.  src: reasoned name
struct SourceBundle {
    void* field00;          // 0x00
    SourceCallable callable;  // 0x08
};

// The callable as the implementation object holds it.  src: reasoned name
struct ImplCallable {
    void* slot;      // 0x00
    uint32_t flags;  // 0x08
    void* field18;   // 0x10
    void* field20;   // 0x18
};

// The implementation object: its vtable and the callable.  src: reasoned name
struct ImplObject {
    void* vtbl;          // 0x00
    ImplCallable callable;  // 0x08
};

extern "C" void* DAT_142d8b718;  // ??_7_Func_impl<_Callable_obj<lambda_...>, ...>
extern "C" void Value_ObjectInterface_ObjectAddRef(void* value, void** slot, void* extra);

// Builds the implementation object: installs the vtable, copies the callable and,
// when its move flag is set, moves the stored pointer and notifies it.
// src: reasoned name
ImplObject* MakeImplObject(ImplObject* self, const SourceBundle* src)
{
    ImplCallable* callable = &self->callable;
    self->vtbl = &DAT_142d8b718;
    callable->slot = 0;
    callable->flags = src->callable.flags;
    callable->field18 = src->callable.field10;
    callable->field20 = src->callable.field18;
    uint32_t bits = src->callable.flags >> 6;
    if (bits & 1) {
        void* value = src->field00;
        callable->slot = value;
        Value_ObjectInterface_ObjectAddRef(value, &callable->slot, callable->field18);
    }
    return self;
}
}   // namespace f4m_1412a51e0

// @f4 0x1412a5270
// std::_Callable_base<<lambda_6d4359260f667c5c02878b9918893e31>,0>::_Callable_base<<lambda_6d4359260f667c5c02878b9918893e31>,0><<lambda_6d4359260f667c5c02878b9918893e31> &>   xrefwrap:317
namespace f4m_1412a5280 {
extern "C" void __fastcall Value_ObjectInterface_ObjectAddRef(void* p, void* dst, uint64_t f10);

struct _1412a5280_Tail {
    uint64_t f10;
    uint64_t f18;
};

struct _1412a5280_Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    _1412a5280_Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    _1412a5280_Obj(const _1412a5280_Obj& o);
};

_1412a5280_Obj::_1412a5280_Obj(const _1412a5280_Obj& o) {
    ptr = 0;
    flags = o.flags;
    tail = o.tail;
    if (o.IsOwned()) {
        void* p = o.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        Value_ObjectInterface_ObjectAddRef(p, this, a3);
    }
}
}   // namespace f4m_1412a5280

// @f4 0x1412a5340
// std::_Func_impl<std::_Callable_obj<<lambda_6d4359260f667c5c02878b9918893e31>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1412a5350 {
extern "C" uint8_t DAT_142d8b718;
extern "C" void Value_ObjectInterface_ObjectAddRef(void* boundObject, void* closure, void* extra);

struct Closure_1412a5350
{
    void* boundObject;                  
    uint32_t flags;                     
    uint32_t unk0c;                     
    void* unk10;                        
    void* unk18;                        
};

struct Source_1412a5350
{
    void* boundObject;                  
    uint32_t flags;                     
    uint32_t unk0c;                     
    void* unk10;                        
    void* unk18;                        
};

struct FunctionObject_1412a5350
{
    void* vtable;                        
    Closure_1412a5350 closure;           
};

FunctionObject_1412a5350* std_Func_impl_ctor(FunctionObject_1412a5350* function, Source_1412a5350* source)
{
    Closure_1412a5350* closure = &function->closure;
    function->vtable = &DAT_142d8b718;
    closure->boundObject = 0;
    closure->flags = source->flags;
    (&closure->unk10)[0] = source->unk10;
    closure->unk18 = source->unk18;

    bool enabled = (source->flags >> 6) & 1;
    if (enabled)
    {
        void* obj = source->boundObject;
        closure->boundObject = obj;
        Value_ObjectInterface_ObjectAddRef(obj, closure, closure->unk10);
    }

    return function;
}
}   // namespace f4m_1412a5350

// @f4 0x1412a53e0
// std::_Callable_base<<lambda_6d4359260f667c5c02878b9918893e31>,0>::_Callable_base<<lambda_6d4359260f667c5c02878b9918893e31>,0><<lambda_6d4359260f667c5c02878b9918893e31> >   xrefwrap:317
namespace f4m_1412a53f0 {
extern "C" void __fastcall Value_ObjectInterface_ObjectAddRef(void* p, void* dst, uint64_t f10);

struct _1412a53f0_Tail {
    uint64_t f10;
    uint64_t f18;
};

struct _1412a53f0_Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    _1412a53f0_Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    _1412a53f0_Obj(const _1412a53f0_Obj& o);
};

_1412a53f0_Obj::_1412a53f0_Obj(const _1412a53f0_Obj& o) {
    ptr = 0;
    flags = o.flags;
    tail = o.tail;
    if (o.IsOwned()) {
        void* p = o.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        Value_ObjectInterface_ObjectAddRef(p, this, a3);
    }
}
}   // namespace f4m_1412a53f0

// @f4 0x1412a5430
// std::_Callable_obj<<lambda_6d4359260f667c5c02878b9918893e31>,0>::_Callable_obj<<lambda_6d4359260f667c5c02878b9918893e31>,0><<lambda_6d4359260f667c5c02878b9918893e31> >   xrefwrap:415
namespace f4m_1412a5440 {
extern "C" void __fastcall Value_ObjectInterface_ObjectAddRef(void* p, void* dst, uint64_t f10);

struct _1412a5440_Tail {
    uint64_t f10;
    uint64_t f18;
};

struct _1412a5440_Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    _1412a5440_Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    _1412a5440_Obj(const _1412a5440_Obj& o);
};

_1412a5440_Obj::_1412a5440_Obj(const _1412a5440_Obj& o) {
    ptr = 0;
    flags = o.flags;
    tail = o.tail;
    if (o.IsOwned()) {
        void* p = o.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        Value_ObjectInterface_ObjectAddRef(p, this, a3);
    }
}
}   // namespace f4m_1412a5440

// @f4 0x1412a5480
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)><<lambda_6d4359260f667c5c02878b9918893e31> >   functional:673
namespace f4m_1412a5490 {
void std_Func_class_Do_alloc(char*, char*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* std_function_ctor(char* arg0, char* arg1)
{
    uint64_t out1;
    std_Func_class_Do_alloc(arg0, arg1, &out1);
    return arg0;
}
}   // namespace f4m_1412a5490

// @f4 0x1412a5a60
// std::_Allocate<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &),0>,std::allocator<std::_Func_class<v   xmemory0:22
namespace f4m_1412a5a70 {
// std_Allocate: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1412a5a70 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1412a5a70(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1412a5a70* std_Allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1412a5a70) < a_count ||
               (block = HeapAllocate_1412a5a70(a_count * sizeof(Item_1412a5a70))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1412a5a70*>(block);
}
}   // namespace f4m_1412a5a70

// @f4 0x1412a5ad0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_6d4359260f667c5c02878b9918893e31>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:22
namespace f4m_1412a5ae0 {
// std_Allocate_2: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1412a5ae0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1412a5ae0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1412a5ae0* std_Allocate_2(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1412a5ae0) < a_count ||
               (block = HeapAllocate_1412a5ae0(a_count * sizeof(Item_1412a5ae0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1412a5ae0*>(block);
}
}   // namespace f4m_1412a5ae0

// @f4 0x1412a5b40
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_a83b60c3ea7bc1c3fbb195647ef164f0>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:22
namespace f4m_1412a5b50 {
// std_Allocate_3: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1412a5b50 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1412a5b50(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1412a5b50* std_Allocate_3(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1412a5b50) < a_count ||
               (block = HeapAllocate_1412a5b50(a_count * sizeof(Item_1412a5b50))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1412a5b50*>(block);
}
}   // namespace f4m_1412a5b50

// @f4 0x1412a5bb0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_c4414c9f09a420b122d91443b1d39733>,0>,std::allocator<std::_Func_class<void,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Ni   xmemory0:22
namespace f4m_1412a5bc0 {
extern unsigned char DAT_1438cc980[];  // MemoryManager instance  // src: PDB 1.10.155
extern unsigned DAT_1438cce00;         // MemoryManager init fence  // src: PDB 1.10.155

void MemoryManager_UpdateInitState(void* manager, unsigned* initFence);                                       // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* manager, unsigned __int64 size, unsigned alignment, bool aligned); // MemoryManager::Allocate  // src: PDB 1.10.155

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// std::_Allocate  // src: PDB 1.10.155
// Allocates room for count stored callables from the game heap; throws bad_alloc on overflow or failure.
static void* GameAllocate(unsigned __int64 size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}

void* std_Allocate_4(unsigned __int64 count, void*)
{
    void* block = 0;
    if (count != 0) {
        if (count > (unsigned __int64)-1 / 16
            || (block = GameAllocate(count * 16)) == 0)
            std::_Xbad_alloc();
    }
    return block;
}
}   // namespace f4m_1412a5bc0

// @f4 0x1412a5c20
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_c917cf2a8d406fbb5d624e085c76a3e1>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BS   xmemory0:22
namespace f4m_1412a5c30 {
// std_Allocate_5: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1412a5c30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1412a5c30(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1412a5c30* std_Allocate_5(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1412a5c30) < a_count ||
               (block = HeapAllocate_1412a5c30(a_count * sizeof(Item_1412a5c30))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1412a5c30*>(block);
}
}   // namespace f4m_1412a5c30

// @f4 0x1412a5ce0
// std::_Callable_obj<<lambda_c917cf2a8d406fbb5d624e085c76a3e1>,0>::_ApplyX<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &>   xrefwrap:431
namespace f4m_1412a5cf0 {
float BSTArray_CopyTo(char*, char*);
float LoginFunctions_PopulateEULA(float);
extern char LoginFunctions_LegalDocsA[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float std_Callable_obj_ApplyX(char* arg0, char* arg1, char* arg2, char* arg3)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    float result2 = BSTArray_CopyTo(arg3, LoginFunctions_LegalDocsA);
    if (value1 == 0) {
        return LoginFunctions_PopulateEULA(result2);
    }
    return result2;
}
}   // namespace f4m_1412a5cf0

// @f4 0x1412a5d40
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<<lambda_6d4359260f667c5c02878b991889   functional:516
namespace f4m_1412a5d50 {
// src: PC_PDB_2019 0x1412a5d50
extern "C" {
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980[];
    extern char DAT_142d8b718[];
    void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(void* cbuffer, unsigned long long size, unsigned int align, bool flag);
    void Value_ObjectInterface_ObjectAddRef(void* object, void* value, void* arg);
}
namespace std { __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(); }
struct BindObj { void* f0; unsigned int f8; char pad[4]; void* f10; void* f18; };
struct Callable { void* f0; unsigned int f8; char pad[4]; void* f10; void* f18; };
struct FuncImpl { const void* vtbl; Callable callable; };
struct ImplRef { FuncImpl* p; };
struct FuncClass { char pad[0x18]; FuncImpl* impl; };

void std_Func_class_Do_alloc(FuncClass* self, BindObj* src) {
    ImplRef ir; 
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ir.p = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false);
    if (!ir.p) std::_Xbad_alloc();
    Callable* c = &ir.p->callable;
    ir.p->vtbl = &DAT_142d8b718;
    Callable* d = &ir.p->callable; c = d; c->f0 = 0; c->f8 = src->f8; c->f10 = src->f10; c->f18 = src->f18;
    unsigned int hi = src->f8 >> 6; bool b = (hi & 1) != 0;
    if (b) { void* fn = src->f0; void* a3; c->f0 = fn; memcpy(&a3, (char*)c+0x10, 8); Value_ObjectInterface_ObjectAddRef(fn, c, a3); }
    self->impl = ir.p;
}
}   // namespace f4m_1412a5d50

// @f4 0x1412a61a0
// <lambda_6d4359260f667c5c02878b9918893e31>::<lambda_6d4359260f667c5c02878b9918893e31>
namespace f4m_1412a61b0 {
extern "C" void __fastcall Value_ObjectInterface_ObjectAddRef(void* p, void* dst, uint64_t f10);

struct _1412a61b0_Tail {
    uint64_t f10;
    uint64_t f18;
};

struct _1412a61b0_Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    _1412a61b0_Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    _1412a61b0_Obj(const _1412a61b0_Obj& o);
};

_1412a61b0_Obj::_1412a61b0_Obj(const _1412a61b0_Obj& o) {
    ptr = 0;
    flags = o.flags;
    tail = o.tail;
    if (o.IsOwned()) {
        void* p = o.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        Value_ObjectInterface_ObjectAddRef(p, this, a3);
    }
}
}   // namespace f4m_1412a61b0

// @f4 0x1412a61f0
// TMenuFactory<MainMenu,&g_pMainMenuNameA>::TMenuFactory<MainMenu,&g_pMainMenuNameA>   tmenufactory.h:39
namespace f4m_1412a6200 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the MainMenu creator with the UI, creating the UI on first use.  src: STRING "MainMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "MainMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_1412a6200

// @f4 0x1412a6270
// std::_Callable_obj<<lambda_6d4359260f667c5c02878b9918893e31>,0>::_Callable_obj<<lambda_6d4359260f667c5c02878b9918893e31>,0>   xrefwrap:409
namespace f4m_1412a6280 {
extern "C" void __fastcall Value_ObjectInterface_ObjectAddRef(void* p, void* dst, uint64_t f10);

struct _1412a6280_Tail {
    uint64_t f10;
    uint64_t f18;
};

struct _1412a6280_Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    _1412a6280_Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    _1412a6280_Obj(const _1412a6280_Obj& o);
};

_1412a6280_Obj::_1412a6280_Obj(const _1412a6280_Obj& o) {
    ptr = 0;
    flags = o.flags;
    tail = o.tail;
    if (o.IsOwned()) {
        void* p = o.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        Value_ObjectInterface_ObjectAddRef(p, this, a3);
    }
}
}   // namespace f4m_1412a6280

// @f4 0x1412a62c0
// std::_Callable_obj<<lambda_6d4359260f667c5c02878b9918893e31>,0>::_Callable_obj<<lambda_6d4359260f667c5c02878b9918893e31>,0>   xrefwrap:404
namespace f4m_1412a62d0 {
extern "C" void __fastcall Value_ObjectInterface_ObjectAddRef(void* p, void* dst, uint64_t f10);

struct _1412a62d0_Tail {
    uint64_t f10;
    uint64_t f18;
};

struct _1412a62d0_Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    _1412a62d0_Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    _1412a62d0_Obj(const _1412a62d0_Obj& o);
};

_1412a62d0_Obj::_1412a62d0_Obj(const _1412a62d0_Obj& o) {
    ptr = 0;
    flags = o.flags;
    tail = o.tail;
    if (o.IsOwned()) {
        void* p = o.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        Value_ObjectInterface_ObjectAddRef(p, this, a3);
    }
}
}   // namespace f4m_1412a62d0

// @f4 0x1412a6380
// std::_Func_impl<std::_Callable_obj<<lambda_6d4359260f667c5c02878b9918893e31>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1412a6390 {
extern "C" uint8_t DAT_142d8b718;
extern "C" void Value_ObjectInterface_ObjectAddRef(void* boundObject, void* closure, void* extra);

struct Closure_1412a6390
{
    void* boundObject;                  
    uint32_t flags;                     
    uint32_t unk0c;                     
    void* unk10;                        
    void* unk18;                        
};

struct Source_1412a6390
{
    void* boundObject;                  
    uint32_t flags;                     
    uint32_t unk0c;                     
    void* unk10;                        
    void* unk18;                        
};

struct FunctionObject_1412a6390
{
    void* vtable;                        
    Closure_1412a6390 closure;           
};

FunctionObject_1412a6390* std_Func_impl_ctor_2(FunctionObject_1412a6390* function, Source_1412a6390* source)
{
    Closure_1412a6390* closure = &function->closure;
    function->vtable = &DAT_142d8b718;
    closure->boundObject = 0;
    closure->flags = source->flags;
    (&closure->unk10)[0] = source->unk10;
    closure->unk18 = source->unk18;

    bool enabled = (source->flags >> 6) & 1;
    if (enabled)
    {
        void* obj = source->boundObject;
        closure->boundObject = obj;
        Value_ObjectInterface_ObjectAddRef(obj, closure, closure->unk10);
    }

    return function;
}
}   // namespace f4m_1412a6390

// @f4 0x1412a6560
// <lambda_6d4359260f667c5c02878b9918893e31>::~<lambda_6d4359260f667c5c02878b9918893e31>
namespace f4m_1412a6570 {
extern "C" void Value_ObjectInterface_ObjectRelease(void* ptr, void* self, void* arg);

struct FUN_140b09010_Struct {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

extern "C" void lambda_6d435926_dtor(FUN_140b09010_Struct* self)
{
    uint32_t bits = self->unk08;
    uint8_t shifted = static_cast<uint8_t>(bits >> 6);
    if ((shifted & 1) != 0) {
        void* ptr = self->unk00;
        void* arg = self->unk10;
        Value_ObjectInterface_ObjectRelease(ptr, self, arg);
        self->unk00 = nullptr;
        self->unk08 = 0;
    } else {
        self->unk08 = 0;
    }
}
}   // namespace f4m_1412a6570

// @f4 0x1412a65a0
// std::_Callable_base<<lambda_6d4359260f667c5c02878b9918893e31>,0>::~_Callable_base<<lambda_6d4359260f667c5c02878b9918893e31>,0>
namespace f4m_1412a65b0 {
extern "C" void Value_ObjectInterface_ObjectRelease(void* ptr, void* self, void* arg);

struct FUN_140b09010_Struct {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

extern "C" void std_Callable_base_dtor(FUN_140b09010_Struct* self)
{
    uint32_t bits = self->unk08;
    uint8_t shifted = static_cast<uint8_t>(bits >> 6);
    if ((shifted & 1) != 0) {
        void* ptr = self->unk00;
        void* arg = self->unk10;
        Value_ObjectInterface_ObjectRelease(ptr, self, arg);
        self->unk00 = nullptr;
        self->unk08 = 0;
    } else {
        self->unk08 = 0;
    }
}
}   // namespace f4m_1412a65b0

// @f4 0x1412a65e0
// std::_Callable_obj<<lambda_6d4359260f667c5c02878b9918893e31>,0>::~_Callable_obj<<lambda_6d4359260f667c5c02878b9918893e31>,0>
namespace f4m_1412a65f0 {
extern "C" void Value_ObjectInterface_ObjectRelease(void* ptr, void* self, void* arg);

struct FUN_140b09010_Struct {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

extern "C" void std_Callable_obj_dtor(FUN_140b09010_Struct* self)
{
    uint32_t bits = self->unk08;
    uint8_t shifted = static_cast<uint8_t>(bits >> 6);
    if ((shifted & 1) != 0) {
        void* ptr = self->unk00;
        void* arg = self->unk10;
        Value_ObjectInterface_ObjectRelease(ptr, self, arg);
        self->unk00 = nullptr;
        self->unk08 = 0;
    } else {
        self->unk08 = 0;
    }
}
}   // namespace f4m_1412a65f0

// @f4 0x1412a6630
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,enum BSPlatform::BNetResul   functional:516
namespace f4m_1412a6640 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1412a6640

// @f4 0x1412a6700
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &)>::~function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform   functional:637
namespace f4m_1412a6710 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor();
};

void ObjectStub::std_function_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1412a6710

// @f4 0x1412a67f0
// nsMainMenu::DLCChanged_ConfirmResetCallback::operator()   mainmenu.cpp:350
namespace f4m_1412a6800 {
struct FUN_1412a6800_Settings
{
    uint8_t unk00[0x25];
    bool    a; // 0x25
    bool    b; // 0x26
};

extern FUN_1412a6800_Settings* appMain;
struct FUN_1412a6800_Part;
void MainMenu_ShowLoading(FUN_1412a6800_Part* part, void* arg);

// Reasoned: unless skipped, refreshes the part (0x10) and turns both settings on.
struct FUN_1412a6800_Object
{
    void nsMainMenu_DLCChanged_ConfirmResetCallback_op_call(bool skip);

    uint8_t             unk00[0x10];
    FUN_1412a6800_Part* part; // 0x10
};

void FUN_1412a6800_Object::nsMainMenu_DLCChanged_ConfirmResetCallback_op_call(bool skip)
{
    if (!skip)
    {
        MainMenu_ShowLoading(part, NULL);
        FUN_1412a6800_Settings* settings = appMain;
        settings->a = true;
        settings->b = true;
    }
}
}   // namespace f4m_1412a6800

// @f4 0x1412a6820
// nsMainMenu::DeviceSelectCallback::operator()   mainmenu.cpp:287
namespace f4m_1412a6830 {
// Does nothing (an empty override or callback).
void nsMainMenu_DeviceSelectCallback_op_call()
{
}
}   // namespace f4m_1412a6830

// @f4 0x1412a6830
// nsMainMenu::NoDurangoUserSignedInCallback::operator()   mainmenu.cpp:308
namespace f4m_1412a6840 {
// Does nothing (an empty override or callback).
void nsMainMenu_NoDurangoUserSignedInCallback_op_call()
{
}
}   // namespace f4m_1412a6840

// @f4 0x1412a6850
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_1412a6860 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142d8b618[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink1412a6860 {
    const void* const* vftable;

    EventSink1412a6860* std_Func_base_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink1412a6860* EventSink1412a6860::std_Func_base_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_142d8b618;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1412a6860

// @f4 0x1412a68a0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &),0>,std::allocator<std::_Func_class<void,enum BSPlat
namespace f4m_1412a68b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d8b618[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142d8b618;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1412a68b0

// @f4 0x1412a68f0
// std::_Func_impl<std::_Callable_obj<<lambda_6d4359260f667c5c02878b9918893e31>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni
namespace f4m_1412a6900 {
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
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern const void* const DAT_142d8b718[];
extern const void* const DAT_142d1ff08[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

struct SavedMenuValueCallback
{
    const void* const* callableVtable;
    Scaleform::GFx::Value capturedValue;

    void* Destroy(unsigned int flags);
};

// src: PC_PDB_2019 0x1412a6900 (scalar deleting destructor of a MainMenu lambda wrapper)
void* SavedMenuValueCallback::Destroy(unsigned int flags)
{
    callableVtable = DAT_142d8b718;
    capturedValue.Reset();
    callableVtable = DAT_142d1ff08;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace f4m_1412a6900

// @f4 0x1412a6990
// std::_Func_impl<std::_Callable_obj<<lambda_a83b60c3ea7bc1c3fbb195647ef164f0>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni
namespace f4m_1412a69a0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142d1ff08[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct PlatformResultCallback
{
    const void* dispatch;
};

PlatformResultCallback* std_Func_impl_scalar_deleting_destructor_2(PlatformResultCallback* callback, uint32_t flags)
{
    callback->dispatch = DAT_142d1ff08;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, callback, false);
    }
    return callback;
}
}   // namespace f4m_1412a69a0

// @f4 0x1412a69e0
// std::_Func_impl<std::_Callable_obj<<lambda_c4414c9f09a420b122d91443b1d39733>,0>,std::allocator<std::_Func_class<void,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,void,std::
namespace f4m_1412a69f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c9c048[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    *self = DAT_142c9c048;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1412a69f0

// @f4 0x1412a6a30
// std::_Func_impl<std::_Callable_obj<<lambda_c917cf2a8d406fbb5d624e085c76a3e1>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,B
namespace f4m_1412a6a40 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d1ffc8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_4(void** self, uint32_t flags) {
    *self = DAT_142d1ffc8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1412a6a40

// @f4 0x1412a6a80
// nsMainMenu::DLCChanged_ConfirmResetCallback::`scalar deleting destructor'
namespace f4m_1412a6a90 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* nsMainMenu_DLCChanged_ConfirmResetCallback_scalar_deleting_destructor(unsigned int flags);
};

void* IMessageBoxCallback::nsMainMenu_DLCChanged_ConfirmResetCallback_scalar_deleting_destructor(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412a6a90

// @f4 0x1412a6ad0
// nsMainMenu::DeviceSelectCallback::`scalar deleting destructor'
namespace f4m_1412a6ae0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* nsMainMenu_DeviceSelectCallback_scalar_deleting_destructor(unsigned int flags);
};

void* IMessageBoxCallback::nsMainMenu_DeviceSelectCallback_scalar_deleting_destructor(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412a6ae0

// @f4 0x1412a6b20
// MainMenu::`scalar deleting destructor'
namespace f4m_1412a6b30 {
extern "C" void MainMenu_dtor(void *obj);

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
    void *MainMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::MainMenu_scalar_deleting_destructor(unsigned int flag)
{
    MainMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_1412a6b30

// @f4 0x1412a6b60
// nsMainMenu::NoDurangoUserSignedInCallback::`scalar deleting destructor'
namespace f4m_1412a6b70 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* nsMainMenu_NoDurangoUserSignedInCallback_scalar_deleting_destructor(unsigned int flags);
};

void* IMessageBoxCallback::nsMainMenu_NoDurangoUserSignedInCallback_scalar_deleting_destructor(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412a6b70

// @f4 0x1412a6c70
// BSSystemUtility::SetNoUserWarningCallback   bssystemutility.h:236
namespace f4m_1412a6c80 {
void std_function_op_assign(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSSystemUtility_SetNoUserWarningCallback(char* arg0, char* arg1)
{
    std_function_op_assign((arg0 + 0xC0));
    char* value2 = *reinterpret_cast<char**>((arg1 + 0x18));
    if (value2 != 0) {
        char* value3 = *reinterpret_cast<char**>(value2);
        bool value4 = value2 != arg1;
        (*reinterpret_cast<void (***)(char*, bool)>(value2))[4](value2, value4);
        *reinterpret_cast<char**>((arg1 + 0x18)) = 0;
    }
    char* value7 = *reinterpret_cast<char**>((arg1 + 0x18));
    if (value7 != 0) {
        char* value8 = *reinterpret_cast<char**>(value7);
        bool value9 = value7 != arg1;
        (*reinterpret_cast<void (***)(char*, bool)>(value7))[4](value7, value9);
        *reinterpret_cast<char**>((arg1 + 0x18)) = 0;
    }
}
}   // namespace f4m_1412a6c80

// @f4 0x1412a6cd0
// nsMainMenu::TriggerMainMenuMusic   mainmenu.cpp:264
namespace f4m_1412a6ce0 {
extern const char DAT_142c4bb83[];
extern char* DAT_145adc0f8;
extern uint16_t nsMainMenu_MainMusicAttenuation;
extern bool nsMainMenu_MusicCategoryApplied;

struct MusicPath {
    char buffer[0x104];
    char* path;
};

struct SoundKey {
    uint64_t unk00;
    uint64_t unk08;
};

struct AudioManager;
struct MusicCache;
extern MusicCache nsMainMenu_hMainMenuMusicHandle;

char* BSResource_PrepareName(char* buffer, uint32_t size, const char* base, const char* folder);
void BSResource_ID_ctor(SoundKey* key, const char* path);
AudioManager* BSAudioManager_QInstance();
void BSAudioManager_GetSoundHandleByFile(AudioManager* manager, MusicCache* cache, SoundKey* key, uint32_t type, uint8_t flags, const char* base);
void BSSoundHandle_SetStaticAttenuation(MusicCache* cache, uint16_t volume);
void BSSoundHandle_Play(MusicCache* cache);

// Points the music cache at the data folder's music directory.
void nsMainMenu_TriggerMainMenuMusic() {
    MusicPath music;
    music.path = BSResource_PrepareName(music.buffer, sizeof(music.buffer), DAT_145adc0f8 ? DAT_145adc0f8 : DAT_142c4bb83, "music\\");
    SoundKey key;
    BSResource_ID_ctor(&key, music.path);
    BSAudioManager_GetSoundHandleByFile(BSAudioManager_QInstance(), &nsMainMenu_hMainMenuMusicHandle, &key, 0x30, 0x80, DAT_145adc0f8 ? DAT_145adc0f8 : DAT_142c4bb83);
    BSSoundHandle_SetStaticAttenuation(&nsMainMenu_hMainMenuMusicHandle, nsMainMenu_MainMusicAttenuation);
    BSSoundHandle_Play(&nsMainMenu_hMainMenuMusicHandle);
    nsMainMenu_MusicCategoryApplied = false;
}
}   // namespace f4m_1412a6ce0

// @f4 0x1412a6d90
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &),0>,std::allocator<std::_Func_class<void,enum BSPlat   functional:239
namespace f4m_1412a6da0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d8b658;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d8b658;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1412a6da0

// @f4 0x1412a6e00
// std::_Func_impl<std::_Callable_obj<<lambda_6d4359260f667c5c02878b9918893e31>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1412a6e10 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// The lambda wrapper's vtable.  src: RTTI (??_7?$_Func_impl@U?$_Callable_obj@V<lambda_...)
extern "C" unsigned char DAT_142d8b718[];

// Memory-manager state and the "manager ready" notifier.  src: reasoned name
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);

// Takes a second reference to a captured handle.  src: reasoned name
extern "C" void Value_ObjectInterface_ObjectAddRef(void* src, void** dst, void* type);

// The capture's flag word; bit 6 marks a reference the copy has to own.
// src: reasoned name
typedef union
{
    uint32_t raw;
    struct
    {
        uint32_t low : 6;
        uint32_t owned : 1;
        uint32_t high : 25;
    } f;
} CaptureFlags;

// The two-pointer tail of the capture.  src: reasoned name
typedef struct
{
    void* value;   // 0x00
    void* extra;   // 0x08
} CaptureTail;

// The captured state of the lambda: a handle, its flags and the tail.
// src: reasoned name
struct Capture
{
    void* handle;        // 0x00
    CaptureFlags flags;  // 0x08
    CaptureTail tail;    // 0x10

    Capture() : handle(0), flags(), tail() {}

    // Copies the capture; an owned handle is re-referenced through the helper.
    // src: reasoned name
    __forceinline Capture(const Capture& other)
        : handle(0), flags(other.flags), tail(other.tail)
    {
        bool owned = other.flags.f.owned != 0;
        if (owned)
            Value_ObjectInterface_ObjectAddRef(handle = other.handle, &handle, tail.value);
    }
};

// The callable the table stores: a vtable and the captured state.
// src: reasoned name
struct FuncImpl
{
    void* vtbl;      // 0x00
    Capture cap;     // 0x08

    __forceinline FuncImpl(const FuncImpl& other) : vtbl(DAT_142d8b718), cap(other.cap) {}
};

// Allocates (if needed) and copy-constructs one callable wrapper.
// src: reasoned name
FuncImpl* CopyFunc_1412a6e10(FuncImpl* src, FuncImpl* where)
{
    if (!where)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        where = (FuncImpl*)((MemoryManager*)DAT_1438cc980)->Allocate(0x30, 0, false);
        if (!where)
            std::_Xbad_alloc();
    }
    ::new ((void*)where) FuncImpl(*src);
    return where;
}
}   // namespace f4m_1412a6e10

// @f4 0x1412a6eb0
// std::_Func_impl<std::_Callable_obj<<lambda_a83b60c3ea7bc1c3fbb195647ef164f0>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1412a6ec0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
};
extern void* DAT_142d8b6d8[];

Object* std_Func_impl_Copy_2(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142d8b6d8;
	pObject->u8 = apThis->u8;
	return pObject;
}
}   // namespace f4m_1412a6ec0

// @f4 0x1412a6f20
// std::_Func_impl<std::_Callable_obj<<lambda_c4414c9f09a420b122d91443b1d39733>,0>,std::allocator<std::_Func_class<void,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,void,std::   functional:239
namespace f4m_1412a6f30 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* DAT_142d8b758[];

Object* std_Func_impl_Copy_3(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142d8b758;
	return pObject;
}
}   // namespace f4m_1412a6f30

// @f4 0x1412a6f80
// std::_Func_impl<std::_Callable_obj<<lambda_c917cf2a8d406fbb5d624e085c76a3e1>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,B   functional:239
namespace f4m_1412a6f90 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* DAT_142d8b698[];

Object* std_Func_impl_Copy_4(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142d8b698;
	return pObject;
}
}   // namespace f4m_1412a6f90

// @f4 0x1412a6fe0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &),0>,std::allocator<std::_Func_class<void,enum BSPlat   functional:239
namespace f4m_1412a6ff0 {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSExternalServerStatusInfo&)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSExternalServerStatusInfo&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct BNetServerStatusCallbackFuncImpl
{
    virtual BNetServerStatusCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetServerStatusCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* info) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetServerStatusCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetServerStatusCallbackFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1412a6ff0

// @f4 0x1412a7040
// std::_Func_impl<std::_Callable_obj<<lambda_6d4359260f667c5c02878b9918893e31>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1412a7050 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_6d435926...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambda6d435926FuncImpl
{
    virtual Lambda6d435926FuncImpl* _Copy(void* where) = 0;
    virtual Lambda6d435926FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda6d435926FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda6d435926FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1412a7050

// @f4 0x1412a70a0
// std::_Func_impl<std::_Callable_obj<<lambda_a83b60c3ea7bc1c3fbb195647ef164f0>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1412a70b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a83b60c3...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdaa83b60c3FuncImpl
{
    virtual Lambdaa83b60c3FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa83b60c3FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa83b60c3FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaa83b60c3FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1412a70b0

// @f4 0x1412a7100
// std::_Func_impl<std::_Callable_obj<<lambda_c4414c9f09a420b122d91443b1d39733>,0>,std::allocator<std::_Func_class<void,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,void,std::   functional:239
namespace f4m_1412a7110 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c4414c9f...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdac4414c9fFuncImpl
{
    virtual Lambdac4414c9fFuncImpl* _Copy(void* where) = 0;
    virtual Lambdac4414c9fFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac4414c9fFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdac4414c9fFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1412a7110

// @f4 0x1412a7160
// std::_Func_impl<std::_Callable_obj<<lambda_c917cf2a8d406fbb5d624e085c76a3e1>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,B   functional:239
namespace f4m_1412a7170 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c917cf2a...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdac917cf2aFuncImpl
{
    virtual Lambdac917cf2aFuncImpl* _Copy(void* where) = 0;
    virtual Lambdac917cf2aFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac917cf2aFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdac917cf2aFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1412a7170

// @f4 0x1412a71c0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &),0>,std::allocator<std::_Func_class<void,enum BSPlat   functional:239
namespace f4m_1412a71d0 {
struct Thunk
{
	void* pA;
	void (*pFunc)(int, void*, void*);
};

void std_Func_impl_Do_call(Thunk* apThis, int* apA, void** apB, void* apC)
{
	apThis->pFunc(*apA, *apB, apC);
}
}   // namespace f4m_1412a71d0

// @f4 0x1412a71e0
// std::_Func_impl<std::_Callable_obj<<lambda_6d4359260f667c5c02878b9918893e31>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1412a71f0 {
void lambda_6d435926_op_call(void* self, int value, void* ptr);

void std_Func_impl_Do_call_2(void* self, int* arg1, void** arg2)
{
    lambda_6d435926_op_call((char*)self + 8, *arg1, *arg2);
}
}   // namespace f4m_1412a71f0

// @f4 0x1412a71f0
// std::_Func_impl<std::_Callable_obj<<lambda_a83b60c3ea7bc1c3fbb195647ef164f0>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1412a7200 {
void lambda_a83b60c3_op_call(void* self, int value, void* ptr);

void std_Func_impl_Do_call_3(void* self, int* arg1, void** arg2)
{
    lambda_a83b60c3_op_call((char*)self + 8, *arg1, *arg2);
}
}   // namespace f4m_1412a7200

// @f4 0x1412a7200
// std::_Func_impl<std::_Callable_obj<<lambda_c4414c9f09a420b122d91443b1d39733>,0>,std::allocator<std::_Func_class<void,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,void,std::   functional:239
namespace f4m_1412a7210 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_c4414c9f_op_call(void*);

void std_Func_impl_Do_call_4(Object* apArg1)
{
    lambda_c4414c9f_op_call(&apArg1->m8);
}
}   // namespace f4m_1412a7210

// @f4 0x1412a7210
// std::_Func_impl<std::_Callable_obj<<lambda_c917cf2a8d406fbb5d624e085c76a3e1>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,B   functional:239
namespace f4m_1412a7220 {
float BSTArray_CopyTo(char*, char*);
float LoginFunctions_PopulateEULA(float);
extern char LoginFunctions_LegalDocsA[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float std_Func_impl_Do_call_5(char* arg0, char* arg1, char* arg2, char* arg3)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    float result2 = BSTArray_CopyTo(arg3, LoginFunctions_LegalDocsA);
    if (value1 == 0) {
        return LoginFunctions_PopulateEULA(result2);
    }
    return result2;
}
}   // namespace f4m_1412a7220

// @f4 0x1412a72d0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &),0>,std::allocator<std::_Func_class<void,enum BSPlat   functional:239
namespace f4m_1412a72e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412a72e0

// @f4 0x1412a72e0
// std::_Func_impl<std::_Callable_obj<<lambda_6d4359260f667c5c02878b9918893e31>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1412a72f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412a72f0

// @f4 0x1412a72f0
// std::_Func_impl<std::_Callable_obj<<lambda_a83b60c3ea7bc1c3fbb195647ef164f0>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1412a7300 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412a7300

// @f4 0x1412a7300
// std::_Func_impl<std::_Callable_obj<<lambda_c4414c9f09a420b122d91443b1d39733>,0>,std::allocator<std::_Func_class<void,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,void,std::   functional:239
namespace f4m_1412a7310 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412a7310

// @f4 0x1412a7310
// std::_Func_impl<std::_Callable_obj<<lambda_c917cf2a8d406fbb5d624e085c76a3e1>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,B   functional:239
namespace f4m_1412a7320 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412a7320

// @f4 0x1412a7320
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:516
namespace f4m_1412a7330 {
struct ObjectWithPointer18 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *pointer18;
};

bool std_Func_class_Local(ObjectWithPointer18 *object) {
  return object->pointer18 == static_cast<void *>(object);
}
}   // namespace f4m_1412a7330

// @f4 0x1412a7330
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &),0>,std::allocator<std::_Func_class<void,enum BSPlat   functional:239
namespace f4m_1412a7340 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d8b658;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d8b658;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1412a7340

// @f4 0x1412a73a0
// std::_Func_impl<std::_Callable_obj<<lambda_6d4359260f667c5c02878b9918893e31>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1412a73b0 {
// The lambda wrapper's vtable.  src: RTTI (??_7?$_Func_impl@U?$_Callable_obj@V<lambda_...)
extern "C" unsigned char DAT_142d8b718[];

// Memory-manager state and the "manager ready" notifier.  src: reasoned name
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);

// Takes a second reference to a captured handle.  src: reasoned name
extern "C" void Value_ObjectInterface_ObjectAddRef(void* src, void** dst, void* type);

// The capture's flag word; bit 6 marks a reference the copy has to own.
// src: reasoned name
typedef union
{
    uint32_t raw;
    struct
    {
        uint32_t low : 6;
        uint32_t owned : 1;
        uint32_t high : 25;
    } f;
} CaptureFlags;

// The two-pointer tail of the capture.  src: reasoned name
typedef struct
{
    void* value;   // 0x00
    void* extra;   // 0x08
} CaptureTail;

// The captured state of the lambda: a handle, its flags and the tail.
// src: reasoned name
struct Capture
{
    void* handle;        // 0x00
    CaptureFlags flags;  // 0x08
    CaptureTail tail;    // 0x10

    Capture() : handle(0), flags(), tail() {}

    // Copies the capture; an owned handle is re-referenced through the helper.
    // src: reasoned name
    __forceinline Capture(const Capture& other)
        : handle(0), flags(other.flags), tail(other.tail)
    {
        bool owned = other.flags.f.owned != 0;
        if (owned)
            Value_ObjectInterface_ObjectAddRef(handle = other.handle, &handle, tail.value);
    }
};

// The callable the table stores: a vtable and the captured state.
// src: reasoned name
struct FuncImpl
{
    void* vtbl;      // 0x00
    Capture cap;     // 0x08

    __forceinline FuncImpl(const FuncImpl& other) : vtbl(DAT_142d8b718), cap(other.cap) {}
};

// Allocates (if needed) and copy-constructs one callable wrapper.
// src: reasoned name
FuncImpl* CopyFunc(FuncImpl* src, FuncImpl* where)
{
    if (!where)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        where = (FuncImpl*)((MemoryManager*)DAT_1438cc980)->Allocate(0x30, 0, false);
        if (!where)
            std::_Xbad_alloc();
    }
    ::new ((void*)where) FuncImpl(*src);
    return where;
}
}   // namespace f4m_1412a73b0

// @f4 0x1412a7450
// std::_Func_impl<std::_Callable_obj<<lambda_a83b60c3ea7bc1c3fbb195647ef164f0>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1412a7460 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
};
extern void* DAT_142d8b6d8[];

Object* std_Func_impl_Move_2(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142d8b6d8;
	pObject->u8 = apThis->u8;
	return pObject;
}
}   // namespace f4m_1412a7460

// @f4 0x1412a74c0
// std::_Func_impl<std::_Callable_obj<<lambda_c4414c9f09a420b122d91443b1d39733>,0>,std::allocator<std::_Func_class<void,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,void,std::   functional:239
namespace f4m_1412a74d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* DAT_142d8b758[];

Object* std_Func_impl_Move_3(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142d8b758;
	return pObject;
}
}   // namespace f4m_1412a74d0

// @f4 0x1412a7520
// std::_Func_impl<std::_Callable_obj<<lambda_c917cf2a8d406fbb5d624e085c76a3e1>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,B   functional:239
namespace f4m_1412a7530 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* DAT_142d8b698[];

Object* std_Func_impl_Move_4(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142d8b698;
	return pObject;
}
}   // namespace f4m_1412a7530

// @f4 0x1412a7580
// std::_Func_class<void,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset   functional:514
namespace f4m_1412a7590 {
// An object whose first virtual entry produces the replacement value.  src: reasoned name
class Object {
public:
    virtual void* Clone(void* owner);
};

// A holder of an object pointer through which a value is acquired.  src: reasoned name
class Holder {
public:
    void* pad000[3];
    Object* object;  // 0x18
};

// Acquires the replacement of the holder's object, passing the requesting holder when the
// object refers back to it.  src: reasoned name
void std_Func_class_Reset(Holder* self, Holder* source)
{
    Object* object = source->object;
    if (object == NULL) {
        self->object = object;
        return;
    }
    if ((void*)object == (void*)source) {
        self->object = (Object*)object->Clone(self);
        return;
    }
    self->object = (Object*)object->Clone(NULL);
}
}   // namespace f4m_1412a7590

// @f4 0x1412a75e0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &),0>,std::allocator<std::_Func_class<void,enum BSPlat   functional:239
namespace f4m_1412a75f0 {
extern char DAT_143808b50;

class BGSProcedureRangeExecState
{
public:
    const void* std_Func_impl_Target_type() const;
};

const void* BGSProcedureRangeExecState::std_Func_impl_Target_type() const
{
    return &DAT_143808b50;
}
}   // namespace f4m_1412a75f0

// @f4 0x1412a75f0
// std::_Func_impl<std::_Callable_obj<<lambda_6d4359260f667c5c02878b9918893e31>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1412a7600 {
// src: reasoned name

extern unsigned char DAT_143808c30[];

void* std_Func_impl_Target_type_2()
{
    return DAT_143808c30;
}
}   // namespace f4m_1412a7600

// @f4 0x1412a7600
// std::_Func_impl<std::_Callable_obj<<lambda_a83b60c3ea7bc1c3fbb195647ef164f0>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:239
namespace f4m_1412a7610 {
// src: reasoned name

extern unsigned char DAT_143808bf0[];

void* std_Func_impl_Target_type_3()
{
    return DAT_143808bf0;
}
}   // namespace f4m_1412a7610

// @f4 0x1412a7610
// std::_Func_impl<std::_Callable_obj<<lambda_c4414c9f09a420b122d91443b1d39733>,0>,std::allocator<std::_Func_class<void,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,void,std::   functional:239
namespace f4m_1412a7620 {
// src: reasoned name

extern unsigned char DAT_143808c70[];

void* std_Func_impl_Target_type_4()
{
    return DAT_143808c70;
}
}   // namespace f4m_1412a7620

// @f4 0x1412a7620
// std::_Func_impl<std::_Callable_obj<<lambda_c917cf2a8d406fbb5d624e085c76a3e1>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,B   functional:239
namespace f4m_1412a7630 {
// src: reasoned name

extern unsigned char DAT_143808bb0[];

void* std_Func_impl_Target_type_5()
{
    return DAT_143808bb0;
}
}   // namespace f4m_1412a7630

// @f4 0x1412a7630
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_1412a7640 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1412a7640

// @f4 0x1412a7660
// std::allocator<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &),0>,std::allocator<std::_Func_class<v   xmemory0:590
namespace f4m_1412a7670 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_1412a7670(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_1412a7670

// @f4 0x1412a76d0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_6d4359260f667c5c02878b9918893e31>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:590
namespace f4m_1412a76e0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(char* allocator, int* initFlag);
void* MemoryManager_Allocate(char* allocator, size_t bytes, int reserved0, int reserved1);

void* std_allocator_allocate(void* self, size_t count)
{
    void* result = nullptr;
    if (count != 0) {
        if (count <= 0x555555555555555ULL) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            result = MemoryManager_Allocate(&DAT_1438cc980, count * 48, 0, 0);
        }
        if (result == nullptr) {
            std::_Xbad_alloc();
        }
    }
    return result;
}
}   // namespace f4m_1412a76e0

// @f4 0x1412a7740
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_a83b60c3ea7bc1c3fbb195647ef164f0>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:590
namespace f4m_1412a7750 {
// Allocator for a standard container of 16-byte elements on the game heap: allocates room for a count of elements,
// reporting bad_alloc on overflow or failure (zero elements give null).

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void* MemoryManager_Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

static inline void* HeapAllocate(size_t a_size)
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
	return DAT_1438cc980.MemoryManager_Allocate(a_size, 0, false);
}

struct Element16
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

struct HeapAllocator
{
	Element16* std_allocator_allocate_2(size_t a_count);
};

Element16* HeapAllocator::std_allocator_allocate_2(size_t a_count)
{
	void* memory = 0;
	if (a_count == 0)
		;
	else if ((size_t)(-1) / sizeof(Element16) < a_count ||
	         (memory = HeapAllocate(a_count * sizeof(Element16))) == 0)
		std::_Xbad_alloc();
	return static_cast<Element16*>(memory);
}
}   // namespace f4m_1412a7750

// @f4 0x1412a77b0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_c4414c9f09a420b122d91443b1d39733>,0>,std::allocator<std::_Func_class<void,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Ni   xmemory0:590
namespace f4m_1412a77c0 {
// std_allocator_allocate_3: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1412a77c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1412a77c0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1412a77c0 {
    Item_1412a77c0* std_allocator_allocate_3(size_t a_count);
};

Item_1412a77c0* Allocator_1412a77c0::std_allocator_allocate_3(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1412a77c0) < a_count ||
               (block = HeapAllocate_1412a77c0(a_count * sizeof(Item_1412a77c0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1412a77c0*>(block);
}
}   // namespace f4m_1412a77c0

// @f4 0x1412a7820
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_c917cf2a8d406fbb5d624e085c76a3e1>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BS   xmemory0:590
namespace f4m_1412a7830 {
// std_allocator_allocate_4: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1412a7830 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1412a7830(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1412a7830 {
    Item_1412a7830* std_allocator_allocate_4(size_t a_count);
};

Item_1412a7830* Allocator_1412a7830::std_allocator_allocate_4(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1412a7830) < a_count ||
               (block = HeapAllocate_1412a7830(a_count * sizeof(Item_1412a7830))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1412a7830*>(block);
}
}   // namespace f4m_1412a7830

// @f4 0x1412a7890
// std::allocator<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &),0>,std::allocator<std::_Func_class<v   xmemory0:585
namespace f4m_1412a78a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412a78a0

// @f4 0x1412a78d0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_6d4359260f667c5c02878b9918893e31>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:585
namespace f4m_1412a78e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412a78e0

// @f4 0x1412a7910
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_a83b60c3ea7bc1c3fbb195647ef164f0>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std   xmemory0:585
namespace f4m_1412a7920 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412a7920

// @f4 0x1412a7950
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_c4414c9f09a420b122d91443b1d39733>,0>,std::allocator<std::_Func_class<void,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Ni   xmemory0:585
namespace f4m_1412a7960 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412a7960

// @f4 0x1412a7990
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_c917cf2a8d406fbb5d624e085c76a3e1>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BS   xmemory0:585
namespace f4m_1412a79a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412a79a0

// @f4 0x142acdad0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142acdae0 {
struct HandleObject;

struct ObjectHandleSlot {
    HandleObject* object;
    uint32_t generation;
    uint32_t nextFreeSlot;
};

const int32_t HandleSlotCount = 1 << 21;
extern ObjectHandleSlot DAT_1438cd038[HandleSlotCount];
void destroy_HandleEntries();
int atexit_f(void (*cleanup)());

void init_HandleEntries()
{
    int32_t remaining = HandleSlotCount - 1;
    ObjectHandleSlot* slot = DAT_1438cd038;
    do {
        --remaining;
        slot->object = nullptr;
        ++slot;
    } while (remaining >= 0);

    atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142acdae0

// @f4 0x142acdb00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142acdb10 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142acdb10

// @f4 0x142acdb10
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142acdb20 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142acdb20()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142acdb20

// @f4 0x142acdb60
// `dynamic initializer for 'MainMenu::LaunchDurangoUserSignIn''   mainmenu.cpp:94
namespace f4m_142acdb70 {
class BSFixedString;

extern BSFixedString MainMenu_LaunchDurangoUserSignIn;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_LaunchDurangoUserSignIn();
extern int atexit_f(void (*cleanup)());

void init_LaunchDurangoUserSignIn()
{
    BSFixedString_ctor(&MainMenu_LaunchDurangoUserSignIn, "LaunchDurangoUserSignIn");
    atexit_f(destroy_LaunchDurangoUserSignIn);
}
}   // namespace f4m_142acdb70

// @f4 0x142acdb90
// `dynamic initializer for 'MainMenu::LoadSaveListFinishedFS''   mainmenu.cpp:96
namespace f4m_142acdba0 {
// init_LoadSaveListFinishedFS: static initialiser for the "LoadSaveListFinishedFS" node name string; schedules its
// release at exit.

extern BSFixedString MainMenu_LoadSaveListFinishedFS;

BSFixedString* BSFixedString_ctor(BSFixedString* a_string, const char* a_text);
void destroy_LoadSaveListFinishedFS();
int atexit_f(void (*a_function)());

int init_LoadSaveListFinishedFS()
{
    BSFixedString_ctor(&MainMenu_LoadSaveListFinishedFS, "LoadSaveListFinishedFS");
    return atexit_f(destroy_LoadSaveListFinishedFS);
}
}   // namespace f4m_142acdba0

// @f4 0x142acdbf0
// `dynamic initializer for 'MainMenu::RefreshUserNameAndIconFS''   mainmenu.cpp:93
namespace f4m_142acdc00 {
class BSFixedString;

extern BSFixedString MainMenu_RefreshUserNameAndIconFS;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_RefreshUserNameAndIconFS();
extern int atexit_f(void (*cleanup)());

void init_RefreshUserNameAndIconFS()
{
    BSFixedString_ctor(&MainMenu_RefreshUserNameAndIconFS, "RefreshUserNameAndIconFS");
    atexit_f(destroy_RefreshUserNameAndIconFS);
}
}   // namespace f4m_142acdc00

// @f4 0x142acdc20
// `dynamic initializer for 'MainMenu::UserSignEventFS''   mainmenu.cpp:92
namespace f4m_142acdc30 {
class BSFixedString;

extern BSFixedString MainMenu_UserSignEventFS;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_UserSignEventFS();
extern int atexit_f(void (*cleanup)());

void init_UserSignEventFS()
{
    BSFixedString_ctor(&MainMenu_UserSignEventFS, "UserSignEventFS");
    atexit_f(destroy_UserSignEventFS);
}
}   // namespace f4m_142acdc30

// @f4 0x142acdc50
// `dynamic initializer for 'MainMenu::ValidateUserFinishedFS''   mainmenu.cpp:95
namespace f4m_142acdc60 {
class BSFixedString;

extern BSFixedString MainMenu_ValidateUserFinishedFS;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_ValidateUserFinishedFS();
extern int atexit_f(void (*cleanup)());

void init_ValidateUserFinishedFS()
{
    BSFixedString_ctor(&MainMenu_ValidateUserFinishedFS, "ValidateUserFinishedFS");
    atexit_f(destroy_ValidateUserFinishedFS);
}
}   // namespace f4m_142acdc60

// @f4 0x142acdc80
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142acdc90 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142acdc90

// @f4 0x142acdca0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142acdcb0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142acdcb0

// @f4 0x142acdcc0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142acdcd0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142acdcd0

// @f4 0x142acdcd0
// LoginFunctions::`dynamic initializer for 'LoginObj''   mainmenu.cpp:368
namespace f4m_142acdce0 {
void LoginFunctions_destroy_LoginObj();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void LoginFunctions_init_LoginObj()
{
    atexit_f(LoginFunctions_destroy_LoginObj);
}
}   // namespace f4m_142acdce0

// @f4 0x142acdce0
// LoginFunctions::`dynamic initializer for 'ManagerObj''   mainmenu.cpp:367
namespace f4m_142acdcf0 {
void LoginFunctions_destroy_ManagerObj();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void LoginFunctions_init_ManagerObj()
{
    atexit_f(LoginFunctions_destroy_ManagerObj);
}
}   // namespace f4m_142acdcf0

// @f4 0x142acdcf0
// LoginFunctions::`dynamic initializer for '_DocsAcceptedA''   mainmenu.cpp:376
namespace f4m_142acdd00 {
extern unsigned char LoginFunctions_DocsAcceptedA[];
extern unsigned char DAT_145adc170[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void LoginFunctions_destroy_DocsAcceptedA();

void LoginFunctions_init_DocsAcceptedA()
{
    BSTArrayHeapAllocator_ctor(LoginFunctions_DocsAcceptedA);
    BSTArrayBase_ctor(DAT_145adc170);
    atexit_f(LoginFunctions_destroy_DocsAcceptedA);
}
}   // namespace f4m_142acdd00

// @f4 0x142acdd20
// LoginFunctions::`dynamic initializer for '_LegalDocsA''   mainmenu.cpp:375
namespace f4m_142acdd30 {
extern unsigned char LoginFunctions_LegalDocsA[];
extern unsigned char DAT_145adc158[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void LoginFunctions_destroy_LegalDocsA();

void LoginFunctions_init_LegalDocsA()
{
    BSTArrayHeapAllocator_ctor(LoginFunctions_LegalDocsA);
    BSTArrayBase_ctor(DAT_145adc158);
    atexit_f(LoginFunctions_destroy_LegalDocsA);
}
}   // namespace f4m_142acdd30

// @f4 0x142acded0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142acdee0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142acdee0

// @f4 0x142acdef0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142acdf00 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142acdf00

// @f4 0x142acdf10
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142acdf20 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142acdf20

// @f4 0x142acdf30
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142acdf40 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142acdf40

// @f4 0x142acdf50
// `dynamic initializer for 'g_MainMenuFactory''   mainmenu.cpp:85
namespace f4m_142acdf60 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_MainMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "MainMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142acdf60

// @f4 0x142ace1d0
// LoginFunctions::`dynamic initializer for 'strDefaultEmail''   mainmenu.cpp:389
namespace f4m_142ace1e0 {
void LoginFunctions_destroy_strDefaultEmail();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void LoginFunctions_init_strDefaultEmail()
{
    atexit_f(LoginFunctions_destroy_strDefaultEmail);
}
}   // namespace f4m_142ace1e0

// @f4 0x142ace1e0
// LoginFunctions::`dynamic initializer for 'strEnteredText''   mainmenu.cpp:378
namespace f4m_142ace1f0 {
void LoginFunctions_destroy_strEnteredText();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void LoginFunctions_init_strEnteredText()
{
    atexit_f(LoginFunctions_destroy_strEnteredText);
}
}   // namespace f4m_142ace1f0

// @f4 0x142ace1f0
// LoginFunctions::`dynamic initializer for 'strLastPassword''   mainmenu.cpp:392
namespace f4m_142ace200 {
void LoginFunctions_destroy_strLastPassword();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void LoginFunctions_init_strLastPassword()
{
    atexit_f(LoginFunctions_destroy_strLastPassword);
}
}   // namespace f4m_142ace200

// @f4 0x142ace200
// LoginFunctions::`dynamic initializer for 'strLastUsername''   mainmenu.cpp:391
namespace f4m_142ace210 {
void LoginFunctions_destroy_strLastUsername();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void LoginFunctions_init_strLastUsername()
{
    atexit_f(LoginFunctions_destroy_strLastUsername);
}
}   // namespace f4m_142ace210

// @f4 0x142ace210
// nsMainMenu::`dynamic initializer for 'strMainMenuMusicFilename''   mainmenu.cpp:255
namespace f4m_142ace220 {
void nsMainMenu_destroy_strMainMenuMusicFilename();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void nsMainMenu_init_strMainMenuMusicFilename()
{
    atexit_f(nsMainMenu_destroy_strMainMenuMusicFilename);
}
}   // namespace f4m_142ace220

// @f4 0x142ace3a0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ace3b0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adc1d4;
extern float DAT_145adc1d8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adc1d4 = fBS2HkScaleSC_f;
	DAT_145adc1d8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ace3b0

// @f4 0x142ace3d0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ace3e0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adc1c4;
extern float DAT_145adc1c8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adc1c4 = fHk2BSScaleSC;
	DAT_145adc1c8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ace3e0

// @f4 0x142bf47b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf47c0 {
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
void DestroyNiPtrArray_142bf47c0() {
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
}   // namespace f4m_142bf47c0

// @f4 0x142bf4810
// `dynamic atexit destructor for 'MainMenu::LaunchDurangoUserSignIn''
namespace f4m_142bf4820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MainMenu_LaunchDurangoUserSignIn;
void BSFixedString_dtor(void *object);

void destroy_LaunchDurangoUserSignIn() { BSFixedString_dtor(&MainMenu_LaunchDurangoUserSignIn); }
}   // namespace f4m_142bf4820

// @f4 0x142bf4820
// `dynamic atexit destructor for 'MainMenu::LoadSaveListFinishedFS''
namespace f4m_142bf4830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MainMenu_LoadSaveListFinishedFS;
void BSFixedString_dtor(void *object);

void destroy_LoadSaveListFinishedFS() { BSFixedString_dtor(&MainMenu_LoadSaveListFinishedFS); }
}   // namespace f4m_142bf4830

// @f4 0x142bf4860
// `dynamic atexit destructor for 'MainMenu::RefreshUserNameAndIconFS''
namespace f4m_142bf4870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MainMenu_RefreshUserNameAndIconFS;
void BSFixedString_dtor(void *object);

void destroy_RefreshUserNameAndIconFS() { BSFixedString_dtor(&MainMenu_RefreshUserNameAndIconFS); }
}   // namespace f4m_142bf4870

// @f4 0x142bf4870
// `dynamic atexit destructor for 'MainMenu::UserSignEventFS''
namespace f4m_142bf4880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MainMenu_UserSignEventFS;
void BSFixedString_dtor(void *object);

void destroy_UserSignEventFS() { BSFixedString_dtor(&MainMenu_UserSignEventFS); }
}   // namespace f4m_142bf4880

// @f4 0x142bf4880
// `dynamic atexit destructor for 'MainMenu::ValidateUserFinishedFS''
namespace f4m_142bf4890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MainMenu_ValidateUserFinishedFS;
void BSFixedString_dtor(void *object);

void destroy_ValidateUserFinishedFS() { BSFixedString_dtor(&MainMenu_ValidateUserFinishedFS); }
}   // namespace f4m_142bf4890

// @f4 0x142bf4890
// LoginFunctions::`dynamic atexit destructor for 'LoginObj''
namespace f4m_142bf48a0 {
extern void* LoginFunctions_LoginObj;
extern uint32_t DAT_145adc130;
extern void* DAT_145adc138;

void Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void LoginFunctions_destroy_LoginObj()
{
    const bool isSet = (DAT_145adc130 >> 6 & 1) != 0;
    if (isSet) {
        Value_ObjectInterface_ObjectRelease(LoginFunctions_LoginObj, &LoginFunctions_LoginObj, DAT_145adc138);
        LoginFunctions_LoginObj = 0;
    }
    DAT_145adc130 = 0;
}
}   // namespace f4m_142bf48a0

// @f4 0x142bf48e0
// LoginFunctions::`dynamic atexit destructor for 'ManagerObj''
namespace f4m_142bf48f0 {
extern void* LoginFunctions_ManagerObj;
extern uint32_t DAT_145adc110;
extern void* DAT_145adc118;

void Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void LoginFunctions_destroy_ManagerObj()
{
    const bool isSet = (DAT_145adc110 >> 6 & 1) != 0;
    if (isSet) {
        Value_ObjectInterface_ObjectRelease(LoginFunctions_ManagerObj, &LoginFunctions_ManagerObj, DAT_145adc118);
        LoginFunctions_ManagerObj = 0;
    }
    DAT_145adc110 = 0;
}
}   // namespace f4m_142bf48f0

// @f4 0x142bf4930
// LoginFunctions::`dynamic atexit destructor for '_DocsAcceptedA''
namespace f4m_142bf4940 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray LoginFunctions_DocsAcceptedA;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void LoginFunctions_destroy_DocsAcceptedA()
{
    if (LoginFunctions_DocsAcceptedA.heap.data) {
        BSTArray_DestructItems(&LoginFunctions_DocsAcceptedA, 0, LoginFunctions_DocsAcceptedA.base.size);
        LoginFunctions_DocsAcceptedA.heap.Deallocate();
        LoginFunctions_DocsAcceptedA.base.size = 0;
    }
    BSTArrayBase_dtor(&LoginFunctions_DocsAcceptedA.base);
    BSTArrayHeapAllocator_dtor(&LoginFunctions_DocsAcceptedA.heap);
}
}   // namespace f4m_142bf4940

// @f4 0x142bf4990
// LoginFunctions::`dynamic atexit destructor for '_LegalDocsA''
namespace f4m_142bf49a0 {
extern BSTArrayHeapAllocator LoginFunctions_LegalDocsA;
extern BSTArrayBase DAT_145adc158;
void BSPlatform_BSLegalDocument_dtor(void* item);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145adc148: its items (BSPlatform_BSLegalDocument_dtor), its block, then the base and allocator.
void LoginFunctions_destroy_LegalDocsA()
{
    char* item = static_cast<char*>(LoginFunctions_LegalDocsA.data);
    if (item) {
        uint32_t count = DAT_145adc158.size;
        if (count) {
            size_t n = count;
            do {
                BSPlatform_BSLegalDocument_dtor(item);
                item += 0x40;
            } while (--n);
        }
        LoginFunctions_LegalDocsA.Deallocate();
        DAT_145adc158.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145adc158);
    BSTArrayHeapAllocator_dtor(&LoginFunctions_LegalDocsA);
}
}   // namespace f4m_142bf49a0

// @f4 0x142bf4c80
// LoginFunctions::`dynamic atexit destructor for 'strDefaultEmail''
namespace f4m_142bf4c90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* LoginFunctions_strDefaultEmail;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void LoginFunctions_destroy_strDefaultEmail()
{
    void* rbx = LoginFunctions_strDefaultEmail;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
        LoginFunctions_strDefaultEmail = 0;
    }
}
}   // namespace f4m_142bf4c90

// @f4 0x142bf4ce0
// LoginFunctions::`dynamic atexit destructor for 'strEnteredText''
namespace f4m_142bf4cf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* LoginFunctions_strEnteredText;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void LoginFunctions_destroy_strEnteredText()
{
    void* rbx = LoginFunctions_strEnteredText;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
        LoginFunctions_strEnteredText = 0;
    }
}
}   // namespace f4m_142bf4cf0

// @f4 0x142bf4d40
// LoginFunctions::`dynamic atexit destructor for 'strLastPassword''
namespace f4m_142bf4d50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* LoginFunctions_strLastPassword;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void LoginFunctions_destroy_strLastPassword()
{
    void* rbx = LoginFunctions_strLastPassword;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
        LoginFunctions_strLastPassword = 0;
    }
}
}   // namespace f4m_142bf4d50

// @f4 0x142bf4da0
// LoginFunctions::`dynamic atexit destructor for 'strLastUsername''
namespace f4m_142bf4db0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* LoginFunctions_strLastUsername;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void LoginFunctions_destroy_strLastUsername()
{
    void* rbx = LoginFunctions_strLastUsername;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
        LoginFunctions_strLastUsername = 0;
    }
}
}   // namespace f4m_142bf4db0

// @f4 0x142bf4e00
// nsMainMenu::`dynamic atexit destructor for 'strMainMenuMusicFilename''
namespace f4m_142bf4e10 {
// Same code as 0x142b43e00 (matched). Original name unknown.

extern uint64_t DAT_145adc0f8;

void nsMainMenu_destroy_strMainMenuMusicFilename() { DAT_145adc0f8 = 0; }
}   // namespace f4m_142bf4e10
