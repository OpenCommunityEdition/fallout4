#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bscore/memorydefs.h"
#include "bscore/memoryreportingstructs.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/widgettabgroup.h"
#include "game/debug/overlay/xdpagesetting.h"

class BSGUIOverlay;
class IBSGraphWidget;
class IBSTextWidget;

struct ColumnData {
    unsigned int uiWidth;
    const char *pName;
};

class HeapRow {
public:
    enum HEAP_COLUMN {
        HC_HEAP,
        HC_TOTAL,
        HC_USEDMEM,
        HC_FREEMEM,
        HC_COUNT,
    };
    static ColumnData ColumnA[4];
    HeapRow(BSGUIOverlay &, WidgetTabGroup::Tab &, BSGUIWidget::Info &, unsigned int);
    void Update(bool);
    IBSTextWidget *GetWidget(HEAP_COLUMN);
protected:
    IBSTextWidget *pWidgetA[4];
    unsigned int uiHeapIndex;
};

class HistoryTab : public WidgetTabGroup::Tab {
public:
    HistoryTab(BSGUIOverlay &arOverlay, const BSGUIWidget::Info &arInfo);
    virtual void Update(bool);
protected:
    IBSGraphWidget *pGraph;
    BSTArray<BSTPoint2<float> > PointA;
    BSTArray<BSTPoint2<float> > PeakPointA;
    unsigned int CaptureCooldown;
};

class HeapsTab : public WidgetTabGroup::Tab {
public:
    enum HeapDetails {
        HD_SIZE,
        HD_BLOCKS,
        HD_USEDBLOCKS,
        HD_FREEBLOCKS,
        HD_MINMAX,
        HD_OVERHEAD,
        HD_FREEOVERHEAD,
        HD_BLOCKOVERHEAD,
        HD_COUNT,
    };
    static const unsigned int uiHEADERCOLOR;
    HeapsTab(BSGUIOverlay &, const BSGUIWidget::Info &);
    virtual ~HeapsTab();
    virtual void Update(bool);
    virtual bool ProcessInput(BasicOverlay *apOverlay, const BSFixedString &arEvent);
    bool AdjustSelection(int aiAdjust);
protected:
    static SettingT<DPageSettingCollection> iSelection;
    static const char *DetailLabelA[8];
    static void BarButtonCallback(const IBSButtonBar::PressResult &arResult);
    BSTArray<HeapRow *> HeapRowA;
    BSTArray<IBSButtonBar::ButtonDefinition> BarButtonA;
    IBSButtonBar *pButtonBar;
    IBSTextWidget *pDetailsA[8];
    int iUpdate;
    int iPoolsIndex;
    int iCompactingIndex;
    int iExternalHavokIndex;
};

class MemTotals {
public:
    MemTotals(const MEM_GROUP &arbcBudget);
    MemTotals();
    void Clear();
    void UpdateTotals(const MEM_GROUP &arbcBudget);
    unsigned __int64 QRenderer() const;
    unsigned __int64 QTexture() const;
    unsigned __int64 QSystem() const;
    unsigned __int64 QTotal() const;
protected:
    unsigned __int64 uiRenderer;
    unsigned __int64 uiTexture;
    unsigned __int64 uiSystem;
    unsigned __int64 uiTotal;
};

class ContextRow {
public:
    enum MEM_COLUMN {
        MCL_CONTEXT,
        MCL_RENDERER,
        MCL_TEXTURE,
        MCL_SYSTEM,
        MCL_TOTAL,
        MCL_COUNT,
    };
    static ColumnData ColumnB[5];
    ContextRow(BSGUIOverlay &, WidgetTabGroup::Tab &, BSGUIWidget::Info &, const MEM_CONTEXT &);
    void Update(int aiFrame, bool abSelected);
    IBSTextWidget *GetWidget(MEM_COLUMN);
    void RemoveAll(BSGUIOverlay &arOverlay, WidgetTabGroup::Tab &arTab);
protected:
    IBSTextWidget *pWidgetA[5];
    MEM_CONTEXT Context;
};

