#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstpoint2.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptevents.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/widgettabgroup.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "game/script/bgsgamescriptevents.h"

class BSGUIOverlay;
class IBSGraphWidget;
class IBSTextWidget;

namespace PapyrusOverlayInternal {

class LogCache {
public:
    struct LogLine {
        char sLine[200];
        BSScript::ErrorLogger::Severity eSeverity;
    };
    static const unsigned int uiMaxLineCountC;
    static const unsigned int uiMaxLineWidthC;
    LogCache(const BSFixedString &asLogName);
    const BSFixedString &QName() const;
    void AddMessage(const BSFixedString &, BSScript::ErrorLogger::Severity);
private:
    void AddSingleLine(const char *asLine, BSScript::ErrorLogger::Severity aeSeverity);
    const BSFixedString sLogName;
    BSSpinLock LogLinesLock;
    PapyrusOverlayInternal::LogCache::LogLine LogLinesA[20];
    unsigned int uiCurrentLogTop;
    unsigned int uiCurLogLineCount;
};

}  // namespace PapyrusOverlayInternal

namespace LogOverlayInternal {

class PapyrusLogOverlay : public BasicOverlay {
    PapyrusLogOverlay(const LogOverlayInternal::PapyrusLogOverlay &);
public:
    PapyrusLogOverlay();
    void SetLine(unsigned int, const char *, BSScript::ErrorLogger::Severity);
protected:
    virtual void Update();
    virtual void ShowHide();
    virtual void CalcDimensions(BSTPoint2<unsigned int> &arSize);
private:
    LogOverlayInternal::PapyrusLogOverlay &operator=(const LogOverlayInternal::PapyrusLogOverlay &);
    void FillWithRecentLines();
    void UpdateSelectedLog();
    static void NextPrevLogBarCallback(const IBSButtonBar::PressResult &aResult);
    void NextLog();
    void PrevLog();
    BSSpinLock UILock;
    BSFixedString sCurrentLog;
    IBSTextWidget *pTitle;
    IBSTextWidget *pSelectedLog;
    IBSButtonBar *pLogButtonBar;
    BSTArray<IBSTextWidget *> LogTextBoxesA;
};

}  // namespace LogOverlayInternal

