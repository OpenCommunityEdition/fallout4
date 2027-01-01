#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstpoint2.h"
#include "bscore/bsttuple.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bssystem/bsfixedstring.h"
#include "bssystemmonitor/bsperfbudgetmanager.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/widgettabgroup.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "scaleform/kernel/sf_threads.h"

class BSGUIOverlay;
class IBSGraphWidget;
class IBSTextWidget;

class GraphTab : public WidgetTabGroup::Tab {
public:
    GraphTab(BSGUIOverlay &arOverlay, const BSGUIWidget::Info &arInfo);
    void AddFrame(float afFPS, bool abMinimized);
    static SettingT<DPageSettingCollection> fMinFPS;
    static SettingT<DPageSettingCollection> fMaxFPS;
protected:
    IBSGraphWidget *pFPSGraph;
    BSTArray<BSTPoint2<float> > FPSPointA;
    BSTArray<BSTPoint2<float> > FPS30LineA;
};

class PerfRow {
public:
    enum PERF_COLUMN {
        PC_CATEGORY,
        PC_TIME,
        PC_BUDGET,
        PC_OVER,
        PC_MAX,
        PC_SUBS,
        PC_COUNT,
    };
    struct ColumnData {
        unsigned int Width;
        const char *pName;
    };
    static ColumnData ColumnA[6];
    PerfRow(BSGUIOverlay &, WidgetTabGroup::Tab &, BSGUIWidget::Info &);
    void Update(bool);
    void ResetMax();
    void Clear();
    void SetData(const char *apName, float aTime, unsigned int aContainsSubs);
    void SetTime(float aTime);
    void SetMaxTime(float aMaxTime);
    void SetContainsSubs(bool aContainsSubs);
    IBSTextWidget *GetWidget(PERF_COLUMN aeColumn) const;
    const char *QName() const;
    float QTime() const;
    bool QContainsSubs() const;
protected:
    void RemoveAll(BSGUIOverlay &arOverlay, WidgetTabGroup::Tab &arTab);
    IBSTextWidget *pWidgetA[6];
    char pName[260];
    float Max;
    float Budget;
    float Time;
    bool ContainsSubs;
    bool NewName;
};

class TelemetryFunctor : public BSTEventSink<BSPerfBudget::FrameCaptured>, public BSPerfBudget::Functor {
    static const unsigned int StackSizeC;
    virtual BSContainer::ForEachResult operator()(const BSPerfBudget::CatInfo &, unsigned int);
    virtual BSContainer::ForEachResult operator()(const BSPerfBudget::ThreadInfo &arInfo);
    virtual BSContainer::ForEachResult operator()(const BSPerfBudget::FrameInfo &arInfo, unsigned int aFrameCount, unsigned int aFrame);
    void AddCategoryToRow(const char *, const float, const bool);
    virtual BSEventNotifyControl ProcessEvent(const BSPerfBudget::FrameCaptured &, BSTEventSource<BSPerfBudget::FrameCaptured> *);
public:
    TelemetryFunctor(const BSPerfBudget::TYPE, BSTArray<PerfRow *> *);
    virtual ~TelemetryFunctor();
    void SetEnabled(bool aEnabled);
    void SetFrameOffset(unsigned int aOffset);
    float GetFrameTime(unsigned int aIndex);
    const float QCatTime() const;
    const char *QCatName() const;
    const BSTHashMap<BSFixedString, BSTTuple<unsigned char, float> > &QCatDataMap() const;
    void PushCat(const char *apName);
    void PopCat();
    const unsigned int QStackDepth() const;
    const unsigned char QCatCount() const;
private:
    BSPerfBudget::TYPE eType;
    BSTHashMap<BSFixedString, BSTTuple<unsigned char, float> > CatDataM;
    BSTHashMap<BSFixedString, float> CatMaxTimesM;
    BSTArray<PerfRow *> *pCatA;
    BSTArray<BSFixedString> CatStackA;
    float FrameTimeA[20];
    unsigned int CatStackOffsetsA[64];
    unsigned int FrameOffset;
    unsigned int ThreadID;
    unsigned int StackDepth;
    unsigned int StackMatchDepth;
    unsigned int SplitCatsOffset;
    unsigned char CatCount;
    float CatTime;
    float PreviousCatTime;
    bool FirstChild;
    bool Thread;
    bool Display;
    bool Enabled;
};

