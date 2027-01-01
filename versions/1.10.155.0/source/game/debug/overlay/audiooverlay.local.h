#pragma once
#include <functional>
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibstextwidget.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/widgettabgroup.h"
#include "game/misc/bgsimpactmanager.h"

struct BSAudioDebugDataEntry;
class BSGUIOverlay;

namespace {

class AudioOverlayColumnHeader {
public:
    AudioOverlayColumnHeader(BSGUIOverlay &arParent, const BSGUIWidget::Info &arInfo, const char *apName,
                             WidgetTabGroup::Tab *apTabGroupTab);
    void ShowHide(bool abShow) { pBar->SetVisible(abShow); }
protected:
    IBSButtonBar *pBar;
    BSTArray<IBSButtonBar::ButtonDefinition> Buttons;
};

struct AudioOverlayColumnInfo {
    AudioOverlayColumnInfo(unsigned int auiWidth, const char *apName, IBSTextWidget::TextAlignment aeAlign)
        : uiWidth(auiWidth), pName(apName), eAlignment(aeAlign) {
    }
    AudioOverlayColumnInfo() : uiWidth(0), pName(nullptr), eAlignment(IBSTextWidget::ALIGNMENT_LEFT) {}
    unsigned int uiWidth;
    const char *pName;
    IBSTextWidget::TextAlignment eAlignment;
};

class AudioOverlayDataRow {
public:
    AudioOverlayDataRow(const BSScrapArray<AudioOverlayColumnInfo> &, BSGUIOverlay &, BSGUIWidget::Info, unsigned int,
                        WidgetTabGroup::Tab *);
    void Update(const std::function<void(IBSTextWidget &, unsigned int)> &arUpdator) {
        for (unsigned int ui = 0; ui < RowCells.QSize(); ++ui)
            arUpdator(*RowCells[ui], ui);
    }
    void ShowHide(bool abShow);
    void Clear();
protected:
    BSTArray<IBSTextWidget *> RowCells;
};

class AudioOverlayTable {
public:
    struct CInfo {
    private:
        CInfo(const CInfo &);
    public:
        CInfo(BSGUIOverlay &arParent, const BSTPoint2<unsigned int> &arTablePosition, unsigned int auiNumRows,
                                        unsigned int auiNumCols, unsigned int auiHeaderHeight, unsigned int auiRowHeight, unsigned int auiRowFontSize,
                                        const BSScrapArray<AudioOverlayColumnInfo> &arColumnInfosA, WidgetTabGroup::Tab *apTabGroupTab)
            : rParent(arParent),
              rTablePosition(arTablePosition),
              uiNumRows(auiNumRows),
              uiNumCols(auiNumCols),
              uiColumnHeaderHeight(auiHeaderHeight),
              uiRowHeight(auiRowHeight),
              uiRowFontSize(auiRowFontSize),
              rColumnInfosA(arColumnInfosA),
              pTabGroupTab(apTabGroupTab) {
        }
    private:
        CInfo &operator=(const CInfo &);
    public:
        BSGUIOverlay &rParent;
        const BSTPoint2<unsigned int> &rTablePosition;
        unsigned int uiNumRows;
        unsigned int uiNumCols;
        unsigned int uiColumnHeaderHeight;
        unsigned int uiRowHeight;
        unsigned int uiRowFontSize;
        const BSScrapArray<AudioOverlayColumnInfo> &rColumnInfosA;
        WidgetTabGroup::Tab *pTabGroupTab;
    };
private:
    AudioOverlayTable(const AudioOverlayTable &);
public:
    AudioOverlayTable() {}
    void Create(const CInfo &);
    void UpdateRow(const unsigned int auiRowIndex, const std::function<void __cdecl(IBSTextWidget &, unsigned int)> &arUpdator);
    void ClearRow(const unsigned int auiRowIndex) { TableRows[auiRowIndex].Clear(); }
    void ShowHide(bool abShow);
    void Clear();
    unsigned int QRowCount() const { return TableRows.QSize(); }
private:
    AudioOverlayTable &operator=(const AudioOverlayTable &);
protected:
    BSTArray<AudioOverlayColumnHeader> ColumnHeaders;
    BSTArray<AudioOverlayDataRow> TableRows;
};

struct ActiveSoundRowMetadata {
    ActiveSoundRowMetadata() : uiSoundID(0xFFFFFFFF), uiTimestamp(0), bIsRed(false) {}
    unsigned int uiSoundID;
    unsigned __int64 uiTimestamp;
    bool bIsRed;
};

class ActiveSoundTab : public WidgetTabGroup::Tab {
public:
    enum AST_FILTER_ID {
        AST_FILTER_ALL,
        AST_FILTER_2D,
        AST_FILTER_3D,
        AST_FILTER_LOOP,
        AST_FILTER_FOOTSTEP,
        AST_FILTER_VOICE,
        AST_FILTER_OTHER,
        AST_FILTER_COUNT,
    };
    enum AST_COLS {
        AST_COL_NAME,
        AST_COL_VOLUME,
        AST_COL_STATIC_ATTEN,
        AST_COL_SYSTEM_ATTEN,
        AST_COL_DISTANCE_ATTEN,
        AST_COL_CAT_ATTEN,
        AST_COL_CURRENT_DIST,
        AST_COL_ATTEN_RANGE,
        AST_COL_LOOP,
        AST_COL_DIMENSION,
        AST_COL_PERCENT,
        AST_COL_ID,
        AST_COL_CATEGORY,
        AST_COL_OUTPUT_MODEL,
        AST_NUM_COLS,
    };
    ActiveSoundTab(BSGUIOverlay &);
    virtual ~ActiveSoundTab() {}
    virtual void Update(bool);
    void UpdateActiveSound(const BSAudioDebugDataEntry &arData, const BSFixedString &arsDisplayName, const unsigned __int64 auiUpdateTime);
    void SetFilter(const AST_FILTER_ID);
protected:
    static void FilterButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void UpdateTableCell(const BSAudioDebugDataEntry &arData, const BSFixedString &arsDisplayName, IBSTextWidget &arCellText,
                                const unsigned int auiColumn);
    unsigned int GetRowIndex(const unsigned int auiSoundID);
    IBSButtonBar *pFilterButtonBar;
    BSTArray<IBSButtonBar::ButtonDefinition> FilterButtonsA;
    AST_FILTER_ID eActiveFilter;
    AudioOverlayTable Table;
    BSTArray<ActiveSoundRowMetadata> RowMetadata;
};

class AudioCacheTab : public WidgetTabGroup::Tab {
public:
    enum ACT_COLS {
        ACT_COL_NAME,
        ACT_COL_SIZE,
        ACT_NUM_COLS,
    };
    enum ACT_PAGE_BUTTONS {
        ACT_PAGEBTN_UP,
        ACT_PAGEBTN_DOWN,
        ACT_PAGEBTN_COUNT,
    };
    AudioCacheTab(BSGUIOverlay &);
    virtual ~AudioCacheTab() {}
    virtual void Update(bool);
    void ChangePage(bool abNext);
    void UpdatePageDisplay();
protected:
    static void PageButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void UpdateTableCell(const BSAudioDebugDataEntry &arData, const BSFixedString &arsDisplayName, IBSTextWidget &arCellText,
                                const unsigned int auiColumn);
    AudioOverlayTable Table;
    IBSButtonBar *pPageButtonBar;
    BSTArray<IBSButtonBar::ButtonDefinition> PageButtonsA;
    IBSTextWidget *pPageTextWidget;
    unsigned int uiPage;
};

class ImpactHistoryTab : public WidgetTabGroup::Tab {
public:
    enum IHT_COLS {
        IHT_COL_MAT1,
        IHT_COL_MAT2,
        IHT_COL_IDATASET,
        IHT_COL_IDATA,
        IHT_NUM_COLS,
    };
    enum IHT_LOG_BUTTONS {
        IHT_LOGBTN_DECREASE,
        IHT_LOGBTN_INCREASE,
        IHT_LOGBTN_COUNT,
    };
    ImpactHistoryTab(BSGUIOverlay &);
    virtual ~ImpactHistoryTab() {}
    virtual void Update(bool);
    void ChangeLogLevel(bool abIncrease);
protected:
    static void LogLevelButtonCallback(const IBSButtonBar::PressResult &arResult);
    void SetLogLevelTextWidget();
    AudioOverlayTable Table;
    IBSButtonBar *pLogLevelButtonBar;
    BSTArray<IBSButtonBar::ButtonDefinition> LogLevelButtonsA;
    IBSTextWidget *pLogLevelTextWidget;
};

class AudioOverlay : public BasicOverlay {
public:
    enum AO_TOP_DATA {
        AOTD_ACOUSTIC_SPACE,
        AOTD_REVERB_TYPE,
        AOTD_MUS,
        AOTD_SNAPSHOT,
        AOTD_DUCKING,
        AOTD_NAME_FILTER,
        AOTD_COUNT,
    };
    static const BSFixedString NameS;
private:
    AudioOverlay(const AudioOverlay &);
public:
    AudioOverlay();
    virtual ~AudioOverlay();
    virtual void Update();
    void SetFilter(const ActiveSoundTab::AST_FILTER_ID);
    void ChangeLogLevel(bool abIncrease);
    void ChangeCachePage(bool abNext);
protected:
    virtual void ShowHide();
    virtual void CalcDimensions(BSTPoint2<unsigned int> &arSize);
    virtual void SetCurrentTab(unsigned int auiIndex) { pTabGroup->SetCurrentTabIndex(auiIndex); }
    void UpdateSystemData();
private:
    AudioOverlay &operator=(const AudioOverlay &);
protected:
    WidgetTabGroup *pTabGroup;
    ActiveSoundTab *pActiveSoundTab;
    AudioCacheTab *pCacheTab;
    ImpactHistoryTab *pImpactHistoryTab;
    IBSTextWidget *pTopLabels[6];
    IBSTextWidget *pTopValues[6];
};

class AudioOverlayImpactHarvester : public BGSImpactManager::IBGSImpactHarvester {
    AudioOverlayImpactHarvester(const AudioOverlayImpactHarvester &);
public:
    AudioOverlayImpactHarvester(AudioOverlayTable &arTable);
    virtual BSContainer::ForEachResult operator()(const BGSImpactManagerDebugDatum &aData);
private:
    AudioOverlayImpactHarvester &operator=(const AudioOverlayImpactHarvester &);
protected:
    AudioOverlayTable &rTable;
    unsigned int uiCurrentRow;
};

}  // namespace
