#include "bscore/bsautolock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstimer.h"
#include "bscore/bstoptional.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/playercharacter.h"
#include "game/debug/overlay/hudmenuoverlay.h"
#include "game/interface/countdowntimer.h"
#include "game/interface/helpmessagemanager.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/hud/hudnotificationevents.h"
#include "game/interface/hud/hudnotificationsmodel.h"
#include "game/interface/hud/xpchangedata.h"
#include "game/interface/menus/hudtypes.h"

namespace nsHUDNotifications { bool IsLocationDiscoveredNotification(const BSFixedString &arType); }
namespace nsHUDNotifications { bool IsObjectiveNotification(const BSFixedString &arType); }
namespace nsHUDNotifications { bool IsQuestNotification(const BSFixedString &arType); }
namespace HUDCRC32 { extern BSFixedString HDT_QUEST_ADDED; }
namespace HUDCRC32 { extern BSFixedString HDT_QUEST_COMPLETED; }
namespace HUDCRC32 { extern BSFixedString HDT_QUEST_FAILED; }
namespace nsLevelUpMenu { void TickLevelUpReminder(); }

SettingT<INISettingCollection> uDelayBetweenLastObjectiveAndQuestCompleteOrFailed("uDelayBetweenLastObjectiveAndQuestCompleteOrFailed:Interface",
    1000u);

SettingT<INISettingCollection> uLocationTextDisplayTime("uLocationTextDisplayTime:Interface", 4000u);
SettingT<INISettingCollection> uQuestVignetteDisplayTime_Max("uQuestVignetteDisplayTime_Max:Interface", 10000u);
SettingT<INISettingCollection> uQuestVignetteDisplayTime_Min("uQuestVignetteDisplayTime_Min:Interface", 6000u);
SettingT<INISettingCollection> uNotificationPostDisplayCooldown("uNotificationPostDisplayCooldown:Interface", 2000u);
SettingT<INISettingCollection> uObjectiveVignetteDisplayTime_Min("uObjectiveVignetteDisplayTime_Min:Interface", 4000u);
SettingT<INISettingCollection> uObjectiveVignetteDisplayTime_Max("uObjectiveVignetteDisplayTime_Max:Interface", 8000u);
SettingT<INISettingCollection> fQuestFadePerSecond("fQuestFadePerSecond:Interface", 150.0f);
SettingT<INISettingCollection> uNotificationSyncedXPStartDelayMS("uNotificationSyncedXPStartDelayMS:Interface", 1000u);
SettingT<INISettingCollection> fXPAnimSpeed("fXPAnimSpeed:Interface", 0.0025f);
SettingT<INISettingCollection> uXPLevelUpDelay("uXPLevelUpDelay:Interface", 5250u);
SettingT<INISettingCollection> uXPNormalDelay("uXPNormalDelay:Interface", 1000u);
SettingT<INISettingCollection> uXPCooldownTimer("uXPCooldownTimer:Interface", 250u);
SettingT<INISettingCollection> uXPSoundCooldownTimer("uXPSoundCooldownTimer:Interface", 1000u);
SettingT<INISettingCollection> bCanPlayAnotherSoundIfAlreadyDisplaying("bCanPlayAnotherSoundIfAlreadyDisplaying:Interface", false);
SettingT<INISettingCollection> uDelayBeforePlayingXPSoundMS("uDelayBeforePlayingXPSoundMS:Interface", 317u);

HUDNotificationsModel::HUDNotificationsModel()
    : QuestUpdateModes(nsHUDModes::QQuestUpdateModesA()), ExperienceMeterModes(nsHUDModes::QExperienceMeterModesA()),
      TutorialTextModes(nsHUDModes::QTutorialTextModesA()), MessagesModes(nsHUDModes::QMessagesModesA()) {
    BSTGlobalEvent::RegisterSink<HUDExperienceUpdateEvent>(this);
    BSTGlobalEvent::RegisterSink<HUDNotificationEvent>(this);
    BSTGlobalEvent::RegisterSink<HUDModeEvent>(this);
}

