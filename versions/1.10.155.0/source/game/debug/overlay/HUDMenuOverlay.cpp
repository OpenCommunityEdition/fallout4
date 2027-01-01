#include <functional>
#include <memory>
#include <windows.h>
#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstsmallarray.h"
#include "bscore/memorymanager.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/controlmap.h"
#include "bsdevices/usereventdefines.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/bsoverlaymanager.h"
#include "bsmenu/bsscaleformwidget.h"
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/uidebug.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actordef.h"
#include "game/ai/combat/vats.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/hudmenuoverlay.h"
#include "game/debug/overlay/hudmenuoverlay.local.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "game/interface/hud/hudactiveeffectsmodel.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/hud/hudradiationmodel.h"
#include "game/interface/menus/sleepwaitmenu.local.h"
#include "game/interface/pipboyinventorydata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/enums.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace Scaleform { namespace Render { namespace BGSTextureUseDebug { extern bool bgsImageSizeDebug; } } }
namespace Scaleform { namespace Render { namespace BGSTextureUseDebug { extern bool bgsMeshCacheError; } } }
namespace Scaleform { namespace Render { namespace BGSTextureUseDebug { extern bool bgsMeshCacheSizing; } } }
namespace Scaleform { namespace Render { namespace BGSTextureUseDebug { extern bool bgsTextureAllocDebug; } } }
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;
#undef BS_FILE
#define BS_FILE "Debug\\Overlay\\HUDMenuOverlay.cpp"
// The name of an overlay, where it stands, and its registration. A width of 0 stands for that of the columns.
#define DEFINE_HUD_OVERLAY(NAME, X, Y, COLUMNS, HEIGHT, WIDTH)                                          \
    const BSFixedString &Q##NAME() {                                                                    \
        static BSFixedString NAME##Str(#NAME);                                                          \
        return NAME##Str;                                                                               \
    }                                                                                                   \
    const HUDMenuOverlayBase::InitParams NAME##InitS(Q##NAME(), X, Y, COLUMNS, HEIGHT, WIDTH);          \
    AutoRegisterCreator<NAME, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > register##NAME(Q##NAME());