class BudgetRow {
public:
    enum BUDGET_COLUMN {
        BCL_BUDGET_NAME,
        BCL_TOTAL,
        BCL_BUDGET,
        BCL_COUNT,
    };
    static ColumnData ColumnA[3];
    BudgetRow(BSGUIOverlay &, WidgetTabGroup::Tab &, BSGUIWidget::Info &, const MEM_GROUP &);
    void Update(int, bool);
    IBSTextWidget *GetWidget(BUDGET_COLUMN);
    void RemoveSubRows(BSGUIOverlay &, WidgetTabGroup::Tab &);
    void AddSubRows(BSGUIOverlay &, WidgetTabGroup::Tab &, BSGUIWidget::Info &);
    unsigned int QNumSubRows() const;
protected:
    void RemoveAll(BSGUIOverlay &arOverlay, WidgetTabGroup::Tab &arTab);
    IBSTextWidget *pWidgetA[3];
    BSTArray<ContextRow *> SubRowA;
    MEM_GROUP Budget;
};

class ContextHistRingIndex {
public:
    ContextHistRingIndex(int aiRingSize);
    int Adjust(int aiAdjust);
    int QValue() const;
    void SetValue(int);
    int QSize() const;
    ContextHistRingIndex &operator++(int);
    ContextHistRingIndex &operator++();
    ContextHistRingIndex &operator--(int);
    ContextHistRingIndex &operator--();
    ContextHistRingIndex &operator+=(int);
    ContextHistRingIndex &operator-=(int aiValue);
    operator int() const;
protected:
    int iValue;
    int iRingSize;
};

class BudgetTab : public WidgetTabGroup::Tab {
public:
    static const unsigned int uiHEADERCOLOR;
    static const int iFRAMESPERPAGE;
    static const int iMINFRAMEOFFSET;
    BudgetTab(BSGUIOverlay &, const BSGUIWidget::Info &);
    virtual ~BudgetTab();
    virtual void Update(bool);
    virtual bool ProcessInput(BasicOverlay *apOverlay, const BSFixedString &arEvent);
    void AddFrame(float);
    int QMaxFrames() const;
    int QFrameOffset() const;
    bool AdjustSelection(BSGUIOverlay &, int);
protected:
    static SettingT<DPageSettingCollection> iSelection;
    static SettingT<DPageSettingCollection> fMinValue;
    static SettingT<DPageSettingCollection> fMaxValue;
    static SettingT<DPageSettingCollection> fScaleValue;
    bool AdjustOffset(int aiOffset);
    static void BarButtonCallback(const IBSButtonBar::PressResult &arResult);
    BSTArray<BudgetRow *> ContextRowA;
    IBSGraphWidget *pHistGraph;
    IBSTextWidget *pCurFrame;
    ContextHistRingIndex iContextHistRingIndex;
    BSTArray<BSTPoint2<float> > HistPointA;
    BSTArray<IBSButtonBar::ButtonDefinition> BarButtonA;
    IBSButtonBar *pButtonBar;
    int iFrameOffset;
    unsigned int uiSubCatY;
    int iUpdate;
private:
    MEM_GROUP bcContextBudgets[127];
};

class PoolRow {
public:
    enum POOL_COLUMN {
        PCLM_POOL,
        PCLM_USED,
        PCLM_COMMITTED,
        PCLM_OVERHEAD,
        PCLM_FREE,
        PCLM_COUNT,
    };
    PoolRow(BSGUIOverlay &, WidgetTabGroup::Tab &, BSGUIWidget::Info &, unsigned int, const char *);
    void Update(bool, unsigned int &, MemoryStats *);
    void UpdateTotal(bool abSelected, unsigned int auiYPos, MemoryStats &ampsTotals);
    IBSTextWidget *GetWidget(POOL_COLUMN);
    static ColumnData ColumnA[5];
    unsigned int QPoolIndex() const;
    bool QEnabled() const;
protected:
    IBSTextWidget *pWidgetA[5];
    unsigned int uiPoolIndex;
    unsigned int uiLastYPos;
    bool bEnabled;
};

