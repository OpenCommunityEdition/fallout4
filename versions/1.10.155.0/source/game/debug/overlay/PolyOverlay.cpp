#include "bscore/bsstring.h"
#include "bscore/bstpoint2.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bsshader/bspreculledobjects.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshadowlight.h"
#include "bsshader/shadowscenenode.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/listbox.h"
#include "game/debug/overlay/polyoverlay.local.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "shared/fileio/tes.h"
#include "shared/tesforms/world/tesobjectcell.h"

namespace BSPreCulledObjects { bool QEnabled(); }
namespace BSPreCulledObjects { bool QTempDisabled(); }
namespace BSPreCulledObjects { bool QWantEnabled(); }
namespace DebugTextUtils { void FormatNumber(__int64, char *, unsigned __int64); }
extern SettingT<INISettingCollection> bUseCombinedObjects;
namespace BSGraphics { extern Renderer gRenderer; }
extern SettingT<DPageSettingCollection> iStartPosX;
extern SettingT<DPageSettingCollection> iStartPosY;
namespace BSPreCulledObjects { bool QEnabled(); }
namespace BSPreCulledObjects { bool QTempDisabled(); }
namespace BSPreCulledObjects { bool QWantEnabled(); }
namespace DebugTextUtils { void FormatNumber(__int64, char *, unsigned __int64); }
#undef BS_FILE
#define BS_FILE "Debug\\Overlay\\PolyOverlay.cpp"
const unsigned int PolyOverlay::uiREGWIDTH = 230;
const unsigned int PolyOverlay::uiREGHEIGHT = 285;
const unsigned int PolyOverlay::uiLEFTX = 2;
PolyOverlay *PolyOverlay::pInstance = nullptr;

namespace {

unsigned int uiColWidthA[4] = {71, 55, 50, 50};

const char *pNameA[4] = {"Name", "Polygons", "Objects", "Ply/Obj"};

const char *pListNames[8] = {"Main", "\nWater Refl", "\nShadows", "\nDefLight", "\nDefComposite", "\nForward", "\nRefraction", "\nTotal"};

void AddString(BSStringT<char, 128, FixedLengthMemoryManagementPol> &arDest, const char *apString) {
    arDest += apString;
    arDest += "\n";
}

void PolyStatData::Clear() {
    uiGeometry = uiTris = uiPass = uiPassTri = uiMemory = uiSkinnedTri = uiTreeTri = uiAlphaTri = uiLODTri = uiNormal = 0;
    fTrisPerObj = 0.0f;
}

PolyStatData PolyStatData::operator+(const PolyStatData &arData) {
    PolyStatData sum;
    sum.uiGeometry = uiGeometry + arData.uiGeometry;
    sum.uiTris = uiTris + arData.uiTris;
    sum.uiPass = uiPass + arData.uiPass;
    sum.uiPassTri = uiPassTri + arData.uiPassTri;
    sum.fTrisPerObj = (fTrisPerObj + arData.fTrisPerObj) * 0.5f;
    sum.uiMemory = uiMemory + arData.uiMemory;
    sum.uiSkinnedTri = uiSkinnedTri + arData.uiSkinnedTri;
    sum.uiTreeTri = uiTreeTri + arData.uiTreeTri;
    sum.uiAlphaTri = uiAlphaTri + arData.uiAlphaTri;
    sum.uiLODTri = uiLODTri + arData.uiLODTri;
    sum.uiNormal = uiNormal + arData.uiNormal;
    return sum;
}

void PolyStatData::Finalize() {
    if (uiPass > 0)
        fTrisPerObj = static_cast<float>(uiPassTri) / static_cast<float>(uiPass);
    uiNormal = uiPassTri - uiLODTri - uiAlphaTri - uiTreeTri - uiSkinnedTri;
}

void PolyStatData::GetDebugStats(BSShaderAccumulator *apAccum) {
    Clear();
    if (apAccum) {
        apAccum->GetDebugStats(uiGeometry, uiTris, uiPass, uiPassTri, uiMemory);
        apAccum->GetGroupDebugStats(uiSkinnedTri, uiTreeTri, uiAlphaTri, uiLODTri);
        Finalize();
    }
}

}  // namespace

