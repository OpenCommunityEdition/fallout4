#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesland.h"
#include "shared/tesforms/world/teslandtexture.h"
#include "shared/tesforms/world/tesobjectcell.h"

namespace { extern TESLandTexture *pDefText; }
namespace { extern unsigned short *pDefTriListBLOCK; }
extern __declspec(thread) MEM_CONTEXT etMemContextS;

SettingT<INISettingCollection> bDisableLandTextureLoad("bDisableLandTextureLoad:Display", false);

namespace {

void UpdateGrassVisibility(void *apCell, bool abShow) {
    if (apCell)
        static_cast<TESObjectCELL *>(apCell)->ShowGrass(abShow);
}

}  // namespace

SettingT<INISettingCollection> bCurrentCellOnly("bCurrentCellOnly:Landscape", false);

SettingT<INISettingCollection> TESObjectLAND::sDefaultLandDiffuseTexture("sDefaultLandDiffuseTexture:Landscape",
    "Ground\\CommonwealthDefault01_d.dds");

SettingT<INISettingCollection> TESObjectLAND::sDefaultLandNormalTexture("sDefaultLandNormalTexture:Landscape",
    "Ground\\CommonwealthDefault01_n.dds");

SettingT<INISettingCollection> TESObjectLAND::sDefaultLandSpecularTexture("sDefaultLandSpecularTexture:Landscape",
    "Ground\\CommonwealthDefault01_s.dds");

TESLandTexture *TESObjectLAND::GetDefaultTexture() {
    return pDefText;
}

unsigned short *TESObjectLAND::GetDefTriListBLOCK() {
    return pDefTriListBLOCK;
}

void TESObjectLAND::InitializeStatics() {
    TESObjectLAND::LoadedLandData::InitSDM();
    bStaticsDefined = true;
}

void TESObjectLAND::KillStatics() {
    if (bStaticsDefined)
        TESObjectLAND::LoadedLandData::KillSDM();
    bStaticsDefined = false;
}

void TESObjectLAND::GetCellXY(int &arX, int &arY) const {
    if (pLoadedData) {
        arX = pLoadedData->iCellX;
        arY = pLoadedData->iCellY;
    } else if (pParentCell) {
        pParentCell->GetDataXandY(arX, arY);
    } else {
        arY = 0;
        arX = 0;
    }
}

int TESObjectLAND::GetCellX() const {
    if (pLoadedData)
        return pLoadedData->iCellX;
    if (pParentCell)
        return pParentCell->GetDataX();
    return 0;
}

int TESObjectLAND::GetCellY() const {
    if (pLoadedData)
        return pLoadedData->iCellY;
    if (pParentCell)
        return pParentCell->GetDataY();
    return 0;
}

bool TESObjectLAND::GetLandRemapped() const {
    return ((Data.iFlags >> 10) & 1) != 0;
}

void TESObjectLAND::SetLandRemapped(bool abVal) {
    if (abVal)
        Data.iFlags |= 0x400;
    else
        Data.iFlags &= ~0x400;
}

bool TESObjectLAND::HasGoodNormals() const {
    return ((Data.iFlags >> 4) & 1) != 0;
}

void TESObjectLAND::SetGoodNormals(bool abVal) {
    if (abVal)
        Data.iFlags |= 0x10;
    else
        Data.iFlags &= ~0x10;
}

void TESObjectLAND::SetVertex(int aiblock, int index, const NiPoint3 &aVert) {
    if (pLoadedData)
        pLoadedData->pfHeights[aiblock * 289 + index] = aVert.z - pLoadedData->fBaseHeight;
}

void TESObjectLAND::SetColorA(int aiBlock, int index, const NiColorA &arColor) {
    pLoadedData->pColors[aiBlock][index][0] = static_cast<unsigned char>(static_cast<__int64>(arColor.r * 255.0f));
    pLoadedData->pColors[aiBlock][index][1] = static_cast<unsigned char>(static_cast<__int64>(arColor.g * 255.0f));
    pLoadedData->pColors[aiBlock][index][2] = static_cast<unsigned char>(static_cast<__int64>(arColor.b * 255.0f));
}

TESForm *TESObjectLAND::CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm *, TESForm *, BSTDefaultScatterTable> *apCopyMap) {
    return dynamic_cast<TESObjectLAND *>(TESForm::CreateDuplicateForm(false, apCopyMap));
}

