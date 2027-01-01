#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsrandom.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/bsrumble.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/setting.h"
#include "bsmenu/ui.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsscript/bsscriptarraywrapper.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/imagespaceeffecthdr.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "bssystemutilities/bsawardssystemutility.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/combat/vats.h"
#include "game/ai/movement/playercontrols.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/interface/hud/sendhudmessage.h"
#include "game/interface/menus/genericmenu.h"
#include "game/interface/menus/looksmenu.h"
#include "game/interface/menus/playbinkmenu.h"
#include "game/interface/menus/specialmenu.h"
#include "game/interface/menus/titlesequencemenu.h"
#include "game/interface/uimessagedata.h"
#include "game/interface/uiutils.h"
#include "game/misc/main.h"
#include "game/misc/radiomanager.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bgsgamevm.h"
#include "game/script/bindings/bgsgamebindings.local.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/extradata/mapmarkerdata.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/screensplatter.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

namespace MiscStatManager { bool QueryStat(const BSFixedString &astrID, int &val); }
namespace MiscStatManager { int ModVal(const BSFixedString &astrID, int aiVal, bool abShouldSendStatUpdateEvent); }
void ShakeCamera(float afMult, const NiPoint3 &arPos, float afDuration, float afDistanceMult);
namespace SendUIMessage { void ShowFaderMenu(bool, bool, float, bool, float, IFadeDoneCallback *, bool, unsigned int); }
namespace GamePlayFormulas { float GetRequiredExperiencePoints(unsigned int); }
extern BGSSaveLoadManager *pSaveLoadManager;
extern Main *appMain;
namespace InterfaceStrings { const BSFixedString &QPlayBinkMenu(); }
extern NiPointer<PlayerCharacter> pPlayer;
extern TES *tes;
namespace nsPlayBinkMenu { void PlayBink(const InitData &); }
namespace BSModelDB { BSResource::ErrorCode Request(const char *, BSResource::EntryDB<DBTraits>::HandleType &, const DBTraits::ArgsType &, unsigned int); }
namespace Rumble { void AddDiscreteRumble(RUMBLE_TYPE, float, float); }
namespace SendUIMessage { void StartLoadingScreenFade(bool, float, IFadeDoneCallback *, float); }
namespace TravelMarkerStateChange { void NotifyOfChange(const BSPointerHandle<TESObjectREFR> &, const MapMarkerData *, unsigned int, bool); }
#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSGameBindings.cpp"
namespace GameScript { namespace { float st_Game_GetGameSettingFloat(BSScript::IVirtualMachine *, unsigned int, void *, const BSFixedString &); }}
namespace GameScript { namespace { int st_Game_GetGameSettingInt(BSScript::IVirtualMachine *, unsigned int, void *, const BSFixedString &); }}
namespace GameScript { namespace { BSFixedString st_Game_GetGameSettingString(BSScript::IVirtualMachine *, unsigned int, void *, const BSFixedString &); }}
namespace GameScript { namespace { BSScript::ArrayWrapper<Actor *> st_Game_GetPlayerFollowers(BSScript::IVirtualMachine *, unsigned int, void *); }}
namespace GameScript { namespace { float st_Game_GetRealHoursPassed(BSScript::IVirtualMachine *, unsigned int, void *); }}

