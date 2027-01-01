#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bscore/bsttuple.h"
#include "bsdiag/idebugvariablecollection.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/bsoverlaymanager.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/debug/overlay/debugoverlaymanager.h"
#include "game/debug/overlay/debugoverlaymanager.local.h"
#include "game/debug/overlay/debugvariableviewer.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "scaleform/gfx/as3/obj/as3_obj_qname.h"
#include "shared/misc/bgsjsonutil.h"

#undef BS_FILE
#define BS_FILE "Debug\\Overlay\\DebugOverlayManager.cpp"
namespace {

BSTPoint2<unsigned int> WidgetMarginsC(5, 5);

}
namespace {

BSTPoint2<unsigned int> ScreenMarginsC(100, 50);

}
namespace {

BSTPoint2<unsigned int> OverlayMarginsC(10, 10);

}

DebugOverlayVariableCollection::DebugOverlayVariableCollection()
    : BSGUIOverlay("MovementGeneralOverlay"), CurrentWidgetPosition(BSTPoint2<unsigned int>::ZERO), pTitle(nullptr), pButtonBar(nullptr), bExpanded(true) {
}

DebugOverlayVariableCollection::~DebugOverlayVariableCollection() {
    Kill();
}

void DebugOverlayVariableCollection::Init() {
    pTitle = static_cast<IBSTextWidget *>(
        AddWidget(InterfaceStrings::QTextWidget(), BSTPoint2<unsigned int>::ZERO, BSTPoint2<unsigned int>::ZERO));
    pButtonBar = static_cast<IBSButtonBar *>(
        AddWidget(InterfaceStrings::QButtonBarWidget(), BSTPoint2<unsigned int>::ZERO, BSTPoint2<unsigned int>::ZERO));
    SetupTitleBar();

    CurrentWidgetPosition = WidgetMarginsC;
    CurrentWidgetPosition.y += 20;

    BSTPoint2<unsigned int> dimensions;
    dimensions.x = QInfo().Dimensions.x;
    dimensions.y = CurrentWidgetPosition.y;
    SetDimensions(dimensions);
}

// The position is relative to the current line.
BSGUIWidget *DebugOverlayVariableCollection::AddWidget(const BSFixedString &arWidgetType, const BSTPoint2<unsigned int> &arPosition,
                                                       const BSTPoint2<unsigned int> &arDimensions) {
    BSGUIWidget::Info widgetInfo(CurrentWidgetPosition + arPosition, arDimensions);
    BSGUIWidget *pwidget = BSGUIOverlay::AddWidget(arWidgetType, widgetInfo);
    if (!Lines.QEmpty()) {
        unsigned int icurrentLine = Lines.QSize() - 1;
        if (arPosition.y + arDimensions.y > Lines[icurrentLine]->Height)
            Lines[icurrentLine]->Height = arPosition.y + arDimensions.y;
        Lines[icurrentLine]->pWidgetsA.Add(pwidget);
        WidgetToLineInfoMap.SetAt(pwidget, icurrentLine);
    }
    return pwidget;
}

void DebugOverlayVariableCollection::RemoveWidget(BSGUIWidget *apWidget) {
    unsigned int ilineIndex;
    if (WidgetToLineInfoMap.GetAt(apWidget, ilineIndex)) {
        unsigned int iindex = Find(Lines[ilineIndex]->pWidgetsA, apWidget);
        if (iindex != UINT_MAX) {
            Lines[ilineIndex]->pWidgetsA.Remove(iindex, 1);
            if (Lines[ilineIndex]->pWidgetsA.QEmpty())
                RemoveLine(ilineIndex);
        } else {
            BSWARNING(WARN_MENUS, "Widget was not found in the list of widgets for its matching line");
        }
        WidgetToLineInfoMap.Remove(apWidget);
    }
    BSGUIOverlay::RemoveWidget(apWidget);
}

// SetPosition makes the widget visible again.
void DebugOverlayVariableCollection::MoveWidget(BSGUIWidget *apWidget, const BSTPoint2<unsigned int> &arOffset) {
    apWidget->SetPosition(apWidget->QInfo().Position + arOffset);
    if (!bExpanded)
        apWidget->SetVisible(false);
}

void DebugOverlayVariableCollection::GetMaxWidgetDimensions(BSTPoint2<unsigned int> &arRetDimensions) const {
    arRetDimensions = QInfo().Dimensions;
    arRetDimensions.x -= WidgetMarginsC.x;
    arRetDimensions.x -= CurrentWidgetPosition.x;
    arRetDimensions.y -= WidgetMarginsC.y * 2;
}

