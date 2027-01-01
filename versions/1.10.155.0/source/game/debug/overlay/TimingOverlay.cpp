#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstpoint2.h"
#include "bscore/bsttuple.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsmain/bstexturearray.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bsmenu/menucursor.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystemmonitor/bsperfbudgetmanager.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/timingoverlay.local.h"
#include "game/debug/overlay/widgettabgroup.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "scaleform/gfx/as3/obj/as3_obj_qname.h"
#include "scaleform/kernel/sf_threads.h"

namespace BSOverlayInput { const BSFixedString &F1(); }
namespace BSOverlayInput { const BSFixedString &F2(); }
namespace BSOverlayInput { const BSFixedString &F3(); }
namespace BSOverlayInput { const BSFixedString &LTrigger(); }
namespace BSOverlayInput { const BSFixedString &RTrigger(); }
namespace BSPerfBudget { bool GetBudget(const char *apName, float &arBudget); }
namespace BSPerfBudget { void ProcessData(const BSPerfBudget::TYPE, BSPerfBudget::Functor &, bool); }
namespace BSPerfBudget { void UnregisterSink(const BSPerfBudget::TYPE, BSTEventSink<BSPerfBudget::FrameCaptured> *); }
extern SettingT<DPageSettingCollection> iStartPosX;
extern SettingT<DPageSettingCollection> iStartPosY;
namespace BSGraphics { extern BSGraphics::RenderTargetManager gRenderTargetManager; }
namespace BSOverlayInput { const BSFixedString &F1(); }
namespace BSOverlayInput { const BSFixedString &F2(); }
namespace BSOverlayInput { const BSFixedString &F3(); }
namespace BSOverlayInput { const BSFixedString &LTrigger(); }
namespace BSOverlayInput { const BSFixedString &RTrigger(); }
namespace BSPerfBudget { bool GetBudget(const char *apName, float &arBudget); }
namespace BSPerfBudget { void ProcessData(const BSPerfBudget::TYPE, BSPerfBudget::Functor &, bool); }
namespace BSPerfBudget { void UnregisterSink(const BSPerfBudget::TYPE, BSTEventSink<BSPerfBudget::FrameCaptured> *); }
#undef BS_FILE
#define BS_FILE "Debug\\Overlay\\TimingOverlay.cpp"
int iUpdate = 0;
PerfRow::ColumnData PerfRow::ColumnA[] = {
    {250, "Category"},
    {40, "Time"},
    {40, "Budget"},
    {40, "Over"},
    {40, "Max"},
    {40, "Subs"},
};
const unsigned int TelemetryFunctor::StackSizeC = 64;
const char *TimingOverlay::pTabNameA[] = {"History", "Telem (CPU)", "Telem (GPU)", "Threads"};
const unsigned int TimingOverlay::REGWIDTH = 640;
const unsigned int TimingOverlay::REGHEIGHT = 300;
const unsigned int TimingOverlay::LEFTX = 2;

SettingT<DPageSettingCollection> GraphTab::fMinFPS("fMinFPS:TIMING", 15.0f);

SettingT<DPageSettingCollection> GraphTab::fMaxFPS("fMaxFPS:TIMING", 70.0f);

void PerfRow::Clear() {
    pName[0] = '\0';
    Time = 0.0f;
    Budget = 0.0f;
    Max = -1.0f;
    ContainsSubs = false;
    NewName = true;
}

void PerfRow::SetData(const char *apName, float aTime, unsigned int aContainsSubs) {
    if (apName) {
        BSstrcpy(pName, sizeof(pName), apName);
        BSPerfBudget::GetBudget(pName, Budget);
        Max = -1.0f;
        if (aContainsSubs)
            ContainsSubs = true;
        NewName = true;
    }
    Time = aTime;
}

void PerfRow::SetTime(float aTime) {
    Time = aTime;
}

void PerfRow::SetMaxTime(float aMaxTime) {
    Max = aMaxTime;
}

void PerfRow::SetContainsSubs(bool aContainsSubs) {
    ContainsSubs = aContainsSubs;
}

IBSTextWidget *PerfRow::GetWidget(PERF_COLUMN aeColumn) const {
    return pWidgetA[aeColumn];
}

const char *PerfRow::QName() const {
    return pName;
}

float PerfRow::QTime() const {
    return Time;
}

bool PerfRow::QContainsSubs() const {
    return ContainsSubs;
}

void PerfRow::ResetMax() {
    Max = -1.0f;
    pWidgetA[PC_MAX]->SetText("0.0", false);
}

