#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstobjectarena.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/ui.h"
#include "game/interface/countdowntimer.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudmessagesmodel.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/hud/scopedhudinventorychangemessagehelper.h"

namespace InterfaceStrings { const BSFixedString &QConsole(); }

SettingT<INISettingCollection> bShowHUDMessages("bShowHUDMessages:Interface", true);

HUDMessagesModel::HUDMessagesModel() : MessagesHUDModes(nsHUDModes::QMessagesModesA()) {
    BSTGlobalEvent::RegisterSink<HUDInventoryChangeMessageEvent>(this);
    BSTGlobalEvent::RegisterSink<ShowHUDMessageEvent>(this);
    BSTGlobalEvent::RegisterSink<ClearHUDMessagesEvent>(this);
    BSTGlobalEvent::RegisterSink<HUDModeEvent>(this);
}

HUDMessagesModel::~HUDMessagesModel() {
    BSTGlobalEvent::EventSource<HUDModeEvent> *source = &BSTGlobalEvent::EventSource<HUDModeEvent>::QInstance();
    if (source)
        source->UnregisterSink(this);
    BSTGlobalEvent::EventSource<ClearHUDMessagesEvent> *pEventSource = &BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>::QInstance();
    if (pEventSource)
        pEventSource->UnregisterSink(this);
    BSTGlobalEvent::EventSource<ShowHUDMessageEvent> *otherSource = &BSTGlobalEvent::EventSource<ShowHUDMessageEvent>::QInstance();
    if (otherSource)
        otherSource->UnregisterSink(this);
    BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent> *newSource = &BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>::QInstance();
    if (newSource)
        newSource->UnregisterSink(this);
}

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
