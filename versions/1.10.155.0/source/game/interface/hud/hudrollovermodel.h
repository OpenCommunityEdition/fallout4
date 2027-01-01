#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstvalueevent.h"
#include "bsdevices/bsinputevent.h"
#include "bsmenu/uidebug.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudquickcontainerdatamodel.h"
#include "game/interface/menus/multiactivatemenu.h"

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

class HUDRolloverModel : public nsUIDebug::UIDebugLogger_NoOp, public BSTEventSink<TESCommandModeEnterEvent>, public BSTEventSink<TESCommandModeExitEvent>, public BSInputEventUser {
public:
    HUDRolloverModel();
    virtual ~HUDRolloverModel();
    void UpdateHUDModel();
    void ProcessInputEventQueue(const InputEvent * apQueueHead);
private:
    void DoUpdateActivatePrompt();
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    bool TryToHandleButtonEvent(const ButtonEvent * apEvent, const BSFixedString & arTestName, MultiActivateManager::BUTTON_INDEX aeButtonIndex);
    virtual BSEventNotifyControl ProcessEvent(const TESCommandModeExitEvent &, BSTEventSource<TESCommandModeExitEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESCommandModeEnterEvent &, BSTEventSource<TESCommandModeEnterEvent> *);
    HUDQuickContainerDataModel QuickContainerModel;  // 0x20
    BSTValueEventSink<PickRefStateChangedEvent> ActivatePromptUpdateQueued;  // 0x2a8
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerState;  // 0x2c0
    BSTValueEventSink<HUDReinitializedEvent> InitHUDValuesQueued;  // 0x398
    BSTValueEventSink<ViewCasterUpdateEvent> ViewCasterUpdate;  // 0x3b0
    BSTValueEventSink<AutoLoadDoorRolloverEvent> AutoLoadDoorRollover;  // 0x408
    BSTValueEventSink<PlayerCommandTypeEvent> PlayerCurrentCommandType;  // 0x438
    BSTValueEventSink<MultiActivateUseRolloverEvent> MultiActivateUseRollover;  // 0x458
    BSTValueEventSink<CompanionMenuEnabled> CompanionMenuEnabledEvent;  // 0x478
    BSTValueEventSink<InventoryUpdateEvent> InventoryUpdate;  // 0x490
    BSTValueEventSink<QuickContainerStateRequiresUpdate> QuickContainerNeedsUpdate;  // 0x4b0
    BSTValueEventSink<RolloverSuppressedEvent> RolloverSuppressed;  // 0x4c8
    BSTValueEventSink<IsPipboyActiveEvent> IsPipboyActive;  // 0x4e0
    BSTValueEventSource<HUDCommmandModeEvent> InHUDCommandMode;  // 0x4f8
    BSTValueEventSource<HUDRolloverStateEvent> CurrentRolloverState;  // 0x510
    BSTValueEventSource<PlayerCrosshairModeEvent> CurrentCrosshairMode;  // 0x550
    BSTValueEventSource<HUDRolloverIsCrime> RolloverIsCrime;  // 0x568
    BSTValueEventSource<PlayerActivatePickRefEvent> ActivatePickRef;  // 0x580
    BSTOptional<BSFixedString> ButtonPressRegistered;  // 0x598
};