void PerfRow::RemoveAll(BSGUIOverlay &arOverlay, WidgetTabGroup::Tab &arTab) {
    for (IBSTextWidget *pw : pWidgetA) {
        arTab.RemoveWidget(pw);
        arOverlay.RemoveWidget(pw);
    }
}

// The data of each frame is read when it has been captured.
BSEventNotifyControl TelemetryFunctor::ProcessEvent(const BSPerfBudget::FrameCaptured &, BSTEventSource<BSPerfBudget::FrameCaptured> *) {
    if (Enabled)
        BSPerfBudget::ProcessData(eType, *this, false);
    return Continue;
}

TelemetryFunctor::~TelemetryFunctor() {
    BSPerfBudget::UnregisterSink(eType, this);
}

void TelemetryFunctor::SetEnabled(bool aEnabled) {
    Enabled = aEnabled;
}

void TelemetryFunctor::SetFrameOffset(unsigned int aOffset) {
    FrameOffset = aOffset;
}

float TelemetryFunctor::GetFrameTime(unsigned int aIndex) {
    return aIndex < ARRAYSIZE(FrameTimeA) ? FrameTimeA[aIndex] : 0.0f;
}

const float TelemetryFunctor::QCatTime() const {
    return CatTime;
}

const char *TelemetryFunctor::QCatName() const {
    return StackDepth > 0 ? CatStackA[StackDepth - 1].QString() : "";
}

const BSTHashMap<BSFixedString, BSTTuple<unsigned char, float> > &TelemetryFunctor::QCatDataMap() const {
    return CatDataM;
}

void TelemetryFunctor::PushCat(const char *apName) {
    BSASSERT(715, StackDepth < StackSizeC, "Stack Overflow");
    CatStackA.Add(apName);
    ++StackDepth;
}

void TelemetryFunctor::PopCat() {
    BSASSERT(723, StackDepth > 0, "Stack Underflow");
    CatStackA.RemoveLast();
    --StackDepth;
}

const unsigned int TelemetryFunctor::QStackDepth() const {
    return StackDepth;
}

const unsigned char TelemetryFunctor::QCatCount() const {
    return CatCount;
}

unsigned int TelemetryTab::QMaxFrames() const {
    return 20;
}

int TelemetryTab::QFrameOffset() const {
    return iFrameOffset;
}

void TelemetryTab::ResetSelection() {
    if (iSelection.Int() != 0) {
        iSelection = 0;
        ++iUpdate;
    }
}

void TelemetryTab::PushCategory() {
    const PerfRow *prow = PerfRowA[iSelection.Int()];
    BSASSERT(781, prow, "null ptr");
    if (prow->QContainsSubs()) {
        MyFunctor.PushCat(prow->QName());
        ResetRows();
        BSPerfBudget::ProcessData(eType, MyFunctor, false);
    }
}

void TelemetryTab::ResetMaxes() {
    for (PerfRow *row : PerfRowA)
        row->ResetMax();
}

SettingT<DPageSettingCollection> TelemetryTab::fMinTime("fMinTelemetryTime:TIMING", 2.0f);

SettingT<DPageSettingCollection> TelemetryTab::fMaxTime("fMaxTelemetryTime:TIMING", 40.0f);

SettingT<DPageSettingCollection> TelemetryTab::fScaleTime("fScaleTelemetryTime:TIMING", 0.2f);

SettingT<DPageSettingCollection> TelemetryTab::iSelection("iSelection:TIMING", 0);

int TelemetryTab::ClampSelection(int aiValue) {
    if (aiValue < 0) {
        aiValue = 0;
    } else {
        int imaxSize = PerfRowA.QSize();
        if (aiValue >= imaxSize)
            aiValue = imaxSize - 1;
    }
    return aiValue;
}

ThreadsTab::ThreadsTab(BSGUIOverlay &, const BSGUIWidget::Info &) {
}

WidgetTabGroup::Tab *TimingOverlay::QCurrentTab() const {
    return pTabGroup->QCurrentTab();
}

TimingOverlay::TABID TimingOverlay::QCurrentTabIndex() const {
    return static_cast<TABID>(pTabGroup->QCurrentTabIndex());
}

