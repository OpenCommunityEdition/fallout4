#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/setting.h"
#include "bsmenu/uidebug.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "game/interface/countdowntimer.h"
#ifdef BETAVERSION
#include "bsdevices/usereventdefines.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "game/ai/actordef.h"
#include "game/interface/menus/hudtypes.h"
#include "game/interface/pipboyinventorydata.h"
#include "shared/misc/enums.h"
#include "shared/misc/handletypes.h"
#endif

// The overlays that show what the parts of the HUD do. Only the beta has them.
#ifdef BETAVERSION
class Actor;
class BGSObjectInstance;
class HUDOverlayTextWidget;
class InputEnableLayerDestroyedEvent;
class OtherEventEnabledEvent;
class UserEventEnabledEvent;
struct ContentStackEvent;
struct HUDModeEvent;
struct PlayerActiveEffectData;
struct PlayerAmmoCounts;
struct PlayerRadiationDamageData;
enum EffectIconColor;

namespace nsUIDebug {

struct UIMessageQueueEvent;

struct DebugShowRolloverEvent {
    DebugShowRolloverEvent(const char *apMessage) : pMessage(apMessage) {}

    const char *pMessage;
};

}  // namespace nsUIDebug

class HUDMenuOverlayBase : public BasicOverlay {
public:
    struct InitParams {
        typedef BSStaticStringT<64> DPageSettingName;

        // A width of 0 stands for that of the columns.
        InitParams(const BSFixedString &arName, unsigned int aPosX, unsigned int aPosY, unsigned int aNumColumns, unsigned int aHeight,
                   unsigned int aWidthOverride)
            : NumColumns(aNumColumns),
              TextFieldWidth(aWidthOverride == 0 ? columnWidthSC : (aWidthOverride - aNumColumns * columnBufferSC) / aNumColumns),
              OverlayInfo(arName, BSTPoint2<unsigned int>(aPosX, aPosY),
                          BSTPoint2<unsigned int>(aWidthOverride == 0 ? TextFieldWidth * aNumColumns + (aNumColumns - 1) * columnBufferSC
                                                                      : aWidthOverride, aHeight)),
              WidgetInfo(BSTPoint2<unsigned int>(0, 0), OverlayInfo.Dimensions) {
            PosXSettingName.SPrintF("uX:%s", arName.QString());
            PosYSettingName.SPrintF("uY:%s", arName.QString());
            MinimizedSettingName.SPrintF("bMinimized:%s", arName.QString());
            VersionSettingName.SPrintF("uVersion:%s", arName.QString());
        }

        unsigned int QPosX() const { return OverlayInfo.Position.x; }
        unsigned int QPosY() const { return OverlayInfo.Position.y; }
        unsigned int QWidth() const { return OverlayInfo.Dimensions.x; }
        unsigned int QHeight() const { return OverlayInfo.Dimensions.y; }

        static const unsigned int columnWidthSC = 295;
        static const unsigned int columnBufferSC = 5;

        DPageSettingName PosXSettingName;
        DPageSettingName PosYSettingName;
        DPageSettingName MinimizedSettingName;
        DPageSettingName VersionSettingName;
        unsigned int NumColumns;
        unsigned int TextFieldWidth;
        BasicOverlay::CInfo OverlayInfo;
        BSGUIWidget::Info WidgetInfo;
    };
protected:
    HUDMenuOverlayBase(const HUDMenuOverlayBase::InitParams &arInitParams);
    virtual ~HUDMenuOverlayBase();
    virtual void Update();
    unsigned int GetTextColumnWidth() const;
    virtual void DoSetPosition();
    virtual void ShowHide();
    void SetDisplayText(const char *apText);
    const BSFixedString &QOverlayName() const { return OverlayName; }
private:
    HUDMenuOverlayBase::InitParams InitParamsStruct;
    BSFixedString OverlayName;
    BSString DisplayText;
    BSSpinLock DisplayTextLock;
    unsigned int NumTextFields;
    BSTArray<HUDOverlayTextWidget *> pTextWidgetsA;
    SettingT<DPageSettingCollection> uStartPosX;
    SettingT<DPageSettingCollection> uStartPosY;
    SettingT<DPageSettingCollection> bMinimizedINI;
    SettingT<DPageSettingCollection> uVersionINI;
    bool bDirty;
};