namespace GameScript { namespace {

PlayBinkFunctor::PlayBinkFunctor() : DelayFunctor(0) {}

PlayBinkFunctor::PlayBinkFunctor(const BSFixedString &arFilenameC, bool abInterruptible, bool abAudioMuted, bool abMusicMuted,
                                 bool abLetterBoxed, bool abIsNewGameBink, BSScript::IVirtualMachine *apVM, unsigned int auiStackID) :
    DelayFunctor(auiStackID), Started(false), pVM(apVM) {
    MenuInitData.Filename = arFilenameC;
    MenuInitData.SetFlag(nsPlayBinkMenu::BPF_Interruptible, abInterruptible);
    MenuInitData.SetFlag(nsPlayBinkMenu::BPF_Letterboxed, abLetterBoxed);
    MenuInitData.SetFlag(nsPlayBinkMenu::BPF_AudioMuted, abAudioMuted);
    MenuInitData.SetFlag(nsPlayBinkMenu::BPF_MusicMuted, abMusicMuted);
    MenuInitData.SetFlag(nsPlayBinkMenu::BPF_IsNewGameBink, abIsNewGameBink);
}

bool PlayBinkFunctor::WantsRequeue() const {
    return UI::QInstance().GetMenuOpen(InterfaceStrings::QPlayBinkMenu());
}

bool PlayBinkFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType PlayBinkFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_PLAY_BINK;
}

GameScript::ConcreteDelayFunctorFactory<PlayBinkFunctor, 25> sPlayBinkFunctorFactory;

// Starts the movie. The functor is queued again until the menu has closed.
BSScript::Variable PlayBinkFunctor::operator()() {
    if (!Started) {
        // the game stands still while the movie runs
        Main::SetGameSystemsShouldUpdate(false);
        nsPlayBinkMenu::PlayBink(MenuInitData);
        Started = true;
    }
    return BSScript::Variable::QNoneValue();
}

bool PlayBinkFunctor::SaveImpl(BSStorage &arStorage) const {
    BSStorageDefs::ErrorCode eretVal = arStorage.WriteString(static_cast<const char *>(MenuInitData.Filename), false);
    return eretVal == BSStorageDefs::NONE && arStorage.Write(MenuInitData.DataFlags) == BSStorageDefs::NONE;
}

bool PlayBinkFunctor::LoadImpl(const BSStorage &aStorage, unsigned int aScriptSaveVersion, bool &) {
    bool retVal = aStorage.ReadString(MenuInitData.Filename, false) == BSStorageDefs::NONE;
    if (aScriptSaveVersion >= 14) {
        retVal = retVal && aStorage.Read(MenuInitData.DataFlags) == BSStorageDefs::NONE;
    } else {
        // one value for each flag, and none of a new game
        bool bInterruptible = false;
        bool bAudioMuted = false;
        bool bMusicMuted = false;
        bool bLetterBoxed = false;
        retVal = retVal && aStorage.Read(bInterruptible) == BSStorageDefs::NONE;
        retVal = retVal && aStorage.Read(bAudioMuted) == BSStorageDefs::NONE;
        retVal = retVal && aStorage.Read(bMusicMuted) == BSStorageDefs::NONE;
        retVal = retVal && aStorage.Read(bLetterBoxed) == BSStorageDefs::NONE;
        MenuInitData.SetFlag(nsPlayBinkMenu::BPF_Interruptible, bInterruptible);
        MenuInitData.SetFlag(nsPlayBinkMenu::BPF_Letterboxed, bLetterBoxed);
        MenuInitData.SetFlag(nsPlayBinkMenu::BPF_AudioMuted, bAudioMuted);
        MenuInitData.SetFlag(nsPlayBinkMenu::BPF_MusicMuted, bMusicMuted);
        MenuInitData.SetFlag(nsPlayBinkMenu::BPF_IsNewGameBink, false);
    }
    QGlobalScriptVM(pVM);
    return retVal;
}

void st_Game_AdvanceSkill(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1, float arg2) {
    const ActorValueInfo *pindex = static_cast<const ActorValueInfo *>(TESForm::GetFormByEditorID(arg1));
    if (!pindex || pindex->QType() != ActorValue::SKILL) {
        char smessageBuffer[256];
        BSsprintf(smessageBuffer, sizeof(smessageBuffer), "Actor value \"%s\" is not a Skill.", static_cast<const char *>(arg1));
        apVM->PostErrorToLogger(smessageBuffer, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    } else if (arg2 > 0.0f) {
        pPlayer->UseSkill(pindex, arg2, 0);
    } else {
        apVM->PostErrorToLogger("Invalid skill advancement amount, must be positive.", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void st_Game_AddAchievement(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, int arg1) {
    char sbuffer[1024];
    BSsprintf(sbuffer, sizeof(sbuffer), "*Achievement %d awarded - a winnar is you!*", arg1);
    apVM->PostErrorToLogger(sbuffer, BSScript::ErrorLogger::ERR_INFO);
    // there are no achievements with mods
    if (!TESDataHandler::QInstance().CheckModsLoaded(true))
        BSAwardsSystemUtility::QInstance().UnlockAward(arg1);
}

void st_Game_AddPerkPoints(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, int arg1) {
    int uicurrent = pPlayer->QPerkCount();
    if (uicurrent < UCHAR_MAX && arg1 > 0)
        pPlayer->SetPerkCount(static_cast<unsigned char>(BSMIN(UCHAR_MAX, uicurrent + arg1)));
}

void st_Game_Error(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1) {
    apVM->PostErrorToLogger([&arg1](BSFixedString &arMessage) { arMessage = arg1; }, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

void st_Game_FadeOutGame(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer, bool abValue, bool abValue2,
                         float afValue, float afValue2, bool abValue3) {
    SendUIMessage::ShowFaderMenu(abValue, abValue2, afValue2, abValue3, afValue, 0, true, 0);
}

void st_Game_FastTravel(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, TESObjectREFR *arg1) {
    if (arg1) {
        pPlayer->QueueFastTravel(arg1->GetHandle(), false);
        return;
    }
    apVM->PostErrorToLogger("Cannot fast-travel to a None object's location", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

TESObjectREFR *st_Game_FindClosestReferenceOfType(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, TESForm *arg1,
                                                  float arg2, float arg3, float arg4, float arg5) {
    TESObjectREFR *pret = 0;
    if (arg1 && arg1->IsBoundObject()) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(
            static_cast<BSPointerHandle<TESObjectREFR> >(BSUntypedPointerHandle<21, 5>::hNull));
        if (tes->FindClosestReferenceOfBaseObjectWithinRadius(*static_cast<TESBoundObject *>(arg1), NiPoint3(arg2, arg3, arg4), arg5,
                                                              spref))
            pret = spref;
    } else {
        // the message names the other function in both
        apVM->PostErrorToLogger("None or invalid form type as Base object for FindClosestReferenceOfType", auiStackID,
                                BSScript::ErrorLogger::ERR_ERROR);
    }
    return pret;
}

TESObjectREFR *st_Game_FindClosestReferenceOfAnyTypeInList(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *,
                                                           BGSListForm *arg1, float arg2, float arg3, float arg4, float arg5) {
    TESObjectREFR *pret = 0;
    if (arg1) {
        BSScrapArray<TESBoundObject *> boundObjects(arg1->QSizeOfArray());
        arg1->ForEachInList([&boundObjects](TESForm *apForm) -> BSContainer::ForEachResult {
            if (apForm && apForm->IsBoundObject())
                boundObjects.Add(static_cast<TESBoundObject *>(apForm));
            return BSContainer::Continue;
        });
        if (!boundObjects.QEmpty()) {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(
                static_cast<BSPointerHandle<TESObjectREFR> >(BSUntypedPointerHandle<21, 5>::hNull));
            if (tes->FindClosestReferenceOfAnyBaseObjectOfSetWithinRadius(boundObjects, NiPoint3(arg2, arg3, arg4), arg5, spref))
                pret = spref;
        }
    } else {
        apVM->PostErrorToLogger("None or invalid form list passed in to FindClosestReferenceOfType", auiStackID,
                                BSScript::ErrorLogger::ERR_ERROR);
    }
    return pret;
}

TESObjectREFR *st_Game_FindRandomReferenceOfType(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, TESForm *arg1,
                                                 float arg2, float arg3, float arg4, float arg5) {
    TESObjectREFR *pret = 0;
    if (arg1 && arg1->IsBoundObject()) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(
            static_cast<BSPointerHandle<TESObjectREFR> >(BSUntypedPointerHandle<21, 5>::hNull));
        if (tes->FindRandomReferenceOfBaseObjectWithinRadius(*static_cast<TESBoundObject *>(arg1), NiPoint3(arg2, arg3, arg4), arg5,
                                                              spref))
            pret = spref;
    } else {
        // the message names the other function in both
        apVM->PostErrorToLogger("None or invalid form type as Base object for FindClosestReferenceOfType", auiStackID,
                                BSScript::ErrorLogger::ERR_ERROR);
    }
    return pret;
}

TESObjectREFR *st_Game_FindRandomReferenceOfAnyTypeInList(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *,
                                                          BGSListForm *arg1, float arg2, float arg3, float arg4, float arg5) {
    TESObjectREFR *pret = 0;
    if (arg1) {
        BSScrapArray<TESBoundObject *> boundObjects(arg1->QSizeOfArray());
        arg1->ForEachInList([&boundObjects](TESForm *apForm) -> BSContainer::ForEachResult {
            if (apForm && apForm->IsBoundObject())
                boundObjects.Add(static_cast<TESBoundObject *>(apForm));
            return BSContainer::Continue;
        });
        if (!boundObjects.QEmpty()) {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(
                static_cast<BSPointerHandle<TESObjectREFR> >(BSUntypedPointerHandle<21, 5>::hNull));
            if (tes->FindRandomReferenceOfAnyBaseObjectOfSetWithinRadius(boundObjects, NiPoint3(arg2, arg3, arg4), arg5, spref))
                pret = spref;
        }
    } else {
        apVM->PostErrorToLogger("None or invalid form list passed in to FindClosestReferenceOfType", auiStackID,
                                BSScript::ErrorLogger::ERR_ERROR);
    }
    return pret;
}

Actor *st_Game_FindClosestActor(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, float arg1, float arg2, float arg3,
                                float arg4) {
    Actor *pret = 0;
    NiPointer<Actor> spret;
    ProcessLists::QInstance().GetClosestActorWithinRangeOfPoint(NiPoint3(arg1, arg2, arg3), arg4, spret);
    if (spret)
        pret = spret;
    return pret;
}

Actor *st_Game_FindRandomActor(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, float arg1, float arg2, float arg3,
                               float arg4) {
    Actor *pret = 0;
    BSScrapArray<NiPointer<Actor> > actors;
    ProcessLists::QInstance().GetActorsWithinRangeOfPoint(NiPoint3(arg1, arg2, arg3), arg4, actors);
    if (!actors.QEmpty())
        pret = actors[RandomUnsignedInt(actors.QSize())];
    return pret;
}

void st_Game_ShowFirstPersonGeometry(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, bool arg1) {
    if (arg1) {
        pPlayer->GetCurrentAIProcess()->Set3DUpdateFlag(RESET_MODEL);
    } else {
        BSTSmartPointer<BipedAnim> spbiped = pPlayer->GetBiped(true);
        if (spbiped)
            spbiped->RemoveAllParts();
    }
    pPlayer->SetHideFirstPersonGeometry(!arg1);
}

void st_Game_ShowAllMapMarkers(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    TESDataHandler::QInstance().ForEachFormOfType(WRLD_ID, [](TESForm *apForm) -> BSContainer::ForEachResult {
        BSScrapArray<BSPointerHandle<TESObjectREFR> > MarkersA;
        static_cast<TESWorldSpace *>(apForm)->BuildMapMarkerList(MarkersA, false);
        for (BSPointerHandle<TESObjectREFR> it : MarkersA) {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(it);
            if (spref) {
                MapMarkerData *pdata = spref->GetMapMarkerData();
                if (pdata && !pdata->GetHidden()) {
                    bool bdiscovered = !pdata->GetVisible();
                    pdata->SetVisible(true);
                    spref->AddChange(0x80000000);
                    TravelMarkerStateChange::NotifyOfChange(it, pdata, 0, bdiscovered);
                }
            }
        }
        return BSContainer::Continue;
    });
}

TESForm *st_Game_GetFormFromFile(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, unsigned int arg1,
                                 const BSFixedString &arg2) {
    TESForm *pretform = 0;
    TESFile *pfile = TESDataHandler::QInstance().GetListFile(static_cast<const char *>(arg2));
    if (pfile && pfile->IsCompiledFile()) {
        // the ID as the file has it, with the place that the file has now
        pfile->AdjustFormIDFileIndex(arg1);
        pretform = TESForm::GetFormByNumericID(arg1);
    }
    return pretform;
}

Actor *st_Game_GetPlayer(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return pPlayer;
}

TESObjectREFR *st_Game_GetPlayerGrabbedRef(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spgrab(pPlayer->GetGrabObject());
    return spgrab;
}

Actor *st_Game_GetPlayersLastRiddenHorse(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spmount(pPlayer->QLastRiddenMount());
    return spmount;
}

unsigned int st_Game_GetXPForLevel(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer,
                                   unsigned int auiValue2) {
    if (auiValue2 != 0)
        return static_cast<unsigned int>(static_cast<__int64>(GamePlayFormulas::GetRequiredExperiencePoints(auiValue2)));
    return 0;
}

void st_Game_IncrementSkill(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, ActorValueInfo *arg1, unsigned int arg2) {
    if (!arg1)
        apVM->PostErrorToLogger("Cannot increment a None skill", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    else if (arg1->QType() != ActorValue::SKILL)
        LogFormError(arg1, "is not a skill", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    else
        pPlayer->IncrementSkill(arg1, arg2);
}

void st_Game_IncrementStat(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1, int arg2) {
    if (operator==(arg1, BSFixedString("Game Difficulty")) || operator==(arg1, BSFixedString("Survival Denied")))
        apVM->PostErrorToLogger("Nope.", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    int iunused;
    if (!MiscStatManager::QueryStat(arg1, iunused)) {
        char smessageBuffer[256];
        BSsprintf(smessageBuffer, 256, "Misc stat \"%s\" is not a stat.", arg1.QString());
        apVM->PostErrorToLogger(smessageBuffer, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    } else {
        MiscStatManager::ModVal(arg1, arg2, true);
    }
}

bool st_Game_IsActivateControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSInputEnableManager::QInstance().OtherEventEnabled(2);
}

bool st_Game_IsVATSControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSInputEnableManager::QInstance().OtherEventEnabled(16);
}

bool st_Game_IsCamSwitchControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return PlayerControls::QInstance().QAllowChangePOV();
}

bool st_Game_IsFastTravelControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSInputEnableManager::QInstance().OtherEventEnabled(4);
}

bool st_Game_IsFastTravelEnabled(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    BSStringT<char> failureMessage;
    return pPlayer->CanFastTravel(-1, failureMessage);
}

bool st_Game_IsFavoritesControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSInputEnableManager::QInstance().OtherEventEnabled(32);
}

bool st_Game_IsFightingControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSInputEnableManager::QInstance().UserEventEnabled(64);
}

bool st_Game_IsJournalControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSInputEnableManager::QInstance().OtherEventEnabled(1);
}

bool st_Game_IsJumpingControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSInputEnableManager::QInstance().UserEventEnabled(1024);
}

bool st_Game_IsLookingControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSInputEnableManager::QInstance().UserEventEnabled(2);
}

bool st_Game_IsMenuControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSInputEnableManager::QInstance().UserEventEnabled(256);
}

bool st_Game_IsMovementControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSInputEnableManager::QInstance().UserEventEnabled(1) && BSInputEnableManager::QInstance().UserEventEnabled(1024);
}