void DebugOverlayVariableCollection::GetDefaultWidgetDimensions(BSTPoint2<unsigned int> &arRetDimensions) const {
    arRetDimensions.x = QInfo().Dimensions.x;
    arRetDimensions.x -= WidgetMarginsC.x;
    arRetDimensions.x -= CurrentWidgetPosition.x;
    arRetDimensions.y = 12;
}

void DebugOverlayVariableCollection::HideTitle() {
    pTitle->SetVisible(false);
}

void DebugOverlayVariableCollection::ToggleExpandCollapse() {
    if (bExpanded) {
        for (unsigned int iline = 0; iline < Lines.QSize(); ++iline) {
            for (unsigned int i = 0; i < Lines[iline]->pWidgetsA.QSize(); ++i)
                Lines[iline]->pWidgetsA[i]->SetVisible(false);
        }
        SetDimensions(BSTPoint2<unsigned int>(QInfo().Dimensions.x, 20));
    } else {
        SetDimensions(BSTPoint2<unsigned int>(QInfo().Dimensions.x, CurrentWidgetPosition.y));
        for (unsigned int iline = 0; iline < Lines.QSize(); ++iline) {
            for (unsigned int i = 0; i < Lines[iline]->pWidgetsA.QSize(); ++i)
                Lines[iline]->pWidgetsA[i]->SetVisible(true);
        }
    }

    bExpanded = !bExpanded;
    SetupTitleBar();
}

namespace {

void TitlebarCallback(const IBSButtonBar::PressResult &arResult) {
    BSTSmartPointer<DebugOverlayVariableCollection> spMe(static_cast<DebugOverlayVariableCollection *>(arResult.pOverlay));
    BSASSERT(386, spMe != nullptr, "DebugOverlayVariableCollection::CollapseButtonCallback() - No overlay, why did this even get called?");

    if (arResult.uiButtonIndex == 0) {
        spMe->ToggleExpandCollapse();
        DebugOverlayManager::QInstance().RepositionOverlays();
    } else if (arResult.uiButtonIndex == 1) {
        DebugOverlayManager::QInstance().RemoveOverlay(spMe);
    }
}

}  // namespace

// The buttons are made once.
void DebugOverlayVariableCollection::SetupTitleBar() {
    if (pTitle && pButtonBar && !pButtonBar->GetButtonName(0)) {
        BSTArray<IBSButtonBar::ButtonDefinition> buttons;
        buttons.Add(IBSButtonBar::ButtonDefinition("_", 0));
        buttons.Add(IBSButtonBar::ButtonDefinition("X", 1));

        BSTPoint2<unsigned int> buttonBarDimensions(40, 20);
        BSTPoint2<unsigned int> buttonBarPosition(QInfo().Dimensions.x - 40, 0);
        pButtonBar->SetPosition(buttonBarPosition);
        pButtonBar->SetDimensions(buttonBarDimensions);
        pButtonBar->SetDirection(IBSButtonBar::DIRECTION_HORIZONTAL);
        pButtonBar->SetupButtons(buttons);
        pButtonBar->SetButtonWidth(20);
        pButtonBar->SetPressCallback(&TitlebarCallback);

        BSTPoint2<unsigned int> textFieldDimensions(QInfo().Dimensions.x - 40, 20);
        pTitle->SetDimensions(textFieldDimensions);
        pTitle->SetPosition(BSTPoint2<unsigned int>(0, 0));
    }
}

void DebugOverlayVariableCollection::Expand() {
    if (!bExpanded) {
        ToggleExpandCollapse();
        DebugOverlayManager::QInstance().RepositionOverlays();
    }
}

void DebugOverlayVariableCollection::Collapse() {
    if (bExpanded) {
        ToggleExpandCollapse();
        DebugOverlayManager::QInstance().RepositionOverlays();
    }
}

bool DebugOverlayVariableCollection::IsExpanded() const {
    return bExpanded;
}

void DebugOverlayVariableCollection::MoveToNextLine() {
    CurrentWidgetPosition.y += Lines.GetLast()->Height;
    CurrentWidgetPosition.y += WidgetMarginsC.y;
    SetDimensions(BSTPoint2<unsigned int>(QInfo().Dimensions.x, CurrentWidgetPosition.y + WidgetMarginsC.y));
    DebugOverlayManager::QInstance().RepositionOverlays();
}

void DebugOverlayVariableCollection::StartGroup() {
    CurrentWidgetPosition.x += 5;
}

void DebugOverlayVariableCollection::EndGroup() {
    CurrentWidgetPosition.x -= 5;
}

void DebugOverlayVariableCollection::DoIncRef() {
    BSGUIOverlay::IncRef();
}

unsigned int DebugOverlayVariableCollection::DoDecRef() {
    return BSGUIOverlay::DecRef();
}