void TESObjectLAND::ClearData() {
    TESForm::ClearData();
    UnLoadVertices();
}

NiNode *TESObjectLAND::GetQuadLandNode(unsigned int auiBlock) {
    if (pLoadedData && pLoadedData->ppMesh[auiBlock])
        return pLoadedData->ppMesh[auiBlock];
    return 0;
}

bool TESObjectLAND::UnLoadVertices() {
    AutoMemContext memContext(MC_GAME_TERRAIN, true, __FILE__, __LINE__);
    Data.iFlags &= ~0x8;
    Detach3D();
    TESObjectLAND::LoadedLandData::Release(pLoadedData);
    pLoadedData = 0;
    return true;
}

void TESObjectLAND::UpdateAllLandShaderBuffers() {}

void TESObjectLAND::CopyIntoLandShaderBuffers(TESObjectLAND *apLand) {}

void TESObjectLAND::RemoveFromLandShaderBuffers(TESObjectLAND *apLand) {}

void TESObjectLAND::UpdateGPUShaderBuffers() {}

void TESObjectLAND::ClearLandShaderBuffers() {}

void TESObjectLAND::CullLandShaderBuffers() {}

void TESObjectLAND::DebugOutputLandShaderData() {}

void TESObjectLAND::MarkLandForHiRes() {
    Data.iFlags |= 0x20;
}

void TESObjectLAND::SetAltered(bool abVal) {
    TESForm::SetAltered(abVal);
    if (abVal && pParentCell)
        pParentCell->SetAltered(true);
}

bool TESObjectLAND::IsLandAltered() {
    return (Data.iFlags & 0x27) != 0;
}

void TESObjectLAND::MarkLoaded(bool loaded) {
    if (loaded)
        Data.iFlags |= 8;
    else
        Data.iFlags &= ~0x8;
}

void TESObjectLAND::AssignTexture(const NiPoint3 &aCoord, TESLandTexture *apTexture) {
    COORD_DATA kCOORD_DATA;
    if (GetCoordData(&kCOORD_DATA, aCoord, 8))
        Data.iFlags |= 4;
}

void TESObjectLAND::AssignTexture(const COORD_DATA &aCoord, TESLandTexture *apTexture) {
    Data.iFlags |= 4;
}

TESLandTexture *TESObjectLAND::GetDefaultTexture(unsigned char acBlock) {
    if (acBlock < 4 && pLoadedData)
        return pLoadedData->pDefQuadTexture[acBlock];
    return 0;
}

TESLandTexture *TESObjectLAND::GetTexture(unsigned char acBlock, unsigned short asTexIndex) {
    return acBlock < 4 && asTexIndex < 12 && pLoadedData ? pLoadedData->pQuadTextureArray[acBlock][asTexIndex] : 0;
}

int TESObjectLAND::GetTextureIndex(unsigned char acBlock, TESLandTexture *apTexture) {
    if (apTexture && acBlock < 4 && pLoadedData) {
        for (unsigned int i = 0; i < 12; ++i) {
            if (pLoadedData->pQuadTextureArray[acBlock][i] == apTexture)
                return i;
        }
    }
    return -1;
}

void TESObjectLAND::SetDefaultTexture(unsigned char acBlock, TESLandTexture *apTexture) {
    if (pLoadedData && acBlock < 4)
        pLoadedData->pDefQuadTexture[acBlock] = apTexture;
}

void TESObjectLAND::SetTexture(unsigned char acBlock, unsigned short asTexIndex, TESLandTexture *apTexture) {
    if (acBlock < 4 && asTexIndex < 12 && pLoadedData)
        pLoadedData->pQuadTextureArray[acBlock][asTexIndex] = apTexture;
}

void TESObjectLAND::RemoveTextureFromArrays(unsigned char acBlock, unsigned short asRemoveIndex, bool abUpdatePercents) {
    RemoveTextureFromArrays(acBlock, asRemoveIndex, pLoadedData, abUpdatePercents);
}

bool TESObjectLAND::GetLandHeight(int iblock, int vertidx, float &height) {
    NiPoint3 kPoint3;
    GetVertex(iblock, vertidx, kPoint3);
    height = kPoint3.z;
    return true;
}

bool TESObjectLAND::GetLandColor(const COORD_DATA &cdata, NiColorA &color) {
    GetColorA(cdata.iBlock, cdata.iVertidx, color);
    return true;
}