#define ENUM_TO_STRING(SCOPE, VALUE) \
    case SCOPE::VALUE:               \
        Set(#VALUE);                 \
        break;
static unsigned int eflagS;

SettingT<INISettingCollection> uLogMessageQueueTimerMS("uLogMessageQueueTimerMS:Interface", 1000u);

namespace {

DEFINE_HUD_OVERLAY(HUDModesOverlay, 10, 10, 2, 145, 0)

DEFINE_HUD_OVERLAY(InputContextStackOverlay, 610, 10, 2, 145, 0)

DEFINE_HUD_OVERLAY(DisableInputLayerOverlay, 610, 160, 1, 550, 600)

DEFINE_HUD_OVERLAY(HUDQuickContainerOverlay, 10, 160, 2, 550, 0)

DEFINE_HUD_OVERLAY(HUDPickRefOverlay, 1310, 10, 2, 900, 0)

DEFINE_HUD_OVERLAY(UIMessageQueueOverlay, 1310, 10, 2, 145, 0)

DEFINE_HUD_OVERLAY(HUDEnemyHealthOverlay, 10, 160, 2, 550, 0)

DEFINE_HUD_OVERLAY(HUDAmmoCountOverlay, 1310, 160, 1, 550, 0)

DEFINE_HUD_OVERLAY(HUDNotificationsOverlay, 10, 10, 2, 550, 0)

DEFINE_HUD_OVERLAY(HUDRadiationOverlay, 10, 160, 2, 550, 0)

DEFINE_HUD_OVERLAY(HUDActiveEffectsOverlay, 610, 160, 1, 550, 600)

DEFINE_HUD_OVERLAY(HUDRolloverOverlay, 1110, 10, 1, 195, 0)

DEFINE_HUD_OVERLAY(HUDCompassModelOverlay, 1110, 210, 1, 500, 0)

void ToggleOverlay(const BSFixedString &arOverlayName) {
    BSTSmartPointer<BSGUIOverlay> spoverlay;
    BSStaticStringT<260> overlayName;
    overlayName.SPrintF("%s0", arOverlayName.QString());
    BSOverlayManager::QInstance().GetOverlay(overlayName, spoverlay);
    if (spoverlay) {
        if (spoverlay->QShown())
            BSOverlayManager::QInstance().RemoveOverlay(spoverlay);
        else
            BSOverlayManager::QInstance().ShowOverlay(spoverlay);
    } else {
        BSOverlayManager::QInstance().AddOverlay(arOverlayName, spoverlay);
    }
}

void ShowOverlay(const BSFixedString &arOverlayName) {
    BSTSmartPointer<BSGUIOverlay> spoverlay;
    BSStaticStringT<260> overlayName;
    overlayName.SPrintF("%s0", arOverlayName.QString());
    BSOverlayManager::QInstance().GetOverlay(overlayName, spoverlay);
    if (spoverlay) {
        if (!spoverlay->QShown())
            BSOverlayManager::QInstance().ShowOverlay(spoverlay);
    } else {
        BSOverlayManager::QInstance().AddOverlay(arOverlayName, spoverlay);
    }
}

void HideOverlay(const BSFixedString &arOverlayName) {
    BSTSmartPointer<BSGUIOverlay> spoverlay;
    BSStaticStringT<260> overlayName;
    overlayName.SPrintF("%s0", arOverlayName.QString());
    BSOverlayManager::QInstance().GetOverlay(overlayName, spoverlay);
    if (spoverlay && spoverlay->QShown())
        BSOverlayManager::QInstance().RemoveOverlay(spoverlay);
}

void SetOverlayVisible(const BSFixedString &arOverlayName, bool aVisible) {
    if (aVisible)
        ShowOverlay(arOverlayName);
    else
        HideOverlay(arOverlayName);
}

const HUDOverlayModes OverlayModesSC[] = {
    HUDOverlayModes(QHUDModesOverlay(), 0xFF),
    HUDOverlayModes(QDisableInputLayerOverlay(), 0xF7),
    HUDOverlayModes(QInputContextStackOverlay(), 0xFF),
    HUDOverlayModes(QHUDQuickContainerOverlay(), 1),
    HUDOverlayModes(QHUDPickRefOverlay(), 1),
    HUDOverlayModes(QUIMessageQueueOverlay(), 2),
    HUDOverlayModes(QHUDAmmoCountOverlay(), 2),
    HUDOverlayModes(QHUDEnemyHealthOverlay(), 2),
    HUDOverlayModes(QHUDNotificationsOverlay(), 4),
    HUDOverlayModes(QHUDRadiationOverlay(), 8),
    HUDOverlayModes(QHUDActiveEffectsOverlay(), 8),
};

const BSFixedString &QHUDOverlayTextWidget() {
    static BSFixedString HUDOverlayTextWidgetStr("HUDOverlayTextWidget");
    return HUDOverlayTextWidgetStr;
}

AutoRegisterCreator<HUDOverlayTextWidget, BSTCreateFactoryManager<BSFixedString, BSGUIWidget, 8> > registerHUDOverlayTextWidget(QHUDOverlayTextWidget());

}  // namespace

namespace nsUIDebug {

// The negative flags switch the debug options of the textures of Scaleform.
void SetHUDOverlayMode(int aModeFlag) {
    if (aModeFlag >= 0) {
        eflagS = aModeFlag;
        for (int i = 0; i < ARRAYSIZE(OverlayModesSC); ++i) {
            const HUDOverlayModes &rmodes = OverlayModesSC[i];
            SetOverlayVisible(rmodes.OverlayName, (rmodes.DisplayFlags & aModeFlag) != 0);
        }
    } else {
        switch (aModeFlag) {
        case -1:
            Scaleform::Render::BGSTextureUseDebug::bgsImageSizeDebug = !Scaleform::Render::BGSTextureUseDebug::bgsImageSizeDebug;
            break;
        case -2:
            Scaleform::Render::BGSTextureUseDebug::bgsTextureAllocDebug = !Scaleform::Render::BGSTextureUseDebug::bgsTextureAllocDebug;
            break;
        case -3:
            Scaleform::Render::BGSTextureUseDebug::bgsMeshCacheError = !Scaleform::Render::BGSTextureUseDebug::bgsMeshCacheError;
            break;
        case -4:
            Scaleform::Render::BGSTextureUseDebug::bgsMeshCacheSizing = !Scaleform::Render::BGSTextureUseDebug::bgsMeshCacheSizing;
            break;
        }
    }
}

void ToggleHUDOverlay() {
    unsigned int nextFlag = eflagS * 2;
    if (nextFlag > 8)
        nextFlag = 0;
    SetHUDOverlayMode(nextFlag);
}

}  // namespace nsUIDebug

HUDMenuOverlayBase::HUDMenuOverlayBase(const HUDMenuOverlayBase::InitParams &arInitParams)
    : BasicOverlay(arInitParams.OverlayInfo),
      InitParamsStruct(arInitParams),
      OverlayName(InitParamsStruct.OverlayInfo.Name),
      DisplayText(InitParamsStruct.OverlayInfo.Name.QString()),
      NumTextFields(arInitParams.NumColumns),
      pTextWidgetsA(NumTextFields),
      uStartPosX(InitParamsStruct.PosXSettingName.QString(), InitParamsStruct.QPosX()),
      uStartPosY(InitParamsStruct.PosYSettingName.QString(), InitParamsStruct.QPosY()),
      bMinimizedINI(InitParamsStruct.MinimizedSettingName.QString(), InitParamsStruct.OverlayInfo.bMinimized),
      uVersionINI(InitParamsStruct.VersionSettingName.QString(), 0u),
      bDirty(false) {
    for (unsigned int i = 0; i < NumTextFields; ++i)
        pTextWidgetsA.Add(static_cast<HUDOverlayTextWidget *>(AddWidget(QHUDOverlayTextWidget(), InitParamsStruct.WidgetInfo)));

    static const unsigned int overlayVersion = 6;
    SettingT<DPageSettingCollection>::QCollection().ReadSetting(uVersionINI);
    if (uVersionINI.UInt() >= overlayVersion) {
        SettingT<DPageSettingCollection>::QCollection().ReadSetting(uStartPosX);
        SettingT<DPageSettingCollection>::QCollection().ReadSetting(uStartPosY);
        SettingT<DPageSettingCollection>::QCollection().ReadSetting(bMinimizedINI);
    } else {
        uVersionINI.UIntR() = overlayVersion;
        SettingT<DPageSettingCollection>::QCollection().WriteSetting(uStartPosX);
        SettingT<DPageSettingCollection>::QCollection().WriteSetting(uStartPosY);
        SettingT<DPageSettingCollection>::QCollection().WriteSetting(bMinimizedINI);
        SettingT<DPageSettingCollection>::QCollection().WriteSetting(uVersionINI);
    }

    // The positions are for a screen that is 1920 pixels wide.
    const unsigned int designWidth = 1920;
    if (BSGraphics::gState.uiBackBufferWidth < designWidth && uStartPosX.UInt() + arInitParams.QWidth() > BSGraphics::gState.uiBackBufferWidth) {
        const unsigned int leftMargin = designWidth - uStartPosX.UInt();
        uStartPosX.UIntR() = BSGraphics::gState.uiBackBufferWidth - leftMargin;
    }

    BSTPoint2<unsigned int> newPos(uStartPosX.UInt(), uStartPosY.UInt());
    SetPosition(newPos);
    SetMinimized(bMinimizedINI.Bool());
    SetSize();

    for (unsigned int i = 0; i < NumTextFields; ++i) {
        HUDOverlayTextWidget *ptextWidget = pTextWidgetsA[i];
        ptextWidget->GetInteface().SetWordWrap(true);
        ptextWidget->GetInteface().SetMultiline(true);
        unsigned int xposition = i * (GetTextColumnWidth() + InitParams::columnBufferSC);
        BSTPoint2<unsigned int> widget2position(xposition, 0);
        ptextWidget->SetPosition(widget2position);
    }

    pTextWidgetsA[0]->GetInteface().SetText(OverlayName.QString(), false);
}

HUDMenuOverlayBase::~HUDMenuOverlayBase() {
    SettingT<DPageSettingCollection>::QCollection().WriteSetting(uStartPosX);
    SettingT<DPageSettingCollection>::QCollection().WriteSetting(uStartPosY);
    SettingT<DPageSettingCollection>::QCollection().WriteSetting(bMinimizedINI);
}

void HUDMenuOverlayBase::DoSetPosition() {
    uStartPosX.UIntR() = QInfo().Position.x;
    uStartPosY.UIntR() = QInfo().Position.y;
}

void HUDMenuOverlayBase::ShowHide() {
    bMinimizedINI.BoolR() = QMinimized();
    bDirty = true;
}

void HUDMenuOverlayBase::SetDisplayText(const char *apText) {
    BSAutoLock<BSSpinLock> locker(DisplayTextLock);
    DisplayText = apText;
    bDirty = true;
}

unsigned int HUDMenuOverlayBase::GetTextColumnWidth() const {
    return InitParamsStruct.TextFieldWidth;
}

HUDModesOverlay::HUDModesOverlay() : HUDMenuOverlayBase(HUDModesOverlayInitS) {
    BSTGlobalEvent::RegisterSink<HUDModeEvent>(this);
}

HUDModesOverlay::HUDModesOverlay(const HUDMenuOverlayBase::InitParams &arInitParams) : HUDMenuOverlayBase(arInitParams) {
    BSTGlobalEvent::RegisterSink<HUDModeEvent>(this);
}

HUDModesOverlay::~HUDModesOverlay() {
    BSTGlobalEvent::UnregisterSink<HUDModeEvent>(this);
}

BSEventNotifyControl HUDModesOverlay::ProcessEvent(const HUDModeEvent &arEvent, BSTEventSource<HUDModeEvent> *) {
    BSStaticStringT<1024> displayText;
    displayText.SPrintF("%s:\n-----------------------------\n", QOverlayName().QString());

    const BSTArray<HUDModeType> &rcurrentHUDModes = mustDeref(arEvent.pCurrentHUDModes);
    for (const HUDModeType &rmode : rcurrentHUDModes) {
        displayText += rmode.QModeString().QString();
        displayText += "\n";
    }

    SetDisplayText(displayText.QString());
    return Continue;
}

InputContextStackOverlay::InputContextStackOverlay() : HUDMenuOverlayBase(InputContextStackOverlayInitS) {
    BSTGlobalEvent::RegisterSink<ContentStackEvent>(this);
}

InputContextStackOverlay::~InputContextStackOverlay() {
    BSTGlobalEvent::UnregisterSink<ContentStackEvent>(this);
}

BSEventNotifyControl InputContextStackOverlay::ProcessEvent(const ContentStackEvent &arEvent, BSTEventSource<ContentStackEvent> *) {
    BSStaticStringT<1024> displayText;
    displayText.SPrintF("%s:\n-----------------------------\n", QOverlayName().QString());

    BSTArray<UserEvents::INPUT_CONTEXT_ID> &rstack = mustDeref(arEvent.pContextPriorityStack);
    for (UserEvents::INPUT_CONTEXT_ID &rcontext : rstack) {
        auto strTemp = nsUIDebug::ConstructDebugStringMaker(rcontext);
        displayText += strTemp.QString();
        displayText += "\n";
    }

    SetDisplayText(displayText.QString());
    return Continue;
}

UIMessageQueueOverlay::UIMessageQueueOverlay()
    : HUDMenuOverlayBase(UIMessageQueueOverlayInitS),
      LastTimeInterval(0),
      NumFramesDuringInterval(0),
      NumMessagesDuringInterval(0),
      MaxMessagesInOneFrame(0),
      AverageMessagesPerFrame(0.0f) {
    BSTGlobalEvent::RegisterSink<nsUIDebug::UIMessageQueueEvent>(this);
}

UIMessageQueueOverlay::~UIMessageQueueOverlay() {
    BSTGlobalEvent::UnregisterSink<nsUIDebug::UIMessageQueueEvent>(this);
}

BSEventNotifyControl UIMessageQueueOverlay::ProcessEvent(const nsUIDebug::UIMessageQueueEvent &arEvent,
                                                         BSTEventSource<nsUIDebug::UIMessageQueueEvent> *) {
    const BSTSmallArray<std::unique_ptr<UIMessage>, 64> &rmessagesA = mustDeref(arEvent.pMessageArray);
    PerFrameMessageCount.Add(rmessagesA.QSize());
    if (!FrameCountTimer.QIsActiveAndCountingDown()) {
        LastTimeInterval = static_cast<unsigned int>(FrameCountTimer.GetElapsedTime());
        NumFramesDuringInterval = PerFrameMessageCount.QSize();
        NumMessagesDuringInterval = 0;
        MaxMessagesInOneFrame = 0;
        for (unsigned int count : PerFrameMessageCount) {
            NumMessagesDuringInterval += count;
            if (count > MaxMessagesInOneFrame)
                MaxMessagesInOneFrame = count;
        }
        AverageMessagesPerFrame = static_cast<float>(NumMessagesDuringInterval) / static_cast<float>(PerFrameMessageCount.QSize());
        PerFrameMessageCount.Clear();
        FrameCountTimer.StartCountdownMS(uLogMessageQueueTimerMS.UInt());

        BSStaticStringT<1024> displayText;
        displayText.SPrintF("%s:\n-----------------------------\nInterval: [%u MilliSeconds]\nNumber of Frames [%u]\n"
                            "Average Number of UIMessages per frame[%f]\nMax in a single frame [%u]\n",
                            QOverlayName().QString(), LastTimeInterval, NumFramesDuringInterval, AverageMessagesPerFrame, MaxMessagesInOneFrame);
        SetDisplayText(displayText.QString());
    }
    return Continue;
}

HUDRolloverOverlay::HUDRolloverOverlay() : HUDMenuOverlayBase(HUDRolloverOverlayInitS) {
    BSTGlobalEvent::RegisterSink<nsUIDebug::DebugShowRolloverEvent>(this);
}

HUDRolloverOverlay::~HUDRolloverOverlay() {
    BSTGlobalEvent::UnregisterSink<nsUIDebug::DebugShowRolloverEvent>(this);
}

template <class T>
HUDMenuOverlayBaseT<T>::HUDMenuOverlayBaseT(const HUDMenuOverlayBase::InitParams &arParams)
    : HUDMenuOverlayBase(arParams), ShowLineNumbers(true) {
    BSTGlobalEvent::RegisterSink<nsUIDebug::OverlayEventT<T> >(this);
}

template <class T>
HUDMenuOverlayBaseT<T>::~HUDMenuOverlayBaseT() {
    BSTGlobalEvent::UnregisterSink<nsUIDebug::OverlayEventT<T> >(this);
}

template <class T>
BSEventNotifyControl HUDMenuOverlayBaseT<T>::ProcessEvent(const nsUIDebug::OverlayEventT<T> &arEvent,
                                                          BSTEventSource<nsUIDebug::OverlayEventT<T> > *) {
    const BSTObjectArena<BSStaticStringT<384>, BSTObjectArenaHeapAlloc, 64> &rmessages = mustDeref(arEvent.pMessages);
    DisplayMessageLog(rmessages);
    return Continue;
}

template <class T>
void HUDMenuOverlayBaseT<T>::DisplayMessageLog(const BSTObjectArena<BSStaticStringT<384>, BSTObjectArenaHeapAlloc, 64> &arMessages) {
    const unsigned __int64 buffLenC = arMessages.QSize() * static_cast<unsigned __int64>(384) + 1024;
    MemoryManager::AutoScrapBuffer charBuff(buffLenC, 8);
    char *pcharBuff = static_cast<char *>(charBuff.QPtr());
    *pcharBuff = '\0';
    char *pappendStart = pcharBuff;
    char *pappendEnd = pcharBuff + buffLenC - 1;

    pappendStart += BSsprintf(pappendStart, pappendEnd - pappendStart, "%s:\n-----------------------------\n", QOverlayName().QString());

    unsigned int i = 0;
    for (const BSStaticStringT<384> &rmessage : arMessages) {
        if (ShowLineNumbers)
            pappendStart += BSsprintf(pappendStart, pappendEnd - pappendStart, "%02u: %s\n", i++, rmessage.QString());
        else
            pappendStart += BSsprintf(pappendStart, pappendEnd - pappendStart, "%s\n", rmessage.QString());
    }

    SetDisplayText(pcharBuff);
}

HUDPickRefOverlay::HUDPickRefOverlay() : HUDMenuOverlayBaseT<HUDPickRefOverlay>(HUDPickRefOverlayInitS) {
}

HUDEnemyHealthOverlay::HUDEnemyHealthOverlay() : HUDMenuOverlayBaseT<HUDEnemyHealthOverlay>(HUDEnemyHealthOverlayInitS) {
}

HUDAmmoCountOverlay::HUDAmmoCountOverlay() : HUDMenuOverlayBaseT<HUDAmmoCountOverlay>(HUDAmmoCountOverlayInitS) {
}

HUDNotificationsOverlay::HUDNotificationsOverlay() : HUDMenuOverlayBaseT<HUDNotificationsOverlay>(HUDNotificationsOverlayInitS) {
}

HUDCompassModelOverlay::HUDCompassModelOverlay() : HUDMenuOverlayBaseT<HUDCompassModelOverlay>(HUDCompassModelOverlayInitS) {
}

HUDQuickContainerOverlay::HUDQuickContainerOverlay() : HUDMenuOverlayBaseT<HUDQuickContainerOverlay>(HUDQuickContainerOverlayInitS) {
}

HUDRadiationOverlay::HUDRadiationOverlay() : HUDMenuOverlayBaseT<HUDRadiationOverlay>(HUDRadiationOverlayInitS) {
}

HUDActiveEffectsOverlay::HUDActiveEffectsOverlay() : HUDMenuOverlayBaseT<HUDActiveEffectsOverlay>(HUDActiveEffectsOverlayInitS) {
}

DisableInputLayerOverlay::DisableInputLayerOverlay() : HUDMenuOverlayBaseT<DisableInputLayerOverlay>(DisableInputLayerOverlayInitS) {
    ShowLineNumbers = false;
    BSInputEnableManager::QInstance().RegisterForLayerDestroyed(this);
    BSInputEnableManager::QInstance().RegisterForOtherEventEnabled(this);
    BSInputEnableManager::QInstance().RegisterForUserEventEnabled(this);
    UpdateDebugText();
}

DisableInputLayerOverlay::~DisableInputLayerOverlay() {
    BSInputEnableManager::QInstance().UnregisterForLayerDestroyed(this);
    BSInputEnableManager::QInstance().UnregisterForOtherEventEnabled(this);
    BSInputEnableManager::QInstance().UnregisterForUserEventEnabled(this);
}

void DisableInputLayerOverlay::UpdateDebugText() {
    BSTObjectArena<BSInputEnableManager::ActiveDisableLayerInfo, BSTObjectArenaScrapAlloc, 32> kactiveLayers;
    unsigned int uiforceEnabledInputUserFlags, uiforceEnabledOtherFlags;
    BSInputEnableManager::QInstance().GetAllActiveDisables(kactiveLayers, uiforceEnabledInputUserFlags, uiforceEnabledOtherFlags);

    AddLine("Force-enabled controls:");
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> kconvertedFlags;
    BSInputEnableManager::QInstance().UserEventFlagsToStrings(uiforceEnabledInputUserFlags, true, kconvertedFlags);
    BSInputEnableManager::QInstance().OtherEventFlagsToStrings(uiforceEnabledOtherFlags, true, kconvertedFlags);
    PrintStringArray("\t", "NONE", ", ", kconvertedFlags);

    AddLine("Layer-disabled controls:");
    if (kactiveLayers.QSize() > 0) {
        kactiveLayers.ForEach([&kconvertedFlags, this](const BSInputEnableManager::ActiveDisableLayerInfo &akCurLayer) -> BSContainer::ForEachResult {
            BSStaticStringT<384> logstring;
            if (akCurLayer.sDebugName.QEmpty())
                logstring.SPrintF("\tLayer %u: ", akCurLayer.uiLayerID);
            else
                logstring.SPrintF("\tLayer %u - %s: ", akCurLayer.uiLayerID, akCurLayer.sDebugName.QString());
            LogStringsArena.Add(logstring);

            kconvertedFlags.Clear(true);
            BSInputEnableManager::QInstance().UserEventFlagsToStrings(akCurLayer.uiUserEventFlags, false, kconvertedFlags);
            BSInputEnableManager::QInstance().OtherEventFlagsToStrings(akCurLayer.uiOtherEventFlags, false, kconvertedFlags);
            PrintStringArray("\t\t", "NONE", ", ", kconvertedFlags);
            return BSContainer::Continue;
        });
    }

    SendDebugLogEvent();
}

BSEventNotifyControl DisableInputLayerOverlay::ProcessEvent(const UserEventEnabledEvent &, BSTEventSource<UserEventEnabledEvent> *) {
    UpdateDebugText();
    return Continue;
}

BSEventNotifyControl DisableInputLayerOverlay::ProcessEvent(const OtherEventEnabledEvent &, BSTEventSource<OtherEventEnabledEvent> *) {
    UpdateDebugText();
    return Continue;
}

BSEventNotifyControl DisableInputLayerOverlay::ProcessEvent(const InputEnableLayerDestroyedEvent &,
                                                            BSTEventSource<InputEnableLayerDestroyedEvent> *) {
    UpdateDebugText();
    return Continue;
}

namespace nsUIDebug {

template <class T>
void UIDebugLoggerT<T>::AddLine(const char *apLine) {
    LogStringsArena.Add(BSStaticStringT<384>(apLine));
}

template <class T>
void UIDebugLoggerT<T>::PrintStringArray(const char *asHeader, const char *asEmptyText, const char *asSeperator,
                                         const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arkStringArray) {
    char sbuffer[256] = {0};
    BSsprintf(sbuffer, sizeof(sbuffer), asHeader);
    if (arkStringArray.QSize() > 0) {
        bool bfirstItem = true;
        arkStringArray.ForEach([&](const BSFixedString &asString) -> BSContainer::ForEachResult {
            if (!bfirstItem)
                BSstrcat(sbuffer, sizeof(sbuffer), asSeperator);
            BSstrcat(sbuffer, sizeof(sbuffer), asString.QString());
            bfirstItem = false;
            return BSContainer::Continue;
        });
    } else {
        BSstrcat(sbuffer, sizeof(sbuffer), asEmptyText);
    }
    AddLine(sbuffer);
}

template <>
void DebugStringMaker<NiPointer<TESObjectREFR> >::ValueToString(const NiPointer<TESObjectREFR> &arVar) {
    Set(arVar ? arVar->GetBaseFullName() : "nullptr");
}

template <>
void DebugStringMaker<TESObjectREFRPtr>::ValueToString(const TESObjectREFRPtr &arVar) {
    Set(arVar ? arVar->GetBaseFullName() : "nullptr");
}

template <>
void DebugStringMaker<PlayerAmmoCounts>::ValueToString(const PlayerAmmoCounts &arVar) {
    SPrintF("Clip Ammo [%u], Reserve Ammo [%u]", arVar.ClipAmmo, arVar.ReserveAmmo);
}

template <>
void DebugStringMaker<BSPointerHandle<Actor> >::ValueToString(const BSPointerHandle<Actor> &arVar) {
    TESObjectREFRPtr spvar(static_cast<BSPointerHandle<TESObjectREFR> >(arVar));
    char strBuff[MAX_PATH];
    memset(strBuff, 0, sizeof(strBuff));
    if (spvar)
        spvar->GetFormDetailedString(strBuff, sizeof(strBuff));
    Set(spvar ? strBuff : "nullptr");
}

template <>
void DebugStringMaker<BSPointerHandle<TESObjectREFR> >::ValueToString(const BSPointerHandle<TESObjectREFR> &arVar) {
    TESObjectREFRPtr spvar(arVar);
    char strBuff[MAX_PATH];
    memset(strBuff, 0, sizeof(strBuff));
    if (spvar)
        spvar->GetFormDetailedString(strBuff, sizeof(strBuff));
    Set(spvar ? strBuff : "nullptr");
}

template <>
void DebugStringMaker<BGSObjectInstance>::ValueToString(const BGSObjectInstance &arVar) {
    Set(arVar.QObject() ? arVar.QObject()->GetFormEditorID() : "nullptr");
}

template <>
void DebugStringMaker<PlayerRadiationDamageData>::ValueToString(const PlayerRadiationDamageData &arVar) {
    if (arVar.spEffect) {
        const float damageAmount = arVar.spEffect->IsActive() ? arVar.GetDamageAmount() : 0.0f;
        const char *szname = arVar.spEffect->QSpell() ? arVar.spEffect->QSpell()->GetFullName() : "";
        SPrintF("%s: [%0.2f]", szname, damageAmount);
    }
}

template <>
void DebugStringMaker<PlayerActiveEffectData>::ValueToString(const PlayerActiveEffectData &arVar) {
    if (arVar.QEffect()) {
        PipboyInventoryData::ITEM_ICON_ID iconID = arVar.QItemIconID();
        const MagicItem *pspell = arVar.QEffect()->QSpell();
        const char *spellname = pspell ? pspell->GetFullName() : "";
        SPrintF("%s: [%2u : %s], Color [%s], Show On HUD [%s]", spellname, iconID, ConstructDebugStringMaker(iconID).QString(),
                ConstructDebugStringMaker(arVar.QColor()).QString(), ConstructDebugStringMaker(arVar.ShouldDisplayOnHUD()).QString());
    }
}

template <>
void DebugStringMaker<EffectIconColor>::ValueToString(const EffectIconColor &arVar) {
    switch (arVar) {
        ENUM_TO_STRING(EffectIconColor, EIC_GREEN)
        ENUM_TO_STRING(EffectIconColor, EIC_YELLOW)
        ENUM_TO_STRING(EffectIconColor, EIC_ORANGE)
        ENUM_TO_STRING(EffectIconColor, EIC_RED)
        ENUM_TO_STRING(EffectIconColor, EIC_COUNT)
    default:
        BSASSERT(883, false, "Invalid value for EffectIconColor enum");
        break;
    }
}

template <>
void DebugStringMaker<CrosshairMode>::ValueToString(const CrosshairMode &arVar) {
    switch (arVar) {
        ENUM_TO_STRING(CrosshairMode, INVALID)
        ENUM_TO_STRING(CrosshairMode, HOLSTERED)
        ENUM_TO_STRING(CrosshairMode, MELEE)
        ENUM_TO_STRING(CrosshairMode, HAND_TO_HAND)
        ENUM_TO_STRING(CrosshairMode, GUN)
        ENUM_TO_STRING(CrosshairMode, ADS_NO_SCOPE)
        ENUM_TO_STRING(CrosshairMode, ADS)
        ENUM_TO_STRING(CrosshairMode, COMMAND)
        ENUM_TO_STRING(CrosshairMode, ACTIVATE)
    default:
        BSASSERT(901, false, "Invalid value for CrosshairMode enum");
        break;
    }
}

template <>
void DebugStringMaker<WEAPON_STATE>::ValueToString(const WEAPON_STATE &arVar) {
    switch (arVar) {
        ENUM_TO_STRING(WEAPON_STATE, WEAPON_SHEATHED)
        ENUM_TO_STRING(WEAPON_STATE, WEAPON_WANT_TO_DRAW)
        ENUM_TO_STRING(WEAPON_STATE, WEAPON_DRAWING)
        ENUM_TO_STRING(WEAPON_STATE, WEAPON_DRAWN)
        ENUM_TO_STRING(WEAPON_STATE, WEAPON_WANT_TO_SHEATH)
        ENUM_TO_STRING(WEAPON_STATE, WEAPON_SHEATHING)
        ENUM_TO_STRING(WEAPON_STATE, WEAPON_STATE_COUNT)
    default:
        BSASSERT(916, false, "Invalid value for WEAPON_STATE enum");
        break;
    }
}

template <>
void DebugStringMaker<PipboyInventoryData::ITEM_ICON_ID>::ValueToString(const PipboyInventoryData::ITEM_ICON_ID &arVar) {
    switch (arVar) {
        ENUM_TO_STRING(PipboyInventoryData, II_NONE)
        ENUM_TO_STRING(PipboyInventoryData, II_BASIC_PISTOL)
        ENUM_TO_STRING(PipboyInventoryData, II_LASER_PISTOL)
        ENUM_TO_STRING(PipboyInventoryData, II_PLASMA_PISTOL)
        ENUM_TO_STRING(PipboyInventoryData, II_SHOTGUN)
        ENUM_TO_STRING(PipboyInventoryData, II_BASIC_RIFLE)
        ENUM_TO_STRING(PipboyInventoryData, II_ASSAULT_RIFLE)
        ENUM_TO_STRING(PipboyInventoryData, II_GAUSS_RIFLE)
        ENUM_TO_STRING(PipboyInventoryData, II_LASER_MUSKET)
        ENUM_TO_STRING(PipboyInventoryData, II_LASER_RIFLE)
        ENUM_TO_STRING(PipboyInventoryData, II_PLASMA_RIFLE)
        ENUM_TO_STRING(PipboyInventoryData, II_1H_MELEE)
        ENUM_TO_STRING(PipboyInventoryData, II_2H_MELEE)
        ENUM_TO_STRING(PipboyInventoryData, II_H2H_WEAP)
        ENUM_TO_STRING(PipboyInventoryData, II_MISSILE_LAUNCHER)
        ENUM_TO_STRING(PipboyInventoryData, II_FATMAN)
        ENUM_TO_STRING(PipboyInventoryData, II_MINIGUN)
        ENUM_TO_STRING(PipboyInventoryData, II_GATLING_LASER)
        ENUM_TO_STRING(PipboyInventoryData, II_CRYOLATOR)
        ENUM_TO_STRING(PipboyInventoryData, II_FLAMER)
        ENUM_TO_STRING(PipboyInventoryData, II_FLARE_GUN)
        ENUM_TO_STRING(PipboyInventoryData, II_GAMMA_GUN)
        ENUM_TO_STRING(PipboyInventoryData, II_JUNK_JET)
        ENUM_TO_STRING(PipboyInventoryData, II_RAILWAY_RIFLE)
        ENUM_TO_STRING(PipboyInventoryData, II_SYRINGER)
        ENUM_TO_STRING(PipboyInventoryData, II_BROADSIDER)
        ENUM_TO_STRING(PipboyInventoryData, II_ALIEN_BLASTER)
        ENUM_TO_STRING(PipboyInventoryData, II_RIPPER)
        ENUM_TO_STRING(PipboyInventoryData, II_SHISHKEBAB)
        ENUM_TO_STRING(PipboyInventoryData, II_THROWN_WEAP)
        ENUM_TO_STRING(PipboyInventoryData, II_EXPLOSIVE_MINE)
        ENUM_TO_STRING(PipboyInventoryData, II_BOTTLECAP_MINE)
        ENUM_TO_STRING(PipboyInventoryData, II_CRYO_MINE)
        ENUM_TO_STRING(PipboyInventoryData, II_CRYO_GRENADE)
        ENUM_TO_STRING(PipboyInventoryData, II_PLASMA_MINE)
        ENUM_TO_STRING(PipboyInventoryData, II_PLASMA_GRENADE)
        ENUM_TO_STRING(PipboyInventoryData, II_PULSE_MINE)
        ENUM_TO_STRING(PipboyInventoryData, II_PULSE_GRENADE)
        ENUM_TO_STRING(PipboyInventoryData, II_MOLOTOV)
        ENUM_TO_STRING(PipboyInventoryData, II_NUKA_GRENADE)
        ENUM_TO_STRING(PipboyInventoryData, II_REPAIR_KIT)
        ENUM_TO_STRING(PipboyInventoryData, II_SURGERY_KIT)
        ENUM_TO_STRING(PipboyInventoryData, II_ARMOR)
        ENUM_TO_STRING(PipboyInventoryData, II_GLOVES)
        ENUM_TO_STRING(PipboyInventoryData, II_HELMET)
        ENUM_TO_STRING(PipboyInventoryData, II_BOOK)
        ENUM_TO_STRING(PipboyInventoryData, II_CLOTHES)
        ENUM_TO_STRING(PipboyInventoryData, II_AMMO)
        ENUM_TO_STRING(PipboyInventoryData, II_ADRENALINE)
        ENUM_TO_STRING(PipboyInventoryData, II_DISEASE)
        ENUM_TO_STRING(PipboyInventoryData, II_SLEEP)
        ENUM_TO_STRING(PipboyInventoryData, II_HUNGER)
        ENUM_TO_STRING(PipboyInventoryData, II_THIRST)
        ENUM_TO_STRING(PipboyInventoryData, II_CHEMS)
        ENUM_TO_STRING(PipboyInventoryData, II_STIMPAK)
        ENUM_TO_STRING(PipboyInventoryData, II_FOOD)
        ENUM_TO_STRING(PipboyInventoryData, II_ALCOHOL)
        ENUM_TO_STRING(PipboyInventoryData, II_STEALTH_BOY)
        ENUM_TO_STRING(PipboyInventoryData, II_UNKNOWN)
    default:
        BSASSERT(984, false, "Invalid value for PipboyInventoryData::ITEM_ICON_ID enum");
        break;
    }
}

template <>
void DebugStringMaker<COMMAND_TYPE>::ValueToString(const COMMAND_TYPE &arVar) {
    switch (arVar) {
        ENUM_TO_STRING(COMMAND_TYPE, COMMAND_NONE)
        ENUM_TO_STRING(COMMAND_TYPE, COMMAND_CALL)
        ENUM_TO_STRING(COMMAND_TYPE, COMMAND_FOLLOW)
        ENUM_TO_STRING(COMMAND_TYPE, COMMAND_MOVE)
        ENUM_TO_STRING(COMMAND_TYPE, COMMAND_ATTACK)
        ENUM_TO_STRING(COMMAND_TYPE, COMMAND_INSPECT)
        ENUM_TO_STRING(COMMAND_TYPE, COMMAND_RETRIEVE)
        ENUM_TO_STRING(COMMAND_TYPE, COMMAND_STAY)
        ENUM_TO_STRING(COMMAND_TYPE, COMMAND_RELEASE)
        ENUM_TO_STRING(COMMAND_TYPE, COMMAND_HEAL)
        ENUM_TO_STRING(COMMAND_TYPE, COMMAND_ASSIGN)
        ENUM_TO_STRING(COMMAND_TYPE, COMMAND_RIDE)
        ENUM_TO_STRING(COMMAND_TYPE, COMMAND_ENTER)
        ENUM_TO_STRING(COMMAND_TYPE, COMMAND_COUNT)
    default:
        BSASSERT(1006, false, "Invalid value for COMMAND_TYPE enum");
        break;
    }
}

template <>
void DebugStringMaker<EnemyHealthTargetType>::ValueToString(const EnemyHealthTargetType &arVar) {
    switch (arVar) {
        ENUM_TO_STRING(EnemyHealthTargetType, VATS)
        ENUM_TO_STRING(EnemyHealthTargetType, AUTO_AIM)
        ENUM_TO_STRING(EnemyHealthTargetType, ACTIVATE)
        ENUM_TO_STRING(EnemyHealthTargetType, NO_TARGET)
    default:
        BSASSERT(1019, false, "Invalid value for EnemyHealthTargetType enum");
        break;
    }
}

template <>
void DebugStringMaker<UserEvents::INPUT_CONTEXT_ID>::ValueToString(const UserEvents::INPUT_CONTEXT_ID &arVar) {
    switch (arVar) {
        ENUM_TO_STRING(UserEvents, ICI_MAIN_GAMEPLAY)
        ENUM_TO_STRING(UserEvents, ICI_BASIC_MENU_NAV)
        ENUM_TO_STRING(UserEvents, ICI_THUMB_NAV)
        ENUM_TO_STRING(UserEvents, ICI_VIRT_CONTROLLER)
        ENUM_TO_STRING(UserEvents, ICI_CURSOR)
        ENUM_TO_STRING(UserEvents, ICI_LTHUMB_CURSOR)
        ENUM_TO_STRING(UserEvents, ICI_CONSOLE)
        ENUM_TO_STRING(UserEvents, ICI_DEBUG_TEXT)
        ENUM_TO_STRING(UserEvents, ICI_BOOK)
        ENUM_TO_STRING(UserEvents, ICI_DEBUG_OVERLAY)
        ENUM_TO_STRING(UserEvents, ICI_TFC)
        ENUM_TO_STRING(UserEvents, ICI_DEBUG_MAP)
        ENUM_TO_STRING(UserEvents, ICI_LOCKPICK)
        ENUM_TO_STRING(UserEvents, ICI_VATS)
        ENUM_TO_STRING(UserEvents, ICI_VATS_PLAYBACK)
        ENUM_TO_STRING(UserEvents, ICI_MULTI_ACTIVATE)
        ENUM_TO_STRING(UserEvents, ICI_WORKSHOP)
        ENUM_TO_STRING(UserEvents, ICI_SCOPE)
        ENUM_TO_STRING(UserEvents, ICI_SITWAIT)
        ENUM_TO_STRING(UserEvents, ICI_LOOKSMENU)
        ENUM_TO_STRING(UserEvents, ICI_WORKSHOP_ADDENDUM)
        ENUM_TO_STRING(UserEvents, ICI_PAUSEMENU)
        ENUM_TO_STRING(UserEvents, ICI_LEVELUPMENU)
        ENUM_TO_STRING(UserEvents, ICI_LEVELUPMENU_PREVNEXT)
        ENUM_TO_STRING(UserEvents, ICI_MAINMENU)
        ENUM_TO_STRING(UserEvents, ICI_QUICKCONTAINERMENU)
        ENUM_TO_STRING(UserEvents, ICI_SPECIALACTIVATEROLLOVER)
        ENUM_TO_STRING(UserEvents, ICI_TWOBUTTONROLLOVER)
        ENUM_TO_STRING(UserEvents, ICI_QUICKCONTAINERMENU_PERK)
        ENUM_TO_STRING(UserEvents, ICI_VERTIBIRD)
        ENUM_TO_STRING(UserEvents, ICI_PLAYBINKMENU)
        ENUM_TO_STRING(UserEvents, ICI_COUNT)
        ENUM_TO_STRING(UserEvents, ICI_NONE)
    default:
        BSASSERT(1060, false, "Invalid value for UserEvents::INPUT_CONTEXT_ID enum");
        break;
    }
}

}  // namespace nsUIDebug
