#include <string.h>
#include "bscore/bstimer.h"
#include "bscore/memorycontexttracker.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/controlmap.h"
#include "bsdevices/usereventdefines.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/ai/viewcaster.h"
#include "game/debug/overlay/hudmenuoverlay.h"
#include "game/dialogue/dialogueitem.h"
#include "game/dialogue/menutopic.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudrollovermodel.h"
#include "game/interface/menus/favoritesmenu.h"
#include "game/interface/menus/hudtypes.h"
#include "game/interface/menus/multiactivatemenu.h"
#include "game/interface/pipboymanager.h"
#include "shared/ai/actorvalue.h"
#include "shared/extradata/extradatalist.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesflora.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern BGSDefaultObject ActivationBlockedKeywordObject;
extern SettingT<GameSettingCollection> sDisarm;
extern SettingT<GameSettingCollection> sHUDDrink;
extern SettingT<GameSettingCollection> sPickpocket;
namespace ActorUtils { bool IsInRoboticsExpertCommandMode(const Actor &arActor); }
namespace ActorUtils { bool PlayerCanCommandHealTarget(const Actor &arTarget); }
namespace BuildABot { BSPointerHandle<TESObjectREFR> QBuildRobot(); }
namespace BuildABot { bool QEnabled(); }
namespace PowerArmor { bool QActorInPowerArmor(const Actor &arActor); }
namespace SendHUDMessage { void OnPlayerSetWeaponState(); }
namespace TESObjectREFR_Events { void RegisterForCommandModeEnter(BSTEventSink<TESCommandModeEnterEvent> *apSink); }
namespace TESObjectREFR_Events { void RegisterForCommandModeExit(BSTEventSink<TESCommandModeExitEvent> *apSink); }
namespace TESObjectREFR_Events { void UnregisterForCommandModeEnter(BSTEventSink<TESCommandModeEnterEvent> *apSink); }
namespace TESObjectREFR_Events { void UnregisterForCommandModeExit(BSTEventSink<TESCommandModeExitEvent> *apSink); }
namespace UIUtils { const char *GetHUDTextForCommandOnTarget(COMMAND_TYPE aeCommand, TESObjectREFR *apTarget); }
Actor *GetAsActor(TESForm *apForm);
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;

HUDRolloverModel::HUDRolloverModel() {
    TESObjectREFR_Events::RegisterForCommandModeEnter(this);
    TESObjectREFR_Events::RegisterForCommandModeExit(this);
}

HUDRolloverModel::~HUDRolloverModel() {
    if (ControlMap::QInitialized() && CurrentRolloverState.QHasValue()) {
        UserEvents::INPUT_CONTEXT_ID inputContext = CurrentRolloverState.QValue().InputContextOverride;
        if (inputContext != UserEvents::ICI_NONE)
            ControlMap::QInstance().PopInputContext(inputContext);
    }
    TESObjectREFR_Events::UnregisterForCommandModeExit(this);
    TESObjectREFR_Events::UnregisterForCommandModeEnter(this);
}

BSEventNotifyControl HUDRolloverModel::ProcessEvent(const TESCommandModeEnterEvent &, BSTEventSource<TESCommandModeEnterEvent> *) {
    InHUDCommandMode.SetValue(true);
    return Continue;
}

BSEventNotifyControl HUDRolloverModel::ProcessEvent(const TESCommandModeExitEvent &, BSTEventSource<TESCommandModeExitEvent> *) {
    InHUDCommandMode.SetValue(false);
    return Continue;
}

void HUDRolloverModel::UpdateHUDModel() {
    const GetEventReceivedAction clearFlag = GetEventReceivedAction::CLEAR_EVENT_RECEIVED_FLAG;
    const bool activatePromptQueued = ActivatePromptUpdateQueued.GetEventReceived(clearFlag);
    const bool autoLoadDoorChanged = AutoLoadDoorRollover.GetEventReceived(clearFlag);
    const bool commandTypeChanged = PlayerCurrentCommandType.GetEventReceived(clearFlag);
    const bool viewCasterChanged = ViewCasterUpdate.GetEventReceived(clearFlag);
    const bool multiActivateChanged = MultiActivateUseRollover.GetEventReceived(clearFlag);
    const bool companionMenuChanged = CompanionMenuEnabledEvent.GetEventReceived(clearFlag);
    const bool initHUDValues = InitHUDValuesQueued.GetEventReceived(clearFlag);
    const bool inventoryChanged = InventoryUpdate.GetEventReceived(clearFlag);
    const bool quickContainerNeedsUpdate = QuickContainerNeedsUpdate.GetEventReceived(clearFlag);
    const bool rolloverSuppressedChanged = RolloverSuppressed.GetEventReceived(clearFlag);
    const bool pipboyActiveChanged = IsPipboyActive.GetEventReceived(clearFlag);

    const bool doUpdateQuickContainer = activatePromptQueued || autoLoadDoorChanged || commandTypeChanged || viewCasterChanged ||
                                        multiActivateChanged || companionMenuChanged || initHUDValues || inventoryChanged ||
                                        quickContainerNeedsUpdate || rolloverSuppressedChanged || pipboyActiveChanged;

    if (doUpdateQuickContainer)
        QuickContainerModel.UpdateHUDModel();

    const bool quickContainerChanged = QuickContainerState.GetEventReceived(clearFlag);
    if (doUpdateQuickContainer || quickContainerChanged)
        DoUpdateActivatePrompt();

    if (initHUDValues) {
        SendHUDMessage::OnPlayerSetWeaponState();
        BSTGlobalEvent::Notify(PipboyLightEvent(pPlayer->IsPipboyLightOn()));
    }
}

