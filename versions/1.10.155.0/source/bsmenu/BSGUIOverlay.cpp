#include "bscore/bstarrayalg.h"
#include "bscore/memorycontexttracker.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/bsoverlayrenderinfo.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bssystem/bstcreatefactory.h"

#undef BS_FILE
#define BS_FILE "BSGUIOverlay.cpp"

namespace BSOverlayInput {

const BSFixedString &Up() { static const BSFixedString str("Up"); return str; }

const BSFixedString &Down() { static const BSFixedString str("Down"); return str; }

const BSFixedString &Left() { static const BSFixedString str("Left"); return str; }

const BSFixedString &Right() { static const BSFixedString str("Right"); return str; }

const BSFixedString &PageUp() { static const BSFixedString str("PageUp"); return str; }

const BSFixedString &PageDown() { static const BSFixedString str("PageDown"); return str; }

const BSFixedString &ToggleMinimize() { static const BSFixedString str("ToggleMinimize"); return str; }

const BSFixedString &ToggleMove() { static const BSFixedString str("ToggleMove"); return str; }

const BSFixedString &Close() { static const BSFixedString str("Close"); return str; }

const BSFixedString &F1() { static const BSFixedString str("F1"); return str; }

const BSFixedString &F2() { static const BSFixedString str("F2"); return str; }

const BSFixedString &F3() { static const BSFixedString str("F3"); return str; }

const BSFixedString &F12() { static const BSFixedString str("F12"); return str; }

const BSFixedString &LTrigger() { static const BSFixedString str("LTrigger"); return str; }

const BSFixedString &RTrigger() { static const BSFixedString str("RTrigger"); return str; }

const BSFixedString &Backspace() { static const BSFixedString str("Backspace"); return str; }

const BSFixedString &Enter() { static const BSFixedString str("Enter"); return str; }

const BSFixedString &B() { static const BSFixedString str("B"); return str; }

const BSFixedString &X() { static const BSFixedString str("X"); return str; }

const BSFixedString &Y() { static const BSFixedString str("Y"); return str; }

}  // namespace BSOverlayInput

BSGUIOverlay::BSGUIOverlay(const char *apType)
    : OverlayInfo(BSTPoint2<unsigned int>::ZERO, BSTPoint2<unsigned int>::ZERO), pType(apType), pRenderInfo(nullptr), pInstanceName(nullptr),
      bShown(false), bUpdateVisibility(false), bHasFocus(false) {
}

BSGUIOverlay::~BSGUIOverlay() {
    RemoveAllWidgets();
    Hide();
    OverlayObj.SetNull();
}

bool BSGUIOverlay::Show(BSOverlayRenderInfo &arRenderInfo) {
    pRenderInfo = &arRenderInfo;
    bShown = true;
    if (UpdateVisibility()) {
        for (BSGUIWidget *iter : Widgets)
            iter->UpdateVisible();
        return true;
    }
    return false;
}

bool BSGUIOverlay::Hide() {
    bool bsuccessfulHide = false;
    bShown = false;
    for (BSGUIWidget *iter : Widgets)
        iter->UpdateVisible(false);
    bsuccessfulHide = UpdateVisibility();
    pRenderInfo = nullptr;
    return bsuccessfulHide;
}

void BSGUIOverlay::SetInfo(const Info &arInfo) {
    OverlayInfo = arInfo;
    UpdateVisibility();
}

void BSGUIOverlay::SetPosition(const BSTPoint2<unsigned int> &arPosition) {
    OverlayInfo.Position = arPosition;
    DoSetPosition();
    UpdateVisibility();
}

void BSGUIOverlay::SetDimensions(const BSTPoint2<unsigned int> &arDimensions) {
    OverlayInfo.Dimensions = arDimensions;
    DoSetDimensions();
    UpdateVisibility();
}

void BSGUIOverlay::SetID(unsigned int auiInstance) {
    Name.SPrintF("%s%u", pType, auiInstance);
    if (pInstanceName)
        pInstanceName->SetText(Name.QString(), false);
}

void BSGUIOverlay::SetShowInstanceName(bool abTF) {
    if (pInstanceName)
        pInstanceName->SetVisible(abTF);
    else if (abTF) {
        BSGUIWidget::Info titleInfo(BSTPoint2<unsigned int>::ZERO, BSTPoint2<unsigned int>(100, 50));
        pInstanceName = static_cast<IBSTextWidget *>(AddWidget(InterfaceStrings::QTextWidget(), titleInfo));
    }
}

bool BSGUIOverlay::GetOverlayObj(Scaleform::GFx::Value &arOverlayObj) const {
    arOverlayObj = OverlayObj;
    return IsOverlayObjectValid();
}

void BSGUIOverlay::SetOverlayObj(Scaleform::GFx::Value &arOverlayObj) { OverlayObj = arOverlayObj; }

bool BSGUIOverlay::IsOverlayObjectValid() const {
    return OverlayObj.IsDisplayObject();
}

BSGUIWidget *BSGUIOverlay::AddWidget(const BSFixedString &arWidgetType, const BSGUIWidget::Info &arInfo) {
    AutoMemContext tempMemContext(MC_DEBUG_SYSTEM, true, BS_FILE, 222);
    BSGUIWidget *pwidget = BSTCreateFactoryManager<BSFixedString, BSGUIWidget, 8>::Create(arWidgetType);
    if (pwidget) {
        pwidget->Init(*this, arInfo);
        Widgets.Add(pwidget);
    }
    return pwidget;
}

void BSGUIOverlay::RemoveWidget(BSGUIWidget *apWidget) {
    unsigned int uifoundIndex = Find(Widgets, apWidget);
    if (uifoundIndex != 0xFFFFFFFF) {
        Widgets.Remove(uifoundIndex, 1);
        apWidget->SetVisible(false);
        delete apWidget;
    }
}

void BSGUIOverlay::RemoveAllWidgets() {
    for (BSGUIWidget *iter : Widgets) {
        if (iter) {
            iter->SetVisible(false);
            delete iter;
        }
    }
    Widgets.Clear(true);
}

void BSGUIOverlay::SetFocus(bool abHasFocus) {
    if (pRenderInfo)
        pRenderInfo->SetOverlayFocus(*this, abHasFocus);
    bHasFocus = abHasFocus;
    DoSetFocus(abHasFocus);
}
