#include <functional>
#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.inl"
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstevent.h"
#include "bscore/bstpoint2.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bsmain/bstexturearray.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/bsoverlaymanager.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibsgraphwidget.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptevents.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstsmartpointer.h"
#include "bssystemmonitor/bsperfbudgetmanager.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/deferreddeleteroverlay.local.h"
#include "game/debug/overlay/papyrusoverlay.h"
#include "game/debug/overlay/papyrusoverlay.local.h"
#include "game/debug/overlay/widgettabgroup.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "game/script/bgsgamescriptevents.h"
#include "game/script/bgsgamevm.h"
#include "scaleform/gfx/as3/obj/as3_obj_qname.h"
#include "scaleform/kernel/sf_string.h"

#undef BS_FILE
#define BS_FILE "debug\\Overlay\\PapyrusOverlay.cpp"

SettingT<INISettingCollection> sPapyrusLogOverlayDefault("sPapyrusLogOverlayDefault:Papyrus", "Papyrus");

namespace PapyrusOverlayInternal {

template <class Functor>
void LogCache::ForEach(const Functor &aFunctor) const {
    BSAutoLock<BSSpinLock> autoLock(LogLinesLock);
    unsigned int uicurLine = uiCurrentLogTop;
    BSContainer::ForEachResult eretVal = BSContainer::Continue;
    for (unsigned int uicount = 0; uicount < uiCurLogLineCount && eretVal == BSContainer::Continue; ++uicount) {
        eretVal = aFunctor(LogLinesA[uicurLine].sLine, LogLinesA[uicurLine].eSeverity);
        if (uicurLine == 0)
            uicurLine = 20;
        --uicurLine;
    }
}

}  // namespace PapyrusOverlayInternal

