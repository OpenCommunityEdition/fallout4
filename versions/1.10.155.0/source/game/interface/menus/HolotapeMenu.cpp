#include "bsaudio/bssoundhandle.h"
#include "bscore/bstarray.h"
#include "bsdevices/bsinputevent.h"
#include "bsdevices/usereventdefines.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/imenu.h"
#include "bsmenu/swftocodefunctionhandler.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/audio/tesaudio.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/interface/menus/holotapemenu.h"
#include "game/interface/menus/holotapemenu.local.h"
#include "game/interface/pipboymanager.h"
#include "gamebryo/corelibs/nimain/nirect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace TerminalMenuUtils { extern NiPointer<TESObjectREFR> spTerminalRef; }
namespace TESAudio { void DisableCategoryDucking(CategoryDuckingType); }
namespace HUDMode { const HUDModeType &QHolotape(); }
namespace SendHUDMessage { void PopHudMode(const HUDModeType &); }
namespace InterfaceStrings { const BSFixedString &QPipboyMenu(); }
namespace InterfaceStrings { const BSFixedString &QPipboyHolotapeMenu(); }
namespace InterfaceStrings { const BSFixedString &QTerminalHolotapeMenu(); }
namespace UIUtils { void PlayMenuSound(const char *); }
namespace TerminalMenuUtils { void StopHolotapeMovie(Scaleform::GFx::Movie &); }
namespace SendHUDMessage { void PushHudMode(const HUDModeType &); }
namespace TESAudio { void ActivateCategoryDucking(CategoryDuckingType); }
namespace nsHolotapeMenu { extern NiRect<float> RenderArea; }
namespace nsHolotapeMenu { extern NiRect<float> RenderAreaPowerArmor; }

BSFixedString HolotapeMenu::strHolotapePath;
const BSFixedStringCS HolotapeMenu::QuitMinigameMenuTitleKeySC("$LeaveMinigame");

HolotapeDataManager::HolotapeDataManager() {
}

HolotapeDataManager::~HolotapeDataManager() {}

void HolotapeMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("executeCommand", 0);
    MapCodeMethodToASFunction("notifyScripts", 1);
    MapCodeMethodToASFunction("closeHolotape", 2);
    MapCodeMethodToASFunction("playSound", 3);
    MapCodeMethodToASFunction("registerSound", 4);
    MapCodeMethodToASFunction("playRegisteredSound", 5);
    MapCodeMethodToASFunction("pauseRegisteredSound", 6);
    MapCodeMethodToASFunction("stopRegisteredSound", 7);
    MapCodeMethodToASFunction("getTextReplaceID", 8);
    MapCodeMethodToASFunction("getTextReplaceValue", 9);
    MapCodeMethodToASFunction("getHighscore", 10);
    MapCodeMethodToASFunction("setHighscore", 11);
    MapCodeMethodToASFunction("getSaveData", 12);
    MapCodeMethodToASFunction("setSaveData", 13);
    MapCodeMethodToASFunction("playActionAnim", 14);
    MapCodeMethodToASFunction("playLeftAnim", 15);
    MapCodeMethodToASFunction("playRightAnim", 16);
}

void HolotapeMenu::ClearSounds() {
    for (BSSoundHandle &rSound : RegisteredSoundsA)
        rSound.Release(false);
    RegisteredSoundsA.Clear(true);
}

const TESForm *HolotapeMenu::GetTextReplaceForm(const char *apStringKey) {
    ExtraTextDisplayData *ptextextra = TerminalMenuUtils::spTerminalRef ? TerminalMenuUtils::spTerminalRef->QExtra().GetTextData() : 0;
    const TESForm *preturn = 0;
    if (ptextextra) {
        BSFixedString strKey(apStringKey);
        preturn = ptextextra->GetTextPairValue(strKey);
    }
    return preturn;
}

void HolotapeMenu::GetTextReplaceFormID(const char *apStringKey, Scaleform::GFx::Value *apReturnVal) {
    const TESForm *pvalueForm = GetTextReplaceForm(apStringKey);
    if (pvalueForm) {
        TESFile *pownerFile = const_cast<TESForm *>(pvalueForm)->GetFile(0);
        unsigned int valueID;
        if (pownerFile && pownerFile->GetSmallFile())
            valueID = 4095;
        else
            valueID = 0xFFFFFF;
        long id = pvalueForm->GetFormID() & valueID;
        apReturnVal->SetUInt(id);
    }
}