HUDNotificationsModel::~HUDNotificationsModel() {
    BSTGlobalEvent::UnregisterSink<HUDModeEvent>(this);
    BSTGlobalEvent::UnregisterSink<HUDNotificationEvent>(this);
    BSTGlobalEvent::UnregisterSink<HUDExperienceUpdateEvent>(this);
}

BSEventNotifyControl HUDNotificationsModel::ProcessEvent(const HUDModeEvent &arHUDModeEvent, BSTEventSource<HUDModeEvent> *apTEventSource) {
    ExperienceMeterModes.OnHUDModesChanged(*arHUDModeEvent.pCurrentHUDModes);
    MessagesModes.OnHUDModesChanged(*arHUDModeEvent.pCurrentHUDModes);
    QuestUpdateModes.OnHUDModesChanged(*arHUDModeEvent.pCurrentHUDModes);
    TutorialTextModes.OnHUDModesChanged(*arHUDModeEvent.pCurrentHUDModes);
    return Continue;
}

void HUDNotificationsModel::UpdateHUDModel() {
    BSAutoLock<BSSpinLock> lock(NotificationsArrayLock);

    if (QuestUpdateModes.QCanBeVisible() && PostDisplayCooldownTimer.QIsActive()) {
        PostDisplayCooldownTimer.TickTimerRealTime();
        if (PostDisplayCooldownTimer.QIsActiveAndCountdownComplete())
            PostDisplayCooldownTimer.DeactivateTimer();
    }

    UI_DEBUG_CALCULATION(postDisplayCooldown, [&]() { return PostDisplayCooldownTimer.QIsActive(); });
    UI_DEBUG_CALCULATION(currentlyShowingNotification, [&]() -> bool { return postDisplayCooldown(); });
    UI_DEBUG_CALCULATION(currentlyShowingQuestVaultBoy, [&]() { return CurrentQuestVaultBoy.QHasValue(); });
    auto getHasPendingQuestNotifications = [&]() -> bool {
        for (auto &rInfo : NotificationsA) {
            if (nsHUDNotifications::IsQuestNotification(rInfo.MessageType))
                return true;
        }
        return false;
    };
    UI_DEBUG_CALCULATION(hasPendingQuestNotification, [&]() { return getHasPendingQuestNotifications(); });
    UI_DEBUG_CALCULATION(isValidTutorialHUDMode, [&]() { return TutorialTextModes.QCanBeVisible(); });
    UI_DEBUG_CALCULATION(isValidQuestUpdateMode, [&]() { return QuestUpdateModes.QCanBeVisible(); });
    UI_DEBUG_CALCULATION(isValidMessageMode, [&]() { return MessagesModes.QCanBeVisible(); });
    UI_DEBUG_CALCULATION(hasHUDMessages, [&]() { return HasHUDMessages.HasValueAndValueIs(true); });
    UI_DEBUG_CALCULATION(showingFeaturedItemVaultBoy, [&]() { return ShowingFeaturedItemVaultBoy.HasValueAndValueIs(true); });

    // A tutorial waits for everything else that uses its place.
    UI_DEBUG_CALCULATION(canShowTutorialText, [&]() {
        return isValidTutorialHUDMode() && !showingFeaturedItemVaultBoy() && (!isValidQuestUpdateMode() || !currentlyShowingQuestVaultBoy()) &&
               (!isValidMessageMode() || !hasHUDMessages());
    });

    BSTOptional<BSFixedString> nextHelpMessage;
    if (canShowTutorialText()) {
        BSInputEventQueue::QInstance().StartInputProcessing(HelpMessageManager::QInstance());
        HelpMessageManager::QInstance().UpdateHelpMessages(nextHelpMessage);
    }
    UI_DEBUG_CALCULATION(hasTutorialText, [&]() { return nextHelpMessage.QHasValue(); });
    UI_DEBUG_CALCULATION(nextTutorialText, [&]() { return nextHelpMessage.QValue(); });
    if (hasTutorialText())
        TutorialText.SetValueIfDifferent(nextTutorialText());
    else
        ConditionalClearValue(TutorialText, CLEAR_VALUE_IF_HAS_VALUE);

    UI_DEBUG_CALCULATION(numNotifications, [&]() { return NotificationsA.QSize(); });
    UI_DEBUG_CALCULATION(showingTutorial, [&]() { return TutorialText.QHasValue(); });
    UI_DEBUG_CALCULATION(hasNotifications, [&]() { return numNotifications() > 0; });
    UI_DEBUG_CALCULATION(showingQuestVignette, [&]() {
        return hasNotifications() && nsHUDNotifications::IsQuestNotification(NotificationsA[0].MessageType);
    });
    UI_DEBUG_CALCULATION(showingObjectiveVignette, [&]() {
        return hasNotifications() && nsHUDNotifications::IsObjectiveNotification(NotificationsA[0].MessageType);
    });
    UI_DEBUG_CALCULATION(showingLocationVignette, [&]() {
        return hasNotifications() && nsHUDNotifications::IsLocationDiscoveredNotification(NotificationsA[0].MessageType);
    });

    UI_DEBUG_CALCULATION(tutorialBlockingQuestNotification, [&]() { return showingTutorial() && showingQuestVignette(); });
    UI_DEBUG_CALCULATION(canShowNotification, [&]() {
        return hasNotifications() && !postDisplayCooldown() && isValidQuestUpdateMode() && !tutorialBlockingQuestNotification();
    });

    if (canShowNotification())
        UpdateNotificationVignette();

    UpdateExperienceMeter();

    ShowingExperience.SetValueIfDifferent(IsShowingXP());

    UI_DEBUG_CALCULATION(ticklevelUpReminder, [&]() {
        return !IsShowingXP() && NotificationsA.QEmpty() && !showingTutorial() && !hasHUDMessages() && isValidMessageMode();
    });
    if (ticklevelUpReminder())
        nsLevelUpMenu::TickLevelUpReminder();

    SendDebugLogEvent();
}

