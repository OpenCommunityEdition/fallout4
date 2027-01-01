#include "bscore/bstevent.h"
#include "bscore/bstpoint2.h"
#include "bscore/memorymanager.h"
#include "bsmain/bsproceduralgeometry.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/bsoverlaymanager.h"
#include "bsmenu/bstinterpolator.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "game/debug/overlay/debugprocessmemoryproblemoverlay.h"
#include "game/debug/overlay/xdpagesetting.h"

#undef BS_FILE
#define BS_FILE "Debug\\Overlay\\DebugProcessMemoryProblemOverlay.cpp"

namespace {

static AutoRegisterCreator<DebugProcessMemoryProblemOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerDebugPMPOverlay(BSFixedString("PMP"));

SettingT<DPageSettingCollection> iStartPosX("iStartPosX:MEMORY", 100);

SettingT<DPageSettingCollection> iStartPosY("iStartPosY:MEMORY", 100);

SettingT<DPageSettingCollection> bVisible("bVisible:MEMORY", false);

}  // namespace

DebugProcessMemoryProblemOverlay::DebugProcessMemoryProblemOverlay()
    : BSGUIOverlay(BSFixedString("PMP")), pText(nullptr), uiPMPEventColor(0x0000FF00), uiredValue(0x00030000), uigreenValue(0x00000300), fElapsedTime(0.0f),
      bFinished(true), bBeginHide(false) {
    MemoryManager::Instance().RegisterSink(this);

    BSGUIOverlay::Info overlayInfo(BSTPoint2<unsigned int>(iStartPosX.Int(), iStartPosY.Int()), BSTPoint2<unsigned int>(0, 0));
    SetInfo(overlayInfo);

    BSGUIWidget::Info widgetInfo(BSTPoint2<unsigned int>(50, 0), BSTPoint2<unsigned int>(100, 100));
    pText = static_cast<IBSTextWidget *>(AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
    pText->SetText("Never Run", false);
    pText->SetColor(uiPMPEventColor);
}

void DebugProcessMemoryProblemOverlay::Update() {
    SetStatus();
    FadeStatus();
    IncrementHideTime();
    pText->SetColor(uiPMPEventColor);
}

// Red while the memory is cleaned up.
BSEventNotifyControl DebugProcessMemoryProblemOverlay::ProcessEvent(const MemoryManagement::PMPEvent &arEvent, BSTEventSource<MemoryManagement::PMPEvent> *) {
    if (arEvent.eStage == MemoryManagement::PMPEvent::Started) {
        uiPMPEventColor = 0x00FF0000;
        bFinished = false;
    } else {
        bFinished = true;
    }
    return Continue;
}

// From red to green once it is over.
void DebugProcessMemoryProblemOverlay::FadeStatus() {
    if (bFinished && uiPMPEventColor >= 0x10000) {
        uiPMPEventColor += uigreenValue - uiredValue;
        if (uiPMPEventColor < 0x10000) {
            pText->SetText("Fine", false);
            bBeginHide = true;
        }
    }
}

bool DebugProcessMemoryProblemOverlay::QVisible() const {
    return bVisible.Bool();
}

void DebugProcessMemoryProblemOverlay::SetStatus() {
    if (uiPMPEventColor > 0x10000) {
        BSOverlayManager::QInstance().ShowOverlay("PMP0");
        if (!bFinished)
            pText->SetText("Running", false);
        else
            pText->SetText("Recent", false);
    }
}

void DebugProcessMemoryProblemOverlay::IncrementHideTime() {
    if (bBeginHide) {
        fElapsedTime += appTimer.QDeltaSeconds();
        if (fElapsedTime > 10.0f) {
            bBeginHide = false;
            fElapsedTime = 0.0f;
            BSOverlayManager::QInstance().HideOverlay("PMP0");
        }
    }
}
