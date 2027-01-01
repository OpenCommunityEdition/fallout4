#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bstevent.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/bsinputevent.h"
#include "bsdevices/usereventdefines.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/imenu.h"
#include "bsmenu/swftocodefunctionhandler.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/interface/menus/levelupmenu.h"
#include "game/interface/menus/levelupmenu.local.h"
#include "game/interface/menus/promptmenu.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> sLevelUpPromptText;
namespace nsLevelUpMenu { extern bool ShouldPlayLevelUpSound; }
namespace nsLevelUpMenu { void ShowMenu(bool); }

SettingT<INISettingCollection> fPipboyGridMoveSpeed("fPipboyGridMoveSpeed:Pipboy", 600.0f);
SettingT<INISettingCollection> fPipboyGridZoomSpeed("fPipboyGridZoomSpeed:Pipboy", 2.0f);
SettingT<INISettingCollection> fPipboyGridZoomWheelSpeed("fPipboyGridZoomWheelSpeed:Pipboy", 2.0f);
SettingT<INISettingCollection> bTEMPGridRowsByLevel("bTEMPGridRowsByLevel:Pipboy", false);

namespace nsLevelUpMenu {

void TriggerLevelUpSound() {
    ShouldPlayLevelUpSound = true;
}

}  // namespace nsLevelUpMenu

nsLevelUpMenu::LevelUpPromptRequest::LevelUpPromptRequest() {
    strPromptInput = UserEvents::QPipboy();
    strPromptMessage << sLevelUpPromptText.uValue.str;
    bUseHeldInput = true;
    BSInputEnableManager::QInstance().AllocateNewLayer(spInputLayer, "LevelUp Prompt Input Layer");
    spInputLayer->EnableOtherEvent(64, false, UserEvents::SENDER_MENU);
}

namespace nsLevelUpMenu {

void LevelUpPromptRequest::onPromptPressed() {
    ShowMenu(false);
}

}  // namespace nsLevelUpMenu

void LevelUpMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("RegisterPerkGridComponents", 0);
    MapCodeMethodToASFunction("PlaySound", 1);
    MapCodeMethodToASFunction("PlayZoomSound", 2);
    MapCodeMethodToASFunction("PlayPerkSound", 3);
    MapCodeMethodToASFunction("StopPerkSound", 4);
    MapCodeMethodToASFunction("GetPerkInfoByRank", 5);
    MapCodeMethodToASFunction("GetXPInfo", 6);
    MapCodeMethodToASFunction("SelectPerk", 7);
    MapCodeMethodToASFunction("onGridAddedToStage", 8);
    MapCodeMethodToASFunction("CloseMenu", 9);
}

void LevelUpMenu::PreDisplay() {
    InitTextures();
}

bool LevelUpMenu::ShouldHandleEvent(const InputEvent *) {
    if (GridObj.IsDisplayObject()) {
        if (bTexturesRegistered)
            return true;
    }
    return false;
}

BSEventNotifyControl LevelUpMenu::ProcessEvent(const PerkAdded::Event &arEvt, BSTEventSource<PerkAdded::Event> *) {
    const Actor *pActor = arEvt.pAdder;
    if (pActor) {
        if (pActor->QIsPlayer())
            MenuObj.Invoke("InvalidateGrid", 0);
    }
    return Continue;
}

void LevelUpMenu::PlayPerkSound(unsigned int auiFormID) {
    BGSSoundDescriptorForm *psndDesc = 0;
    TESForm *pform = TESForm::GetFormByNumericID(auiFormID);
    bool bResult = pform && pform->GetFormTypeAsChar() == PERK_ID;
    if (bResult)
        psndDesc = static_cast<BGSPerk *>(pform)->QSound();
    hPerkSound.Stop();
    if (psndDesc) {
        BSAudioManager::QInstance().GetSoundHandle(hPerkSound, *psndDesc, 0.0f, 16, 0);
        hPerkSound.Play();
    }
}

void LevelUpMenu::StopPerkSound() {
    hPerkSound.Stop();
}

PerkAccumulatorFunc::PerkAccumulatorFunc(Scaleform::GFx::Value &arPerkArray) : rPerkObjArray(arPerkArray) {}
