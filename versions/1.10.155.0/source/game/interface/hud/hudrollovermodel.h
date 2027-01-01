#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstvalueevent.h"
#include "bsdevices/bsinputevent.h"
#include "bsmenu/uidebug.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudquickcontainerdatamodel.h"
#include "game/interface/menus/multiactivatemenu.h"
#ifdef BETAVERSION
class HUDPickRefOverlay;
#endif

class BSFixedString;
class ButtonEvent;
class CompanionMenuEnabled;
class HUDRolloverStateEvent;
class InputEvent;
class InventoryUpdateEvent;
class IsPipboyActiveEvent;
class MultiActivateUseRolloverEvent;
class PlayerActivatePickRefEvent;
class PlayerCommandTypeEvent;
class PlayerCrosshairModeEvent;
class QuickContainerStateEvent;
class QuickContainerStateRequiresUpdate;
class RolloverSuppressedEvent;
class ViewCasterUpdateEvent;
struct AutoLoadDoorRolloverEvent;
struct HUDCommmandModeEvent;
struct HUDReinitializedEvent;
struct HUDRolloverIsCrime;
struct PickRefStateChangedEvent;
struct TESCommandModeEnterEvent;
struct TESCommandModeExitEvent;
template <class T> class BSTEventSource;

#ifdef BETAVERSION
class HUDRolloverModel : public nsUIDebug::UIDebugLoggerT<nsUIDebug::OverlayEventT<HUDPickRefOverlay> >, public BSTEventSink<TESCommandModeEnterEvent>,
#else
class HUDRolloverModel : public nsUIDebug::UIDebugLogger_NoOp, public BSTEventSink<TESCommandModeEnterEvent>,
#endif
        public BSTEventSink<TESCommandModeExitEvent>, public BSInputEventUser {
public:
    HUDRolloverModel();
    virtual ~HUDRolloverModel();
    void UpdateHUDModel();
    void ProcessInputEventQueue(const InputEvent *apQueueHead);
private:
    void DoUpdateActivatePrompt();
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
    virtual void HandleEvent(const ButtonEvent *apEvent);
    bool TryToHandleButtonEvent(const ButtonEvent *apEvent, const BSFixedString &arTestName,
                                MultiActivateManager::BUTTON_INDEX aeButtonIndex);
    virtual BSEventNotifyControl ProcessEvent(const TESCommandModeExitEvent &, BSTEventSource<TESCommandModeExitEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESCommandModeEnterEvent &, BSTEventSource<TESCommandModeEnterEvent> *);
    HUDQuickContainerDataModel QuickContainerModel;
    BSTValueEventSink<PickRefStateChangedEvent> ActivatePromptUpdateQueued;
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerState;
    BSTValueEventSink<HUDReinitializedEvent> InitHUDValuesQueued;
    BSTValueEventSink<ViewCasterUpdateEvent> ViewCasterUpdate;
    BSTValueEventSink<AutoLoadDoorRolloverEvent> AutoLoadDoorRollover;
    BSTValueEventSink<PlayerCommandTypeEvent> PlayerCurrentCommandType;
    BSTValueEventSink<MultiActivateUseRolloverEvent> MultiActivateUseRollover;
    BSTValueEventSink<CompanionMenuEnabled> CompanionMenuEnabledEvent;
    BSTValueEventSink<InventoryUpdateEvent> InventoryUpdate;
    BSTValueEventSink<QuickContainerStateRequiresUpdate> QuickContainerNeedsUpdate;
    BSTValueEventSink<RolloverSuppressedEvent> RolloverSuppressed;
    BSTValueEventSink<IsPipboyActiveEvent> IsPipboyActive;
    BSTValueEventSource<HUDCommmandModeEvent> InHUDCommandMode;
    BSTValueEventSource<HUDRolloverStateEvent> CurrentRolloverState;
    BSTValueEventSource<PlayerCrosshairModeEvent> CurrentCrosshairMode;
    BSTValueEventSource<HUDRolloverIsCrime> RolloverIsCrime;
    BSTValueEventSource<PlayerActivatePickRefEvent> ActivatePickRef;
    BSTOptional<BSFixedString> ButtonPressRegistered;
};
