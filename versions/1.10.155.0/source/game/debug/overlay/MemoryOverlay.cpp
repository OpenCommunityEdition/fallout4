#include "bscore/bstarrayalg.h"
#include "bscore/bstpoint2.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/memoryreportingstructs.h"
#include "bscore/memoryusagetracker.h"
#include "bsmain/bsproceduralgeometry.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibstextwidget.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/memoryoverlay.local.h"
#include "game/debug/overlay/widgettabgroup.h"
#include "game/debug/overlay/xdpagesetting.h"

namespace BSOverlayInput { const BSFixedString &Down(); }
namespace BSOverlayInput { const BSFixedString &F1(); }
namespace BSOverlayInput { const BSFixedString &F2(); }
namespace BSOverlayInput { const BSFixedString &F3(); }
namespace BSOverlayInput { const BSFixedString &LTrigger(); }
namespace BSOverlayInput { const BSFixedString &Left(); }
namespace BSOverlayInput { const BSFixedString &PageDown(); }
namespace BSOverlayInput { const BSFixedString &PageUp(); }
namespace BSOverlayInput { const BSFixedString &RTrigger(); }
namespace BSOverlayInput { const BSFixedString &Right(); }
namespace BSOverlayInput { const BSFixedString &Up(); }
namespace DebugTextUtils { void FormatNumber(__int64, char *, unsigned __int64); }
extern SettingT<DPageSettingCollection> iStartPosX;
extern SettingT<DPageSettingCollection> iStartPosY;
extern int iUpdate;
namespace BSOverlayInput { const BSFixedString &Down(); }
namespace BSOverlayInput { const BSFixedString &F1(); }
namespace BSOverlayInput { const BSFixedString &F2(); }
namespace BSOverlayInput { const BSFixedString &F3(); }
namespace BSOverlayInput { const BSFixedString &LTrigger(); }
namespace BSOverlayInput { const BSFixedString &Left(); }
namespace BSOverlayInput { const BSFixedString &PageDown(); }
namespace BSOverlayInput { const BSFixedString &PageUp(); }
namespace BSOverlayInput { const BSFixedString &RTrigger(); }
namespace BSOverlayInput { const BSFixedString &Right(); }
namespace BSOverlayInput { const BSFixedString &Up(); }
namespace DebugTextUtils { void FormatNumber(__int64, char *, unsigned __int64); }
ColumnData HeapRow::ColumnA[] = {
    {120, "Heap"},
    {70, "Total"},
    {70, "UsedMem"},
    {70, "FreeMem"},
};
const char *HeapsTab::DetailLabelA[] = {
    "MemHeapSize/Committed", "NumBlocks/Mem",  "BlocksUsed/Mem",    "BlocksFree/Mem",
    "Smallest/Largest",      "Heap Overhead", "FreeList Overhead", "Block Overhead",
};
ColumnData ContextRow::ColumnB[] = {
    {100, "Context Group"},
    {80, "Renderer"},
    {80, "Texture"},
    {80, "System"},
    {80, "Total"},
};
ColumnData BudgetRow::ColumnA[] = {
    {120, "Budget Names"},
    {120, "Total"},
    {120, "Budget"},
};
ContextHistRingIndex &ContextHistRingIndex::operator-=(int aiValue) {
    Adjust(-aiValue);
    return *this;
}
const unsigned int BudgetTab::uiHEADERCOLOR = 0xFF00FFFF;
const int BudgetTab::iFRAMESPERPAGE = 20;
const int BudgetTab::iMINFRAMEOFFSET = 2;
ColumnData PoolRow::ColumnA[] = {
    {120, "Pool"},
    {70, "Used"},
    {70, "Committed"},
    {70, "Overhead"},
    {70, "Free"},
};
ColumnData GraphicHeapRow::ColumnA[] = {
    {250, "Heap"},         {70, "Level"},      {70, "Max alloc"},  {70, "Min free depth"},
    {70, "Alloc count"}, {70, "Free count"}, {70, "Hysteresis"},
};
const unsigned int MemoryOverlay::uiREGWIDTH = 300;
const unsigned int MemoryOverlay::uiREGHEIGHT = 400;
const unsigned int MemoryOverlay::uiLEFTX = 2;
const char *MemoryOverlay::pTabNameA[] = {"History", "Heaps", "Pools", "Contexts", "Gfx heaps"};