class TelemetryTab : public WidgetTabGroup::Tab {
public:
    static const unsigned int HEADERCOLOR;
    static const unsigned int BUTTONCOUNT;
    TelemetryTab(BSPerfBudget::TYPE, BSGUIOverlay &, const BSGUIWidget::Info &);
    virtual ~TelemetryTab();
    virtual void Update(bool);
    virtual bool ProcessInput(BasicOverlay *apOverlay, const BSFixedString &arEvent);
    void AddFrame(float);
    unsigned int QMaxFrames() const;
    int QFrameOffset() const;
    void ResetSelection();
    void PopCategory();
    void PushCategory();
private:
    static SettingT<DPageSettingCollection> iSelection;
    static SettingT<DPageSettingCollection> fMinTime;
    static SettingT<DPageSettingCollection> fMaxTime;
    static SettingT<DPageSettingCollection> fScaleTime;
    bool AdjustOffset(int aiOffset);
    bool AdjustSelection(int aiAdjust);
    void ResetMaxes();
    void ResetRows();
    bool TryCategoryClick(BasicOverlay *apOverlay);
    static void BarButtonCallback(const IBSButtonBar::PressResult &arResult);
    static const char *pButtonNameA[5];
    int ClampSelection(int aiValue);
    BSPerfBudget::TYPE eType;
    BSTArray<PerfRow *> PerfRowA;
    IBSGraphWidget *pHistGraph;
    IBSTextWidget *pCurFrame;
    IBSTextWidget *pTotal;
    BSTArray<BSTPoint2<float> > HistPointA;
    BSTArray<IBSButtonBar::ButtonDefinition> BarButtonA;
    IBSButtonBar *pButtonBar;
    TelemetryFunctor MyFunctor;
    int iFrameOffset;
    unsigned int SubCatY;
    BSTPoint2<unsigned int> ListPos;
    BSTPoint2<unsigned int> ListSize;
};

class ThreadsTab : public WidgetTabGroup::Tab {
public:
    ThreadsTab(BSGUIOverlay &arOverlay, const BSGUIWidget::Info &arInfo);
};

class TimingOverlay : public BasicOverlay {
public:
    enum TABID {
        T_HISTORY,
        T_TELEMETRY_CPU,
        T_TELEMETRY_GPU,
        T_THREADS,
        T_COUNT,
    };
    static const BSFixedString NameS;
    TimingOverlay();
    virtual ~TimingOverlay();
    virtual void Update();
    static SettingT<DPageSettingCollection> iStartPosX;
    static SettingT<DPageSettingCollection> iStartPosY;
    static SettingT<DPageSettingCollection> bMinimizedINI;
    static SettingT<DPageSettingCollection> fFrequency;
    WidgetTabGroup::Tab *QCurrentTab() const;
    TABID QCurrentTabIndex() const;
protected:
    static BasicOverlay::CInfo CreateInfo;
    static const unsigned int REGWIDTH;
    static const unsigned int REGHEIGHT;
    static const unsigned int LEFTX;
    static SettingT<DPageSettingCollection> CurrentTab;
    virtual void DoSetPosition();
    virtual void ProcessInput(const BSFixedString &arEvent);
    virtual void ShowHide();
    virtual void CalcDimensions(BSTPoint2<unsigned int> &arSize);
    virtual void SetCurrentTab(unsigned int aIndex);
    void SetFPSText();
private:
    static const char *pTabNameA[4];
    void SetFPS();
    void SetBudgets();
protected:
    IBSTextWidget *pDRRatios;
    IBSTextWidget *pFPS;
    IBSTextWidget *pCpuFPS;
    IBSTextWidget *pGpuFPS;
    WidgetTabGroup *pTabGroup;
private:
    float fAverageFPS;
    float fAverageCpuFPS;
    float fAverageGpuFPS;
    float fAverageTimeMs;
    float fAverageCpuTimeMs;
    float fAverageGpuTimeMs;
    float fUpdateDelay;
};