void DebugOverlayVariableCollection::SetName(const BSFixedString &arName) {
    Name = arName;
    pTitle->SetText(arName, false);
}

const BSFixedString &DebugOverlayVariableCollection::QName() const {
    return Name;
}

// Every variable has a line of its own.
unsigned int DebugOverlayVariableCollection::AddVariable(const BSFixedString &arName, const BSFixedString &arType) {
    unsigned int iret = UINT_MAX;
    const DebugVariableViewerFactory *pfactory = DebugVariableViewerFactoryManager::QInstance().GetFactory(arType);
    if (pfactory) {
        StartNewLine();
        DebugVariableViewer *pviewer = pfactory->Create(*this, arName);
        if (pviewer) {
            Viewers.SetAt(arName, BSTTuple<DebugVariableViewer *, BSFixedString>(pviewer, arType));
            iret = Lines.QSize() - 1;
            Lines[iret]->ViewerName = arName;
        }
        MoveToNextLine();
    }
    return iret;
}

void DebugOverlayVariableCollection::RemoveVariable(const BSFixedString &arName) {
    BSTTuple<DebugVariableViewer *, BSFixedString> viewer;
    if (Viewers.GetAt(arName, viewer)) {
        delete viewer.First;
        Viewers.Remove(arName);
    }
}

void DebugOverlayVariableCollection::MoveVariable(const BSFixedString &arName, unsigned int aiNewLineIndex) {
    unsigned int ioldLineIndex = 0;
    while (ioldLineIndex < Lines.QSize() && Lines[ioldLineIndex]->ViewerName != arName)
        ++ioldLineIndex;

    if (ioldLineIndex != Lines.QSize())
        MoveVariable(ioldLineIndex, aiNewLineIndex);
}

void DebugOverlayVariableCollection::SetEnable(const BSFixedString &arName, bool abEnable) {
    BSTTuple<DebugVariableViewer *, BSFixedString> viewer;
    if (Viewers.GetAt(arName, viewer))
        viewer.First->SetEnabled(abEnable);
}

void DebugOverlayVariableCollection::Notify(unsigned int aiNotifyEvent) {
    for (auto it = Viewers.Begin(); it != Viewers.End(); ++it) {
        BSFixedString ignoreString;
        BSTTuple<DebugVariableViewer *, BSFixedString> viewer;
        Viewers.GetAt(it, ignoreString, viewer);
        viewer.First->Notify(aiNotifyEvent);
    }
}

bool DebugOverlayVariableCollection::DoUpdateVariable(const BSFixedString &arName, const void *apRawValue, unsigned int aiRawValueSize) const {
    BSASSERT(694, apRawValue, "nullptr raw value");

    bool bret = false;
    BSTTuple<DebugVariableViewer *, BSFixedString> viewer;
    if (Viewers.GetAt(arName, viewer)) {
        const DebugVariableViewerFactory *pfactory = DebugVariableViewerFactoryManager::QInstance().GetFactory(viewer.Second);
        if (pfactory)
            bret = pfactory->UpdateVariable(*viewer.First, apRawValue, aiRawValueSize);
    }
    return bret;
}

DebugOverlayManager::DebugOverlayManager() : CurrentOverlayPosition(ScreenMarginsC) {
}

DebugOverlayManager::~DebugOverlayManager() {
    Kill();
}

void DebugOverlayManager::RepositionOverlays() {
    CurrentOverlayPosition = ScreenMarginsC;
    for (unsigned int i = 0; i < spOverlaysA.QSize(); ++i)
        PositionOverlay(spOverlaysA[i]);
}

// A full column starts the next one.
void DebugOverlayManager::PositionOverlay(const BSTSmartPointer<DebugOverlayVariableCollection> &aspOverlay) {
    unsigned int uioverlayWidth = ComputeOverlayWidth();
    unsigned int uioverlayHeight = aspOverlay->QInfo().Dimensions.y;
    if (CurrentOverlayPosition.y + ScreenMarginsC.y + uioverlayHeight >= BSGraphics::gState.uiBackBufferHeight) {
        CurrentOverlayPosition.x += uioverlayWidth + OverlayMarginsC.x;
        CurrentOverlayPosition.y = ScreenMarginsC.y;
    }
    aspOverlay->SetPosition(CurrentOverlayPosition);
    CurrentOverlayPosition.y += uioverlayHeight + OverlayMarginsC.y;
}

// Three columns fit on the screen.
unsigned int DebugOverlayManager::ComputeOverlayWidth() const {
    unsigned int uioverlayWidth = BSGraphics::gState.uiBackBufferWidth - (ScreenMarginsC.x + OverlayMarginsC.x) * 2;
    return uioverlayWidth / 3;
}
