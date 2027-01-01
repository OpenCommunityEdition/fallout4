#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/collisionmeshoverlay.local.h"
#include "game/debug/overlay/listbox.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/gamebryoenums.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace BSOverlayInput { const BSFixedString &Down(); }
namespace BSOverlayInput { const BSFixedString &PageDown(); }
namespace BSOverlayInput { const BSFixedString &PageUp(); }
namespace BSOverlayInput { const BSFixedString &Up(); }
extern SettingT<DPageSettingCollection> iStartPosX;
extern SettingT<DPageSettingCollection> iStartPosY;
namespace BSOverlayInput { const BSFixedString &Down(); }
namespace BSOverlayInput { const BSFixedString &PageDown(); }
namespace BSOverlayInput { const BSFixedString &PageUp(); }
namespace BSOverlayInput { const BSFixedString &Up(); }
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;
unsigned int uiColMeshColWidthA[CM_COUNT] = {190, 60, 110, 85};
const char *pColMeshNameA[CM_COUNT] = {"Refr ID", "Tri Count", "Col/Render Tri Ratio", "Tri per m^3"};
CollisionMeshOverlay *CollisionMeshOverlay::pInstance = nullptr;
const unsigned int CollisionMeshOverlay::uiREGWIDTH = 450;
const unsigned int CollisionMeshOverlay::uiREGHEIGHT = 310;
const unsigned int CollisionMeshOverlay::uiLEFTX = 2;
namespace {

const unsigned int uiLINESPERPAGE = 19;

}

namespace {

RenderTriGeomCountVistor::RenderTriGeomCountVistor() : uiTriCount(0) {
}

bool FindMeshEntFunctor::operator()(const EntityMeshData &arMeshData, hknpBodyId aID) const {
    return arMeshData.id == aID;
}

TriCountCmp::TriCountCmp(bool abFlip) : iFlip(abFlip ? -1 : 1) {
}

int TriCountCmp::operator()(const EntityMeshData &arMeshDataA, const EntityMeshData &arMeshDataB) const {
    return arMeshDataA.uiNumTris < arMeshDataB.uiNumTris ? -iFlip : arMeshDataA.uiNumTris > arMeshDataB.uiNumTris ? iFlip : 0;
}

RefrCmp::RefrCmp(bool abFlip) : iFlip(abFlip ? -1 : 1) {
}

int RefrCmp::operator()(const EntityMeshData &arMeshDataA, const EntityMeshData &arMeshDataB) const {
    TESObjectREFRPtr sprefrA(arMeshDataA.hRefr), sprefrB(arMeshDataB.hRefr);
    const unsigned int uirefrIDA = sprefrA ? sprefrA->GetFormID() : 0;
    const unsigned int uirefrIDB = sprefrB ? sprefrB->GetFormID() : 0;
    return uirefrIDA < uirefrIDB ? -iFlip : uirefrIDA > uirefrIDB ? iFlip : 0;
}

ColRenderRatioCmp::ColRenderRatioCmp(bool abFlip) : iFlip(abFlip ? -1 : 1) {
}

int ColRenderRatioCmp::operator()(const EntityMeshData &arMeshDataA, const EntityMeshData &arMeshDataB) const {
    return arMeshDataA.fColRenderTriRatio < arMeshDataB.fColRenderTriRatio   ? -iFlip
           : arMeshDataA.fColRenderTriRatio > arMeshDataB.fColRenderTriRatio ? iFlip
                                                                             : 0;
}

TriPerVolCmp::TriPerVolCmp(bool abFlip) : iFlip(abFlip ? -1 : 1) {
}

int TriPerVolCmp::operator()(const EntityMeshData &arMeshDataA, const EntityMeshData &arMeshDataB) const {
    return arMeshDataA.fTriPerCubicMeter < arMeshDataB.fTriPerCubicMeter   ? -iFlip
           : arMeshDataA.fTriPerCubicMeter > arMeshDataB.fTriPerCubicMeter ? iFlip
                                                                           : 0;
}

}  // namespace

CollisionMeshOverlay *CollisionMeshOverlay::QInstance() {
    return pInstance;
}

void CollisionMeshOverlay::FlipSort() {
    bUpdateSort = true;
    bSortDir = !bSortDir;
}

COLMESH_COL CollisionMeshOverlay::QSort() const {
    return eSort;
}

void CollisionMeshOverlay::SetSort(COLMESH_COL aeSort) {
    eSort = aeSort;
    bUpdateSort = true;
}

void CollisionMeshOverlay::ResetDisplayPage() {
    uiDisplayPage = 0;
}