namespace {

unsigned int StripLastWord(const char *apString) {
    const char *pfound = strrchr(apString, ' ');
    return pfound ? static_cast<unsigned int>(pfound - apString) : 0;
}

unsigned int StripFirstWord(const char *apString) {
    const char *pfound = strchr(apString, ' ');
    return pfound ? static_cast<unsigned int>(pfound - apString) : 0;
}

// The selected row has a star before the number.
void FormatText(bool abSelected, unsigned __int64 auiValue, IBSTextWidget *apTextWidget, bool abAddNotation) {
    char cstrA[32];
    cstrA[0] = abSelected ? '*' : ' ';
    DebugTextUtils::FormatNumber(auiValue, &cstrA[1], sizeof(cstrA) - 1);
    unsigned __int64 uisuffixIndex = BSstrlen(cstrA);
    if (abAddNotation) {
        cstrA[uisuffixIndex] = 'b';
        cstrA[uisuffixIndex + 1] = '\0';
    }
    apTextWidget->SetText(cstrA, false);
}

void FormatComparisonText(unsigned __int64 auiValue1, unsigned __int64 auiValue2, IBSTextWidget *apTextWidget) {
    char cstr1A[32];
    char cstr2A[32];
    char cfinalStrA[64];
    DebugTextUtils::FormatNumber(auiValue1, cstr1A, sizeof(cstr1A));
    DebugTextUtils::FormatNumber(auiValue2, cstr2A, sizeof(cstr2A));
    BSsprintf(cfinalStrA, sizeof(cfinalStrA), "%s%c / %s%c", cstr1A, 'b', cstr2A, 'b');
    apTextWidget->SetText(cfinalStrA, false);
}

void GetAllPoolStats(MemoryStats &arStats) {
    unsigned int uiTotalPools = MemoryManager::Instance().QTotalPools();
    for (unsigned int i = 0; i < uiTotalPools; ++i) {
        MemoryPoolStats kMemoryPoolStats;
        if (MemoryManager::Instance().GetPoolStats(i, &kMemoryPoolStats)) {
            arStats.uiOverhead += kMemoryPoolStats.iOverhead;
            arStats.uiReservedSize += kMemoryPoolStats.iReservedMem;
            arStats.uiCommittedSize += kMemoryPoolStats.iCommittedMem;
            arStats.uiFreeSize += kMemoryPoolStats.iFreeBlocks * kMemoryPoolStats.iBlockSize;
            arStats.uiUsedSize += kMemoryPoolStats.iBlockSize * kMemoryPoolStats.iUsedBlocks;
        }
    }
}

}  // namespace

SettingT<DPageSettingCollection> HeapsTab::iSelection("iHeapSelection:MEMORY", 0);

MemTotals::MemTotals(const MEM_GROUP &arbcBudget) {
    UpdateTotals(arbcBudget);
}

void MemTotals::Clear() {
    uiRenderer = uiTexture = uiSystem = uiTotal = 0;
}

unsigned __int64 MemTotals::QTotal() const {
    return uiTotal;
}

void ContextRow::RemoveAll(BSGUIOverlay &arOverlay, WidgetTabGroup::Tab &arTab) {
    for (unsigned int ui = 0; ui < MCL_COUNT; ++ui) {
        IBSTextWidget *pw = pWidgetA[ui];
        arTab.RemoveWidget(pw);
        arOverlay.RemoveWidget(pw);
    }
}

void BudgetRow::RemoveAll(BSGUIOverlay &arOverlay, WidgetTabGroup::Tab &arTab) {
    for (unsigned int ui = 0; ui < BCL_COUNT; ++ui) {
        IBSTextWidget *pw = pWidgetA[ui];
        arTab.RemoveWidget(pw);
        arOverlay.RemoveWidget(pw);
    }
}

void BudgetRow::RemoveSubRows(BSGUIOverlay &arOverlay, WidgetTabGroup::Tab &arTab) {
    for (ContextRow *pr : SubRowA) {
        if (pr) {
            pr->RemoveAll(arOverlay, arTab);
            delete pr;
        }
    }
    SubRowA.Clear();
}

ContextHistRingIndex::ContextHistRingIndex(int aiRingSize) : iValue(0), iRingSize(aiRingSize) {
}

int ContextHistRingIndex::Adjust(int aiAdjust) {
    iValue += aiAdjust;
    BSWrap(iValue, 0, iRingSize);
    return iValue;
}

