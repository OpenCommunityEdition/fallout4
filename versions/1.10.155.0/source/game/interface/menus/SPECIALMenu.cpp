#include "bsaudio/bsaudiomanager.h"
#include "bscore/bstevent.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/specialmenu.h"
#include "game/interface/menus/specialmenu.local.h"
#include "game/interface/uimessagedata.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"

namespace SPECIALMenuEvent { BSTEventSource<NameChangedEvent> &QSource(); }
namespace InterfaceStrings { const BSFixedString &QSPECIALMenu(); }
namespace BGSAudio { BGSSoundDescriptorForm *GetSoundDescriptor(const char *); }

SettingT<INISettingCollection> sSalesmanActorID("sSalesmanActorID:Interface", "0xabfa0");

namespace {

SettingT<INISettingCollection> sValidNameCharsFile("sValidNameCharsFile:General", "Interface/FontConfig.txt");

}  // namespace

namespace nsSPECIALMenu {

void ShowMenu() {
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QSPECIALMenu(), UIMT_SHOW);
}

ConfirmResetPointsCallback::ConfirmResetPointsCallback(Scaleform::GFx::Value &arMenuObj) : rMenuObj(arMenuObj) {}

}  // namespace nsSPECIALMenu

void SPECIALMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("initMenu", 0);
    MapCodeMethodToASFunction("modValue", 1);
    MapCodeMethodToASFunction("startEditText", 2);
    MapCodeMethodToASFunction("endEditText", 3);
    MapCodeMethodToASFunction("tryCloseMenu", 4);
    MapCodeMethodToASFunction("playSound", 5);
    MapCodeMethodToASFunction("PlayPerkSound", 6);
    MapCodeMethodToASFunction("StopPerkSound", 7);
    MapCodeMethodToASFunction("confirmResetPoints", 8);
}

void SPECIALMenu::VirtualKeyboardUserCancelled(void *apData, const char *apEnteredText) {
    if (apData)
        static_cast<SPECIALMenu *>(apData)->OnVirtualKeyboardCancel();
}

void SPECIALMenu::SetVirtualKeyboardPendingEvt(bool abPending) {
    bVirtualKeyboardPendingEvt = abPending;
}

bool SPECIALMenu::GetVirtualKeyboardPendingEvt() {
    return bVirtualKeyboardPendingEvt;
}

void SPECIALMenu::PlayPerkSound(const char *astrSoundName) {
    BGSSoundDescriptorForm *pSoundDescriptor = BGSAudio::GetSoundDescriptor(astrSoundName);
    hPerkSound.Stop();
    if (pSoundDescriptor) {
        BSAudioManager::QInstance().GetSoundHandle(hPerkSound, *pSoundDescriptor, 0.0f, 16, 0);
        hPerkSound.Play();
    }
}

void SPECIALMenu::StopPerkSound() {
    hPerkSound.Stop();
}

namespace SPECIALMenuEvent {

void RegisterSink(BSTEventSink<NameChangedEvent> *apSink) {
    QSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<NameChangedEvent> *apSink) {
    QSource().UnregisterSink(apSink);
}

}  // namespace SPECIALMenuEvent
