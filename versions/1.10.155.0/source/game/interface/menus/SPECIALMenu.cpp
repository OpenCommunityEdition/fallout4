#include "bsaudio/bsaudiomanager.h"
#include "bscore/bsstring.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/controlmap.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/imenu.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/specialmenu.h"
#include "game/interface/menus/specialmenu.local.h"
#include "game/interface/uimessagedata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesdescription.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/tesforms/character/tesnpc.h"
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

void SPECIALMenu::VirtualKeyboardDone(void *apData, const char *apEnteredText) {
    static_cast<SPECIALMenu *>(apData)->bVirtualKeyboardPendingEvt = true;
    if (apEnteredText)
        static_cast<SPECIALMenu *>(apData)->SetPlayerName(apEnteredText);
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

void SPECIALMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime) {
    if (bVirtualKeyboardPendingEvt) {
        Scaleform::GFx::Value args[2];
        args[0].SetString(pPlayer->GetNPC()->GetFullName());
        args[1].SetBoolean(true);
        MenuObj.Invoke("onVirtualKeyboardResult", 0, args, 2);
        ControlMap::QInstance().SetTextEntryMode(false);
        bVirtualKeyboardPendingEvt = false;
    }
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
}

void SPECIALMenu::InitMenu(Scaleform::GFx::Value &arDataArray) {
    if (arDataArray.IsArray()) {
        Scaleform::GFx::Value newItemObj;
        Scaleform::GFx::Value tempVal;
        BSStringT<char, -1, DynamicMemoryManagementPol> cdesc;
        DataArray = arDataArray;
        (*pUIMovie).CreateObject(&newItemObj, 0, 0, 0);
        tempVal.SetString("$SpecialIntroText");
        newItemObj.SetMember("description", tempVal);
        arDataArray.PushBack(newItemObj);
        (*pUIMovie).CreateObject(&newItemObj, 0, 0, 0);
        tempVal.SetString(ActorValue::QSTRENGTH().GetActorValueName());
        newItemObj.SetMember("text", tempVal);
        ActorValue::QSTRENGTH().GetDescription(cdesc, 0);
        tempVal.SetString(cdesc.QString());
        newItemObj.SetMember("description", tempVal);
        arDataArray.PushBack(newItemObj);
        (*pUIMovie).CreateObject(&newItemObj, 0, 0, 0);
        tempVal.SetString(ActorValue::QPERCEPTION().GetActorValueName());
        newItemObj.SetMember("text", tempVal);
        ActorValue::QPERCEPTION().GetDescription(cdesc, 0);
        tempVal.SetString(cdesc.QString());
        newItemObj.SetMember("description", tempVal);
        arDataArray.PushBack(newItemObj);
        (*pUIMovie).CreateObject(&newItemObj, 0, 0, 0);
        tempVal.SetString(ActorValue::QENDURANCE().GetActorValueName());
        newItemObj.SetMember("text", tempVal);
        ActorValue::QENDURANCE().GetDescription(cdesc, 0);
        tempVal.SetString(cdesc.QString());
        newItemObj.SetMember("description", tempVal);
        arDataArray.PushBack(newItemObj);
        (*pUIMovie).CreateObject(&newItemObj, 0, 0, 0);
        tempVal.SetString(ActorValue::QCHARISMA().GetActorValueName());
        newItemObj.SetMember("text", tempVal);
        ActorValue::QCHARISMA().GetDescription(cdesc, 0);
        tempVal.SetString(cdesc.QString());
        newItemObj.SetMember("description", tempVal);
        arDataArray.PushBack(newItemObj);
        (*pUIMovie).CreateObject(&newItemObj, 0, 0, 0);
        tempVal.SetString(ActorValue::QINTELLIGENCE().GetActorValueName());
        newItemObj.SetMember("text", tempVal);
        ActorValue::QINTELLIGENCE().GetDescription(cdesc, 0);
        tempVal.SetString(cdesc.QString());
        newItemObj.SetMember("description", tempVal);
        arDataArray.PushBack(newItemObj);
        (*pUIMovie).CreateObject(&newItemObj, 0, 0, 0);
        tempVal.SetString(ActorValue::QAGILITY().GetActorValueName());
        newItemObj.SetMember("text", tempVal);
        ActorValue::QAGILITY().GetDescription(cdesc, 0);
        tempVal.SetString(cdesc.QString());
        newItemObj.SetMember("description", tempVal);
        arDataArray.PushBack(newItemObj);
        (*pUIMovie).CreateObject(&newItemObj, 0, 0, 0);
        tempVal.SetString(ActorValue::QLUCK().GetActorValueName());
        newItemObj.SetMember("text", tempVal);
        ActorValue::QLUCK().GetDescription(cdesc, 0);
        tempVal.SetString(cdesc.QString());
        newItemObj.SetMember("description", tempVal);
        arDataArray.PushBack(newItemObj);
    }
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