PolyOverlay *PolyOverlay::QInstance() {
    return pInstance;
}

void PolyOverlay::SetPolyCounts() {
    if (QShown())
        Do_SetPolyCounts();
}

const BSFixedString PolyOverlay::NameS("Polygons");

SettingT<DPageSettingCollection> PolyOverlay::iStartPosX("iX:POLYGONS", 30);

SettingT<DPageSettingCollection> PolyOverlay::iStartPosY("iY:POLYGONS", 30);

SettingT<DPageSettingCollection> PolyOverlay::bMinimizedINI("bMinimized:POLYGONS", true);

SettingT<INISettingCollection> PolyOverlay::uiPolyCountYellowThreshold("uiPolyCountYellowThreshold:POLYGONS", 800000u);

SettingT<INISettingCollection> PolyOverlay::uiPolyCountRedThreshold("uiPolyCountRedThreshold:POLYGONS", 1000000u);

BasicOverlay::CInfo PolyOverlay::CreateInfo(NameS, BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(uiREGWIDTH, uiREGHEIGHT));

AutoRegisterCreator<PolyOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerPolyOverlay(PolyOverlay::NameS);

PolyOverlay::~PolyOverlay() {
    if (pInstance == this)
        pInstance = nullptr;
    delete pPolyList;
}

void PolyOverlay::DoSetPosition() {
    iStartPosX.IntR() = QInfo().Position.x;
    iStartPosY.IntR() = QInfo().Position.y;
}

void PolyOverlay::ShowHide() {
    bool bmin = QMinimized();
    bMinimizedINI.BoolR() = bmin;
    bool bshow = !bmin;
    pPolyList->ShowHide(bshow);
    pBar->SetVisible(bshow);
}

void PolyOverlay::SetPolyNames() {
    BSStringT<char, 128, FixedLengthMemoryManagementPol> nameBuffer;
    for (unsigned int ui = 0; ui < 8; ++ui)
        nameBuffer += pListNames[ui];
    pPolyList->SetText(0, nameBuffer);
}

// From black over green to yellow, and then to red.
void PolyOverlay::SetColor(unsigned int auiPolyCount) {
    unsigned int uifullRed = uiPolyCountRedThreshold.UInt();
    unsigned int uifullYellow = uiPolyCountYellowThreshold.UInt();
    float fper;
    if (auiPolyCount < uifullRed) {
        if (auiPolyCount < uifullYellow) {
            fper = static_cast<float>(auiPolyCount) / static_cast<float>(uifullYellow);
        } else {
            auiPolyCount -= uifullYellow;
            uifullRed -= uifullYellow;
            fper = static_cast<float>(auiPolyCount) / static_cast<float>(uifullRed) + 1.0f;
        }
    } else {
        fper = 2.0f;
    }

    float fred = fper * 255.0f;
    float fgreen = 255.0f;
    if (fred > 255.0f) {
        fgreen = 255.0f - (fred - 255.0f);
        fred = 255.0f;
    }
    unsigned int uicolor = ((static_cast<int>(fred) << 8 | static_cast<int>(fgreen)) << 8) | 0xFF000000;
    pPolys->SetColor(uicolor);
}

void PolyOverlay::ButtonCallback(const IBSButtonBar::PressResult &arResult) {
    BSShaderManager::SetDebugMode(BSShaderManager::GetDebugMode() != BSShaderManager::BSSM_RENDER_FADENODETRIDEBUG
                                      ? BSShaderManager::BSSM_RENDER_FADENODETRIDEBUG
                                      : BSShaderManager::BSSM_RENDER_NORMAL);
}

void UpdatePolyOverlay() {
    PolyOverlay *poverlay = PolyOverlay::QInstance();
    if (poverlay)
        poverlay->SetPolyCounts();
}