int ContextHistRingIndex::QValue() const {
    return iValue;
}

int ContextHistRingIndex::QSize() const {
    return iRingSize;
}

ContextHistRingIndex &ContextHistRingIndex::operator-=(int aiValue) {
    iValue -= aiValue;
    if (iRingSize > 0) {
        if (iValue < 0)
            iValue = iRingSize - (-1 - iValue) % iRingSize - 1;
        else if (iValue >= iRingSize)
            iValue %= iRingSize;
    }
    return *this;
}

int BudgetTab::QMaxFrames() const {
    return iContextHistRingIndex.QSize();
}

int BudgetTab::QFrameOffset() const {
    return iFrameOffset;
}

SettingT<DPageSettingCollection> BudgetTab::fMinValue("fMinTelemetryValue:MEMORY", 1.0f);

SettingT<DPageSettingCollection> BudgetTab::fMaxValue("fMaxTelemetryValue:MEMORY", 400.0f);

SettingT<DPageSettingCollection> BudgetTab::fScaleValue("fScaleTelemetryValue:MEMORY", 0.2f);

SettingT<DPageSettingCollection> BudgetTab::iSelection("iContextSelection:MEMORY", 0);

bool BudgetTab::ProcessInput(BasicOverlay *apOverlay, const BSFixedString &arEvent) {
    bool bhandled = false;
    if (BSOverlayInput::Right() == arEvent) {
        AdjustOffset(-1);
        bhandled = true;
    } else if (BSOverlayInput::Left() == arEvent) {
        AdjustOffset(1);
        bhandled = true;
    } else if (BSOverlayInput::Up() == arEvent) {
        AdjustSelection(*apOverlay, -1);
        bhandled = true;
    } else if (BSOverlayInput::Down() == arEvent) {
        AdjustSelection(*apOverlay, 1);
        bhandled = true;
    } else if (BSOverlayInput::PageUp() == arEvent) {
        AdjustOffset(iFRAMESPERPAGE);
        bhandled = true;
    } else if (BSOverlayInput::PageDown() == arEvent) {
        AdjustOffset(-iFRAMESPERPAGE);
        bhandled = true;
    }
    return bhandled;
}

bool BudgetTab::AdjustOffset(int aiOffset) {
    bool bdo;
    if (aiOffset < 1) {
        bdo = iFrameOffset > iMINFRAMEOFFSET;
        if (bdo) {
            iFrameOffset = BSMAX(iFrameOffset + aiOffset, iMINFRAMEOFFSET);
            ++iUpdate;
        }
    } else {
        bdo = iFrameOffset < QMaxFrames() - 3;
        if (bdo) {
            iFrameOffset = BSMIN(iFrameOffset + aiOffset, QMaxFrames() - 1);
            ++iUpdate;
        }
    }
    return bdo;
}

bool BudgetTab::AdjustSelection(BSGUIOverlay &arOverlay, int aiAdjust) {
    int inewSelection = iSelection.Int() + aiAdjust;
    int imaxSize = ContextRowA.QSize();
    BSWrap(inewSelection, 0, imaxSize);
    if (inewSelection != iSelection.Int()) {
        if (iSelection.Int() >= 0)
            ContextRowA[iSelection.Int()]->RemoveSubRows(arOverlay, *this);

        iSelection = inewSelection;

        BSGUIWidget::Info widgetInfo(BSTPoint2<unsigned int>(2, uiSubCatY), BSTPoint2<unsigned int>(300, 200));
        ContextRowA[inewSelection]->AddSubRows(arOverlay, *this, widgetInfo);
        return true;
    }
    return false;
}

unsigned int PoolRow::QPoolIndex() const {
    return uiPoolIndex;
}

bool PoolRow::QEnabled() const {
    return bEnabled;
}

SettingT<DPageSettingCollection> PoolsTab::iSelection("iPoolSelection:MEMORY", 0);

PoolsTab::~PoolsTab() {
    ClearArray(PoolRowA, true);
}

bool PoolsTab::ProcessInput(BasicOverlay *, const BSFixedString &arEvent) {
    bool bhandled = false;
    if (BSOverlayInput::Up() == arEvent) {
        AdjustSelection(-1);
        bhandled = true;
    } else if (BSOverlayInput::Down() == arEvent) {
        AdjustSelection(1);
        bhandled = true;
    }
    return bhandled;
}