namespace LogOverlayInternal {

static const BSFixedString sOverlayType("PapyrusLog");

static const unsigned int uiErrorColorsC[] = {0xFF00FF00, 0xFFFFFF00, 0xFFFF0000, 0xFFFFFFFF};
static const unsigned int uiFontSizeC = 10;
static const unsigned int uiLineSpacingC = 2;
static const unsigned int uiLineHeightC = uiFontSizeC + uiLineSpacingC;
static const unsigned int uiLineCountC = 20;
static const unsigned int uiMinimizedLineCountC = 5;
static const unsigned int uiWindowWidthC = 1000;

static const unsigned int uiHeaderTopC = BasicOverlay::uiBUTTONH;

static const unsigned int uiHeaderHeightC = BSMAX(uiFontSizeC, BasicOverlay::uiBUTTONH);

static const unsigned int uiTextBoxTopC = uiHeaderTopC + uiHeaderHeightC + uiLineSpacingC;

static const BSTPoint2<unsigned int> InitialTextBoxPosC(0, uiTextBoxTopC);

static const BSTPoint2<unsigned int> TextBoxSizeC(uiWindowWidthC, uiFontSizeC);

static const BSTPoint2<unsigned int> WindowPosC(10, 10);

static const unsigned int uiWindowHeightC = uiTextBoxTopC + uiLineCountC * uiLineHeightC;

static const BSTPoint2<unsigned int> WindowSizeC(uiWindowWidthC, uiWindowHeightC);

static const BasicOverlay::CInfo CInfoC(sOverlayType, WindowPosC, WindowSizeC);

static const BSTPoint2<unsigned int> TitlePosC(0, 0);

static const unsigned int uiTitleHeightC = BasicOverlay::uiMINHEIGHT;

static const BSTPoint2<unsigned int> TitleSizeC(uiWindowWidthC - 60, uiTitleHeightC);

static const unsigned int uiNextPrevBarTopC = uiHeaderTopC;

static const BSTPoint2<unsigned int> InitialNextPrevBarPosC(0, uiNextPrevBarTopC);

static const unsigned int uiNextPrevButtonWidthC = BasicOverlay::uiBUTTONH;

static const unsigned int uiNextPrevButtonHeightC = BasicOverlay::uiBUTTONH;

static const unsigned int uiNextPrevBarWidthC = uiNextPrevButtonWidthC * 2;

static const BSTPoint2<unsigned int> NextPrevBarSizeC(uiNextPrevBarWidthC, uiNextPrevButtonHeightC);

static const unsigned int uiSelectedLogTextBoxTopC = uiHeaderTopC;

static const unsigned int uiSelectedLogTextBoxLeftC = uiNextPrevBarWidthC + 2;

static const BSTPoint2<unsigned int> InitialSelectedLogTextBoxPosC(uiSelectedLogTextBoxLeftC, uiSelectedLogTextBoxTopC);

static const unsigned int uiSelectedLogTextBoxWidthC = uiWindowWidthC - uiSelectedLogTextBoxLeftC;

static const BSTPoint2<unsigned int> SelectedLogTextBoxSizeC(uiSelectedLogTextBoxWidthC, uiFontSizeC);

static const unsigned int uiMinimizedHeightC = uiTextBoxTopC + uiMinimizedLineCountC * uiLineHeightC;

static const BSTPoint2<unsigned int> MinimizedSizeC(uiWindowWidthC, uiMinimizedHeightC);

enum NextPrevButtonID {
    PREV_LOG_BUTTON = 1,
    NEXT_LOG_BUTTON,
};

AutoRegisterCreator<PapyrusLogOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerPapyrusLogOverlay(sOverlayType);

PapyrusLogOverlay::PapyrusLogOverlay() : BasicOverlay(CInfoC), sCurrentLog(sPapyrusLogOverlayDefault.String()) {
    AutoMemContext tempMemContext(MC_DEBUG_SYSTEM, true, BS_FILE, 285);

    BSGUIWidget::Info widgetInfo(TitlePosC, TitleSizeC);
    pTitle = static_cast<IBSTextWidget *>(AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
    pTitle->SetText("Papyrus Log", false);

    widgetInfo.Position = InitialNextPrevBarPosC;
    widgetInfo.Dimensions = NextPrevBarSizeC;
    pLogButtonBar = static_cast<IBSButtonBar *>(AddWidget(InterfaceStrings::QButtonBarWidget(), widgetInfo));
    BSTArray<IBSButtonBar::ButtonDefinition> buttonDefinitionsA;
    buttonDefinitionsA.Add("<", PREV_LOG_BUTTON);
    buttonDefinitionsA.Add(">", NEXT_LOG_BUTTON);
    BSASSERT(299, buttonDefinitionsA.QSize() == NEXT_LOG_BUTTON, "Button count mismatch");
    pLogButtonBar->SetupButtons(buttonDefinitionsA);
    pLogButtonBar->SetButtonWidth(uiNextPrevButtonWidthC);
    pLogButtonBar->SetPressCallback(&NextPrevLogBarCallback);

    widgetInfo.Position = InitialSelectedLogTextBoxPosC;
    widgetInfo.Dimensions = SelectedLogTextBoxSizeC;
    pSelectedLog = static_cast<IBSTextWidget *>(AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
    pSelectedLog->SetFontSize(uiFontSizeC);
    UpdateSelectedLog();

    LogTextBoxesA.SetSize(uiLineCountC);
    widgetInfo.Position = InitialTextBoxPosC;
    widgetInfo.Dimensions = TextBoxSizeC;
    for (unsigned int uicurLine = QMinimized() ? uiLineCountC - uiMinimizedLineCountC : 0; uicurLine < uiLineCountC; ++uicurLine) {
        LogTextBoxesA[uicurLine] = static_cast<IBSTextWidget *>(AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
        LogTextBoxesA[uicurLine]->SetText("", false);
        LogTextBoxesA[uicurLine]->SetFontSize(uiFontSizeC);
        widgetInfo.Position.y += uiLineHeightC;
    }
}

void PapyrusLogOverlay::SetLine(unsigned int auiLineIndex, const char *asText, BSScript::ErrorLogger::Severity aeSeverity) {
    const unsigned int auiMaxLineC = QMinimized() ? uiMinimizedLineCountC : uiLineCountC;
    if (auiLineIndex < auiMaxLineC) {
        BSAutoLock<BSSpinLock> autoLock(UILock);
        LogTextBoxesA[auiLineIndex]->SetText(asText, false);
        unsigned int uicolor = 0xFFFFFFFF;
        if (aeSeverity < BSScript::ErrorLogger::ERR_COUNT)
            uicolor = uiErrorColorsC[aeSeverity];
        LogTextBoxesA[auiLineIndex]->SetColor(uicolor);
    }
}

void PapyrusLogOverlay::Update() {
    BasicOverlay::Update();
    if (QShown())
        FillWithRecentLines();
}

void PapyrusLogOverlay::ShowHide() {
    for (unsigned int uicurLine = uiMinimizedLineCountC; uicurLine < uiLineCountC; ++uicurLine)
        LogTextBoxesA[uicurLine]->SetVisible(!QMinimized());
}

void PapyrusLogOverlay::CalcDimensions(BSTPoint2<unsigned int> &arSize) {
    arSize = QMinimized() ? MinimizedSizeC : WindowSizeC;
}

void PapyrusLogOverlay::FillWithRecentLines() {
    BSFixedString slogToIterate;
    {
        BSAutoLock<BSSpinLock> autoLock(UILock);
        slogToIterate = sCurrentLog;
    }

    unsigned int uinextLine = QMinimized() ? uiMinimizedLineCountC - 1 : uiLineCountC - 1;
    PapyrusLogDataStore::QInstance().ForEach(slogToIterate,
        [this, &uinextLine](const char *asText, BSScript::ErrorLogger::Severity aeSeverity) -> BSContainer::ForEachResult {
            SetLine(uinextLine, asText, aeSeverity);
            BSContainer::ForEachResult eretVal = BSContainer::Stop;
            if (uinextLine > 0) {
                --uinextLine;
                eretVal = BSContainer::Continue;
            }
            return eretVal;
        });
}

void PapyrusLogOverlay::UpdateSelectedLog() {
    BSStaticStringT<256> sbuffer;
    sbuffer.SPrintF("Log: %s", sCurrentLog.QString());
    pSelectedLog->SetText(sbuffer, false);
}

void PapyrusLogOverlay::NextPrevLogBarCallback(const IBSButtonBar::PressResult &aResult) {
    PapyrusLogOverlay *poverlay = static_cast<PapyrusLogOverlay *>(aResult.pOverlay);
    if (aResult.uiCallbackValue == NEXT_LOG_BUTTON)
        poverlay->NextLog();
    else if (aResult.uiCallbackValue == PREV_LOG_BUTTON)
        poverlay->PrevLog();
}

void PapyrusLogOverlay::NextLog() {
    BSFixedString scurLogCopy;
    {
        BSAutoLock<BSSpinLock> autoLock(UILock);
        scurLogCopy = sCurrentLog;
    }

    BSFixedString snextLog;
    PapyrusLogDataStore::QInstance().GetNextLog(scurLogCopy, snextLog);
    {
        BSAutoLock<BSSpinLock> autoLock(UILock);
        sCurrentLog = snextLog;
        UpdateSelectedLog();
    }
}

void PapyrusLogOverlay::PrevLog() {
    BSFixedString scurLogCopy;
    {
        BSAutoLock<BSSpinLock> autoLock(UILock);
        scurLogCopy = sCurrentLog;
    }

    BSFixedString sprevLog;
    PapyrusLogDataStore::QInstance().GetPrevLog(scurLogCopy, sprevLog);
    {
        BSAutoLock<BSSpinLock> autoLock(UILock);
        sCurrentLog = sprevLog;
        UpdateSelectedLog();
    }
}

}  // namespace LogOverlayInternal

PapyrusLogDataStore::PapyrusLogDataStore() {
    AutoMemContext tempMemContext(MC_DEBUG_SYSTEM, true, BS_FILE, 466);
    BSTSmartPointer<BSScript::IVirtualMachine> pvm;
    QGlobalScriptVM(pvm);
    pvm->RegisterForLogEvent(this);
}

PapyrusLogDataStore::~PapyrusLogDataStore() {
    BSTSmartPointer<BSScript::IVirtualMachine> pvm;
    QGlobalScriptVM(pvm);
    pvm->UnregisterForLogEvent(this);

    for (PapyrusOverlayInternal::LogCache *pcurCache : LogCachesA)
        delete pcurCache;
}

BSEventNotifyControl PapyrusLogDataStore::ProcessEvent(const BSScript::LogEvent &arEvent, BSTEventSource<BSScript::LogEvent> *) {
    AutoMemContext tempMemContext(MC_DEBUG_SYSTEM, true, BS_FILE, 491);
    BSFixedString serrorMsg;
    arEvent.ErrorMsg.GetErrorMsg(serrorMsg);

    BSAutoLock<BSSpinLock> autoLock(DataLock);
    PapyrusOverlayInternal::LogCache *pcache = GetOrCreateLogCache(arEvent.sLogName);
    if (pcache)
        pcache->AddMessage(serrorMsg, arEvent.eSeverity);
    return Continue;
}

void PapyrusLogDataStore::ForEach(const BSFixedString &asLogName,
                                  const std::function<BSContainer::ForEachResult(const char *, BSScript::ErrorLogger::Severity)> &aFunctor) const {
    BSAutoLock<BSSpinLock> autoLock(DataLock);
    const PapyrusOverlayInternal::LogCache *pcache = GetLogCache(asLogName);
    if (pcache)
        pcache->ForEach(aFunctor);
}

void PapyrusLogDataStore::GetNextLog(const BSFixedString &asCurLog, BSFixedString &asNextLog) const {
    asNextLog = asCurLog;

    BSAutoLock<BSSpinLock> autoLock(DataLock);
    unsigned int uiindex = FindLogCache(asCurLog);
    if (uiindex != 0xFFFFFFFF) {
        uiindex = (uiindex + 1) % LogCachesA.QSize();
        asNextLog = LogCachesA[uiindex]->QName();
    } else if (LogCachesA.QSize() > 0) {
        asNextLog = LogCachesA[0]->QName();
    }
}

void PapyrusLogDataStore::GetPrevLog(const BSFixedString &asCurLog, BSFixedString &asPrevLog) const {
    asPrevLog = asCurLog;

    BSAutoLock<BSSpinLock> autoLock(DataLock);
    unsigned int uiindex = FindLogCache(asCurLog);
    if (uiindex != 0xFFFFFFFF) {
        if (uiindex == 0)
            uiindex = LogCachesA.QSize();
        --uiindex;
        asPrevLog = LogCachesA[uiindex]->QName();
    } else if (LogCachesA.QSize() > 0) {
        asPrevLog = LogCachesA[0]->QName();
    }
}

PapyrusOverlayInternal::LogCache *PapyrusLogDataStore::GetOrCreateLogCache(const BSFixedString &asLogName) {
    PapyrusOverlayInternal::LogCache *pretVal = GetLogCache(asLogName);
    if (!pretVal) {
        pretVal = new PapyrusOverlayInternal::LogCache(asLogName);
        SortedInsert(LogCachesA, pretVal, [](PapyrusOverlayInternal::LogCache *apItem1, PapyrusOverlayInternal::LogCache *apItem2) -> int {
            return BSstricmp(apItem1->QName().QString(), apItem2->QName().QString());
        });
    }
    return pretVal;
}

PapyrusOverlayInternal::LogCache *PapyrusLogDataStore::GetLogCache(const BSFixedString &asLogName) {
    PapyrusOverlayInternal::LogCache *pretVal = nullptr;
    unsigned int uiindex = FindLogCache(asLogName);
    if (uiindex != 0xFFFFFFFF)
        pretVal = LogCachesA[uiindex];
    return pretVal;
}

const PapyrusOverlayInternal::LogCache *PapyrusLogDataStore::GetLogCache(const BSFixedString &asLogName) const {
    const PapyrusOverlayInternal::LogCache *pretVal = nullptr;
    unsigned int uiindex = FindLogCache(asLogName);
    if (uiindex != 0xFFFFFFFF)
        pretVal = LogCachesA[uiindex];
    return pretVal;
}

unsigned int PapyrusLogDataStore::FindLogCache(const BSFixedString &asLogName) const {
    return SortedFind(LogCachesA, asLogName, [](const BSFixedString &asName, PapyrusOverlayInternal::LogCache *apItem) -> int {
        return BSstricmp(asName.QString(), apItem->QName().QString());
    });
}

namespace PapyrusStatsInternal {

const float GraphTab::fGraphXMinC = 0.0f;
const float GraphTab::fGraphYMinC = 0.0f;
const float GraphTab::fGraphXMaxC = 1.0f;
const float GraphTab::fGraphYMaxC = 1.0f;
const float GraphTab::fXSectionCountC = 4.0f;
const float GraphTab::fYSectionCountC = 4.0f;

GraphTab::GraphTab(BSGUIOverlay &arOverlay, const BSGUIWidget::Info &arInfo) {
    AutoMemContext tempMemContext(MC_DEBUG_SYSTEM, true, BS_FILE, 674);
    pGraph = static_cast<IBSGraphWidget *>(arOverlay.AddWidget(InterfaceStrings::QGraphWidget(), arInfo));
    Add(pGraph);
    pGraph->SetExtents(fGraphXMaxC, fGraphXMinC, (fGraphXMaxC - fGraphXMinC) / fXSectionCountC,
                       fGraphYMaxC, fGraphYMinC, (fGraphYMaxC - fGraphYMinC) / fYSectionCountC);
    pGraph->SetDrawBackground(true, false, true);
    pGraph->SetShowLabels(false, false);
}

unsigned int GraphTab::AddDataGroup(float afMin, float afMax, unsigned int auiSampleCount, unsigned int auiColor) {
    unsigned int uiretVal = kDataGroups.QSize();
    kDataGroups.Add(GraphData(afMin, afMax, auiSampleCount, auiColor));
    return uiretVal;
}

void GraphTab::AddFrame(unsigned int auiGroupID, float afValue) {
    if (auiGroupID < kDataGroups.QSize())
        kDataGroups[auiGroupID].AddFrame(afValue);
}

float GraphTab::GetGroupMaxDataValue(unsigned int auiGroupID) const {
    float fretVal = 0.0f;
    if (auiGroupID < kDataGroups.QSize())
        fretVal = kDataGroups[auiGroupID].QMaxDataValue();
    return fretVal;
}

void GraphTab::ResetGroupMaxDataValue(unsigned int auiGroupID) {
    if (auiGroupID < kDataGroups.QSize())
        kDataGroups[auiGroupID].ResetMaxDataValue();
}

float GraphTab::GetGroupLastDataValue(unsigned int auiGroupID) const {
    float fretVal = 0.0f;
    if (auiGroupID < kDataGroups.QSize())
        fretVal = kDataGroups[auiGroupID].QLastDataValue();
    return fretVal;
}

void GraphTab::Draw() {
    pGraph->Clear();
    for (unsigned int uicurData = 0; uicurData < kDataGroups.QSize(); ++uicurData)
        kDataGroups[uicurData].Draw(*pGraph);
}

GraphTab::GraphData::GraphData(float afMin, float afMax, unsigned int auiSampleCount, unsigned int auiColor)
    : fMin(afMin), fMax(afMax), uiColor(auiColor), fMaxDataValue(0.0f), fLastDataValue(0.0f) {
    float fxCoordMult = 1.0f / auiSampleCount;
    kGraphPoints.SetSize(auiSampleCount);
    for (unsigned int uicurPoint = 0; uicurPoint < auiSampleCount; ++uicurPoint)
        kGraphPoints[uicurPoint] = BSTPoint2<float>(uicurPoint * fxCoordMult, 0.0f);
}

void GraphTab::GraphData::AddFrame(float afValue) {
    for (unsigned int uicurItem = 1; uicurItem < kGraphPoints.QSize(); ++uicurItem)
    {
        const BSTPoint2<float> &rpoint = kGraphPoints[uicurItem];
        kGraphPoints[uicurItem - 1].y = rpoint.y;
    }

    fMaxDataValue = BSMAX(afValue, fMaxDataValue);
    fLastDataValue = afValue;

    BSClamp(afValue, fMin, fMax);
    kGraphPoints[kGraphPoints.QSize() - 1].y = afValue / (fMax - fMin);
}

void GraphTab::GraphData::Draw(IBSGraphWidget &arGraph) const {
    arGraph.SetLineColor(uiColor);
    arGraph.PlotLine(kGraphPoints);
}

SettingT<DPageSettingCollection> PapyrusStatsOverlay::iMaxTimersINI("iMaxTimers:PAPYRUS", 50);

SettingT<DPageSettingCollection> PapyrusStatsOverlay::iTimersSamplesINI("iTimersSamples:PAPYRUS", 100);

SettingT<DPageSettingCollection> PapyrusStatsOverlay::iMaxRunningStacksINI("iMaxRunningStacks:PAPYRUS", 100);

SettingT<DPageSettingCollection> PapyrusStatsOverlay::iRunningStacksSamplesINI("iRunningStacksSamples:PAPYRUS", 100);

SettingT<DPageSettingCollection> PapyrusStatsOverlay::iMaxSuspendedStacksINI("iMaxSuspendedStacks:PAPYRUS", 100);

SettingT<DPageSettingCollection> PapyrusStatsOverlay::iSuspendedStacksSamplesINI("iSuspendedStacksSamples:PAPYRUS", 100);

SettingT<DPageSettingCollection> PapyrusStatsOverlay::iMaxFunctionMsgsINI("iMaxFunctionMsgs:PAPYRUS", 100);

SettingT<DPageSettingCollection> PapyrusStatsOverlay::iFunctionMsgsSamplesINI("iFunctionMsgsSamples:PAPYRUS", 100);

SettingT<DPageSettingCollection> PapyrusStatsOverlay::iMaxPageMemoryINI("iMaxPageMemory:PAPYRUS", 153600);

SettingT<DPageSettingCollection> PapyrusStatsOverlay::iPageMemorySamplesINI("iPageMemorySamples:PAPYRUS", 100);

SettingT<DPageSettingCollection> PapyrusStatsOverlay::iMaxPersistINI("iMaxPersist:PAPYRUS", 1000);

SettingT<DPageSettingCollection> PapyrusStatsOverlay::iPersistSamplesINI("iPersistSamples:PAPYRUS", 100);

SettingT<DPageSettingCollection> PapyrusStatsOverlay::iMaxDetachedObjINI("iMaxDetachedObj:PAPYRUS", 100);

SettingT<DPageSettingCollection> PapyrusStatsOverlay::iDetachedObjSamplesINI("iDetachedObjSamples:PAPYRUS", 100);

SettingT<DPageSettingCollection> PapyrusStatsOverlay::iMaxLOSEventINI("iMaxLOSEvent:PAPYRUS", 100);

SettingT<DPageSettingCollection> PapyrusStatsOverlay::iLOSEventSamplesINI("iLOSEventSamples:PAPYRUS", 100);

SettingT<DPageSettingCollection> PapyrusStatsOverlay::iMaxDistanceEventINI("iMaxDistanceEvent:PAPYRUS", 100);

SettingT<DPageSettingCollection> PapyrusStatsOverlay::iDistanceEventSamplesINI("iDistanceEventSamples:PAPYRUS", 100);

const BSFixedString PapyrusStatsOverlay::sOverlayType("PapyrusStats");

const unsigned int PapyrusStatsOverlay::uiWindowTopC = LogOverlayInternal::uiWindowHeightC + 20;

const unsigned int PapyrusStatsOverlay::uiWindowLeftC = 10;

const BSTPoint2<unsigned int> PapyrusStatsOverlay::kWindowPosC(uiWindowLeftC, uiWindowTopC);

const unsigned int PapyrusStatsOverlay::uiWindowHeightC = 300;

const unsigned int PapyrusStatsOverlay::uiWindowWidthC = 700;

const BSTPoint2<unsigned int> PapyrusStatsOverlay::kWindowSizeC(uiWindowWidthC, uiWindowHeightC);

const BasicOverlay::CInfo PapyrusStatsOverlay::kCInfoC(sOverlayType, kWindowPosC, kWindowSizeC);

const unsigned int PapyrusStatsOverlay::uiResetMaxBtnIDC = 1;

const unsigned int PapyrusStatsOverlay::uiTitleBarBtnTopC = 0;

const unsigned int PapyrusStatsOverlay::uiTitleBarBtnLeftC = 0;

const BSTPoint2<unsigned int> PapyrusStatsOverlay::kTitleBarBtnInitialPosC(uiTitleBarBtnLeftC, uiTitleBarBtnTopC);

const unsigned int PapyrusStatsOverlay::uiTitleBarBtnHeightC = BasicOverlay::uiMINHEIGHT;

const unsigned int PapyrusStatsOverlay::uiTitleBarBtnWidthC = 100;

const BSTPoint2<unsigned int> PapyrusStatsOverlay::kTitleBarBtnSizeC(uiTitleBarBtnWidthC, uiTitleBarBtnHeightC);

// The buttons of this overlay, and those that minimize, move and close it.
const unsigned int PapyrusStatsOverlay::uiAllTitleBarButtonsWidthC = uiTitleBarBtnWidthC + 60;

const unsigned int PapyrusStatsOverlay::uiStatusLineTopC = 0;

const unsigned int PapyrusStatsOverlay::uiStatusLineLeftC = uiTitleBarBtnLeftC + uiTitleBarBtnWidthC;

const BSTPoint2<unsigned int> PapyrusStatsOverlay::kStatusLinePosC(uiStatusLineLeftC, uiStatusLineTopC);

const unsigned int PapyrusStatsOverlay::uiStatusLineHeightC = BasicOverlay::uiMINHEIGHT;

const unsigned int PapyrusStatsOverlay::uiStatusLineWidthC = uiWindowWidthC - uiAllTitleBarButtonsWidthC;

const BSTPoint2<unsigned int> PapyrusStatsOverlay::kStatusLineSizeC(uiStatusLineWidthC, uiStatusLineHeightC);

const unsigned int PapyrusStatsOverlay::uiTabCtrlTopC = uiStatusLineTopC + uiStatusLineHeightC;

const unsigned int PapyrusStatsOverlay::uiTabCtrlLeftC = 0;

const BSTPoint2<unsigned int> PapyrusStatsOverlay::kTabCtrlPosC(uiTabCtrlLeftC, uiTabCtrlTopC);

const unsigned int PapyrusStatsOverlay::uiTabCtrlHeightC = uiWindowHeightC - uiStatusLineHeightC;

const unsigned int PapyrusStatsOverlay::uiTabCtrlWidthC = uiWindowWidthC;

const BSTPoint2<unsigned int> PapyrusStatsOverlay::kTabCtrlSizeC(uiTabCtrlWidthC, uiTabCtrlHeightC);

const char *PapyrusStatsOverlay::sTabNamesC[] = {
    "Timers", "Stacks", "Function Msgs", "Page Memory", "Persisted Objs", "Detached Objs", "LOS Events", "Distance Events",
};

const unsigned int PapyrusStatsOverlay::uiGraphCtrlTopC = uiTabCtrlTopC + BasicOverlay::uiBUTTONH;

const unsigned int PapyrusStatsOverlay::uiGraphCtrlLeftC = 0;

const BSTPoint2<unsigned int> PapyrusStatsOverlay::kGraphCtrlPosC(uiGraphCtrlLeftC, uiGraphCtrlTopC);

const unsigned int PapyrusStatsOverlay::uiGraphCtrlHeightC = uiTabCtrlHeightC - BasicOverlay::uiBUTTONH;

const unsigned int PapyrusStatsOverlay::uiGraphCtrlWidthC = uiTabCtrlWidthC;

const BSTPoint2<unsigned int> PapyrusStatsOverlay::kGraphCtrlSizeC(uiGraphCtrlWidthC, uiGraphCtrlHeightC);

const unsigned int PapyrusStatsOverlay::uiTimersGraphColorC = 0xFF00FF00;
const unsigned int PapyrusStatsOverlay::uiRunningStacksGraphColorC = 0xFF00FF00;
const unsigned int PapyrusStatsOverlay::uiSuspendedStacksGraphColorC = 0xFFFFFF00;
const unsigned int PapyrusStatsOverlay::uiFunctionMsgsGraphColorC = 0xFF00FF00;
const unsigned int PapyrusStatsOverlay::uiPageMemoryGraphColorC = 0xFF00FF00;
const unsigned int PapyrusStatsOverlay::uiPersistGraphColorC = 0xFF00FF00;
const unsigned int PapyrusStatsOverlay::uiDetachedObjGraphColorC = 0xFF00FF00;
const unsigned int PapyrusStatsOverlay::uiLOSEventGraphColorC = 0xFF00FF00;
const unsigned int PapyrusStatsOverlay::uiDistanceEventGraphColorC = 0xFF00FF00;

AutoRegisterCreator<PapyrusStatsOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> >
    registerPapyrusStatsOverlay(PapyrusStatsOverlay::sOverlayType);

PapyrusStatsOverlay::PapyrusStatsOverlay()
    : BasicOverlay(kCInfoC),
      pTitleButtonBar(nullptr),
      pStatusLine(nullptr),
      pTabGroup(nullptr),
      uiTimersDataIndex(0),
      uiRunningStacksDataIndex(0),
      uiSuspendedStacksDataIndex(0),
      uiFunctionMsgsDataIndex(0) {
    AutoMemContext tempMemContext(MC_DEBUG_SYSTEM, true, BS_FILE, 1004);

    BSGUIWidget::Info kwidgetInfo(kTitleBarBtnInitialPosC, kTitleBarBtnSizeC);
    kTitleButtons.Add("Reset Max", uiResetMaxBtnIDC);
    pTitleButtonBar = static_cast<IBSButtonBar *>(AddWidget(InterfaceStrings::QButtonBarWidget(), kwidgetInfo));
    pTitleButtonBar->SetupButtons(kTitleButtons);
    pTitleButtonBar->SetButtonWidth(uiTitleBarBtnWidthC);
    pTitleButtonBar->SetPressCallback(&TitleBarButtonCallback);

    kwidgetInfo.Position = kStatusLinePosC;
    kwidgetInfo.Dimensions = kStatusLineSizeC;
    pStatusLine = static_cast<IBSTextWidget *>(AddWidget(InterfaceStrings::QTextWidget(), kwidgetInfo));
    pStatusLine->SetText("Status Here", false);

    kwidgetInfo.Position = kTabCtrlPosC;
    kwidgetInfo.Dimensions = kTabCtrlSizeC;
    pTabGroup = new WidgetTabGroup(kwidgetInfo, this, sTabNamesC, TAB_COUNT);

    kwidgetInfo.Position = kGraphCtrlPosC;
    kwidgetInfo.Dimensions = kGraphCtrlSizeC;

    GraphTab *pnewGraphTab = new GraphTab(*this, kwidgetInfo);
    uiTimersDataIndex = pnewGraphTab->AddDataGroup(0.0f, static_cast<float>(iMaxTimersINI.Int()), iTimersSamplesINI.Int(), uiTimersGraphColorC);
    pTabGroup->Add(pnewGraphTab);

    pnewGraphTab = new GraphTab(*this, kwidgetInfo);
    uiRunningStacksDataIndex = pnewGraphTab->AddDataGroup(0.0f, static_cast<float>(iMaxRunningStacksINI.Int()), iRunningStacksSamplesINI.Int(),
                                                          uiRunningStacksGraphColorC);
    uiSuspendedStacksDataIndex = pnewGraphTab->AddDataGroup(0.0f, static_cast<float>(iMaxSuspendedStacksINI.Int()),
                                                            iSuspendedStacksSamplesINI.Int(), uiSuspendedStacksGraphColorC);
    pTabGroup->Add(pnewGraphTab);

    pnewGraphTab = new GraphTab(*this, kwidgetInfo);
    uiFunctionMsgsDataIndex = pnewGraphTab->AddDataGroup(0.0f, static_cast<float>(iMaxFunctionMsgsINI.Int()), iFunctionMsgsSamplesINI.Int(),
                                                         uiFunctionMsgsGraphColorC);
    pTabGroup->Add(pnewGraphTab);

    pnewGraphTab = new GraphTab(*this, kwidgetInfo);
    uiPageMemoryDataIndex = pnewGraphTab->AddDataGroup(0.0f, static_cast<float>(iMaxPageMemoryINI.Int()), iPageMemorySamplesINI.Int(),
                                                       uiPageMemoryGraphColorC);
    pTabGroup->Add(pnewGraphTab);

    pnewGraphTab = new GraphTab(*this, kwidgetInfo);
    uiPersistDataIndex = pnewGraphTab->AddDataGroup(0.0f, static_cast<float>(iMaxPersistINI.Int()), iPersistSamplesINI.Int(),
                                                    uiPersistGraphColorC);
    pTabGroup->Add(pnewGraphTab);

    pnewGraphTab = new GraphTab(*this, kwidgetInfo);
    uiDetachedObjDataIndex = pnewGraphTab->AddDataGroup(0.0f, static_cast<float>(iMaxDetachedObjINI.Int()), iDetachedObjSamplesINI.Int(),
                                                        uiDetachedObjGraphColorC);
    pTabGroup->Add(pnewGraphTab);

    pnewGraphTab = new GraphTab(*this, kwidgetInfo);
    uiLOSEventDataIndex = pnewGraphTab->AddDataGroup(0.0f, static_cast<float>(iMaxLOSEventINI.Int()), iLOSEventSamplesINI.Int(),
                                                     uiLOSEventGraphColorC);
    pTabGroup->Add(pnewGraphTab);

    pnewGraphTab = new GraphTab(*this, kwidgetInfo);
    uiDistanceEventDataIndex = pnewGraphTab->AddDataGroup(0.0f, static_cast<float>(iMaxDistanceEventINI.Int()), iDistanceEventSamplesINI.Int(),
                                                          uiDistanceEventGraphColorC);
    pTabGroup->Add(pnewGraphTab);

    pTabGroup->SetCurrentTabIndex(TAB_RUNNING_STACKS);

    GameVM::QInstance().RegisterForStatsEvent(this);
    BSTSmartPointer<BSScript::IVirtualMachine> pvm;
    QGlobalScriptVM(pvm);
    pvm->RegisterForStatsEvent(this);
}

BSEventNotifyControl PapyrusStatsOverlay::ProcessEvent(const GameScript::StatsEvent &arEvent, BSTEventSource<GameScript::StatsEvent> *) {
    HandleStatUpdate(arEvent.uiTimersCount, TAB_TIMERS, uiTimersDataIndex);
    HandleStatUpdate(arEvent.uiLOSEventCount, TAB_LOS_EVENTS, uiLOSEventDataIndex);
    HandleStatUpdate(arEvent.uiDistanceEventCount, TAB_DISTANCE_EVENTS, uiDistanceEventDataIndex);
    HandleStatUpdate(arEvent.uiPersistCount, TAB_PERSIST, uiPersistDataIndex);
    HandleStatUpdate(arEvent.uiPageMemSize, TAB_PAGE_MEMORY, uiPageMemoryDataIndex);
    return Continue;
}

BSEventNotifyControl PapyrusStatsOverlay::ProcessEvent(const BSScript::StatsEvent &arEvent, BSTEventSource<BSScript::StatsEvent> *) {
    HandleStatUpdate(arEvent.uiRunningStacksCount, TAB_RUNNING_STACKS, uiRunningStacksDataIndex);
    HandleStatUpdate(arEvent.uiSuspendedStacksCount, TAB_RUNNING_STACKS, uiSuspendedStacksDataIndex);
    HandleStatUpdate(arEvent.uiFunctionMsgCount, TAB_FUNCTION_MSGS, uiFunctionMsgsDataIndex);
    HandleStatUpdate(arEvent.uiDetachedObjectCount, TAB_DETACHED_OBJS, uiDetachedObjDataIndex);
    return Continue;
}

void PapyrusStatsOverlay::Update() {
    BasicOverlay::Update();

    BSAutoLock<BSSpinLock> kautoUILock(kUILock);
    BSAutoLock<BSSpinLock> kautoDataLock(kDataLock);
    if (QShown() && bDirty) {
        GraphTab *pcurTab = static_cast<GraphTab *>(QCurrentTab());
        if (pcurTab) {
            BSStaticStringT<4096> sbuffer;
            switch (QCurrentTabIndex()) {
            case TAB_TIMERS: {
                unsigned int uimax = static_cast<unsigned int>(pcurTab->GetGroupMaxDataValue(uiTimersDataIndex));
                unsigned int uicur = static_cast<unsigned int>(pcurTab->GetGroupLastDataValue(uiTimersDataIndex));
                sbuffer.SPrintF("Timers: %u Max: %u", uicur, uimax);
                break;
            }
            case TAB_RUNNING_STACKS: {
                unsigned int uimaxRunning = static_cast<unsigned int>(pcurTab->GetGroupMaxDataValue(uiRunningStacksDataIndex));
                unsigned int uicurRunning = static_cast<unsigned int>(pcurTab->GetGroupLastDataValue(uiRunningStacksDataIndex));
                unsigned int uimaxSuspended = static_cast<unsigned int>(pcurTab->GetGroupMaxDataValue(uiSuspendedStacksDataIndex));
                unsigned int uicurSuspended = static_cast<unsigned int>(pcurTab->GetGroupLastDataValue(uiSuspendedStacksDataIndex));
                sbuffer.SPrintF("Stacks - Running: %u Max: %u - Suspended: %u Max: %u", uicurRunning, uimaxRunning, uicurSuspended, uimaxSuspended);
                break;
            }
            case TAB_FUNCTION_MSGS: {
                unsigned int uimax = static_cast<unsigned int>(pcurTab->GetGroupMaxDataValue(uiFunctionMsgsDataIndex));
                unsigned int uicur = static_cast<unsigned int>(pcurTab->GetGroupLastDataValue(uiFunctionMsgsDataIndex));
                sbuffer.SPrintF("Function Messages: %u Max: %u", uicur, uimax);
                break;
            }
            case TAB_PAGE_MEMORY: {
                unsigned int uimax = static_cast<unsigned int>(pcurTab->GetGroupMaxDataValue(uiPageMemoryDataIndex));
                unsigned int uicur = static_cast<unsigned int>(pcurTab->GetGroupLastDataValue(uiPageMemoryDataIndex));
                float fmaxInKB = uimax / 1024.0f;
                float fcurInKB = uicur / 1024.0f;
                sbuffer.SPrintF("Page Memory Committed: %.2fKB Max: %.2fKB.", fcurInKB, fmaxInKB);
                break;
            }
            case TAB_PERSIST: {
                unsigned int uimax = static_cast<unsigned int>(pcurTab->GetGroupMaxDataValue(uiPersistDataIndex));
                unsigned int uicur = static_cast<unsigned int>(pcurTab->GetGroupLastDataValue(uiPersistDataIndex));
                sbuffer.SPrintF("Persist Count: %u Max: %u", uicur, uimax);
                break;
            }
            case TAB_DETACHED_OBJS: {
                unsigned int uimax = static_cast<unsigned int>(pcurTab->GetGroupMaxDataValue(uiDetachedObjDataIndex));
                unsigned int uicur = static_cast<unsigned int>(pcurTab->GetGroupLastDataValue(uiDetachedObjDataIndex));
                sbuffer.SPrintF("Detached Object Count: %u Max: %u", uicur, uimax);
                break;
            }
            case TAB_LOS_EVENTS: {
                unsigned int uimax = static_cast<unsigned int>(pcurTab->GetGroupMaxDataValue(uiLOSEventDataIndex));
                unsigned int uicur = static_cast<unsigned int>(pcurTab->GetGroupLastDataValue(uiLOSEventDataIndex));
                sbuffer.SPrintF("LOS Event Count: %u Max: %u", uicur, uimax);
                break;
            }
            case TAB_DISTANCE_EVENTS: {
                unsigned int uimax = static_cast<unsigned int>(pcurTab->GetGroupMaxDataValue(uiDistanceEventDataIndex));
                unsigned int uicur = static_cast<unsigned int>(pcurTab->GetGroupLastDataValue(uiDistanceEventDataIndex));
                sbuffer.SPrintF("Distance Event Count: %u Max: %u", uicur, uimax);
                break;
            }
            default:
                sbuffer = "Bad tab index";
                break;
            }
            pStatusLine->SetText(sbuffer, false);
            pcurTab->Draw();
        }
        bDirty = false;
    }
}

void PapyrusStatsOverlay::ShowHide() {
    BSAutoLock<BSSpinLock> kautoUILock(kUILock);
    pTabGroup->ShowHide(!QMinimized());
}

void PapyrusStatsOverlay::DoClose() {
    BSTSmartPointer<BSGUIOverlay> pthisSmartPtr(this);
    BSOverlayManager::QInstance().RemoveOverlay(pthisSmartPtr);
}

void PapyrusStatsOverlay::SetCurrentTab(unsigned int auiIndex) {
    BSAutoLock<BSSpinLock> kautoUILock(kUILock);
    pTabGroup->SetCurrentTabIndex(auiIndex);

    BSAutoLock<BSSpinLock> kautoDataLock(kDataLock);
    bDirty = true;
}

void PapyrusStatsOverlay::HandleStatUpdate(unsigned int auiNewValue, TabID aeTab, unsigned int auiDataIndex) {
    BSAutoLock<BSSpinLock> kautoUILock(kUILock);
    GraphTab *pgt = static_cast<GraphTab *>(pTabGroup->QTab(aeTab));
    if (pgt)
        pgt->AddFrame(auiDataIndex, static_cast<float>(auiNewValue));

    if (QCurrentTabIndex() == aeTab) {
        BSAutoLock<BSSpinLock> kautoDataLock(kDataLock);
        bDirty = true;
    }
}

void PapyrusStatsOverlay::ResetMax() {
    BSAutoLock<BSSpinLock> kautoUILock(kUILock);
    GraphTab *pcurTab = static_cast<GraphTab *>(QCurrentTab());
    if (pcurTab) {
        switch (QCurrentTabIndex()) {
        case TAB_TIMERS:
            pcurTab->ResetGroupMaxDataValue(uiTimersDataIndex);
            break;
        case TAB_RUNNING_STACKS:
            pcurTab->ResetGroupMaxDataValue(uiRunningStacksDataIndex);
            pcurTab->ResetGroupMaxDataValue(uiSuspendedStacksDataIndex);
            break;
        case TAB_FUNCTION_MSGS:
            pcurTab->ResetGroupMaxDataValue(uiFunctionMsgsDataIndex);
            break;
        case TAB_PAGE_MEMORY:
            pcurTab->ResetGroupMaxDataValue(uiPageMemoryDataIndex);
            break;
        case TAB_PERSIST:
            pcurTab->ResetGroupMaxDataValue(uiPersistDataIndex);
            break;
        case TAB_DETACHED_OBJS:
            pcurTab->ResetGroupMaxDataValue(uiDetachedObjDataIndex);
            break;
        case TAB_LOS_EVENTS:
            pcurTab->ResetGroupMaxDataValue(uiLOSEventDataIndex);
            break;
        case TAB_DISTANCE_EVENTS:
            pcurTab->ResetGroupMaxDataValue(uiDistanceEventDataIndex);
            break;
        }

        BSAutoLock<BSSpinLock> kautoDataLock(kDataLock);
        bDirty = true;
    }
}

void PapyrusStatsOverlay::TitleBarButtonCallback(const IBSButtonBar::PressResult &arResult) {
    switch (arResult.uiCallbackValue) {
    case uiResetMaxBtnIDC:
        static_cast<PapyrusStatsOverlay *>(arResult.pOverlay)->ResetMax();
        break;
    }
}

}  // namespace PapyrusStatsInternal