namespace PapyrusStatsInternal {

class GraphTab : public WidgetTabGroup::Tab {
public:
    class GraphData {
    public:
        GraphData(float afMin, float afMax, unsigned int auiSampleCount, unsigned int auiColor);
        float QMaxDataValue() const;
        void ResetMaxDataValue();
        float QLastDataValue() const;
        void AddFrame(float afValue);
        void Draw(IBSGraphWidget &arGraph) const;
    private:
        float fMin;
        float fMax;
        unsigned int uiColor;
        BSTArray<BSTPoint2<float> > kGraphPoints;
        float fMaxDataValue;
        float fLastDataValue;
    };
    GraphTab(BSGUIOverlay &, const BSGUIWidget::Info &);
    unsigned int AddDataGroup(float afMin, float afMax, unsigned int auiSampleCount, unsigned int auiColor);
    void AddFrame(unsigned int auiGroupID, float afValue);
    float GetGroupMaxDataValue(unsigned int auiGroupID) const;
    void ResetGroupMaxDataValue(unsigned int auiGroupID);
    float GetGroupLastDataValue(unsigned int auiGroupID) const;
    void Draw();
private:
    static const float fGraphXMinC;
    static const float fGraphYMinC;
    static const float fGraphXMaxC;
    static const float fGraphYMaxC;
    static const float fXSectionCountC;
    static const float fYSectionCountC;
    IBSGraphWidget *pGraph;
    BSTArray<PapyrusStatsInternal::GraphTab::GraphData> kDataGroups;
};

class PapyrusStatsOverlay : public BasicOverlay, public BSTEventSink<GameScript::StatsEvent>, public BSTEventSink<BSScript::StatsEvent> {
public:
    enum TabID {
        TAB_TIMERS,
        TAB_RUNNING_STACKS,
        TAB_FUNCTION_MSGS,
        TAB_PAGE_MEMORY,
        TAB_PERSIST,
        TAB_DETACHED_OBJS,
        TAB_LOS_EVENTS,
        TAB_DISTANCE_EVENTS,
        TAB_COUNT,
    };
private:
    PapyrusStatsOverlay(const PapyrusStatsInternal::PapyrusStatsOverlay &);
public:
    PapyrusStatsOverlay();
    virtual ~PapyrusStatsOverlay();
    virtual BSEventNotifyControl ProcessEvent(const BSScript::StatsEvent &arEvent, BSTEventSource<BSScript::StatsEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const GameScript::StatsEvent &arEvent, BSTEventSource<GameScript::StatsEvent> *);
    static const BSFixedString sOverlayType;
protected:
    virtual void Update();
    virtual void ShowHide();
    virtual void DoClose();
    virtual void SetCurrentTab(unsigned int);
private:
    PapyrusStatsInternal::PapyrusStatsOverlay &operator=(const PapyrusStatsInternal::PapyrusStatsOverlay &);
    WidgetTabGroup::Tab *QCurrentTab() const;
    PapyrusStatsInternal::PapyrusStatsOverlay::TabID QCurrentTabIndex() const;
    void HandleStatUpdate(unsigned int, PapyrusStatsInternal::PapyrusStatsOverlay::TabID, unsigned int);
    void ResetMax();
    static void TitleBarButtonCallback(const IBSButtonBar::PressResult &arResult);
    static SettingT<DPageSettingCollection> iMaxTimersINI;
    static SettingT<DPageSettingCollection> iTimersSamplesINI;
    static SettingT<DPageSettingCollection> iMaxRunningStacksINI;
    static SettingT<DPageSettingCollection> iRunningStacksSamplesINI;
    static SettingT<DPageSettingCollection> iMaxSuspendedStacksINI;
    static SettingT<DPageSettingCollection> iSuspendedStacksSamplesINI;
    static SettingT<DPageSettingCollection> iMaxFunctionMsgsINI;
    static SettingT<DPageSettingCollection> iFunctionMsgsSamplesINI;
    static SettingT<DPageSettingCollection> iMaxPageMemoryINI;
    static SettingT<DPageSettingCollection> iPageMemorySamplesINI;
    static SettingT<DPageSettingCollection> iMaxPersistINI;
    static SettingT<DPageSettingCollection> iPersistSamplesINI;
    static SettingT<DPageSettingCollection> iMaxDetachedObjINI;
    static SettingT<DPageSettingCollection> iDetachedObjSamplesINI;
    static SettingT<DPageSettingCollection> iMaxLOSEventINI;
    static SettingT<DPageSettingCollection> iLOSEventSamplesINI;
    static SettingT<DPageSettingCollection> iMaxDistanceEventINI;
    static SettingT<DPageSettingCollection> iDistanceEventSamplesINI;
    static const unsigned int uiWindowTopC;
    static const unsigned int uiWindowLeftC;
    static const BSTPoint2<unsigned int> kWindowPosC;
    static const unsigned int uiWindowHeightC;
    static const unsigned int uiWindowWidthC;
    static const BSTPoint2<unsigned int> kWindowSizeC;
    static const BasicOverlay::CInfo kCInfoC;
    static const unsigned int uiResetMaxBtnIDC;
    static const unsigned int uiTitleBarBtnTopC;
    static const unsigned int uiTitleBarBtnLeftC;
    static const BSTPoint2<unsigned int> kTitleBarBtnInitialPosC;
    static const unsigned int uiTitleBarBtnHeightC;
    static const unsigned int uiTitleBarBtnWidthC;
    static const BSTPoint2<unsigned int> kTitleBarBtnSizeC;
    static const unsigned int uiAllTitleBarButtonsWidthC;
    static const unsigned int uiStatusLineTopC;
    static const unsigned int uiStatusLineLeftC;
    static const BSTPoint2<unsigned int> kStatusLinePosC;
    static const unsigned int uiStatusLineHeightC;
    static const unsigned int uiStatusLineWidthC;
    static const BSTPoint2<unsigned int> kStatusLineSizeC;
    static const unsigned int uiTabCtrlTopC;
    static const unsigned int uiTabCtrlLeftC;
    static const BSTPoint2<unsigned int> kTabCtrlPosC;
    static const unsigned int uiTabCtrlHeightC;
    static const unsigned int uiTabCtrlWidthC;
    static const BSTPoint2<unsigned int> kTabCtrlSizeC;
    static const char *sTabNamesC[8];
    static const unsigned int uiGraphCtrlTopC;
    static const unsigned int uiGraphCtrlLeftC;
    static const BSTPoint2<unsigned int> kGraphCtrlPosC;
    static const unsigned int uiGraphCtrlHeightC;
    static const unsigned int uiGraphCtrlWidthC;
    static const BSTPoint2<unsigned int> kGraphCtrlSizeC;
    static const unsigned int uiTimersGraphColorC;
    static const unsigned int uiRunningStacksGraphColorC;
    static const unsigned int uiSuspendedStacksGraphColorC;
    static const unsigned int uiFunctionMsgsGraphColorC;
    static const unsigned int uiPageMemoryGraphColorC;
    static const unsigned int uiPersistGraphColorC;
    static const unsigned int uiDetachedObjGraphColorC;
    static const unsigned int uiLOSEventGraphColorC;
    static const unsigned int uiDistanceEventGraphColorC;
    BSSpinLock kUILock;
    BSTArray<IBSButtonBar::ButtonDefinition> kTitleButtons;
    IBSButtonBar *pTitleButtonBar;
    IBSTextWidget *pStatusLine;
    WidgetTabGroup *pTabGroup;
    BSSpinLock kDataLock;
    bool bDirty;
    unsigned int uiTimersDataIndex;
    unsigned int uiRunningStacksDataIndex;
    unsigned int uiSuspendedStacksDataIndex;
    unsigned int uiFunctionMsgsDataIndex;
    unsigned int uiPageMemoryDataIndex;
    unsigned int uiPersistDataIndex;
    unsigned int uiDetachedObjDataIndex;
    unsigned int uiLOSEventDataIndex;
    unsigned int uiDistanceEventDataIndex;
};

}  // namespace PapyrusStatsInternal
