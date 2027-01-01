#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/widgettabgroup.h"
#include "game/debug/overlay/xdpagesetting.h"

class BGSStoryEvent;
class BSGUIOverlay;
class IBSTextWidget;
class TESQuest;

class iSelectedQuestData {
public:
    iSelectedQuestData(unsigned int auiWidgets) : pWidgetA(auiWidgets) {}
    virtual ~iSelectedQuestData() {}
    virtual void AddToTab(BSGUIOverlay &, WidgetTabGroup::Tab &, BSGUIWidget::Info &) = 0;
    virtual void Update(const TESQuest *) {}
    virtual void Update(const BGSStoryEvent *) {}
    IBSTextWidget *QWidget(unsigned int auiIndex) { return pWidgetA[auiIndex]; }
protected:
    unsigned int AddTextWidget(BSGUIOverlay &arOverlay, WidgetTabGroup::Tab &arTab, BSGUIWidget::Info &arInfo);
    BSTArray<IBSTextWidget *> pWidgetA;
};

class GenericData : public iSelectedQuestData {
public:
    enum GENERICDATA_WIDGETS {
        LD_DISPLAY1,
        LD_DISPLAY2,
        LD_DISPLAY3,
        LD_DISPLAY4,
        LD_COUNT,
    };
    GenericData();
    virtual void AddToTab(BSGUIOverlay &, WidgetTabGroup::Tab &, BSGUIWidget::Info &);
    void ClearAll();
    void CheckNew(const void *apObject);
    virtual void Update(const TESQuest *);
    virtual void Update(const BGSStoryEvent *);
protected:
    const void *pOld;
    bool bDirty;
};

class QuestRow {
public:
    enum QUEST_COLUMN {
        QC_INDEX,
        QC_NAME,
        QC_STATE,
        QC_TIME,
        QC_COUNT,
    };
    struct ColumnData {
        unsigned int uiWidth;
        const char *pName;
    };
    static ColumnData ColumnA[4];
    static const unsigned int uiVISIBLECOLOR;
    static const unsigned int uiCULLEDCOLOR;
    QuestRow(BSGUIOverlay &, WidgetTabGroup::Tab &, BSGUIWidget::Info &);
    void Update(bool, const BGSStoryEvent *, int, unsigned int);
    void Update(bool abSelected, const TESQuest *apQuest, int aiIndex, unsigned int auiColor);
    void ShowHide(bool abTF);
    IBSTextWidget *GetWidget(QUEST_COLUMN);
protected:
    void SetIndex(int, bool);
    void SetState(const TESQuest *apQuest);
    void RemoveAll(BSGUIOverlay &, WidgetTabGroup::Tab &);
    IBSTextWidget *pWidgetA[4];
};

class QuestTab : public WidgetTabGroup::Tab {
public:
    class QuestDataUpdater {
        QuestDataUpdater(const QuestDataUpdater &);
        QuestDataUpdater();
    public:
        QuestDataUpdater(const TESQuest *apQuest) : pQuest(apQuest) {}
        BSContainer::ForEachResult operator()(iSelectedQuestData *apData);
    protected:
        const TESQuest *pQuest;
    };
    class StoryDataUpdater {
        StoryDataUpdater(const StoryDataUpdater &);
        StoryDataUpdater();
    public:
        StoryDataUpdater(const BGSStoryEvent *apEvent) : pEvent(apEvent) {}
        BSContainer::ForEachResult operator()(iSelectedQuestData *apData);
    protected:
        const BGSStoryEvent *pEvent;
    };
    static const unsigned int uiHEADERCOLOR;
    static const unsigned int uiBUTTONCOUNT;
    static const int iQUESTSPERPAGE;
    static const int iMINFRAMEOFFSET;
    QuestTab(BSGUIOverlay &, BSGUIWidget::Info &, const char *);
    virtual ~QuestTab();
    virtual void SendMessageA(const char *) {}
    virtual bool ProcessInput(BasicOverlay *apOverlay, const BSFixedString &arEvent);
protected:
    void UpdateSelected(const BGSStoryEvent *apEvent);
    void UpdateSelected(const TESQuest *apQuest);
    unsigned int Add(BSGUIOverlay &arOverlay, iSelectedQuestData *apData, BSGUIWidget::Info &arInfo);
    bool AdjustSelection(BSGUIOverlay &arOverlay, int aiAdjust);
    static void BarButtonCallback(const IBSButtonBar::PressResult &arResult);
    bool TryQuestClick(BasicOverlay *apOverlay);
private:
    void CalcStartIndex();
    void ClampSelection();
protected:
    const char *pName;
    IBSTextWidget *pTotalQuests;
    BSTArray<QuestRow *> QuestRowA;
    BSTArray<iSelectedQuestData *> SelectedQuestDataA;
    BSTArray<IBSButtonBar::ButtonDefinition> BarButtonA;
    IBSButtonBar *pButtonBar;
    unsigned int uiQuestSpecY;
    int iStartIndex;
    int iSelection;
    int iTotal;
    BSTPoint2<unsigned int> ListPos;
    BSTPoint2<unsigned int> ListSize;
};