BSString GetActivateText(TESObjectREFR &arPickRef) {
    BSString activateText;
    arPickRef.GetActivateText(activateText);
    return activateText;
}

float EntryPoint_FilterActivation(BGSObjectInstance &arPickRefInstance) {
    float entryPointResult = 0.0f;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::FILTER_ACTIVATION, pPlayer, &arPickRefInstance, &entryPointResult);
    return entryPointResult;
}

BSString EntryPoint_GetPerkActivateText(BGSObjectInstance &arPickRefInstance) {
    BSString perkActivateText;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::SET_ACTIVATE_LABEL, pPlayer, &arPickRefInstance, &perkActivateText);
    return perkActivateText;
}

void HUDRolloverModel::DoUpdateActivatePrompt() {
    AutoMemContext tempMemContext34(MC_UI_SYSTEM, true, __FILE__, __LINE__);

    // What the player looks at
    UI_DEBUG_CALCULATION(viewCasterEvent, [&]() { return ViewCasterUpdate.CopyEventData(); });
    UI_DEBUG_CALCULATION(copyrolloverSuppressed, [&]() { return RolloverSuppressed.CopyEventData(); });
    UI_DEBUG_CALCULATION(rolloverSuppressed, [&]() { return copyrolloverSuppressed().QHasValue() && copyrolloverSuppressed().QValue(); });
    UI_DEBUG_CALCULATION(pipboyActive, [&]() { return PipboyManager::QInitialized() && PipboyManager::QInstance().QPipboyActive(); });

    UI_DEBUG_CALCULATION(currentVCData, [&]() { return viewCasterEvent().QValue().QCurrentVCData(); });
    UI_DEBUG_CALCULATION(hplayerActivatePickRef, [&]() { return currentVCData().hActivatePickRef; });
    UI_DEBUG_CALCULATION(htelekinesisPickRef, [&]() { return currentVCData().hTelekinesisPickRef; });
    UI_DEBUG_CALCULATION(hdialoguePickRef, [&]() { return currentVCData().hDialoguePickRef; });
    UI_DEBUG_CALCULATION(buildABotEnabled, [&]() { return BuildABot::QEnabled(); });
    UI_DEBUG_CALCULATION(hbuildABotPickRef, [&]() { return BuildABot::QBuildRobot(); });

    UI_DEBUG_CALCULATION(spplayerActivatePickRef, [&]() { return TESObjectREFRPtr(hplayerActivatePickRef()); });
    UI_DEBUG_CALCULATION(sptelekinesisPickRef, [&]() { return TESObjectREFRPtr(htelekinesisPickRef()); });
    UI_DEBUG_CALCULATION(spdialoguePickRef, [&]() { return TESObjectREFRPtr(hdialoguePickRef()); });
    UI_DEBUG_CALCULATION(spbuildABotPickRef, [&]() { return TESObjectREFRPtr(hbuildABotPickRef()); });

    UI_DEBUG_CALCULATION(hasPlayerActivatePickRef, [&]() { return viewCasterEvent().QHasValue() && spplayerActivatePickRef() != nullptr; });
    UI_DEBUG_CALCULATION(hasTelekinesisPickRef, [&]() { return viewCasterEvent().QHasValue() && sptelekinesisPickRef() != nullptr; });
    UI_DEBUG_CALCULATION(hasDialoguePickRef, [&]() { return viewCasterEvent().QHasValue() && spdialoguePickRef() != nullptr; });
    UI_DEBUG_CALCULATION(hasBuildABotPickRef, [&]() { return spbuildABotPickRef() != nullptr; });

    auto getNextPickRef = [&]() -> BSPointerHandle<TESObjectREFR> {
        BSPointerHandle<TESObjectREFR> hnextPickRef(BSUntypedPointerHandle<>::hNull);
        if (hasPlayerActivatePickRef())
            hnextPickRef = hplayerActivatePickRef();
        else if (hasTelekinesisPickRef())
            hnextPickRef = htelekinesisPickRef();
        else if (hasDialoguePickRef())
            hnextPickRef = hdialoguePickRef();
        return hnextPickRef;
    };

    UI_DEBUG_CALCULATION(activatePickRefHandle, [&]() { return getNextPickRef(); });
    UI_DEBUG_CALCULATION(spPickRef, [&]() { return TESObjectREFRPtr(activatePickRefHandle()); });
    UI_DEBUG_CALCULATION(pickRefInstance, [&]() { return BGSObjectInstance(spPickRef(), nullptr); });

    UI_DEBUG_CALCULATION(playerDoingTelekinesis, [&]() { return pPlayer->GetActorValue(ActorValue::QTELEKINESIS()) > 0.0f; });
    UI_DEBUG_CALCULATION(telekinesisUsed, [&]() {
        return hasTelekinesisPickRef() && activatePickRefHandle() == htelekinesisPickRef() && playerDoingTelekinesis();
    });
    UI_DEBUG_CALCULATION(dialogueRefUsed, [&]() { return hasDialoguePickRef() && activatePickRefHandle() == hdialoguePickRef(); });
    UI_DEBUG_CALCULATION(buildabotRefUsed, [&]() {
        return buildABotEnabled() && hasBuildABotPickRef() && activatePickRefHandle() == hbuildABotPickRef();
    });
    UI_DEBUG_CALCULATION(activateLabelOnly, [&]() { return telekinesisUsed() || dialogueRefUsed(); });

    UI_DEBUG_CALCULATION(pickRefActor, [&]() { return GetAsActor(spPickRef()); });
    UI_DEBUG_CALCULATION(pickRefIsActor, [&]() { return pickRefActor() != nullptr; });

    UI_DEBUG_CALCULATION(playerInIronSights, [&]() { return pPlayer->GetInIronSights(); });
    UI_DEBUG_CALCULATION(pickRefActorInCombatWithPlayer, [&]() { return pickRefIsActor() && pickRefActor()->IsInCombatWithActor(pPlayer); });
    UI_DEBUG_CALCULATION(playerIsOnMount, [&]() { return pPlayer->IsOnMount(); });
    UI_DEBUG_CALCULATION(playerIsGrabbing, [&]() { return pPlayer->QGrabType() == PlayerCharacter::GRAB_NORMAL; });
    UI_DEBUG_CALCULATION(playerInPowerArmor, [&]() { return PowerArmor::QActorInPowerArmor(*pPlayer); });
    UI_DEBUG_CALCULATION(pickRefIsWater, [&]() { return spPickRef()->IsWater(); });
    UI_DEBUG_CALCULATION(activationEventEnabled, [&]() {
        return BSInputEnableManager::QInstance().OtherEventEnabled(OtherInputEvents::OEF_ACTIVATION);
    });

    UI_DEBUG_CALCULATION(pickRefIsMount, [&]() { return pickRefActor()->IsMount(); });
    UI_DEBUG_CALCULATION(pickRefIsNPCNoActivation, [&]() { return pickRefActor()->GetNPC()->GetNoActivation(); });
    UI_DEBUG_CALCULATION(pickRefActorHasAIProcess, [&]() { return pickRefActor()->GetCurrentAIProcess() != nullptr; });
    UI_DEBUG_CALCULATION(pickRefActorRestrained, [&]() { return pickRefActor()->IsRestrained(); });
    UI_DEBUG_CALCULATION(pickRefActorAlive, [&]() { return pickRefActor()->GetLifeState() == ACTOR_LIFE_STATE_ALIVE; });

    UI_DEBUG_CALCULATION(pickRefIsQuickContainer, [&]() { return QuickContainerState.CopyEventData().QHasValue(); });
    UI_DEBUG_CALCULATION(playerCanActivatePickRefAtDistance, [&]() { return pPlayer->CanActivateAtADistance(spPickRef()); });

    UI_DEBUG_CALCULATION(pactorDoingPlayerCommand, [&]() { return pPlayer->GetActorDoingPlayerCommand(); });
    UI_DEBUG_CALCULATION(pickRefIsActorDoingPlayerCommand, [&]() { return pickRefIsActor() && pickRefActor() == pactorDoingPlayerCommand(); });

    UI_DEBUG_CALCULATION(targetActorCanDoFavor, [&]() { return pickRefIsActor() && pickRefActor()->GetCanDoFavor(false); });
    UI_DEBUG_CALCULATION(commandedActorIsEssentialDown, [&]() { return pactorDoingPlayerCommand()->IsEssentialDown(); });
    UI_DEBUG_CALCULATION(commandedActorCanEssentialDownSpeak, [&]() { return pactorDoingPlayerCommand()->CanEssentialDownSpeak(); });
    UI_DEBUG_CALCULATION(hasActorDoingPlayerCommand, [&]() {
        return pactorDoingPlayerCommand() != nullptr && (!commandedActorIsEssentialDown() || commandedActorCanEssentialDownSpeak());
    });
    UI_DEBUG_CALCULATION(commandedActorDisplayName, [&]() { return pactorDoingPlayerCommand()->GetDisplayFullName(); });
    UI_DEBUG_CALCULATION(showDrinkText, [&]() { return pickRefIsWater() && !hasActorDoingPlayerCommand(); });

    UI_DEBUG_CALCULATION(playerShouldActivate, [&]() {
        return viewCasterEvent().QHasValue() && viewCasterEvent().QValue().QPlayerShouldActivate();
    });
    UI_DEBUG_CALCULATION(pickRefDestroyed, [&]() { return spPickRef()->GetDestroyed(); });
    UI_DEBUG_CALCULATION(pkeyword, [&]() { return ActivationBlockedKeywordObject.QFormT<BGSKeyword>(); });
    UI_DEBUG_CALCULATION(keywordCheck, [&]() {
        return pkeyword() != nullptr && spPickRef()->HasKeyword(pkeyword(), spPickRef()->GetInstanceData());
    });
    UI_DEBUG_CALCULATION(pickRefBlocksActivateText, [&]() {
        return spPickRef()->QExtra().GetExtraFlag(EXTRA_FLAG_BLOCK_ACTIVATE_TEXT) || keywordCheck();
    });

    UI_DEBUG_CALCULATION(pickRefActorIsEssentialDown, [&]() { return pickRefIsActor() && pickRefActor()->IsEssentialDown(); });
    UI_DEBUG_CALCULATION(pickRefActorInBleedout, [&]() { return pickRefIsActor() && pickRefActor()->IsInBleedout(); });
    UI_DEBUG_CALCULATION(pickRefActorIsTeammate, [&]() { return pickRefIsActor() && pickRefActor()->IsPlayerTeammate(); });
    UI_DEBUG_CALCULATION(pickRefActorCanEssentialDownSpeak, [&]() { return pickRefIsActor() && pickRefActor()->CanEssentialDownSpeak(); });
    UI_DEBUG_CALCULATION(targetActorNeedsStimpak, [&]() { return pickRefIsActor() && ActorUtils::PlayerCanCommandHealTarget(*pickRefActor()); });

    UI_DEBUG_CALCULATION(entryPointFilterResult, [&]() { return EntryPoint_FilterActivation(pickRefInstance()); });
    UI_DEBUG_CALCULATION(passedEntryPointFilter, [&]() { return entryPointFilterResult() == 0.0f; });

    UI_DEBUG_CALCULATION(testPerkActivateEntryPoint, [&]() { return true; });
    UI_DEBUG_CALCULATION(perkActivateText, [&]() { return EntryPoint_GetPerkActivateText(pickRefInstance()); });
    UI_DEBUG_CALCULATION(usePerkActivateText, [&]() { return testPerkActivateEntryPoint() && !perkActivateText().IsEmpty(); });

    UI_DEBUG_CALCULATION(activateText, [&]() { return GetActivateText(*spPickRef()); });
    UI_DEBUG_CALCULATION(hasActivateText, [&]() { return !activateText().IsEmpty(); });

    // Commands for a companion
    UI_DEBUG_CALCULATION(inRoboticsExpertCommandMode, [&]() {
        return pickRefIsActorDoingPlayerCommand() && ActorUtils::IsInRoboticsExpertCommandMode(*pickRefActor());
    });
    UI_DEBUG_CALCULATION(useCommandText, [&]() {
        return targetActorCanDoFavor() || (playerShouldActivate() ? targetActorNeedsStimpak() || inRoboticsExpertCommandMode() : hasActorDoingPlayerCommand());
    });
    UI_DEBUG_CALCULATION(currentCommandType, [&]() { return PlayerCurrentCommandType.CopyEventData().QValue(); });
    UI_DEBUG_CALCULATION(commandModeText, [&]() { return UIUtils::GetHUDTextForCommandOnTarget(currentCommandType(), spPickRef()); });
    UI_DEBUG_CALCULATION(isValidCommandType, [&]() { return currentCommandType() != COMMAND_NONE && currentCommandType() != COMMAND_COUNT; });

    auto getStartingConversation = [&]() -> bool {
        if (pickRefIsActor()) {
            AIProcess *pprocess = pickRefActor()->GetCurrentAIProcess();
            if (pprocess) {
                DialogueItem *pdialogueItem = pprocess->GetGreetingInfo();
                if (pdialogueItem) {
                    TESTopicInfo *pdialogueInfo = pdialogueItem->GetInfo();
                    if (pdialogueInfo &&
                        (pdialogueInfo->QStartSceneOnEnd() ||
                         (pdialogueInfo->pParentTopic && pdialogueInfo->pParentTopic->QDialogueSubtype() == DST_FAVOR_TRADE)))
                        return true;
                }
            }
        }
        return false;
    };

    UI_DEBUG_CALCULATION(isStartingConversation, [&]() { return getStartingConversation(); });
    UI_DEBUG_CALCULATION(menuTopicManagerHasDialogueMenuOpen, [&]() { return MenuTopicManager::QInstance().QDialogueMenuOpen(); });
    UI_DEBUG_CALCULATION(suppressCommandText, [&]() {
        return !isValidCommandType() || isStartingConversation() || menuTopicManagerHasDialogueMenuOpen();
    });

    // The multi activate menu
    UI_DEBUG_CALCULATION(targetIsCloseEnoughToPlayerToActivate, [&]() { return pPlayer->CloseEnoughForPlayerToActivate(spPickRef()); });
    UI_DEBUG_CALCULATION(suppressMultiActivate, [&]() {
        return hasActorDoingPlayerCommand() && pickRefIsActorDoingPlayerCommand() && targetIsCloseEnoughToPlayerToActivate();
    });
    UI_DEBUG_CALCULATION(multiActivateEventData, [&]() { return MultiActivateUseRollover.CopyEventData(); });
    UI_DEBUG_CALCULATION(useMultiActivateButtons, [&]() {
        return !playerIsGrabbing() && !suppressMultiActivate() && multiActivateEventData().QHasValue();
    });
    MultiActivateManager::ButtonsDataArray CachedMultiActivateButtons;
    if (useMultiActivateButtons())
        MultiActivateManager::QInstance().CopyOutButtonDataArray(CachedMultiActivateButtons);

    UI_DEBUG_CALCULATION(firstMultiActivateButton, [&]() { return CachedMultiActivateButtons[MultiActivateManager::BTN_A]; });
    UI_DEBUG_CALCULATION(secondMultiActivatebutton, [&]() { return CachedMultiActivateButtons[MultiActivateManager::BTN_B]; });
    UI_DEBUG_CALCULATION(multiActivateMode, [&]() { return multiActivateEventData().QValue(); });
    UI_DEBUG_CALCULATION(userEventActivationEnabled, [&]() {
        return BSInputEnableManager::QInstance().UserEventEnabled(UserEvents::UEF_ACTIVATE | UserEvents::UEF_MENU);
    });
    UI_DEBUG_CALCULATION(nextActivateButtonEnabled, [&]() { return userEventActivationEnabled(); });
    UI_DEBUG_CALCULATION(nextSecondaryButtonEnabled, [&]() {
        return userEventActivationEnabled() && useMultiActivateButtons() && multiActivateMode() == MARM_TWO_BUTTON && secondMultiActivatebutton().IsEnabled;
    });

    UI_DEBUG_CALCULATION(supportsIronSightsActivate, [&]() { return useMultiActivateButtons() && multiActivateMode() == MARM_ONE_BUTTON; });

    UI_DEBUG_CALCULATION(suppressActivatePrompt, [&]() {
        return playerIsGrabbing() || buildabotRefUsed() || useCommandText() || useMultiActivateButtons() ||
               (playerInIronSights() && !supportsIronSightsActivate()) || pickRefActorInCombatWithPlayer() || playerIsOnMount() ||
               (playerInPowerArmor() && pickRefIsWater()) || !activationEventEnabled();
    });

    UI_DEBUG_CALCULATION(canActivatePickRef, [&]() {
        return !pickRefIsActor() || pickRefIsMount() ||
               (!pickRefIsNPCNoActivation() && pickRefActorHasAIProcess() && (pickRefActorRestrained() || pickRefActorAlive())) ||
               playerCanActivatePickRefAtDistance() || (pickRefActorIsEssentialDown() && pickRefActorCanEssentialDownSpeak());
    });

    UI_DEBUG_CALCULATION(useActivateText, [&]() {
        return spPickRef() != nullptr && !suppressActivatePrompt() && canActivatePickRef() && passedEntryPointFilter() &&
               (!pickRefDestroyed() || pickRefIsActor()) && !pickRefBlocksActivateText() && hasActivateText();
    });

    // Doors that load by themselves
    auto getValidatedAutoLoadDoorName = [&]() -> BSTOptional<BGSLocalizedString> {
        BSTOptional<BGSLocalizedString> validatedName;

        // The value could change between the copy and the clearing.
        BSAutoLock<BSSpinLock> autoLock(AutoLoadDoorRollover.QDataLock());
        auto dataCopy = AutoLoadDoorRollover.CopyEventData();
        if (dataCopy.QHasValue()) {
            UI_DEBUG_CALCULATION(autoDoorHandle, [&]() { return dataCopy.QValue().hAutoLoadDoor; });
            TESObjectREFRPtr spdoor(autoDoorHandle());
            if (spdoor && spdoor->Get3D())
                validatedName.SetValue(dataCopy.QValue().DoorRolloverText);
            else
                AutoLoadDoorRollover.ClearEventData();
        }
        return validatedName;
    };

    UI_DEBUG_CALCULATION(autoLoadDoorText, [&]() { return getValidatedAutoLoadDoorName(); });
    UI_DEBUG_CALCULATION(useAutoLoadDoorText, [&]() { return autoLoadDoorText().QHasValue(); });

    UI_DEBUG_CALCULATION(companionMenuEvent, [&]() { return CompanionMenuEnabledEvent.CopyEventData(); });
    UI_DEBUG_CALCULATION(showingCompanionMenu, [&]() { return companionMenuEvent().QHasValue() && companionMenuEvent().QValue(); });

    UI_DEBUG_CALCULATION(showRollover, [&]() {
        return !pipboyActive() && !rolloverSuppressed() && !pickRefIsQuickContainer() && !showingCompanionMenu() && !dialogueRefUsed() &&
               (useMultiActivateButtons() || (useCommandText() && !suppressCommandText()) || useActivateText() || useAutoLoadDoorText());
    });

    // The texts are "noun\nverb".
    UI_DEBUG_CALCULATION(firstMultiString, [&]() { return firstMultiActivateButton().TextStr; });
    UI_DEBUG_CALCULATION(firstMultiStringHasToken, [&]() { return BSStrrchr(firstMultiString(), '\n') != static_cast<size_t>(-1); });

    auto getActivateButtonText = [&]() -> const char * {
        const char *preturn = nullptr;
        if (showDrinkText())
            preturn = sHUDDrink.String();
        else if (activateLabelOnly())
            preturn = spPickRef()->GetDisplayFullName();
        else if (usePerkActivateText())
            preturn = perkActivateText();
        else if (hasActivateText())
            preturn = activateText();
        return preturn;
    };

    enum RolloverNounState {
        None,
        UseFirstMultiString,
        UseFullDispalyName,
        UseCommandedActorDisplayName,
        UseActivateText,
        UseLoadDoorText,
    };

    auto getRolloverNounState = [&]() -> RolloverNounState {
        RolloverNounState returnState = None;
        if (useMultiActivateButtons()) {
            if (firstMultiStringHasToken())
                returnState = UseFirstMultiString;
            else if (spPickRef())
                returnState = UseFullDispalyName;
        } else if (useCommandText()) {
            if (currentCommandType() != COMMAND_HEAL) {
                if (pactorDoingPlayerCommand())
                    returnState = UseCommandedActorDisplayName;
                else if (spPickRef())
                    returnState = UseFullDispalyName;
            }
        } else if (useActivateText()) {
            returnState = UseActivateText;
        } else if (useAutoLoadDoorText()) {
            returnState = UseLoadDoorText;
        }
        return returnState;
    };
    UI_DEBUG_CALCULATION(nextRolloverNounState, [&]() { return getRolloverNounState(); });

    auto getRolloverNoun = [&]() -> BSString {
        BSString rolloverNoun;
        switch (nextRolloverNounState()) {
        case UseFirstMultiString: {
            char ptemp[512];
            char *pstrtokRemainder = nullptr;
            strcpy_s(ptemp, firstMultiActivateButton().TextStr);
            rolloverNoun << strtok_s(ptemp, "\n", &pstrtokRemainder);
            break;
        }
        case UseFullDispalyName:
            rolloverNoun << spPickRef()->GetDisplayFullName();
            break;
        case UseCommandedActorDisplayName:
            rolloverNoun << commandedActorDisplayName();
            break;
        case UseActivateText: {
            char ptemp[512];
            char *pstrtokRemainder = nullptr;
            strcpy_s(ptemp, getActivateButtonText());
            rolloverNoun << strtok_s(ptemp, "\n", &pstrtokRemainder);
            break;
        }
        case UseLoadDoorText:
            rolloverNoun << autoLoadDoorText().QValue().QString();
            break;
        }
        return rolloverNoun;
    };
    UI_DEBUG_CALCULATION(nextRolloverNoun, [&]() { return getRolloverNoun(); });

    auto getRolloverVerb = [&]() -> BSString {
        BSString rolloverVerb;
        if (useMultiActivateButtons()) {
            if (firstMultiStringHasToken()) {
                char ptemp[512];
                char *pstrtokRemainder = nullptr;
                strcpy_s(ptemp, firstMultiActivateButton().TextStr);
                strtok_s(ptemp, "\n", &pstrtokRemainder);
                rolloverVerb << pstrtokRemainder;
            } else {
                rolloverVerb << firstMultiString();
            }
        } else if (useCommandText()) {
            if (spPickRef() && !pickRefIsActorDoingPlayerCommand() && currentCommandType() != COMMAND_CALL && currentCommandType() != COMMAND_MOVE)
                rolloverVerb.SPrintF("%s %s", commandModeText(), spPickRef()->GetDisplayFullName());
            else
                rolloverVerb << commandModeText();
        } else if (useActivateText()) {
            char ptemp[512];
            char *pstrtokRemainder = nullptr;
            strcpy_s(ptemp, getActivateButtonText());
            strtok_s(ptemp, "\n", &pstrtokRemainder);
            rolloverVerb << pstrtokRemainder;
        }
        return rolloverVerb;
    };
    UI_DEBUG_CALCULATION(nextRolloverVerb, [&]() { return getRolloverVerb(); });

    auto getRolloverVerbSecondary = [&]() -> BSString {
        BSString rolloverVerbSecondary;
        if (useMultiActivateButtons() && multiActivateMode() == MARM_TWO_BUTTON)
            rolloverVerbSecondary << secondMultiActivatebutton().TextStr;
        return rolloverVerbSecondary;
    };
    UI_DEBUG_CALCULATION(nextRolloverVerbSecondary, [&]() { return getRolloverVerbSecondary(); });

    // The icons
    UI_DEBUG_CALCULATION(objectReference, [&]() { return spPickRef()->GetObjectReference(); });
    UI_DEBUG_CALCULATION(objectRefFormType, [&]() { return objectReference()->GetFormType(); });
    UI_DEBUG_CALCULATION(pickRefIsHolotape, [&]() { return spPickRef() != nullptr && objectRefFormType() == NOTE_ID; });
    UI_DEBUG_CALCULATION(nextHolotape, [&]() { return pickRefIsHolotape() && !useCommandText(); });

    UI_DEBUG_CALCULATION(legendary, [&]() { return spPickRef() != nullptr && spPickRef()->QExtra().GetLegendaryMod() != nullptr; });
    UI_DEBUG_CALCULATION(nextLegendary, [&]() { return legendary() && nextRolloverNounState() != UseCommandedActorDisplayName; });

    // Flora is tagged for what it gives.
    UI_DEBUG_CALCULATION(isFlora, [&]() { return objectRefFormType() == FLOR_ID; });
    UI_DEBUG_CALCULATION(pFlora, [&]() { return GetFormAsTypeChecked<TESFlora>(objectReference()); });
    UI_DEBUG_CALCULATION(componentSearchItem, [&]() { return isFlora() ? pFlora()->GetProduceItem() : objectReference(); });

    UI_DEBUG_CALCULATION(taggedForSearch, [&]() {
        return spPickRef() != nullptr && FavoritesManager::QInstance().DoesItemProvideComponentForFavoritedItem(componentSearchItem());
    });

    UI_DEBUG_CALCULATION(isDisarmingProjectile, [&]() { return spPickRef()->IsProjectile() && nextRolloverVerb() == sDisarm.String(); });
    UI_DEBUG_CALCULATION(isPickpocket, [&]() { return nextRolloverVerb() == sPickpocket.String(); });
    UI_DEBUG_CALCULATION(isCrime, [&]() {
        return isPickpocket() || (spPickRef() != nullptr && !isDisarmingProjectile() && spPickRef()->IsCrimeToActivate());
    });
    UI_DEBUG_CALCULATION(currentSecondaryState, [&]() {
        return CurrentRolloverState.QHasValue() && !CurrentRolloverState.QValue().ActivateButtonTextSecondary.QEmpty();
    });

    auto getNextSpecialInputMode = [&]() -> UserEvents::INPUT_CONTEXT_ID {
        UserEvents::INPUT_CONTEXT_ID nextMode = UserEvents::ICI_NONE;
        if (useMultiActivateButtons()) {
            switch (multiActivateMode()) {
            case MARM_ONE_BUTTON:
                nextMode = UserEvents::ICI_SPECIALACTIVATEROLLOVER;
                break;
            case MARM_TWO_BUTTON:
                nextMode = UserEvents::ICI_TWOBUTTONROLLOVER;
                break;
            }
        }
        return nextMode;
    };

    UI_DEBUG_CALCULATION(nextInputContextOverride, [&]() { return getNextSpecialInputMode(); });
    UI_DEBUG_CALCULATION(currentInputContextOverride, [&]() {
        return CurrentRolloverState.QHasValue() ? CurrentRolloverState.QValue().InputContextOverride : UserEvents::ICI_NONE;
    });

    if (showRollover()) {
        ShowRolloverParameters nextParams;
        nextParams.RolloverNoun << nextRolloverNoun();
        nextParams.ActivateButtonText << nextRolloverVerb();
        nextParams.ActivateButtonTextSecondary << nextRolloverVerbSecondary();
        nextParams.ActivateButtonEnabled = nextActivateButtonEnabled();
        nextParams.SecondaryButtonEnabled = nextSecondaryButtonEnabled();
        nextParams.Holotape = nextHolotape();
        nextParams.Legendary = nextLegendary();
        nextParams.TaggedForSearch = taggedForSearch();
        nextParams.InputContextOverride = nextInputContextOverride();

        UI_DEBUG_CALCULATION(inputContextChanged, [&]() { return currentInputContextOverride() != nextInputContextOverride(); });

        if (inputContextChanged()) {
            if (currentInputContextOverride() != UserEvents::ICI_NONE)
                ControlMap::QInstance().PopInputContext(currentInputContextOverride());

            if (nextInputContextOverride() != UserEvents::ICI_NONE)
                ControlMap::QInstance().PushInputContext(nextInputContextOverride());
        }

        CurrentRolloverState.SetValueIfDifferent(nextParams);
        RolloverIsCrime.SetValueIfDifferent(isCrime());
        const bool pickRefChanged = ActivatePickRef.SetValueIfDifferent(activatePickRefHandle());

        if (inputContextChanged() || pickRefChanged)
            ButtonPressRegistered.ClearValue();
    } else {
        if (currentInputContextOverride() != UserEvents::ICI_NONE)
            ControlMap::QInstance().PopInputContext(currentInputContextOverride());

        ButtonPressRegistered.ClearValue();
        CurrentRolloverState.ClearValueIfHasValue();
        RolloverIsCrime.ClearValueIfHasValue();
        ActivatePickRef.ClearValueIfHasValue();
    }

    auto getCrosshairMode = [&]() -> CrosshairMode {
        CrosshairMode enewMode;
        if (pickRefIsQuickContainer()) {
            enewMode = CrosshairMode::ACTIVATE;
        } else if (showRollover()) {
            if (useCommandText() && hasActorDoingPlayerCommand() && (!playerShouldActivate() || !inRoboticsExpertCommandMode()))
                enewMode = CrosshairMode::COMMAND;
            else
                enewMode = CrosshairMode::ACTIVATE;
        } else {
            BGSObjectInstanceT<TESObjectWEAP> weaponInstance = pPlayer->GetCurrentWeapon();
            WEAPON_STATE weaponState = pPlayer->GetWeaponState();
            if (weaponState < WEAPON_WANT_TO_DRAW || weaponState > WEAPON_DRAWN)
                enewMode = CrosshairMode::HOLSTERED;
            else if (!weaponInstance.QObject())
                enewMode = CrosshairMode::HAND_TO_HAND;
            else if (weaponInstance.QObject()->IsMeleeWeapon())
                enewMode = CrosshairMode::MELEE;
            else if (pPlayer->GetInIronSights())
                enewMode = weaponInstance.QObject()->HasScope(weaponInstance.QInstanceData()) ? CrosshairMode::ADS : CrosshairMode::ADS_NO_SCOPE;
            else
                enewMode = CrosshairMode::GUN;
        }
        return enewMode;
    };
    UI_DEBUG_CALCULATION(nextCrosshairMode, [&]() { return getCrosshairMode(); });
    CurrentCrosshairMode.SetValueIfDifferent(nextCrosshairMode());

    SendDebugLogEvent();
}

