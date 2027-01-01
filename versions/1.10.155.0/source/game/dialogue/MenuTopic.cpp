#include "bscore/bstevent.h"
#include "bscore/bstimer.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/ui.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/bgsplayerevents.h"
#include "game/ai/playercharacter.h"
#include "game/dialogue/menutopic.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

namespace InterfaceStrings { const BSFixedString &QWorkshopMenu(); }
namespace InterfaceStrings { const BSFixedString &QCookingMenu(); }
namespace InterfaceStrings { const BSFixedString &QCraftingMenu(); }
namespace InterfaceStrings { const BSFixedString &QExamineMenu(); }
namespace InterfaceStrings { const BSFixedString &QPowerArmorModMenu(); }
namespace InterfaceStrings { const BSFixedString &QWorkshop_CaravanMenu(); }
extern BSTimer appTimer;
extern NiPointer<PlayerCharacter> pPlayer;

SettingT<INISettingCollection> bDialogueActiveRefRequired("bDialogueActiveRefRequired:Dialogue", true);
SettingT<INISettingCollection> bDialogueUseFrustrumCheckNotPick("bDialogueUseFrustrumCheckNotPick:Dialogue", true);
SettingT<INISettingCollection> bDialogueSwingCameraNewPlayerInput("bDialogueSwingCameraNewPlayerInput:Dialogue", false);

void MenuTopicManager::UpdateOutofDialogueMenuTimer() {
    fNotInMenuTimer -= appTimer.QDeltaSeconds();
}

void MenuTopicManager::SetOutofDialogueMenuTimer(float afTime) {
    fNotInMenuTimer = afTime;
}

void MenuTopicManager::SetLastSpeaker(Actor *apActor) {
    if (apActor)
        hLastSpeaker = apActor->GetHandle();
    else
        hLastSpeaker = BSUntypedPointerHandle<21, 5>::hNull;
}

bool MenuTopicManager::IsCraftingMenuOpen() {
    return UI::QInstance().GetMenuOpen(InterfaceStrings::QWorkshopMenu()) ||
        UI::QInstance().GetMenuOpen(InterfaceStrings::QCookingMenu()) || UI::QInstance().GetMenuOpen(InterfaceStrings::QCraftingMenu()) ||
        UI::QInstance().GetMenuOpen(InterfaceStrings::QExamineMenu()) ||
        UI::QInstance().GetMenuOpen(InterfaceStrings::QPowerArmorModMenu()) ||
        UI::QInstance().GetMenuOpen(InterfaceStrings::QWorkshop_CaravanMenu());
}

void MenuTopicManager::StartCamera() {}

void MenuTopicManager::StopCamera() {}

BSEventNotifyControl MenuTopicManager::ProcessEvent(const PositionPlayerEvent &arPositionPlayerEvent,
                                                    BSTEventSource<PositionPlayerEvent> *apTEventSource) {
    if (!bShutMenu && arPositionPlayerEvent.QType() == PositionPlayerEvent::PRE_POSITION_PLAYER)
        SpeakerShutMenu(0, pPlayer->GetCurrentScene(), true);
    return Continue;
}

void MenuTopicManager::ResetLookTimer() {
    fReLookTimer = -2.0f;
}

bool MenuTopicManager::StopRotation() {
    if (-2.0f == fReLookTimer)
        return true;
    fReLookTimer = -1.0f;
    return false;
}
