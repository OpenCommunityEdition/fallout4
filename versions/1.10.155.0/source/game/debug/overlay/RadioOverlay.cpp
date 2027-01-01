#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bsthashmap.h"
#include "bscore/bstpoint2.h"
#include "bscore/memorycontexttracker.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/listbox.h"
#include "game/debug/overlay/radiooverlay.local.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "game/misc/radiomanager.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/fileio/tes.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

namespace BGSAudio { float QPipboyRadioMaxFrequency(); }
namespace BGSAudio { float QPipboyRadioMinFrequency(); }
extern SettingT<DPageSettingCollection> iStartPosX;
extern SettingT<DPageSettingCollection> iStartPosY;
namespace BGSAudio { float QPipboyRadioMaxFrequency(); }
namespace BGSAudio { float QPipboyRadioMinFrequency(); }
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;

namespace {

TabLite::~TabLite() {}

void TabLite::NextPrev(bool aNext) {}

void TabLite::HandleButton(unsigned int aButtonVal) {}

const char *MenuItemNamesC[RadioOverlay::MI_COUNT] = {"Transmitters", "Receivers", "PgUp", "PgDn"};

TabGroupLite::TabGroupLite() : CurrTab(UINT_MAX) {
}

void TabGroupLite::Update() {
    if (CurrTab < Tabs.QSize())
        Tabs[CurrTab]->Update();
}

void TabGroupLite::ShowHide(bool aShow) {
    if (CurrTab < Tabs.QSize())
        Tabs[CurrTab]->ShowHide(aShow);
}

void TabGroupLite::NextPrevPage(bool aNext) {
    if (CurrTab < Tabs.QSize())
        Tabs[CurrTab]->NextPrev(aNext);
}

void TabGroupLite::HandleTabButton(unsigned int aButtonVal) {
    if (CurrTab < Tabs.QSize())
        Tabs[CurrTab]->HandleButton(aButtonVal);
}

void TabGroupLite::AddTab(const BSTSmartPointer<TabLite> &arspTab) {
    if (arspTab) {
        Tabs.Add(arspTab);
        arspTab->ShowHide(false);
    }
}

void TabGroupLite::SetActiveTab(unsigned int aIndex) {
    if (aIndex < Tabs.QSize() && aIndex != CurrTab) {
        if (CurrTab < Tabs.QSize())
            Tabs[CurrTab]->ShowHide(false);

        Tabs[aIndex]->ShowHide(true);
        CurrTab = aIndex;
    }
}

TransmittersTab::~TransmittersTab() {
    delete pGrid;
}

ReceiversTab::~ReceiversTab() {
    delete pGrid;
}

void RadioOverlay::MenuButtonCallback(const IBSButtonBar::PressResult &arResult) {
    static_cast<RadioOverlay *>(arResult.pOverlay)->HandleMenuPress(static_cast<MENU_ITEMS>(arResult.uiCallbackValue));
}

void RadioOverlay::TabGroupButtonCallback(const IBSButtonBar::PressResult &arResult) {
    static_cast<RadioOverlay *>(arResult.pOverlay)->HandleTabButtonPress(arResult.uiCallbackValue);
}

LBColInfoData::LBColInfoData(unsigned int aWidth, const char *apName, IBSTextWidget::TextAlignment aAlign)
    : Width(aWidth), pName(apName), Align(aAlign) {
}

}  // namespace

const BSFixedString RadioOverlay::NameS("Radio");

SettingT<DPageSettingCollection> RadioOverlay::iStartPosX("iX:Radio", 50);

SettingT<DPageSettingCollection> RadioOverlay::iStartPosY("iY:Radio", 50);

SettingT<DPageSettingCollection> RadioOverlay::bMinimizedINI("bMinimized:Radio", false);

SettingT<DPageSettingCollection> RadioOverlay::iActiveTab("iTab:Radio", 0);

