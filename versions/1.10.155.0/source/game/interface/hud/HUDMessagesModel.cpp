#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstobjectarena.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/ui.h"
#include "game/interface/countdowntimer.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudmessagesmodel.h"
#include "game/interface/hud/hudmodes.h"

namespace InterfaceStrings { const BSFixedString &QConsole(); }

SettingT<INISettingCollection> bShowHUDMessages("bShowHUDMessages:Interface", true);

void HUDMessagesModel::UpdateHUDModel() {
    const bool showingQuestVaultBoy = QuestVaultBoySwfName.CopyEventData(CopyEventDataAction::CLEAR_EVENT_RECEIVED_FLAG).QHasValue();
    const bool showingFeaturedItemVaultBoy = ShowingFeaturedItemVaultBoy.HasValueAndValueIs(true);
    if (!showingQuestVaultBoy && !showingFeaturedItemVaultBoy && MessagesHUDModes.QCanBeVisible() &&
        !UI::QInstance().GetMenuOpen(InterfaceStrings::QConsole())) {
        {
            BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(ThrottleArenaLock);
            auto tickTimersFunc = [](ThrottleMessageData &arData) -> BSContainer::ForEachResult {
                arData.ThrottleTimer.TickTimerRealTime();
                return BSContainer::Continue;
            };
            ThrottleA.ForEach(tickTimersFunc);

            while (!ThrottleA.QEmpty() && ThrottleA.QFront().ThrottleTimer.QIsActiveAndCountdownComplete())
                ThrottleA.ClearFront();
        }

        if (CanShowNextMessage.HasValueAndValueIs(true)) {
            BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(QueuedMessagesLock);
            if (!QueuedMessagesA.QEmpty()) {
                NextMessageData.SetValue(QueuedMessagesA.QFront());
                QueuedMessagesA.ClearFront();
            } else if (!HasHUDMessages.HasValueAndValueIs(true)) {
                NextMessageData.ClearValueIfHasValue();
            }
        }
    }
}

BSEventNotifyControl HUDMessagesModel::ProcessEvent(const HUDModeEvent &arHUDModeEvent, BSTEventSource<HUDModeEvent> *apTEventSource) {
    MessagesHUDModes.OnHUDModesChanged(*arHUDModeEvent.pCurrentHUDModes);
    return Continue;
}