void HolotapeMenu::ShowHolotapeInPipboy(const BSFixedString &astrHolotapePath) {
    strHolotapePath = astrHolotapePath;
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QPipboyHolotapeMenu(), UIMT_SHOW);
}

void HolotapeMenu::ShowHolotapeInTerminal(const BSFixedString &astrHolotapePath) {
    strHolotapePath = astrHolotapePath;
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QTerminalHolotapeMenu(), UIMT_SHOW);
}

bool HolotapeMenu::OnButtonEventRelease(const BSFixedString &arEventName) {
    bool bhandled = false;
    if (operator==(arEventName, UserEvents::QCancel())) {
        if (bIsMinigame) {
            MenuObj.Invoke("ConfirmQuit", 0, 0, 0);
        } else {
            Scaleform::GFx::Value bhandledVal;
            if (MenuObj.IsDisplayObject())
                MenuObj.Invoke("HandleCancelPress", &bhandledVal, 0, 0);
            if (!(bhandledVal.IsBool() && bhandledVal.GetBool())) {
                ProcessCancel();
                bhandled = true;
            }
        }
    }
    return bhandled;
}

bool HolotapeMenu::CanHandleWhenDisabled(const ButtonEvent *apEvent) {
    return operator==(apEvent->QRawUserEvent(), UserEvents::QJump());
}

bool HolotapeMenu::ShouldHandleEvent(const InputEvent *apEvent) {
    if (!bIsMinigame || !bUseOwnCursor || apEvent->QEventType() != IET_THUMBSTICK) {
        if (!IMenu::ShouldHandleEvent(apEvent))
            return false;
    }
    return true;
}

PipboyHolotapeMenu::PipboyHolotapeMenu(const UIMessage &arMessage) : HolotapeMenu(arMessage), bWasPipboyActive(false) {
    if (UI::QInstance().GetMenuOpen(InterfaceStrings::QPipboyMenu()))
        bWasPipboyActive = true;
    SendHUDMessage::PushHudMode(HUDMode::QHolotape());
    TESAudio::ActivateCategoryDucking(TESAudio::HOLOTAPE_PROGRAM);
    PipboyManager::QInstance().AddMenuToPipboy(*this, nsHolotapeMenu::RenderArea, nsHolotapeMenu::RenderAreaPowerArmor);
}

PipboyHolotapeMenu::~PipboyHolotapeMenu() {
    TESAudio::DisableCategoryDucking(TESAudio::HOLOTAPE_PROGRAM);
    SendHUDMessage::PopHudMode(HUDMode::QHolotape());
}

void PipboyHolotapeMenu::ProcessCancel() {
    if (!bWasPipboyActive)
        BSUIMessageData::SendUIBoolMessage(InterfaceStrings::QPipboyMenu(), UIMT_SHOW, true);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QPipboyHolotapeMenu(), UIMT_HIDE);
}

TerminalHolotapeMenu::~TerminalHolotapeMenu() {
    TESAudio::DisableCategoryDucking(TESAudio::HOLOTAPE_PROGRAM);
}

void TerminalHolotapeMenu::ProcessCancel() {
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QTerminalHolotapeMenu(), UIMT_HIDE);
    UIUtils::PlayMenuSound("UITerminalHolotapeProgramQuit");
    TerminalMenuUtils::StopHolotapeMovie(*pUIMovie);
}

void TerminalHolotapeMenu::ProcessChatterImpl(const Scaleform::GFx::FunctionHandler::Params &arParams) const {
    if (arParams.ArgCount == 1) {
        BSUIMessageData::SendUIStringMessage(InterfaceStrings::QTerminalMenu(), UIMT_CHATTER_EVENT,
            BSFixedString(arParams.pArgs->GetString()));
    } else if (arParams.ArgCount == 2 && arParams.pArgs[1].IsNumber()) {
        const char *name = arParams.pArgs->GetString();
        BSUIMessageData::SendUIStringFloatMessage(InterfaceStrings::QTerminalMenu(), UIMT_CHATTER_EVENT, BSFixedString(name),
            arParams.pArgs[1].GetNumber());
    }
}