void HUDRolloverModel::ProcessInputEventQueue(const InputEvent *apQueueHead) {
    QuickContainerModel.ProcessInputEventQueue(apQueueHead);

    for (const InputEvent *pcurrEvent = apQueueHead; pcurrEvent; pcurrEvent = pcurrEvent->QNext())
        HandleInputEvent(pcurrEvent);
}

bool HUDRolloverModel::ShouldHandleEvent(const InputEvent *apEvent) {
    return CurrentRolloverState.QHasValue() &&
           (apEvent->QUserEvent() == UserEvents::QSpecialActivate() || apEvent->QUserEvent() == UserEvents::QSecondaryActivate());
}

void HUDRolloverModel::HandleEvent(const ButtonEvent *apEvent) {
    const bool handled = TryToHandleButtonEvent(apEvent, UserEvents::QSpecialActivate(), MultiActivateManager::BTN_A);
    if (!handled)
        TryToHandleButtonEvent(apEvent, UserEvents::QSecondaryActivate(), MultiActivateManager::BTN_SECONDARYACTIVATE);
}

bool HUDRolloverModel::TryToHandleButtonEvent(const ButtonEvent *apEvent, const BSFixedString &arTestName,
                                              MultiActivateManager::BUTTON_INDEX aeButtonIndex) {
    const BSFixedString &arEventName = apEvent->QUserEvent();
    const bool handleEvent = arEventName == arTestName;
    if (handleEvent) {
        if (apEvent->QJustPressed()) {
            ButtonPressRegistered.SetValue(arEventName);
        } else if (apEvent->QReleased(0.0f)) {
            if (ButtonPressRegistered.QHasValue() && ButtonPressRegistered.QValue() == arEventName)
                MultiActivateManager::QInstance().OnButtonRelease(aeButtonIndex);
            ButtonPressRegistered.ClearValue();
        }
    }
    return handleEvent;
}