namespace {

const LBColInfoData TransColData[TransmittersTab::TC_COUNT] = {
    LBColInfoData(75, "Ref ID", IBSTextWidget::ALIGNMENT_LEFT),
    LBColInfoData(225, "Ref Name", IBSTextWidget::ALIGNMENT_LEFT),
    LBColInfoData(300, "Parent Space", IBSTextWidget::ALIGNMENT_LEFT),
    LBColInfoData(40, "Enabled", IBSTextWidget::ALIGNMENT_CENTER),
    LBColInfoData(70, "Freq", IBSTextWidget::ALIGNMENT_RIGHT),
    LBColInfoData(125, "Fuzzy Range", IBSTextWidget::ALIGNMENT_RIGHT),
    LBColInfoData(75, "Player Dist", IBSTextWidget::ALIGNMENT_RIGHT),
    LBColInfoData(40, "Det.", IBSTextWidget::ALIGNMENT_CENTER),
};

const LBColInfoData RcvrColData[ReceiversTab::RC_COUNT] = {
    LBColInfoData(75, "Ref ID", IBSTextWidget::ALIGNMENT_RIGHT),
    LBColInfoData(125, "Ref Name", IBSTextWidget::ALIGNMENT_LEFT),
    LBColInfoData(300, "Parent Space", IBSTextWidget::ALIGNMENT_LEFT),
    LBColInfoData(50, "On?", IBSTextWidget::ALIGNMENT_CENTER),
    LBColInfoData(100, "Curr/Station Freq", IBSTextWidget::ALIGNMENT_CENTER),
    LBColInfoData(50, "Volume", IBSTextWidget::ALIGNMENT_RIGHT),
    LBColInfoData(250, "Output Model", IBSTextWidget::ALIGNMENT_LEFT),
};

AutoRegisterCreator<RadioOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerRadioOverlay(RadioOverlay::NameS);

BasicOverlay::CInfo RadioOverlayCInfoC(RadioOverlay::NameS, BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(100, 100));

const unsigned int BasicOverlayHeaderHtC = BasicOverlay::uiBUTTONH;
const unsigned int MenuCtrlHt = BasicOverlay::uiBUTTONH;

const unsigned int TableFontSize = 12;
const unsigned int RowsPerPage = 30;
const unsigned int ColHeaderHt = BasicOverlay::uiBUTTONH;
const unsigned int TableRowsHt = 480;

const unsigned int TableTotalHt = ColHeaderHt + TableRowsHt;

const unsigned int TotalOverlayHtC = BasicOverlayHeaderHtC + MenuCtrlHt + TableTotalHt;

typedef BSStringT<char, 7680, FixedLengthMemoryManagementPol> ColumnString;

// The names of the cells and worlds are built only once.
BSTHashMap<unsigned __int64, BSFixedString> ParentSpaceStringMap;

unsigned __int64 LocToParentKey(TESWorldSpace *apWorld, TESObjectCELL *apParent, const NiPoint3A &arLoc) {
    if (apWorld) {
        const unsigned __int64 world = static_cast<unsigned __int64>(apWorld->GetFormID()) << 32;
        unsigned __int64 retval = (WorldToCellCoord(arLoc.x) << 16) & 0xFFFF0000;
        retval |= WorldToCellCoord(arLoc.y) & 0xFFFF;
        return retval | world;
    }
    if (apParent)
        return apParent->GetFormID();
    return 0;
}

const char *GetParentSpaceString(TESObjectREFR &arRef) {
    TESWorldSpace *pworld = arRef.GetWorldSpace();
    TESObjectCELL *pparentCell = arRef.GetParentCell();
    const unsigned __int64 parentKey = LocToParentKey(pworld, pparentCell, arRef.GetLocationOnReference());
    BSFixedString parentStr;
    if (!ParentSpaceStringMap.GetAt(parentKey, parentStr)) {
        char buf[256];
        if (pworld) {
            const char *pworldName = pworld->GetFormEditorID();
            const int icellx = WorldToCellCoord(arRef.GetLocationOnReference().x);
            const int icelly = WorldToCellCoord(arRef.GetLocationOnReference().y);
            BSsprintf(buf, sizeof(buf), "%s [%i,%i] (%s)", pworldName, icellx, icelly, pparentCell ? pparentCell->GetFormEditorID() : "");
        } else if (pparentCell) {
            BSstrcpy(buf, sizeof(buf), pparentCell->GetFormEditorID());
        } else {
            BSstrcpy(buf, sizeof(buf), "... None?");
        }
        parentStr = buf;
        ParentSpaceStringMap.SetAt(parentKey, parentStr);
    }
    return parentStr;
}

void ScrubParentSpaceStrings() {
    ParentSpaceStringMap.Clear(true);
}

const char *GetRefName(TESObjectREFR &arRef) {
    const char *prefName = "<NoName>";
    if (arRef.QIsPlayer()) {
        prefName = "Player";
    } else {
        const char *ptemp = arRef.GetDisplayFullName();
        if (!BSstrempty(ptemp))
            prefName = ptemp;
    }
    return prefName;
}

int CompareBools(bool aBool1, bool aBool2) {
    const int val1 = aBool1 ? 0 : 1;
    const int val2 = aBool2 ? 0 : 1;
    return val1 - val2;
}

int CompareFloats(float aFloat1, float aFloat2) {
    int retval = 0;
    if (aFloat1 > aFloat2)
        retval = 1;
    else if (aFloat1 < aFloat2)
        retval = -1;
    return retval;
}

int CompareRefIDs(BSPointerHandle<TESObjectREFR> aRef1, BSPointerHandle<TESObjectREFR> aRef2) {
    TESObjectREFRPtr spref1(aRef1);
    TESObjectREFRPtr spref2(aRef2);
    const unsigned int refID1 = spref1 ? spref1->GetFormID() : 0;
    const unsigned int refID2 = spref2 ? spref2->GetFormID() : 0;
    int retval = 0;
    if (refID1 < refID2)
        retval = -1;
    else if (refID1 > refID2)
        retval = 1;
    return retval;
}

int CompareRefParents(BSPointerHandle<TESObjectREFR> aRef1, BSPointerHandle<TESObjectREFR> aRef2) {
    TESObjectREFRPtr spref1(aRef1);
    TESObjectREFRPtr spref2(aRef2);
    const char *refID1 = spref1 ? GetParentSpaceString(*spref1) : "";
    const char *refID2 = spref2 ? GetParentSpaceString(*spref2) : "";
    return BSstricmp(refID1, refID2);
}

int CompareRefEnabledStatus(BSPointerHandle<TESObjectREFR> aRef1, BSPointerHandle<TESObjectREFR> aRef2) {
    TESObjectREFRPtr spref1(aRef1);
    TESObjectREFRPtr spref2(aRef2);
    const bool ref1Enabled = spref1 && !spref1->GetDisabled();
    const bool ref2Enabled = spref2 && !spref2->GetDisabled();
    return CompareBools(ref1Enabled, ref2Enabled);
}

int CompareOutputModels(const BGSSoundOutput *apOPM1, const BGSSoundOutput *apOPM2) {
    const char *pname1 = apOPM1 ? apOPM1->GetDebugID() : "";
    const char *pname2 = apOPM2 ? apOPM2->GetDebugID() : "";
    return BSstricmp(pname1, pname2);
}

TransmittersTab::TransmittersTab(BasicOverlay &arOverlay) : pGrid(new ListBox(&arOverlay)), CurrGridPage(0), SortColumn(TC_FREQ), SortAscending(true) {
    ListBox::ColumnInfo ci;
    ci.pOwner = &arOverlay;
    ci.uiFontSize = TableFontSize;
    ci.Callback = &RadioOverlay::TabGroupButtonCallback;

    unsigned int x = 0;
    unsigned int y = TotalOverlayHtC - TableTotalHt;
    unsigned int h = TableTotalHt;
    for (unsigned int i = 0; i < TC_COUNT; ++i) {
        unsigned int w = TransColData[i].Width;
        ci.Position = BSTPoint2<unsigned int>(x, y);
        ci.Dimensions = BSTPoint2<unsigned int>(w, h);
        ci.pName = TransColData[i].pName;
        ci.Alignment = TransColData[i].Align;
        ci.CallbackValue = i;
        pGrid->Add(ci);
        x += w;
    }
}

void TransmittersTab::ShowHide(bool aShow) {
    if (pGrid)
        pGrid->ShowHide(aShow);
}

void TransmittersTab::NextPrev(bool aNext) {
    CurrGridPage += aNext ? 1 : -1;
}

void TransmittersTab::HandleButton(unsigned int aButtonVal) {
    TRANS_COLS oldSort = SortColumn;
    SortColumn = static_cast<TRANS_COLS>(aButtonVal);
    if (oldSort == SortColumn)
        SortAscending = !SortAscending;
}

ReceiversTab::ReceiversTab(BasicOverlay &arOverlay) : pGrid(new ListBox(&arOverlay)), CurrGridPage(0), SortColumn(RC_FREQ), SortAscending(true) {
    ListBox::ColumnInfo ci;
    ci.pOwner = &arOverlay;
    ci.uiFontSize = TableFontSize;
    ci.Callback = &RadioOverlay::TabGroupButtonCallback;

    unsigned int x = 0;
    unsigned int y = TotalOverlayHtC - TableTotalHt;
    unsigned int h = TableTotalHt;
    for (unsigned int i = 0; i < RC_COUNT; ++i) {
        unsigned int w = RcvrColData[i].Width;
        ci.Position = BSTPoint2<unsigned int>(x, y);
        ci.Dimensions = BSTPoint2<unsigned int>(w, h);
        ci.pName = RcvrColData[i].pName;
        ci.Alignment = RcvrColData[i].Align;
        ci.CallbackValue = i;
        pGrid->Add(ci);
        x += w;
    }
}

void ReceiversTab::ShowHide(bool aShow) {
    if (pGrid)
        pGrid->ShowHide(aShow);
}

void ReceiversTab::NextPrev(bool aNext) {
    CurrGridPage += aNext ? 1 : -1;
}

void ReceiversTab::HandleButton(unsigned int aButtonVal) {
    RCVR_COLS oldSort = SortColumn;
    SortColumn = static_cast<RCVR_COLS>(aButtonVal);
    if (oldSort == SortColumn)
        SortAscending = !SortAscending;
}

RadioOverlay::RadioOverlay() : BasicOverlay(RadioOverlayCInfoC), MenuButtons(MI_COUNT), pMenuBar(nullptr) {
    AutoMemContext tempMemContext34(MC_DEBUG_SYSTEM, true, "Debug\\Overlay\\RadioOverlay.cpp", 860);

    unsigned int transWidth = 0;
    for (const LBColInfoData &rcol : TransColData)
        transWidth += rcol.Width;

    unsigned int rcvrWidth = 0;
    for (const LBColInfoData &rcol : RcvrColData)
        rcvrWidth += rcol.Width;

    NewSize(BSTPoint2<unsigned int>(BSMAX(transWidth, rcvrWidth), TotalOverlayHtC));

    BSTPoint2<unsigned int> newPos(iStartPosX.Int(), iStartPosY.Int());
    SetPosition(newPos);
    SetMinimized(bMinimizedINI.Bool());

    for (unsigned int i = 0; i < MI_COUNT; ++i)
        MenuButtons.Add(MenuItemNamesC[i], i);

    BSGUIWidget::Info widgetInfo(BSTPoint2<unsigned int>(0, BasicOverlayHeaderHtC), BSTPoint2<unsigned int>(400, MenuCtrlHt));
    pMenuBar = static_cast<IBSButtonBar *>(AddWidget(InterfaceStrings::QButtonBarWidget(), widgetInfo));
    pMenuBar->SetupButtons(MenuButtons);
    pMenuBar->SetPressCallback(&MenuButtonCallback);
    pMenuBar->SetButtonWidth(100);

    TabGroup.AddTab(BSTSmartPointer<TabLite>(new TransmittersTab(*this)));
    TabGroup.AddTab(BSTSmartPointer<TabLite>(new ReceiversTab(*this)));
    TabGroup.SetActiveTab(iActiveTab.Int());

    SetSize();
}

RadioOverlay::~RadioOverlay() {
    ScrubParentSpaceStrings();
}

void RadioOverlay::Update() {
    BasicOverlay::Update();
    if (QShown() && !QMinimized())
        TabGroup.Update();
}

void RadioOverlay::ShowHide() {
    const bool bmin = QMinimized();
    bMinimizedINI.BoolR() = bmin;
    const bool bshow = !bmin;
    TabGroup.ShowHide(bshow);
    if (pMenuBar)
        pMenuBar->SetVisible(bshow);
}

void RadioOverlay::HandleMenuPress(MENU_ITEMS aItem) {
    if (aItem < MI_PREV) {
        TabGroup.SetActiveTab(aItem);
        iActiveTab.IntR() = aItem;
    } else if (aItem == MI_PREV) {
        TabGroup.NextPrevPage(false);
    } else if (aItem == MI_NEXT) {
        TabGroup.NextPrevPage(true);
    }
}

void RadioOverlay::DoSetPosition() {
    iStartPosX.IntR() = QInfo().Position.x;
    iStartPosY.IntR() = QInfo().Position.y;
}

void RadioOverlay::HandleTabButtonPress(unsigned int aButtonVal) {
    TabGroup.HandleTabButton(aButtonVal);
}

}  // namespace