class HUDModesOverlay : public HUDMenuOverlayBase, public BSTEventSink<HUDModeEvent> {
public:
    HUDModesOverlay(const HUDMenuOverlayBase::InitParams &arInitParams);
    HUDModesOverlay();
    virtual ~HUDModesOverlay();
private:
    virtual BSEventNotifyControl ProcessEvent(const HUDModeEvent &arEvent, BSTEventSource<HUDModeEvent> *apSource);
};

class InputContextStackOverlay : public HUDMenuOverlayBase, public BSTEventSink<ContentStackEvent> {
public:
    InputContextStackOverlay();
    virtual ~InputContextStackOverlay();
private:
    virtual BSEventNotifyControl ProcessEvent(const ContentStackEvent &arEvent, BSTEventSource<ContentStackEvent> *apSource);
};

class UIMessageQueueOverlay : public HUDMenuOverlayBase, public BSTEventSink<nsUIDebug::UIMessageQueueEvent> {
public:
    UIMessageQueueOverlay();
    virtual ~UIMessageQueueOverlay();
private:
    virtual BSEventNotifyControl ProcessEvent(const nsUIDebug::UIMessageQueueEvent &arEvent,
                                              BSTEventSource<nsUIDebug::UIMessageQueueEvent> *apSource);

    static const unsigned int MaxFramesInArraySC = 240;
    BSTSmallArray<unsigned int, MaxFramesInArraySC> PerFrameMessageCount;
    CountdownTimer FrameCountTimer;
    unsigned int LastTimeInterval;
    unsigned int NumFramesDuringInterval;
    unsigned int NumMessagesDuringInterval;
    unsigned int MaxMessagesInOneFrame;
    float AverageMessagesPerFrame;
};

class HUDRolloverOverlay : public HUDMenuOverlayBase, public BSTEventSink<nsUIDebug::DebugShowRolloverEvent> {
public:
    typedef nsUIDebug::DebugShowRolloverEvent OverlayEvent;

    HUDRolloverOverlay();
    virtual ~HUDRolloverOverlay();
private:
    virtual BSEventNotifyControl ProcessEvent(const nsUIDebug::DebugShowRolloverEvent &arEvent,
                                              BSTEventSource<nsUIDebug::DebugShowRolloverEvent> *apSource);
};

// An overlay that shows the lines of a UIDebugLoggerT. The bodies are in HUDMenuOverlay.cpp, which has all its instantiations.
template <class T>
class HUDMenuOverlayBaseT : public HUDMenuOverlayBase, public BSTEventSink<nsUIDebug::OverlayEventT<T> > {
public:
    typedef nsUIDebug::OverlayEventT<T> EventType;
protected:
    HUDMenuOverlayBaseT(const HUDMenuOverlayBase::InitParams &arParams);
    virtual ~HUDMenuOverlayBaseT();
    virtual BSEventNotifyControl ProcessEvent(const nsUIDebug::OverlayEventT<T> &arEvent,
                                              BSTEventSource<nsUIDebug::OverlayEventT<T> > *apSource);
    void DisplayMessageLog(const BSTObjectArena<BSStaticStringT<384>, BSTObjectArenaHeapAlloc, 64> &arMessages);
    bool ShowLineNumbers;
};

class HUDNotificationsOverlay : public HUDMenuOverlayBaseT<HUDNotificationsOverlay> {
public:
    HUDNotificationsOverlay();
};

class HUDPickRefOverlay : public HUDMenuOverlayBaseT<HUDPickRefOverlay> {
public:
    HUDPickRefOverlay();
};

class HUDEnemyHealthOverlay : public HUDMenuOverlayBaseT<HUDEnemyHealthOverlay> {
public:
    HUDEnemyHealthOverlay();
};

