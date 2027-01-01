#include <float.h>
#include <windows.h>
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesland.h"
#include "shared/tesforms/world/teslandtexture.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesworldspace.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\World\\TESLand.cpp"
namespace { extern BSSpinLock LoadedLandDataCacheLock; }
namespace { extern TESObjectLAND::LoadedLandData *pLoadedLandDataFreeHead; }
namespace { extern unsigned int uiCurrentCacheSize; }
namespace { extern unsigned int uiCurrentOutstanding; }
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

TESWorldSpace *TESObjectLAND::GetWorldSpace() {
    return pParentCell ? pParentCell->GetWorldSpace() : nullptr;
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

void TESObjectLAND::GetNormal(int iblock, int index, NiPoint3 &norm) const {
    if (!HasVertices()) {
        norm.x = 0.0f;
        norm.y = 0.0f;
        norm.z = 1.0f;
        return;
    }
    norm.x = pLoadedData->pNormals[iblock][index].cX * (1.0f / 127.0f);
    norm.y = pLoadedData->pNormals[iblock][index].cY * (1.0f / 127.0f);
    norm.z = pLoadedData->pNormals[iblock][index].cZ * (1.0f / 127.0f);
    norm.Unitize();
}

void TESObjectLAND::SetNormal(int aiBlock, int index, const NiPoint3 &arNorm) {
    if (HasVertices()) {
        pLoadedData->pNormals[aiBlock][index].cX = static_cast<int>(arNorm.x * 127.0f);
        pLoadedData->pNormals[aiBlock][index].cY = static_cast<int>(arNorm.y * 127.0f);
        pLoadedData->pNormals[aiBlock][index].cZ = static_cast<int>(arNorm.z * 127.0f);
    }
}

void TESObjectLAND::GetColorA(int iblock, int index, NiColorA &color) const {
    if (!HasVertices()) {
        color = NiColorA::WHITE;
        return;
    }
    float inv = 1.0f / 255.0f;
    color.r = pLoadedData->pColors[iblock][index][0] * inv;
    color.g = pLoadedData->pColors[iblock][index][1] * inv;
    color.b = pLoadedData->pColors[iblock][index][2] * inv;
    color.a = 1.0f;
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
    AutoMemContext memContext(MC_GAME_TERRAIN, true, BS_FILE, 1791);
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

bool TESObjectLAND::IsLandMarkedHiRes() const {
    return ((Data.iFlags >> 5) & 1) != 0;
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

float TESObjectLAND::GetDefaultWorldHeight() const {
    float fheight = -2048.0f;
    TESObjectCELL *pcell = pParentCell;
    if (pcell) {
        TESWorldSpace *pworld = pcell->GetInterior() ? nullptr : pcell->GetWorldSpace();
        if (pworld)
            fheight = pworld->GetDefaultLandHeight();
    }
    return fheight;
}

TESLandTexture *TESObjectLAND::GetDefaultTexture(unsigned char acBlock) {
    if (acBlock < 4 && pLoadedData)
        return pLoadedData->pDefQuadTexture[acBlock];
    return 0;
}

TESLandTexture *TESObjectLAND::GetMainTexture(const NiPoint3 &aCoord) {
    COORD_DATA cdata;
    if (GetCoordData(&cdata, aCoord, 6))
        return GetMainTexture(cdata.iBlock, cdata.iVertidx);
    return 0;
}

TESLandTexture *TESObjectLAND::GetMainTexture(unsigned char acBlock, unsigned short asVertIndex) {
    TESLandTexture *prettex = 0;
    if (acBlock < 4 && asVertIndex < 289) {
        float ftotperc = -FLT_MAX;
        unsigned short imaxtex = 0;
        float fmax = 0.0f;
        for (unsigned short itex = 0; itex < 12; ++itex) {
            float fdefperc = 0.0f;
            if (itex < 12 && pLoadedData)
                fdefperc = pLoadedData->pPercentArrays[acBlock][asVertIndex][itex] * (1.0f / 255.0f);
            float fretval = fdefperc;
            if (fretval > ftotperc) {
                ftotperc = fretval;
                imaxtex = itex;
            }
            fmax += fretval;
        }
        if (ftotperc > 1.0f - fmax) {
            TESLandTexture *ptex = 0;
            if (imaxtex < 12 && pLoadedData)
                ptex = pLoadedData->pQuadTextureArray[acBlock][imaxtex];
            prettex = ptex;
        } else {
            TESLandTexture *pLandTexture = 0;
            if (pLoadedData)
                pLandTexture = pLoadedData->pDefQuadTexture[acBlock];
            prettex = pLandTexture;
        }
    }
    return prettex;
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

float TESObjectLAND::GetDefaultTexturePercent(int aiBlock, int aiVertIndex) const {
    float fretval = 0.0f;
    if (aiBlock < 4 && aiVertIndex < 289 && pLoadedData) {
        __int64 index = static_cast<__int64>(aiBlock) * 289 + aiVertIndex;
        unsigned char *group = &pLoadedData->pPercentArrays[0][index][2];
        for (unsigned __int64 remaining = 2; remaining; --remaining, group += 6) {
            fretval += group[-2] * (1.0f / 255.0f);
            fretval += group[-1] * (1.0f / 255.0f);
            fretval += *group * (1.0f / 255.0f);
            fretval += group[1] * (1.0f / 255.0f);
            fretval += group[2] * (1.0f / 255.0f);
            fretval += group[3] * (1.0f / 255.0f);
        }
        return 1.0f - fretval;
    }
    return fretval;
}

float TESObjectLAND::GetTexturePercent(unsigned char acBlock, unsigned short asVertIndex, unsigned short asTexIndex) {
    float fretval = 0.0f;
    if (acBlock < 4 && asVertIndex < 289 && asTexIndex < 12 && pLoadedData)
        fretval = pLoadedData->pPercentArrays[acBlock][asVertIndex][asTexIndex] * (1.0f / 255.0f);
    return fretval;
}

void TESObjectLAND::SetTexturePercent(unsigned char acBlock, unsigned short asVertIndex, unsigned short asTexIndex, float afPercent) {
    if (acBlock < 4 && asVertIndex < 289 && asTexIndex < 12 && pLoadedData) {
        if (afPercent > 0.0f)
            pLoadedData->pPercentArrays[acBlock][asVertIndex][asTexIndex] = static_cast<unsigned char>(afPercent * 255.0f);
        else
            pLoadedData->pPercentArrays[acBlock][asVertIndex][asTexIndex] = 0;
    }
}

void TESObjectLAND::RemoveTextureFromArrays(unsigned char acBlock, unsigned short asRemoveIndex, bool abUpdatePercents) {
    RemoveTextureFromArrays(acBlock, asRemoveIndex, pLoadedData, abUpdatePercents);
}

void TESObjectLAND::RemoveTextureFromArrays(unsigned char acBlock, unsigned short asRemoveIndex,
    TESObjectLAND::LoadedLandData *apLoadedData, bool abUpdatePercents) {
    if (acBlock < 4 && asRemoveIndex < 12 && apLoadedData) {
        for (int i = asRemoveIndex; i < 11; ++i)
            apLoadedData->pQuadTextureArray[acBlock][i] = apLoadedData->pQuadTextureArray[acBlock][i + 1];
        apLoadedData->pQuadTextureArray[acBlock][11] = 0;
        if (abUpdatePercents) {
            for (int v = 0; v < 289; ++v) {
                for (unsigned int j = asRemoveIndex; j < 11; ++j)
                    apLoadedData->pPercentArrays[acBlock][v][j] = apLoadedData->pPercentArrays[acBlock][v][j + 1];
                apLoadedData->pPercentArrays[acBlock][v][11] = 0;
            }
        }
    }
}

void TESObjectLAND::SetNewDefaultTexture(unsigned char acBlock, unsigned short asNewDefaultIndex) {
    if (acBlock < 4 && asNewDefaultIndex < 12 && pLoadedData) {
        TESLandTexture *polddefault = pLoadedData->pDefQuadTexture[acBlock];
        pLoadedData->pDefQuadTexture[acBlock] = pLoadedData->pQuadTextureArray[acBlock][asNewDefaultIndex];
        pLoadedData->pQuadTextureArray[acBlock][asNewDefaultIndex] = polddefault;
        for (unsigned short ivert = 0; ivert < 289; ++ivert) {
            float folddefpercent = 0.0f;
            for (unsigned short itex = 0; itex < 12; ++itex) {
                float foldtotal = 0.0f;
                if (ivert < 289 && itex < 12 && pLoadedData)
                    foldtotal = pLoadedData->pPercentArrays[acBlock][ivert][itex] * (1.0f / 255.0f);
                folddefpercent += foldtotal;
            }
            float fretval = 1.0f - folddefpercent;
            if (fretval < 0.0f)
                fretval = 0.0f;
            pLoadedData->pPercentArrays[acBlock][ivert][asNewDefaultIndex] = static_cast<unsigned char>(fretval * 255.0f);
        }
    }
}

// How much of a block a texture covers, as the sum over its vertices.
float TESObjectLAND::GetTextureUsePercent(unsigned char acBlock, unsigned short asTexIndex) {
    float fpercent = 0.0f;
    if (acBlock < 4 && asTexIndex < 12) {
        if (pLoadedData && pLoadedData->pQuadTextureArray[acBlock][asTexIndex]) {
            for (unsigned short i = 0; i < 289; ++i) {
                float fvertex = 0.0f;
                if (i < 289)
                    fvertex = pLoadedData->pPercentArrays[acBlock][i][asTexIndex] / 255.0f;
                fpercent += fvertex;
            }
        }
    }
    return fpercent;
}

void TESObjectLAND::GetVertexLocation(unsigned int aiBlock, unsigned int aiVertIndex, int *apCellX, int *apCellY,
    NiPoint3 &arReturn) const {
    int iX = apCellX ? *apCellX : pLoadedData ? pLoadedData->iCellX : pParentCell ? pParentCell->GetDataX() : 0;
    arReturn.x = iX << 12;
    int iY = apCellY ? *apCellY : pLoadedData ? pLoadedData->iCellY : pParentCell ? pParentCell->GetDataY() : 0;
    arReturn.z = 0.0f;
    unsigned int uiRow = aiVertIndex / 17;
    unsigned int uiCol = aiVertIndex % 17;
    arReturn.x = (uiCol << 7) + (static_cast<int>((aiBlock & 1) << 11) + arReturn.x);
    arReturn.y = static_cast<float>(static_cast<int>((aiBlock & 2) << 10)) + (iY << 12) + (uiRow << 7);
}

bool TESObjectLAND::GetLandNormal(const NiPoint3 &aCoord, NiPoint3 &aNormal, NiPoint3 &aFaceNormal) {
    COORD_DATA cdata;
    if (!GetCoordData(&cdata, aCoord, 5))
        return false;
    return GetLandNormal(cdata, aNormal, aFaceNormal);
}

bool TESObjectLAND::VertexInRect(tagRECT *apRect, const NiPoint3 &aPoint) {
    if (apRect) {
        int ival;
        if (pLoadedData) {
            ival = pLoadedData->iCellY;
        } else if (pParentCell)
            ival = pParentCell->GetDataY();
        else
            ival = 0;
        int cellX = 0;
        if (pLoadedData) {
            cellX = pLoadedData->iCellX;
        } else if (pParentCell)
            cellX = pParentCell->GetDataX();
        float fX = CellToWorldCoord(cellX) + 2048.0f + aPoint.x;
        float fY = CellToWorldCoord(ival) + 2048.0f + aPoint.y;
        if (fX > apRect->right || fY > apRect->top || fX < apRect->left || fY < apRect->bottom)
            return false;
    }
    return true;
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

namespace {

BSSpinLock LoadedLandDataCacheLock;

}  // namespace

TESObjectLAND::LoadedLandData *TESObjectLAND::LoadedLandData::Request() {
    LoadedLandData *preturn = 0;
    {
        BSAutoLock<BSSpinLock> guard(LoadedLandDataCacheLock);
        LoadedLandData *head = pLoadedLandDataFreeHead;
        ++uiCurrentOutstanding;
        if (head) {
            preturn = head;
            LoadedLandData *next = head->pNext;
            --uiCurrentCacheSize;
            pLoadedLandDataFreeHead = next;
        }
    }
    if (!preturn) {
        AutoMemContext tempMemContext(MC_GAME_TERRAIN, false, BS_FILE, 6019);
        LoadedLandData *created = new LoadedLandData;
        return created;
    }
    return preturn;
}
