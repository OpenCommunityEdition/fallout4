#include "bscore/bscoremath.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bsdevices/bsinputevent.h"
#include "bsmenu/imenu.h"
#include "bsmenu/iuimessagedata.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/gameenums.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#ifdef BETAVERSION
#include "bsmain/xinisetting.h"
#include "bsmenu/idebugtext.h"
#endif

namespace InterfaceStrings { const BSFixedString &QPauseMenu(); }
namespace InterfaceStrings { const BSFixedString &QCursorMenu(); }
namespace Scaleform { void *GetCurrentThreadId(); }

#ifdef BETAVERSION
SettingT<INISettingCollection> bDebugCursor("bDebugCursor:Interface", false);
#endif

void IMenu::OnAddedToMenuStack() {
    uiMenuFlags |= 0x40;
    OnMenuDisplayStateChanged();
}

void IMenu::OnRemovedFromMenuStack() {
    uiMenuFlags &= ~0x40;
    OnMenuDisplayStateChanged();
}

void IMenu::UpdateFlag(unsigned int auiFlag, bool aOn) {
    if (aOn)
        uiMenuFlags |= auiFlag;
    else
        uiMenuFlags &= ~auiFlag;
}

void IMenu::OnMenuStackChanged(const BSFixedString &arTopMenuName, bool abPassesTopMenuTest) {
    bool bCalculatedPassesTopMenuTest = abPassesTopMenuTest || (arTopMenuName == InterfaceStrings::QPauseMenu() && CheckFlags(0x200000));
    if (bPassesTopMenuTest != bCalculatedPassesTopMenuTest) {
        bPassesTopMenuTest = bCalculatedPassesTopMenuTest;
        OnMenuDisplayStateChanged();
    }
}

void IMenu::SetPassesTopMenuTest(bool abPassesTopMenuTest) {
    if (bPassesTopMenuTest != abPassesTopMenuTest) {
        bPassesTopMenuTest = abPassesTopMenuTest;
        OnMenuDisplayStateChanged();
    }
}

void IMenu::SetMenuCanBeVisible(bool abMenuCanBeVisible) {
    if (bMenuCanBeVisible != abMenuCanBeVisible) {
        bMenuCanBeVisible = abMenuCanBeVisible;
        OnMenuDisplayStateChanged();
    }
}

bool IMenu::IsMenuDisplayEnabled() const {
    return bPassesTopMenuTest && bMenuCanBeVisible;
}

bool IMenu::CanAdvanceMovie(bool abPauseMenuShowing) const {
    return !abPauseMenuShowing || ucDepthPriority >= 11 || (uiMenuFlags & 0x100000) > 0;
}

void IMenu::ShutdownRendering() {
    if (pUIMovie)
        pUIMovie->ShutdownRendering(false);
}

bool IMenu::IsShutdownRenderingComplete() {
    if (pUIMovie)
        return pUIMovie->IsShutdownRenderingComplete();
    return true;
}

bool IMenu::PassesRenderConditionText(MENU_RENDER_CONTEXT aeReason, const BSFixedString &arCustomRendererName) const {
    bool bpassesTest = false;
    switch (aeReason) {
    case MRC_MENU_DELETE:
    case MRC_PRE_DISPLAY:
    case MRC_POST_DISPLAY:
        bpassesTest = true;
        break;
    case MRC_RENDER_SCREENSPACE:
        if (bHasDoneFirstAdvanceMovie && !CheckFlags(0x8000)) {
            bpassesTest = true;
            if (UI::QInstance().UseFreezeFrameDuringGamePause()) {
                if (UI::QInstance().GetMenuOpen(InterfaceStrings::QPauseMenu()) && CheckFlags(0x2000000)
                    && !UI::QInstance().QFreezeFrameScreenshotReady())
                    bpassesTest = false;
            }
        } else {
            bpassesTest = false;
        }
        break;
    case MRC_RENDER_COPYQUADS:
        if (bPassesTopMenuTest && bMenuCanBeVisible && bHasDoneFirstAdvanceMovie && bHasQuadsForCumstomRenderer && CheckFlags(0x8000)
            && arCustomRendererName.QLength() && arCustomRendererName == CustomRendererName)
            bpassesTest = true;
        else
            bpassesTest = false;
        break;
    case MRC_RENDER_IMAGESPACE:
        if (bHasDoneFirstAdvanceMovie && CheckFlags(0x8000) && arCustomRendererName.QLength() && arCustomRendererName == CustomRendererName)
            bpassesTest = true;
        else
            bpassesTest = false;
        break;
    case MRC_ENSURE_DISPLAY_MENU_CALLED:
        bpassesTest = AdvanceWithoutRenderCount.Get() > 0;
        break;
    }
    return bpassesTest;
}

UI_MESSAGE_RESULTS IMenu::ProcessMessage(UIMessage &arMessage) {
    switch (arMessage.QType()) {
    case UIMT_SHOW:
    case UIMT_HIDE:
        return UIMR_HANDLED;
    case UIMT_SCALEFORM_EVENT:
        return ProcessScaleformEvent(pUIMovie.GetPtr(), arMessage.QData());
    case UIMT_INVENTORY_UPDATE:
        return UIMR_PASS_ON;
    case UIMT_UPDATE_CONTROLLER:
        RefreshPlatform();
        return UIMR_PASS_ON;
    default:
        return UIMR_PASS_ON;
    }
}

bool IMenu::CanHandleWhenDisabled(const ButtonEvent *apButtonEvent) {
    return false;
}

void IMenu::SetCaptureThreadID() {
    if (pUIMovie) {
        pUIMovie->SetCaptureThread(Scaleform::GetCurrentThreadId());
        pUIMovie->GetHeap()->AssignToCurrentThread();
    }
}

void IMenu::CacheShaderFXQuadsForRenderer() {
    bHasQuadsForCumstomRenderer = CacheShaderFXQuadsForRenderer_Impl();
}

void IMenu::SetMenuCodeObject(Scaleform::GFx::Movie &arMovie, const char *apMenuObjPath) {
    arMovie.GetVariable(&MenuObj, apMenuObjPath);
    RegisterCodeObject(arMovie, MenuObj);
}

void IMenu::RefreshPlatform() {
    bool bgamepadConnected = BSInputDeviceManager::QInstance().QUsingGamepad();
    Scaleform::GFx::Value platformInfo[2];
    if (bgamepadConnected)
        platformInfo[0].SetUInt(1);
    else
        platformInfo[0].SetUInt(0);
    platformInfo[1].SetBoolean(false);
    if (!MenuObj.IsUndefined() && MenuObj.HasMember("SetPlatform"))
        MenuObj.Invoke("SetPlatform", 0, platformInfo, 2);
    if (CheckFlags(0x400)) {
        if (bgamepadConnected) {
            uiMenuFlags &= ~0x4;
            UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QCursorMenu(), UIMT_HIDE);
        } else {
            SetFlag(4);
            bool b = UI::QInstance().GetMenuOpen(InterfaceStrings::QCursorMenu());
            UIMessageQueue *queue = &UIMessageQueue::QInstance();
            if (b)
                queue->AddMessage(InterfaceStrings::QCursorMenu(), UIMT_UPDATE);
            else
                queue->AddMessage(InterfaceStrings::QCursorMenu(), UIMT_SHOW);
        }
    }
}

#ifdef BETAVERSION
void IMenu::DisplayDebugText(IDebugText &arIDebugText) {}
#endif