class QueuedQuestTab : public QuestTab {
public:
    QueuedQuestTab(BSGUIOverlay &, BSGUIWidget::Info &);
    virtual void Update(bool abCurrent);
    virtual void SendMessageA(const char *apMessage);
protected:
    static const unsigned int uiMESSAGEMAXSIZE;
    static const unsigned int uiMESSAGEWIDGETS;
    void ClearMessages();
    void SetQuestCounts(unsigned int, unsigned int, unsigned int, unsigned int);
    IBSTextWidget *pStartStopQuest;
    GenericData Generic;
    char pMessages[4][100];
    IBSTextWidget *pMessageWidgets[4];
    unsigned int uiCurrentMessage;
    bool bDirty;
};

class RunningQuestTab : public QuestTab {
public:
    RunningQuestTab(BSGUIOverlay &, BSGUIWidget::Info &);
    virtual void Update(bool abCurrent);
    void SetQuestCount();
protected:
    IBSTextWidget *pLiveQuest;
    IBSTextWidget *pVisibleQuest;
    GenericData Generic;
};

class CompletedQuestTab : public WidgetTabGroup::Tab {
public:
    static const unsigned int uiHEADERCOLOR;
    static const unsigned int uiBUTTONCOUNT;
    static const int iQUESTSPERPAGE;
    static const unsigned int uiTEXTMAXSIZE;
    static const int iMINFRAMEOFFSET;
    CompletedQuestTab(BSGUIOverlay &, BSGUIWidget::Info &);
    virtual void Update(bool abCurrent);
    void Clear();
    void SetDirty() { bDirty = true; }
    void SendMessageA(const char *apEvent);
protected:
    static void BarButtonCallback(const IBSButtonBar::PressResult &arResult);
    void SetRowWidgetText();
    BSTArray<IBSTextWidget *> CompletedQuestRowA;
    BSTArray<IBSButtonBar::ButtonDefinition> BarButtonA;
    char RowTextA[30][128];
    IBSButtonBar *pButtonBar;
    int iCurrentIndex;
    bool bDirty;
};

class QuestOverlay : public BasicOverlay {
public:
    enum TABID {
        T_QUEUED,
        T_RUNNING,
        T_COMPLETED,
        T_COUNT,
    };
    QuestOverlay();
    virtual ~QuestOverlay();
    virtual void Update();
    static const BSFixedString NameS;
    static SettingT<DPageSettingCollection> iStartPosX;
    static SettingT<DPageSettingCollection> iStartPosY;
    static SettingT<DPageSettingCollection> bMinimizedINI;
    WidgetTabGroup::Tab *QCurrentTab() const { return pTabGroup->QCurrentTab(); }
    QuestOverlay::TABID QCurrentTabIndex() const { return static_cast<TABID>(pTabGroup->QCurrentTabIndex()); }
    void SendMessageA(unsigned int auiTab, const char *apMessage);
protected:
    static BasicOverlay::CInfo CreateInfo;
    static const unsigned int uiREGWIDTH;
    static const unsigned int uiREGHEIGHT;
    static const unsigned int uiLEFTX;
    static SettingT<DPageSettingCollection> fUpdateRate;
    static SettingT<DPageSettingCollection> uiCurrentTab;
    static SettingT<DPageSettingCollection> uiMaxQuest;
    virtual void DoSetPosition();
    virtual void ProcessInput(const BSFixedString &arEvent);
    virtual void ShowHide();
    virtual void SetCurrentTab(unsigned int auiIndex);
    void SetQuestCount();
    void ForceUpdate() { fUpdateTimer = 0.0f; }
private:
    static const char *pTabNameA[3];
    bool AdvanceTimer();
protected:
    IBSTextWidget *pAllQuests;
    WidgetTabGroup *pTabGroup;
    float fUpdateTimer;
};