void HUDNotificationsModel::UpdateNotificationVignette() {
    BSFixedString curMessageType((&NotificationsA.GetFirst())->MessageType);
    nsHUDTypes::NotificationInfo *sub = &NotificationsA.GetFirst();
    bool waitTimeComplete;
    if (sub->WaitTime.QIsActiveAndCountdownComplete())
        waitTimeComplete = true;
    else
        waitTimeComplete = false;
    if (nsHUDNotifications::IsObjectiveNotification(curMessageType)) {
        if (waitTimeComplete)
            UpdateObjectivesVignette();
    } else if (nsHUDNotifications::IsQuestNotification(curMessageType)) {
        if (waitTimeComplete)
            UpdateQuestVignette();
    } else if (nsHUDNotifications::IsLocationDiscoveredNotification(curMessageType)) {
        if (waitTimeComplete)
            UpdateLocationVignette();
    }
}

void HUDNotificationsModel::UpdateQuestVignette() {
    BSFixedString kFixedString(NotificationsA[0].MessageType);
    if (kFixedString == HUDCRC32::HDT_QUEST_ADDED)
        UpdateQuestVignette_QuestAdded();
    else if (kFixedString == HUDCRC32::HDT_QUEST_COMPLETED)
        UpdateQuestVignette_QuestCompleted();
    else if (kFixedString == HUDCRC32::HDT_QUEST_FAILED)
        UpdateQuestVignette_QuestFailed();
}

bool HUDNotificationsModel::CanDisplayXPChange(const ExperienceModelData &arData) const {
    return !arData.ChangeData.SyncedXP || (CurrentSyncedXP.QHasValue() && CurrentSyncedXP.QValue() == arData.ChangeData);
}