void TimingOverlay::SetFPSText() {
    char tempStringA[32];
    BSsprintf(tempStringA, sizeof(tempStringA), "Frame: %.1f (%.1fms)", fAverageFPS, fAverageTimeMs);
    pFPS->SetText(tempStringA, false);

    if (fAverageCpuFPS == 0.0f)
        BSsprintf(tempStringA, sizeof(tempStringA), "CPU: -");
    else
        BSsprintf(tempStringA, sizeof(tempStringA), "CPU: %.1f (%.1fms)", fAverageCpuFPS, fAverageCpuTimeMs);
    pCpuFPS->SetText(tempStringA, false);

    if (fAverageGpuFPS == 0.0f)
        BSsprintf(tempStringA, sizeof(tempStringA), "GPU: -");
    else
        BSsprintf(tempStringA, sizeof(tempStringA), "GPU: %.1f (%.1fms)", fAverageGpuFPS, fAverageGpuTimeMs);
    pGpuFPS->SetText(tempStringA, false);

    BSsprintf(tempStringA, sizeof(tempStringA), "DR: w:%.2f h:%.2f", BSGraphics::gRenderTargetManager.QGetDynamicWidthRatio(),
              BSGraphics::gRenderTargetManager.QGetDynamicHeightRatio());
    pDRRatios->SetText(tempStringA, false);
}

const BSFixedString TimingOverlay::NameS("Timing");

SettingT<DPageSettingCollection> TimingOverlay::CurrentTab("uCurrentTab:TIMING", 0u);

SettingT<DPageSettingCollection> TimingOverlay::fFrequency("fFrequency:TIMING", 1.0f);

SettingT<DPageSettingCollection> TimingOverlay::iStartPosX("iX:TIMING", -1);

SettingT<DPageSettingCollection> TimingOverlay::iStartPosY("iY:TIMING", 30);

SettingT<DPageSettingCollection> TimingOverlay::bMinimizedINI("bMinimized:TIMING", true);

BasicOverlay::CInfo TimingOverlay::CreateInfo(TimingOverlay::NameS, BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(REGWIDTH, REGHEIGHT));

AutoRegisterCreator<TimingOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerTimingOverlay(TimingOverlay::NameS);

TimingOverlay::~TimingOverlay() {
    delete pTabGroup;
}

void TimingOverlay::DoSetPosition() {
    iStartPosX.IntR() = QInfo().Position.x;
    iStartPosY.IntR() = QInfo().Position.y;
}

void TimingOverlay::ProcessInput(const BSFixedString &arEvent) {
    bool bhandled = false;
    if (BSOverlayInput::F1() == arEvent) {
        SetCurrentTab(T_HISTORY);
        bhandled = true;
    }
    if (BSOverlayInput::F2() == arEvent) {
        SetCurrentTab(T_TELEMETRY_CPU);
        bhandled = true;
    }
    if (BSOverlayInput::F3() == arEvent) {
        SetCurrentTab(T_THREADS);
        bhandled = true;
    }
    if (BSOverlayInput::LTrigger() == arEvent) {
        unsigned int index = QCurrentTabIndex();
        if (index > 0)
            SetCurrentTab(index - 1);
        bhandled = true;
    }
    if (BSOverlayInput::RTrigger() == arEvent) {
        unsigned int index = QCurrentTabIndex();
        if (index < T_COUNT)
            SetCurrentTab(index + 1);
        bhandled = true;
    }
    if (!bhandled) {
        bhandled = pTabGroup->ProcessInput(arEvent);
        if (!bhandled)
            BasicOverlay::ProcessInput(arEvent);
    }
}

void TimingOverlay::ShowHide() {
    bool bmin = QMinimized();
    bMinimizedINI.BoolR() = bmin;
    pTabGroup->ShowHide(!bmin);
}

void TimingOverlay::CalcDimensions(BSTPoint2<unsigned int> &arSize) {
    arSize = QSize();
    unsigned int h = uiMINHEIGHT;
    if (!QMinimized()) {
        switch (QCurrentTabIndex()) {
        case T_HISTORY:
            break;
        case T_TELEMETRY_CPU:
        case T_TELEMETRY_GPU:
            h = arSize.y + 170;
            break;
        default:
            h = arSize.y;
            break;
        }
    }
    arSize.y = h;
}

void TimingOverlay::Update() {
    BasicOverlay::Update();
    if (QShown()) {
        SetFPS();
        pTabGroup->Update();
    }
}

void TimingOverlay::SetCurrentTab(unsigned int aIndex) {
    CurrentTab.UIntR() = aIndex;
    pTabGroup->SetCurrentTabIndex(aIndex);
    SetSize();

    TelemetryTab *ptab = static_cast<TelemetryTab *>(QCurrentTab());
    ptab->ResetSelection();
}