class PoolsTab : public WidgetTabGroup::Tab {
public:
    enum PoolDetails {
        PD_COUNT = 40,
    };
    static const unsigned int uiHEADERCOLOR;
    PoolsTab(BSGUIOverlay &, const BSGUIWidget::Info &);
    virtual ~PoolsTab();
    virtual void Update(bool);
    virtual bool ProcessInput(BasicOverlay *apOverlay, const BSFixedString &arEvent);
    bool AdjustSelection(int aiAdjust);
protected:
    static SettingT<DPageSettingCollection> iSelection;
    static const char *DetailLabelA[40];
    static void BarButtonCallback(const IBSButtonBar::PressResult &arResult);
    BSTArray<PoolRow *> PoolRowA;
    BSTArray<IBSButtonBar::ButtonDefinition> BarButtonA;
    IBSButtonBar *pButtonBar;
    IBSTextWidget *pDetailsA[40];
    int iUpdate;
    MemoryStats mpsTotals;
    unsigned int uiTOTALSROW;
    unsigned int uiBaseYPos;
};

class GraphicHeapRow {
public:
    enum GRAPHIC_HEAP_COLUMN {
        GHCLM_HEAP,
        GHCLM_LEVEL,
        GHCLM_MAXALLOC,
        GHCLM_MINFREE,
        GHCLM_ALLOCCOUNT,
        GHCLM_FREECOUNT,
        GHCLM_HYSTERESIS,
        GHCLM_COUNT,
    };
    GraphicHeapRow(BSGUIOverlay &, WidgetTabGroup::Tab &, BSGUIWidget::Info &, unsigned int, const char *, bool);
    void Update();
    IBSTextWidget *GetWidget(GRAPHIC_HEAP_COLUMN);
    static ColumnData ColumnA[7];
    unsigned int QHeapIndex() const;
protected:
    IBSTextWidget *pWidgetA[7];
    unsigned int uiHeapIndex;
    unsigned int uiLastYPos;
    bool bLarge;
};

class GraphicHeapTab : public WidgetTabGroup::Tab {
public:
    enum PoolDetails {
        PD_COUNT = 40,
    };
    static const unsigned int uiHEADERCOLOR;
    GraphicHeapTab(BSGUIOverlay &, const BSGUIWidget::Info &);
    virtual ~GraphicHeapTab();
    virtual void Update(bool abCurrent);
protected:
    static SettingT<DPageSettingCollection> iSelection;
    static const unsigned int RowCount;
    static const unsigned int RowId[1];
    static const char *RowName[1];
    static void BarButtonCallback(const IBSButtonBar::PressResult &arResult);
    BSTArray<GraphicHeapRow *> GraphicHeapRowA;
    int iUpdate;
    unsigned int uiBaseYPos;
};

class MemoryOverlay : public BasicOverlay {
public:
    enum TABID {
        T_HISTORY,
        T_HEAPS,
        T_POOLS,
        T_CONTEXTS,
        T_GRAPHICHEAPS,
        T_COUNT,
    };
    static const BSFixedString NameS;
    MemoryOverlay();
    virtual ~MemoryOverlay();
    virtual void Update();
    static SettingT<DPageSettingCollection> iStartPosX;
    static SettingT<DPageSettingCollection> iStartPosY;
    static SettingT<DPageSettingCollection> bMinimizedINI;
    static SettingT<DPageSettingCollection> uiMaxMemory;
    WidgetTabGroup::Tab *QCurrentTab() const;
    TABID QCurrentTabIndex() const;
protected:
    static BasicOverlay::CInfo CreateInfo;
    static const unsigned int uiREGWIDTH;
    static const unsigned int uiREGHEIGHT;
    static const unsigned int uiLEFTX;
    static SettingT<DPageSettingCollection> uiCurrentTab;
    virtual void DoSetPosition();
    virtual void ProcessInput(const BSFixedString &arEvent);
    virtual void ShowHide();
    virtual void CalcDimensions(BSTPoint2<unsigned int> &arSize);
    virtual void SetCurrentTab(unsigned int auiIndex);
    void SetMemText(unsigned __int64);
private:
    static const char *pTabNameA[5];
    void SetMemory();
    void SetBudgets();
protected:
    IBSTextWidget *pTotalMem;
    WidgetTabGroup *pTabGroup;
};