bool st_Game_IsPluginInstalled(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1) {
    TESFile *pfile = TESDataHandler::QInstance().GetListFile(static_cast<const char *>(arg1));
    return pfile && pfile->IsCompiledFile();
}

bool st_Game_IsSneakingControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSInputEnableManager::QInstance().UserEventEnabled(128);
}

void st_Game_PassTime(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer, unsigned int auiValue2) {
    TaskQueueInterface::GetInstance()->QueuePlayerPassTime(auiValue2, false);
}

bool latentST_Game_PlayBink(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1, bool arg2,
    bool arg3, bool arg4, bool arg5, bool arg6) {
    PlayBinkFunctor *functor;
    functor = new PlayBinkFunctor(arg1, arg2, arg3, arg4, arg5, arg6, apVM, auiStackID);
    BSTSmartPointer<GameScript::DelayFunctor> spFunctor(functor);
    return GameVM::QInstance().QueuePostRenderCall(spFunctor);
}

FadeThenMainMenuCallback::FadeThenMainMenuCallback() {}

void FadeThenMainMenuCallback::OnFadeComplete() {
    appMain->ResetGame();
}

int st_Game_QueryStat(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1) {
    int iunused;
    if (!MiscStatManager::QueryStat(arg1, iunused)) {
        char smessageBuffer[256];
        BSsprintf(smessageBuffer, sizeof(smessageBuffer), "Misc stat \"%s\" is not a stat.", static_cast<const char *>(arg1));
        apVM->PostErrorToLogger(smessageBuffer, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        iunused = 0;
    }
    return iunused;
}

void st_Game_QuitToMainMenu(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    SendUIMessage::StartLoadingScreenFade(true, 1.0f, new FadeThenMainMenuCallback, 0.0f);
}

void st_Game_RequestAutosave(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    pSaveLoadManager->QueueSaveLoadTask(BGSSaveLoadManager::QUEUED_AUTO_SAVE);
}

void st_Game_RequestModel(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1) {
    // the model stays in the database for a while, although nothing holds the handle
    BSResource::EntryDB<BSModelDB::DBTraits>::HandleType handle;
    BSModelDB::Request(static_cast<const char *>(arg1), handle, BSModelDB::DBTraits::ArgsType(), 1);
}

void st_Game_RequestSave(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    pSaveLoadManager->QueueSaveLoadTask(BGSSaveLoadManager::QUEUED_FORCE_SAVE);
}

void st_Game_RewardPlayerXP(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer, unsigned int auiValue2,
                            bool abValue) {
    pPlayer->RewardExperience(static_cast<float>(auiValue2), abValue, 0, 0);
}

void st_Game_ShakeCamera(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, TESObjectREFR *arg1, float arg2, float arg3) {
    float fullIntensity = 1.0f;
    float strength = arg2;
    if (strength > 0.0f) {
        if (strength > fullIntensity)
            strength = fullIntensity;
    } else {
        strength = 0.0f;
    }
    NiPoint3 kshakePos;
    if (arg1)
        kshakePos = arg1->GetLocationOnReference();
    else
        kshakePos = pPlayer->GetLocationOnReference();
    ShakeCamera(strength, kshakePos, arg3, 1.0f);
}

void st_Game_ShakeController(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, float arg1, float arg2, float arg3) {
    arg1 = BSMIN(1.0f, BSMAX(arg1, 0.0f));
    arg2 = BSMIN(1.0f, BSMAX(arg2, 0.0f));
    Rumble::AddDiscreteRumble(Rumble::SMALL_MOTOR, arg1, arg3);
    Rumble::AddDiscreteRumble(Rumble::BIG_MOTOR, arg2, arg3);
}

void st_Game_SetSittingRotation(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, float arg1) {
    PlayerCamera::QInstance().SetSittingRotation(DEG_TO_RAD * arg1);
}

void st_Game_PlayEventCamera(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, BGSCameraShot *arg1, TESObjectREFR *arg2) {
    if (arg1 && arg2) {
        PlayerCamera::QInstance().PlayDialogueCameraEventCam(arg1, arg2, arg2);
    } else {
        if (!arg1)
            apVM->PostErrorToLogger("Missing CameraShot for PlayEventCamera", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        if (!arg2)
            apVM->PostErrorToLogger("Missing attach reference for PlayEventCamera", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void st_Game_Warning(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1) {
    GameVM::QInstance().LogMessage(static_cast<const char *>(arg1), BSScript::ErrorLogger::ERR_WARNING);
}

const ActorValueInfo *st_Game_GetAggressionAV(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return &ActorValue::QAGGRESSION();
}

const ActorValueInfo *st_Game_GetConfidenceAV(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return &ActorValue::QCONFIDENCE();
}

const ActorValueInfo *st_Game_GetSuspiciousAV(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return &ActorValue::QSUSPICIOUS();
}

const ActorValueInfo *st_Game_GetHealthAV(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return &ActorValue::QHEALTH();
}

const ActorValueInfo *st_Game_GetStrengthAV(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return &ActorValue::QSTRENGTH();
}

const ActorValueInfo *st_Game_GetPerceptionAV(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return &ActorValue::QPERCEPTION();
}

const ActorValueInfo *st_Game_GetEnduranceAV(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return &ActorValue::QENDURANCE();
}

const ActorValueInfo *st_Game_GetCharismaAV(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return &ActorValue::QCHARISMA();
}

const ActorValueInfo *st_Game_GetIntelligenceAV(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return &ActorValue::QINTELLIGENCE();
}

const ActorValueInfo *st_Game_GetAgilityAV(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return &ActorValue::QAGILITY();
}

const ActorValueInfo *st_Game_GetLuckAV(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return &ActorValue::QLUCK();
}

}}  // namespace GameScript

namespace GameScript {

void BindGameToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 1206);

    BIND_STATIC(1, Game, AddAchievement, void, int);
    BIND_STATIC(1, Game, AddPerkPoints, void, int);
    BIND_STATIC(2, Game, AdvanceSkill, void, const BSFixedString &, float);
    BIND_INLINE_STATIC_0(Game, ClearTempEffects, void, ProcessLists::QInstance().DetachTempEffects(false));
    BIND_INLINE_STATIC_0(Game, ClearPrison, void, pPlayer->ClearPrison());
    BIND_INLINE_STATIC_1(Game, EnablePipboyHDRMask, void, bool, ImageSpaceEffectHDR::SetUsePipboyScreenMask(arg1));
    BIND_STATIC(1, Game, Error, void, const BSFixedString &);
    BIND_STATIC(5, Game, FadeOutGame, void, bool, bool, float, float, bool);
    BIND_STATIC(1, Game, FastTravel, void, TESObjectREFR *);
    BIND_STATIC(5, Game, FindClosestReferenceOfType, TESObjectREFR *, TESForm *, float, float, float, float);
    BIND_STATIC(5, Game, FindClosestReferenceOfAnyTypeInList, TESObjectREFR *, BGSListForm *, float, float, float, float);
    BIND_STATIC(5, Game, FindRandomReferenceOfType, TESObjectREFR *, TESForm *, float, float, float, float);
    BIND_STATIC(5, Game, FindRandomReferenceOfAnyTypeInList, TESObjectREFR *, BGSListForm *, float, float, float, float);
    BIND_STATIC(4, Game, FindClosestActor, Actor *, float, float, float, float);
    BIND_STATIC(4, Game, FindRandomActor, Actor *, float, float, float, float);
    BIND_INLINE_STATIC_3(Game, ForceDisableSSRGodraysDirLight, void, bool, bool, bool,
                         BSShaderManager::ForceDisableSSRGodraysDirLight(arg1, arg2, arg3));
    BIND_INLINE_STATIC_0(Game, ForceThirdPerson, void, PlayerCamera::QInstance().Force3rdPerson());
    BIND_INLINE_STATIC_0(Game, ForceFirstPerson, void, PlayerCamera::QInstance().Force1stPerson());
    BIND_STATIC(1, Game, ShowFirstPersonGeometry, void, bool);
    BIND_STATIC(0, Game, ShowAllMapMarkers, void);
    BIND_INLINE_STATIC_0(Game, GetDifficulty, int, return pPlayer->GetDifficultyLevel());
    BIND_INLINE_STATIC_1(Game, GetForm, TESForm *, int, return TESForm::GetFormByNumericID(arg1));
    apVM->SetCallableFromTasklets("Game", "GetForm", true);
    BIND_STATIC(2, Game, GetFormFromFile, TESForm *, unsigned int, const BSFixedString &);
    apVM->SetCallableFromTasklets("Game", "GetFormFromFile", true);
    BIND_STATIC(1, Game, GetGameSettingFloat, float, const BSFixedString &);
    BIND_STATIC(1, Game, GetGameSettingInt, int, const BSFixedString &);
    BIND_STATIC(1, Game, GetGameSettingString, BSFixedString, const BSFixedString &);
    BIND_STATIC(0, Game, GetPlayer, Actor *);
    apVM->SetCallableFromTasklets("Game", "GetPlayer", true);
    BIND_STATIC(0, Game, GetPlayerFollowers, BSScript::ArrayWrapper<Actor *>);
    BIND_STATIC(0, Game, GetPlayerGrabbedRef, TESObjectREFR *);
    BIND_INLINE_STATIC_0(Game, GetPlayerRadioFrequency, float, return RadioManager::QCurrentPlayerFreq());
    BIND_STATIC(0, Game, GetPlayersLastRiddenHorse, Actor *);
    BIND_STATIC(0, Game, GetRealHoursPassed, float);
    BIND_STATIC(1, Game, GetXPForLevel, unsigned int, unsigned int);
    apVM->SetCallableFromTasklets("Game", "GetXPForLevel", true);
    BIND_STATIC(2, Game, IncrementSkill, void, ActorValueInfo *, unsigned int);
    BIND_STATIC(2, Game, IncrementStat, void, const BSFixedString &, int);
    BIND_INLINE_STATIC_0(Game, InitializeMarkerDistances, void, HUDMenuUtils::InitializeMarkerDistances());
    BIND_STATIC(0, Game, IsActivateControlsEnabled, bool);
    BIND_STATIC(0, Game, IsCamSwitchControlsEnabled, bool);
    BIND_STATIC(0, Game, IsFastTravelControlsEnabled, bool);
    BIND_STATIC(0, Game, IsFastTravelEnabled, bool);
    BIND_STATIC(0, Game, IsFavoritesControlsEnabled, bool);
    BIND_STATIC(0, Game, IsFightingControlsEnabled, bool);
    BIND_STATIC(0, Game, IsJournalControlsEnabled, bool);
    BIND_STATIC(0, Game, IsJumpingControlsEnabled, bool);
    BIND_STATIC(0, Game, IsLookingControlsEnabled, bool);
    BIND_STATIC(0, Game, IsMenuControlsEnabled, bool);
    BIND_STATIC(0, Game, IsMovementControlsEnabled, bool);
    BIND_INLINE_STATIC_1(Game, IsPlayerInRadioRange, bool, float, return RadioManager::IsPlayerInOuterRange(arg1));
    BIND_INLINE_STATIC_1(Game, IsPlayerListening, bool, float, return RadioManager::IsPlayerListening(arg1));
    BIND_INLINE_STATIC_0(Game, IsPlayerRadioOn, bool, return RadioManager::QPlayerRadioEnabled());
    BIND_STATIC(1, Game, IsPluginInstalled, bool, const BSFixedString &);
    apVM->SetCallableFromTasklets("Game", "IsPluginInstalled", true);
    BIND_STATIC(0, Game, IsSneakingControlsEnabled, bool);
    BIND_STATIC(0, Game, IsVATSControlsEnabled, bool);
    BIND_INLINE_STATIC_0(Game, IsVATSPlaybackActive, bool, return VATS::QInstance().IsInVats());
    BIND_STATIC(1, Game, PassTime, void, unsigned int);
    BIND_LATENT_STATIC(6, Game, PlayBink, void, const BSFixedString &, bool, bool, bool, bool, bool);
    BIND_INLINE_STATIC_0(Game, PrecacheCharGen, void, LooksMenuUtils::PreCacheCharGenData());
    BIND_INLINE_STATIC_0(Game, PrecacheCharGenClear, void, LooksMenuUtils::ClearCachedCharGenData());
    BIND_STATIC(1, Game, QueryStat, int, const BSFixedString &);
    BIND_STATIC(0, Game, QuitToMainMenu, void);
    BIND_STATIC(0, Game, RequestAutosave, void);
    BIND_STATIC(1, Game, RequestModel, void, const BSFixedString &);
    BIND_STATIC(0, Game, RequestSave, void);
    BIND_STATIC(2, Game, RewardPlayerXP, void, unsigned int, bool);
    BIND_INLINE_STATIC_0(Game, ServeTime, void, pPlayer->ServePrisonTime());
    BIND_INLINE_STATIC_1(Game, SetCameraTarget, void, Actor *, PlayerCamera::QInstance().SetCameraTarget(arg1));
    BIND_INLINE_STATIC_1(Game, SetCharGenHUDMode, void, unsigned int, SendHUDMessage::SetCharGenHUDMode(arg1));
    BIND_INLINE_STATIC_3(Game, SetInChargen, void, bool, bool, bool, pPlayer->SetInChargen(arg1, arg2, arg3));
    BIND_INLINE_STATIC_2(Game, ShowPerkVaultBoyOnHUD, void, const BSFixedString &, BGSSoundDescriptorForm *,
                         SendHUDMessage::ShowPerkVaultBoyOnHUD(arg1, arg2));
    apVM->SetCallableFromTasklets("Game", "ShowPerkVaultBoyOnHUD", true);
    BIND_INLINE_STATIC_1(Game, SetInsideMemoryHUDMode, void, bool, SendHUDMessage::SetInsideMemoryHUDMode(arg1));
    BIND_INLINE_STATIC_1(Game, SetPlayerAIDriven, void, bool, pPlayer->SetAIControlledPackage(arg1));
    BIND_INLINE_STATIC_1(Game, SetPlayerOnElevator, void, bool, pPlayer->SetOnElevator(arg1));
    BIND_INLINE_STATIC_1(Game, SetPlayerRadioFrequency, void, float, RadioManager::TunePlayerRadio(arg1, false));
    BIND_INLINE_STATIC_1(Game, SetPlayerReportCrime, void, bool, pPlayer->SetReportCrime(arg1));
    BIND_STATIC(1, Game, SetSittingRotation, void, float);
    BIND_STATIC(3, Game, ShakeCamera, void, TESObjectREFR *, float, float);
    BIND_STATIC(3, Game, ShakeController, void, float, float, float);
    BIND_INLINE_STATIC_0(Game, ShowFatigueWarningOnHUD, void, SendHUDMessage::ShowFatigueWarningOnHUD());
    BIND_INLINE_STATIC_0(Game, ShowTitleSequenceMenu, void, TitleSequenceMenu::ShowTitleSequenceMenu());
    BIND_INLINE_STATIC_0(Game, HideTitleSequenceMenu, void, TitleSequenceMenu::HideTitleSequenceMenu());
    BIND_INLINE_STATIC_1(Game, StartTitleSequence, void, const BSFixedString &, TitleSequenceMenu::StartSequence(arg1));
    BIND_INLINE_STATIC_1(Game, ShowPipboyBootSequence, void, const BSFixedString &, GenericMenu::ShowPipboyBootSequence(arg1));
    BIND_INLINE_STATIC_0(Game, ShowPipboyPlugin, void, GenericMenu::ShowPipboyPlugin());
    BIND_INLINE_STATIC_5(Game, ShowRaceMenu, void, TESObjectREFR *, unsigned int, TESObjectREFR *, TESObjectREFR *, TESObjectREFR *,
                         LooksMenuUtils::ShowLooksMenu(arg1, arg2, arg3, arg4, arg5));
    BIND_INLINE_STATIC_0(Game, ShowSPECIALMenu, void, nsSPECIALMenu::ShowMenu());
    BIND_INLINE_STATIC_1(Game, ShowTrainingMenu, void, Actor *, UIUtils::ShowTrainingMenu(arg1));
    BIND_INLINE_STATIC_1(Game, TriggerScreenBlood, void, unsigned int, ScreenSplatter::Activate(arg1, 0.0f, SCREENSPLATTER_BLOOD));
    BIND_STATIC(2, Game, PlayEventCamera, void, BGSCameraShot *, TESObjectREFR *);
    BIND_INLINE_STATIC_1(Game, StartDialogueCameraOrCenterOnTarget, void, TESObjectREFR *,
                         pPlayer->StartDialogueCameraOrCenterOnTarget(arg1));
    BIND_INLINE_STATIC_2(Game, StopDialogueCamera, void, bool, bool, pPlayer->StopDialogueCamera(arg1, arg2));
    BIND_INLINE_STATIC_1(Game, TurnPlayerRadioOn, void, bool, RadioManager::EnablePlayerRadio(arg1, true));
    BIND_INLINE_STATIC_0(Game, UsingGamepad, bool, return BSInputDeviceManager::QInstance().QUsingGamepad());
    BIND_STATIC(1, Game, Warning, void, const BSFixedString &);
    BIND_STATIC(0, Game, GetAggressionAV, const ActorValueInfo *);
    apVM->SetCallableFromTasklets("Game", "GetAggressionAV", true);
    BIND_STATIC(0, Game, GetConfidenceAV, const ActorValueInfo *);
    apVM->SetCallableFromTasklets("Game", "GetConfidenceAV", true);
    BIND_STATIC(0, Game, GetSuspiciousAV, const ActorValueInfo *);
    apVM->SetCallableFromTasklets("Game", "GetSuspiciousAV", true);
    BIND_STATIC(0, Game, GetHealthAV, const ActorValueInfo *);
    apVM->SetCallableFromTasklets("Game", "GetHealthAV", true);
    BIND_STATIC(0, Game, GetStrengthAV, const ActorValueInfo *);
    apVM->SetCallableFromTasklets("Game", "GetStrengthAV", true);
    BIND_STATIC(0, Game, GetPerceptionAV, const ActorValueInfo *);
    apVM->SetCallableFromTasklets("Game", "GetPerceptionAV", true);
    BIND_STATIC(0, Game, GetEnduranceAV, const ActorValueInfo *);
    apVM->SetCallableFromTasklets("Game", "GetEnduranceAV", true);
    BIND_STATIC(0, Game, GetCharismaAV, const ActorValueInfo *);
    apVM->SetCallableFromTasklets("Game", "GetCharismaAV", true);
    BIND_STATIC(0, Game, GetIntelligenceAV, const ActorValueInfo *);
    apVM->SetCallableFromTasklets("Game", "GetIntelligenceAV", true);
    BIND_STATIC(0, Game, GetAgilityAV, const ActorValueInfo *);
    apVM->SetCallableFromTasklets("Game", "GetAgilityAV", true);
    BIND_STATIC(0, Game, GetLuckAV, const ActorValueInfo *);
    apVM->SetCallableFromTasklets("Game", "GetLuckAV", true);
}

}  // namespace GameScript