const BSFixedString CollisionMeshOverlay::NameS("CollisionMesh");

SettingT<DPageSettingCollection> CollisionMeshOverlay::iStartPosX("iX:CollisionMesh", 90);

SettingT<DPageSettingCollection> CollisionMeshOverlay::iStartPosY("iY:CollisionMesh", 30);

SettingT<DPageSettingCollection> CollisionMeshOverlay::bMinimizedINI("bMinimized:CollisionMesh", true);

SettingT<INISettingCollection> CollisionMeshOverlay::uiTriCountYellowThreshold("uiTriCountYellowThreshold:CollisionMesh", 150000u);

SettingT<INISettingCollection> CollisionMeshOverlay::uiTriCountRedThreshold("uiTriCountRedThreshold:CollisionMesh", 250000u);

BasicOverlay::CInfo CollisionMeshOverlay::CreateInfo(CollisionMeshOverlay::NameS, BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(uiREGWIDTH, uiREGHEIGHT));

AutoRegisterCreator<CollisionMeshOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> >
    registerCollisionMeshOverlay(CollisionMeshOverlay::NameS);

CollisionMeshOverlay::~CollisionMeshOverlay() {
    if (pInstance == this)
        pInstance = nullptr;
    delete pMeshList;
}

void CollisionMeshOverlay::DoSetPosition() {
    iStartPosX.IntR() = QInfo().Position.x;
    iStartPosY.IntR() = QInfo().Position.y;
}

void CollisionMeshOverlay::ShowHide() {
    bool bmin = QMinimized();
    bMinimizedINI.BoolR() = bmin;
    bool bshow = !bmin;
    pMeshList->ShowHide(bshow);
    pPrevButton->SetVisible(bshow);
    pNextButton->SetVisible(bshow);
}

// From green to yellow at the first threshold, and to red at the second one
void CollisionMeshOverlay::SetColor(unsigned int auiTriCount) {
    const unsigned int uifullRed = uiTriCountRedThreshold.UInt();
    const unsigned int uifullYellow = uiTriCountYellowThreshold.UInt();
    float fper;
    if (auiTriCount < uifullRed) {
        if (auiTriCount < uifullYellow)
            fper = static_cast<float>(auiTriCount) / static_cast<float>(uifullYellow);
        else
            fper = static_cast<float>(auiTriCount - uifullYellow) / static_cast<float>(uifullRed - uifullYellow) + 1.0f;
    } else {
        fper = 2.0f;
    }
    float fred = fper * 255.0f;
    float fgreen = 255.0f;
    if (fred > 255.0f) {
        fgreen -= fred - 255.0f;
        fred = 255.0f;
    }
    const unsigned int uicolor = 0xFF000000 | (((static_cast<int>(fred) << 8) | static_cast<int>(fgreen)) << 8);
    pTriText->SetColor(uicolor);
}

void CollisionMeshOverlay::SortButtonCallback(const IBSButtonBar::PressResult &arResult) {
    COLMESH_COL enewSort = static_cast<COLMESH_COL>(arResult.uiCallbackValue % CM_COUNT);
    CollisionMeshOverlay *pinst = QInstance();
    if (pinst) {
        if (enewSort == pinst->QSort())
            pinst->FlipSort();
        else
            pinst->SetSort(enewSort);
        pinst->ResetDisplayPage();
    }
}

void CollisionMeshOverlay::NextButtonCallback(const IBSButtonBar::PressResult &) {
    CollisionMeshOverlay *pinst = QInstance();
    if (pinst)
        pinst->NextDisplayPage();
}

void CollisionMeshOverlay::PrevButtonCallback(const IBSButtonBar::PressResult &) {
    CollisionMeshOverlay *pinst = QInstance();
    if (pinst)
        pinst->PrevDisplayPage();
}

void CollisionMeshOverlay::NextDisplayPage() {
    if ((uiDisplayPage + 1) * uiLINESPERPAGE < MeshDataA.QSize())
        ++uiDisplayPage;
}

void CollisionMeshOverlay::PrevDisplayPage() {
    if (uiDisplayPage > 0)
        --uiDisplayPage;
}

void CollisionMeshOverlay::ProcessInput(const BSFixedString &arEvent) {
    if (!QMinimized()) {
        if (BSOverlayInput::Up() == arEvent || BSOverlayInput::PageUp() == arEvent) {
            PrevDisplayPage();
            return;
        }
        if (BSOverlayInput::Down() == arEvent || BSOverlayInput::PageDown() == arEvent) {
            NextDisplayPage();
            return;
        }
    }
    BasicOverlay::ProcessInput(arEvent);
}