class HUDAmmoCountOverlay : public HUDMenuOverlayBaseT<HUDAmmoCountOverlay> {
public:
    HUDAmmoCountOverlay();
};

class HUDCompassModelOverlay : public HUDMenuOverlayBaseT<HUDCompassModelOverlay> {
public:
    HUDCompassModelOverlay();
};

class HUDQuickContainerOverlay : public HUDMenuOverlayBaseT<HUDQuickContainerOverlay> {
public:
    HUDQuickContainerOverlay();
};

class HUDRadiationOverlay : public HUDMenuOverlayBaseT<HUDRadiationOverlay> {
public:
    HUDRadiationOverlay();
};

class HUDActiveEffectsOverlay : public HUDMenuOverlayBaseT<HUDActiveEffectsOverlay> {
public:
    HUDActiveEffectsOverlay();
};

class DisableInputLayerOverlay : public HUDMenuOverlayBaseT<DisableInputLayerOverlay>,
        public nsUIDebug::UIDebugLoggerT<nsUIDebug::OverlayEventT<DisableInputLayerOverlay> >, public BSTEventSink<UserEventEnabledEvent>,
        public BSTEventSink<OtherEventEnabledEvent>, public BSTEventSink<InputEnableLayerDestroyedEvent> {
public:
    DisableInputLayerOverlay();
    virtual ~DisableInputLayerOverlay();
private:
    void UpdateDebugText();
    virtual BSEventNotifyControl ProcessEvent(const UserEventEnabledEvent &arEvent, BSTEventSource<UserEventEnabledEvent> *apSource);
    virtual BSEventNotifyControl ProcessEvent(const OtherEventEnabledEvent &arEvent, BSTEventSource<OtherEventEnabledEvent> *apSource);
    virtual BSEventNotifyControl ProcessEvent(const InputEnableLayerDestroyedEvent &arEvent,
                                              BSTEventSource<InputEnableLayerDestroyedEvent> *apSource);
};

// How the log writes the results of calculations of these types.
namespace nsUIDebug {

template <>
void DebugStringMaker<Actor *>::ValueToString(Actor *const &arVar);
template <>
void DebugStringMaker<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > >::ValueToString(
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > &arVar);
template <>
void DebugStringMaker<NiPointer<TESObjectREFR> >::ValueToString(const NiPointer<TESObjectREFR> &arVar);
template <>
void DebugStringMaker<BSPointerHandle<Actor> >::ValueToString(const BSPointerHandle<Actor> &arVar);
template <>
void DebugStringMaker<BSPointerHandle<TESObjectREFR> >::ValueToString(const BSPointerHandle<TESObjectREFR> &arVar);
template <>
void DebugStringMaker<BGSObjectInstance>::ValueToString(const BGSObjectInstance &arVar);
template <>
void DebugStringMaker<PlayerAmmoCounts>::ValueToString(const PlayerAmmoCounts &arVar);
template <>
void DebugStringMaker<PlayerRadiationDamageData>::ValueToString(const PlayerRadiationDamageData &arVar);
template <>
void DebugStringMaker<PlayerActiveEffectData>::ValueToString(const PlayerActiveEffectData &arVar);
template <>
void DebugStringMaker<EffectIconColor>::ValueToString(const EffectIconColor &arVar);
template <>
void DebugStringMaker<CrosshairMode>::ValueToString(const CrosshairMode &arVar);
template <>
void DebugStringMaker<WEAPON_STATE>::ValueToString(const WEAPON_STATE &arVar);
template <>
void DebugStringMaker<PipboyInventoryData::ITEM_ICON_ID>::ValueToString(const PipboyInventoryData::ITEM_ICON_ID &arVar);
template <>
void DebugStringMaker<COMMAND_TYPE>::ValueToString(const COMMAND_TYPE &arVar);
template <>
void DebugStringMaker<EnemyHealthTargetType>::ValueToString(const EnemyHealthTargetType &arVar);
template <>
void DebugStringMaker<UserEvents::INPUT_CONTEXT_ID>::ValueToString(const UserEvents::INPUT_CONTEXT_ID &arVar);

}  // namespace nsUIDebug
#endif