// Only the PS4 has this information.
void GraphicHeapRow::Update() {
    for (unsigned int ui = 0; ui < GHCLM_COUNT; ++ui) {
        IBSTextWidget *pwidget = pWidgetA[ui];
        if (pwidget) {
            pwidget->SetVisible(ui == 0);
            pwidget->SetColor(0xFF0000);
        }
    }
}

SettingT<DPageSettingCollection> GraphicHeapTab::iSelection("iPoolSelection:MEMORY", 0);

GraphicHeapTab::~GraphicHeapTab() {
    ClearArray(GraphicHeapRowA, true);
}

void GraphicHeapTab::Update(bool abCurrent) {
    if (abCurrent) {
        for (unsigned int I = 0; I < GraphicHeapRowA.QSize() - 1; ++I)
            GraphicHeapRowA[I]->Update();
    }
}

WidgetTabGroup::Tab *MemoryOverlay::QCurrentTab() const {
    return pTabGroup->QCurrentTab();
}

MemoryOverlay::TABID MemoryOverlay::QCurrentTabIndex() const {
    return static_cast<TABID>(pTabGroup->QCurrentTabIndex());
}

void MemoryOverlay::SetMemText(unsigned __int64 auiTotalMem) {
    char cstrA[32];
    char ctempStringA[32];
    DebugTextUtils::FormatNumber((auiTotalMem + 1023) / 1024, cstrA, sizeof(cstrA));
    BSsprintf(ctempStringA, sizeof(ctempStringA), "Mem: %sk", cstrA);
    pTotalMem->SetText(ctempStringA, false);
}

const BSFixedString MemoryOverlay::NameS("Memory");

SettingT<DPageSettingCollection> MemoryOverlay::uiCurrentTab("uCurrentTab:MEMORY", 0u);

SettingT<DPageSettingCollection> MemoryOverlay::uiMaxMemory("uMaxMEM:MEMORY", 400u);

SettingT<DPageSettingCollection> MemoryOverlay::iStartPosX("iX:MEMORY", -1);

SettingT<DPageSettingCollection> MemoryOverlay::iStartPosY("iY:MEMORY", 30);

SettingT<DPageSettingCollection> MemoryOverlay::bMinimizedINI("bMinimized:MEMORY", true);

BasicOverlay::CInfo MemoryOverlay::CreateInfo(MemoryOverlay::NameS, BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(uiREGWIDTH, uiREGHEIGHT));

AutoRegisterCreator<MemoryOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerMemoryOverlay(MemoryOverlay::NameS);

MemoryOverlay::~MemoryOverlay() {
    delete pTabGroup;
}

void MemoryOverlay::DoSetPosition() {
    iStartPosX.IntR() = QInfo().Position.x;
    iStartPosY.IntR() = QInfo().Position.y;
}

void MemoryOverlay::ShowHide() {
    bool bmin = QMinimized();
    bMinimizedINI.BoolR() = bmin;
    pTabGroup->ShowHide(!bmin);
}

void MemoryOverlay::Update() {
    BasicOverlay::Update();
    if (QShown()) {
        SetMemory();
        pTabGroup->Update();
    }
}

void MemoryOverlay::SetCurrentTab(unsigned int auiIndex) {
    uiCurrentTab.UIntR() = auiIndex;
    pTabGroup->SetCurrentTabIndex(auiIndex);
    SetSize();
}

void BudgetTab::BarButtonCallback(const IBSButtonBar::PressResult &arResult) {
    MemoryOverlay *poverlay = static_cast<MemoryOverlay *>(arResult.pOverlay);
    BudgetTab *ptab = static_cast<BudgetTab *>(poverlay->QCurrentTab());
    switch (arResult.uiButtonIndex) {
    case 0:
        ptab->AdjustOffset(iFRAMESPERPAGE);
        break;
    case 1:
        ptab->AdjustOffset(-iFRAMESPERPAGE);
        break;
    case 2:
        ptab->AdjustOffset(1);
        break;
    case 3:
        ptab->AdjustOffset(-1);
        break;
    case 4:
        ptab->AdjustSelection(*poverlay, -1);
        break;
    case 5:
        ptab->AdjustSelection(*poverlay, 1);
        break;
    }
}

void GraphicHeapTab::BarButtonCallback(const IBSButtonBar::PressResult &) {
}
