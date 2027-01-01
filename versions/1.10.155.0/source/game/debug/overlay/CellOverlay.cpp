#include "bscore/bstpoint2.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmain/bstexturearray.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/bstinterpolator.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibsgraphwidget.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "game/ai/playercharacter.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/celloverlay.local.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "shared/fileio/tes.h"
#include "shared/tesforms/world/tesobjectcell.h"

extern SettingT<DPageSettingCollection> iStartPosX;
extern SettingT<DPageSettingCollection> iStartPosY;
const unsigned int CellOverlay::uiREGWIDTH = 300;
const unsigned int CellOverlay::uiREGHEIGHT = 256;
const unsigned int CellOverlay::uiLEFTX = 2;
const unsigned int CellOverlay::uiRADARHEIGHT = 140;
const unsigned int CellOverlay::uiNUMINTCELLS = 7;
const unsigned int CellOverlay::uiNUMEXTCELLS = 49;

namespace {

const float fRADARCELLS = 7.0f;
const unsigned int uiGRIDCELLS = 7;

void ActorRadar::SetPosition(const BSTPoint2<float> &arPos) {
    Position = arPos;
}

void ActorRadar::ShowHide(bool abShow) {
    pRadar->SetVisible(abShow);
}

const unsigned int uiCELLFONTSIZE = 9;

IntCellData::IntCellData(BSGUIOverlay &arOverlay, const BSGUIWidget::Info &arInfo) {
    unsigned int x = arInfo.Position.x;
    unsigned int y = arInfo.Position.y;
    BSGUIWidget::Info widgetInfo(BSTPoint2<unsigned int>(x, y), BSTPoint2<unsigned int>(200, uiCELLFONTSIZE));
    pCellName = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
    pCellName->SetFontSize(uiCELLFONTSIZE);

    x += 200;
    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    pObjs = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
    pObjs->SetFontSize(uiCELLFONTSIZE);
}

void IntCellData::ShowHide(bool abShow) {
    pCellName->SetVisible(abShow);
    pObjs->SetVisible(abShow);
}

ExtCellData::ExtCellData(BSGUIOverlay &arOverlay, const BSGUIWidget::Info &arInfo) {
    BSGUIWidget::Info widgetInfo(arInfo.Position, BSTPoint2<unsigned int>(100, uiCELLFONTSIZE));
    pObjs = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
    pObjs->SetFontSize(uiCELLFONTSIZE);
}

// F: the center of the grid in flight, P: the player, C: the current cell
void ExtCellData::Update(TESObjectCELL *apCell) {
    if (apCell) {
        char ctempA[64];
        int iqrefs = apCell->GetQueuedRefCount();
        bool bcombined = apCell->HasLoadedCombinedObjects();
        bool bprevis = apCell->HasPrecomputedVisibilityData();
        bool bplayer = pPlayer && apCell == pPlayer->GetParentCell();
        bool bcenter = tes->GetCurrentCell() == apCell;
        bool bflight = apCell->GetDataX() == WorldToCellCoord(pPlayer->QFlightGridCenter().x) &&
                       apCell->GetDataY() == WorldToCellCoord(pPlayer->QFlightGridCenter().y);

        unsigned int uicolor;
        if (iqrefs)
            uicolor = 0xFFFFA080;
        else if (apCell->GetAttached())
            uicolor = 0xFF80FF80;
        else
            uicolor = 0xFFFFFF80;

        int irefs = apCell->GetReferenceCount();
        if (iqrefs)
            BSsprintf(ctempA, sizeof(ctempA), "%s%s%s%d-%d", bflight ? "F" : "", bplayer ? "P" : "", bcenter ? "C" : "", irefs, iqrefs);
        else
            BSsprintf(ctempA, sizeof(ctempA), "%s%s%s%d", bflight ? "F" : "", bplayer ? "P" : "", bcenter ? "C" : "", irefs);
        if (!bcombined || !bprevis)
            BSstrcat(ctempA, sizeof(ctempA), " (X)");

        pObjs->SetText(ctempA, false);
        pObjs->SetColor(uicolor);
    } else {
        pObjs->SetText("-", false);
        pObjs->SetColor(0xFF808080);
    }
}

void ExtCellData::ShowHide(bool abShow) {
    pObjs->SetVisible(abShow);
}

}  // namespace

CellOverlay::~CellOverlay() {
    for (unsigned int I = 0; I < uiNUMINTCELLS; ++I)
        delete pIntCellA[I];

    for (unsigned int I = 0; I < uiNUMEXTCELLS; ++I)
        delete pExtCellA[I];

    delete pRadar;
}

void CellOverlay::ShowHide() {
    bool bmin = QMinimized();
    bMinimizedINI.BoolR() = bmin;
    bool bshow = !bmin;
    pExtCells->SetVisible(bshow);
    pIntCells->SetVisible(bshow);
    pButtonBar->SetVisible(bshow);

    for (unsigned int I = 0; I < uiNUMEXTCELLS; ++I)
        pExtCellA[I]->ShowHide(bshow);

    for (unsigned int I = 0; I < uiNUMINTCELLS; ++I)
        pIntCellA[I]->ShowHide(bshow);

    for (unsigned int I = 0; I < 7; ++I) {
        XCoordA[I]->SetVisible(bshow);
        YCoordA[I]->SetVisible(bshow);
    }

    pRadar->ShowHide(bRadarOn & bshow);
}

void CellOverlay::DoSetPosition() {
    iStartPosX.IntR() = QInfo().Position.x;
    iStartPosY.IntR() = QInfo().Position.y;
}

void CellOverlay::SetCellCount(unsigned int auiExt, unsigned int auiInt) {
    char tempStringA[16];
    BSsprintf(tempStringA, sizeof(tempStringA), "Cells: %u/%u", auiExt, auiInt);
    pCells->SetText(tempStringA, false);
}

void CellOverlay::ToggleRadar() {
    bRadarOn = !bRadarOn;
    pRadar->ShowHide(bRadarOn && !QMinimized());
}

bool CellOverlay::InRange(int aiX, int aiY) {
    return aiX >= 0 && static_cast<unsigned int>(aiX) < uiGRIDCELLS && aiY >= 0 && static_cast<unsigned int>(aiY) < uiGRIDCELLS;
}

void CellOverlay::BarButtonCallback(const IBSButtonBar::PressResult &arResult) {
    CellOverlay *poverlay = static_cast<CellOverlay *>(arResult.pOverlay);
    switch (arResult.uiButtonIndex) {
    case 0:
        poverlay->ToggleRadar();
        break;
    }
}

bool CellOverlay::AdvanceTimer() {
    fUpdateTimer -= appTimer.QDeltaSeconds();
    bool bupdate = fUpdateTimer <= 0.0f;
    if (bupdate)
        fUpdateTimer = fUpdateRate.Float();
    return bupdate;
}

const BSFixedString CellOverlay::NameS("Cell");

SettingT<DPageSettingCollection> CellOverlay::fUpdateRate("fUpdateRate:Cell", 0.001f);

SettingT<DPageSettingCollection> CellOverlay::iStartPosX("iX:Cell", 60);

SettingT<DPageSettingCollection> CellOverlay::iStartPosY("iY:Cell", 40);

SettingT<DPageSettingCollection> CellOverlay::bMinimizedINI("bMinimized:Cell", false);

BasicOverlay::CInfo CellOverlay::CreateInfo(CellOverlay::NameS, BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(uiREGWIDTH, uiREGHEIGHT));

AutoRegisterCreator<CellOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerCellOverlay(CellOverlay::NameS);
