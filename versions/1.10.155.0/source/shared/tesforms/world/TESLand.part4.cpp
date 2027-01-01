#include "f4_common.h"
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "NiPoint2.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include <math.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x1403a4740
// TESObjectLAND::GetLandData   tesland.cpp:5013
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1403a4750 {
// Samples the land at a point: interpolated height, vertex normal, face normal and vertex colour.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class TESWorldSpace
{
public:
    float GetDefaultLandHeight();
};

class TESObjectCELL
{
public:
    int GetDataX() const;
    int GetDataY() const;

    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    unsigned char cCellFlags;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    uint64_t uiUnknown60;
    uint64_t uiUnknown68;
    uint64_t uiUnknown70;
    uint64_t uiUnknown78;
    uint64_t uiUnknown80;
    uint64_t uiUnknown88;
    uint64_t uiUnknown90;
    uint64_t uiUnknown98;
    uint64_t uiUnknownA0;
    uint64_t uiUnknownA8;
    uint64_t uiUnknownB0;
    uint64_t uiUnknownB8;
    uint64_t uiUnknownC0;
    TESWorldSpace* pWorldSpace;
};

extern const float DAT_142c56184;
extern float DAT_1459d6b38[4];
extern float DAT_1459d6b48[4];

class QueuedFile;
class NiNode;
class BSTriShape;
class TESLandTexture;
class hknpShape;

class TESChildCell
{
public:
    virtual TESObjectCELL* GetSaveParentCell() const;
};

struct tagPOINT
{
    long x;
    long y;
};

struct COORD_DATA
{
    NiPoint2 Cellpoint;
    NiPoint2 Blockpoint;
    tagPOINT Block;
    int iBlock;
    NiPoint2 Tilepoint;
    tagPOINT Tile;
    int iShape;
    NiPoint3 Vertcoord;
    int iVertidx;
    int iTrivertidx[3];
    bool bTriright;
    bool bTriupper;
};

struct OBJ_LAND
{
    uint32_t iFlags;
};

extern NiColorA NiColorA_WHITE;

class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    struct LoadedLandData
    {
        NiNode* ppMesh[4];
        float pfHeights[4][289];
        unsigned char pPercentArrays[4][289][12];
        unsigned char pColors[4][289][3];
        signed char pNormals[4][289][3];
        BSTArray<hkRefPtr<const hknpShape>, BSTArrayHeapAllocator> SaveLoadHfDataA;
        NiPointer<BSTriShape> spGeom[4];
        NiPointer<BSTriShape> spBorder;
        NiPoint2 HeightExtents;
        TESLandTexture* pDefQuadTexture[4];
        TESLandTexture* pQuadTextureArray[4][12];
        int iCellX;
        int iCellY;
        float fBaseHeight;
    };

    void GetLandData(const COORD_DATA& arData, float& arHeight, NiPoint3& arLandNormal, NiPoint3& arFaceNormal, NiColorA& arLandColor) const;
    void GetColorA(int aiBlock, int aiVertidx, NiColorA& arColor) const;

    int GetCellX() const
    {
        if (pLoadedData)
            return pLoadedData->iCellX;
        if (pParentCell)
            return pParentCell->GetDataX();
        return 0;
    }

    int GetCellY() const
    {
        if (pLoadedData)
            return pLoadedData->iCellY;
        if (pParentCell)
            return pParentCell->GetDataY();
        return 0;
    }

    // World position of the south-west corner of the cell.
    void GetCellOrigin(NiPoint2& arPoint) const
    {
        arPoint.x = (float)(GetCellX() << 12);
        arPoint.y = (float)(GetCellY() << 12);
    }

    // World position of a height vertex: cell corner, quadrant offset, then 128 units per row and column.
    void GetWorldPoint(int aiBlock, int aiVertidx, NiPoint2& arPoint) const
    {
        GetCellOrigin(arPoint);
        arPoint.x += (float)((aiBlock & 1) << 11);
        arPoint.y += (float)((aiBlock & 2) << 10);
        arPoint.x += (float)(((unsigned int)aiVertidx % 17) << 7);
        arPoint.y += (float)(((unsigned int)aiVertidx / 17) << 7);
    }

protected:
    void GetVertex(int aiBlock, int aiVertidx, NiPoint3& arVertex) const;
    void GetNormal(int aiBlock, int aiVertidx, NiPoint3& arNormal) const;

public:
    OBJ_LAND Data;
    TESObjectCELL* pParentCell;
    NiPointer<QueuedFile> spQueuedTextures;
    LoadedLandData* pLoadedData;
};

void TESObjectLAND::GetVertex(int aiBlock, int aiVertidx, NiPoint3& arVertex) const
{
    if (!pLoadedData)
    {
        float fHeight = DAT_142c56184;
        if (pParentCell && !(pParentCell->cCellFlags & 1) && pParentCell->pWorldSpace)
            fHeight = pParentCell->pWorldSpace->GetDefaultLandHeight();
        arVertex.x = 0.0f;
        arVertex.y = 0.0f;
        arVertex.z = fHeight;
    }
    else
    {
        arVertex.x = (float)(aiVertidx % 17 * 128) + DAT_1459d6b38[aiBlock];
        arVertex.y = (float)(aiVertidx / 17 * 128) + DAT_1459d6b48[aiBlock];
        arVertex.z = pLoadedData->pfHeights[aiBlock][aiVertidx];
        arVertex.z += pLoadedData->fBaseHeight;
    }
}

void TESObjectLAND::GetNormal(int aiBlock, int aiVertidx, NiPoint3& arNormal) const
{
    if (!pLoadedData)
    {
        arNormal.x = 0.0f;
        arNormal.y = 0.0f;
        arNormal.z = 1.0f;
    }
    else
    {
        arNormal.x = pLoadedData->pNormals[aiBlock][aiVertidx][0] / 127.0f;
        arNormal.y = pLoadedData->pNormals[aiBlock][aiVertidx][1] / 127.0f;
        arNormal.z = pLoadedData->pNormals[aiBlock][aiVertidx][2] / 127.0f;
        arNormal.Unitize();
    }
}

// src: PC_PDB_2019 0x1403a4750
void TESObjectLAND::GetLandData(const COORD_DATA& arData, float& arHeight, NiPoint3& arLandNormal, NiPoint3& arFaceNormal, NiColorA& arLandColor) const
{
    if (!pLoadedData)
    {
        arHeight = 0.0f;
        arLandNormal = NiPoint3::ZERO;
        arFaceNormal = NiPoint3::ZERO;
        arLandColor = NiColorA_WHITE;
        return;
    }

    NiPoint3 v0;
    NiPoint3 shiftedvert;
    NiPoint3 vert0;
    NiPoint3 vert2;
    NiPoint3 vert1;
    GetVertex(arData.iBlock, arData.iTrivertidx[0], vert0);
    GetVertex(arData.iBlock, arData.iTrivertidx[1], vert1);
    GetVertex(arData.iBlock, arData.iTrivertidx[2], vert2);

    if (!arData.bTriright)
    {
        float fSlopeX = (vert0.z - vert1.z) / 128.0f;
        float fSlopeY = (vert2.z - vert0.z) / 128.0f;
        if (!arData.bTriupper)
            arHeight = vert1.z + fSlopeX * arData.Tilepoint.x + fSlopeY * arData.Tilepoint.y;
        else
            arHeight = vert1.z + fSlopeX * arData.Tilepoint.y + fSlopeY * arData.Tilepoint.x;
    }
    else
    {
        if (arData.bTriupper)
            arHeight = vert0.z - ((128.0f - arData.Tilepoint.x) * ((vert0.z - vert2.z) / 128.0f) + (128.0f - arData.Tilepoint.y) * ((vert0.z - vert1.z) / 128.0f));
        else
            arHeight = vert0.z + (vert1.z - vert0.z) / 128.0f * arData.Tilepoint.x + (vert2.z - vert0.z) / 128.0f * arData.Tilepoint.y;
    }

    NiPoint2 kWorld;
    GetWorldPoint(arData.iBlock, arData.iVertidx, kWorld);

    GetVertex(arData.iBlock, arData.iVertidx, v0);
    // The game adds to shiftedvert without setting it first; the sums start from whatever the stack holds.
    shiftedvert.x += (float)(GetCellX() << 12) + v0.x + 2048.0f;
    shiftedvert.y += (float)(GetCellY() << 12) + v0.y + 2048.0f;

    if (shiftedvert.x == kWorld.x && shiftedvert.y == kWorld.y)
    {
        GetNormal(arData.iBlock, arData.iVertidx, arLandNormal);
        arFaceNormal = arLandNormal;
    }
    else
    {
        float fWeightX = fmodf(kWorld.x, 128.0f) / 128.0f;
        float fWeightY = fmodf(kWorld.y, 128.0f) / 128.0f;
        NiPoint3 kNormal = NiPoint3::UNIT_Z;

        NiPoint3 normal0;
        NiPoint3 normal1;
        NiPoint3 normal2;
        GetNormal(arData.iBlock, arData.iTrivertidx[0], normal0);
        GetNormal(arData.iBlock, arData.iTrivertidx[1], normal1);
        GetNormal(arData.iBlock, arData.iTrivertidx[2], normal2);

        if (!arData.bTriright && !arData.bTriupper)
            kNormal = ((1.0f - fWeightX) * normal1 + normal0 * fWeightX) * (1.0f - fWeightY) + normal2 * fWeightY;
        if (!arData.bTriright && arData.bTriupper)
            kNormal = ((1.0f - fWeightX) * normal0 + normal2 * fWeightX) * fWeightY + (1.0f - fWeightY) * normal1;
        if (arData.bTriright && !arData.bTriupper)
            kNormal = (1.0f - fWeightY) * ((1.0f - fWeightX) * normal0 + normal1 * fWeightX) + normal2 * fWeightY;
        if (arData.bTriright && arData.bTriupper)
            kNormal = (normal2 * (1.0f - fWeightX) + normal0 * fWeightX) * fWeightY + (1.0f - fWeightY) * normal1;
        arLandNormal = kNormal;
        arLandNormal.Unitize();

        NiPoint3 kEdge1 = vert0 - vert1;
        NiPoint3 kEdge2 = vert0 - vert2;
        if ((arData.bTriright && !arData.bTriupper) || (!arData.bTriright && arData.bTriupper))
            arFaceNormal = kEdge1.UnitCross(kEdge2);
        else
            arFaceNormal = kEdge2.UnitCross(kEdge1);
    }

    GetColorA(arData.iBlock, arData.iVertidx, arLandColor);
}
}   // namespace f4m_1403a4750
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1403a53b0
// TESObjectLAND::GetLandNormal   tesland.cpp:4744
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1403a53c0 {
// Finds the land normal at a point: the stored vertex normal when the point is a vertex, otherwise the blend of the
// triangle's three vertex normals, and the triangle's face normal.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// Partial declarations for the cell and land data referenced here.
class TESObjectCELL
{
public:
    int GetDataX() const;
    int GetDataY() const;
};

class QueuedFile;

class TESChildCell
{
public:
    virtual TESObjectCELL* GetSaveParentCell() const;
};

struct tagPOINT
{
    long x;
    long y;
};

struct COORD_DATA
{
    NiPoint2 Cellpoint;
    NiPoint2 Blockpoint;
    tagPOINT Block;
    int iBlock;
    NiPoint2 Tilepoint;
    tagPOINT Tile;
    int iShape;
    NiPoint3 Vertcoord;
    int iVertidx;
    int iTrivertidx[3];
    bool bTriright;
    bool bTriupper;
};

struct OBJ_LAND
{
    uint32_t iFlags;
};

class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    struct LoadedLandData
    {
        void* pMesh[4];                          // 0x0000 (element type not known)
        float fHeights[4][289];                  // 0x0020
        unsigned char unknown1230[0x4860 - 0x1230];
        unsigned char cColors[4][289][3];        // 0x4860
        signed char cNormals[4][289][3];         // 0x55ec
        unsigned char unknown6378[0x6560 - 0x6378];
        int iCellX;                              // 0x6560
        int iCellY;                              // 0x6564
        float fBaseHeight;                       // 0x6568
    };

    bool GetLandNormal(const COORD_DATA& cdata, NiPoint3& aNormal, NiPoint3& aFaceNormal);

    // Use the loaded cell coordinates when available, falling back to the parent cell.
    int GetCellX() const
    {
        if (pLoadedData)
            return pLoadedData->iCellX;
        if (pParentCell)
            return pParentCell->GetDataX();
        return 0;
    }

    int GetCellY() const
    {
        if (pLoadedData)
            return pLoadedData->iCellY;
        if (pParentCell)
            return pParentCell->GetDataY();
        return 0;
    }

protected:
    void GetVertex(int aiBlock, int aiVertidx, NiPoint3& arVertex) const;
    void GetNormal(int aiBlock, int aiVertidx, NiPoint3& arNormal) const;

public:
    OBJ_LAND Data;
    TESObjectCELL* pParentCell;
    NiPointer<QueuedFile> spQueuedTextures;
    LoadedLandData* pLoadedData;
};

static_assert(sizeof(TESObjectLAND) == 0x48, "TESObjectLAND layout");
static_assert(sizeof(COORD_DATA) == 0x50, "COORD_DATA layout");
static_assert(offsetof(TESObjectLAND::LoadedLandData, cNormals) == 0x55ec, "land normal data");

// Decode the signed normal components and default to straight up for unloaded land.
void TESObjectLAND::GetNormal(int aiBlock, int aiVertidx, NiPoint3& arNormal) const
{
    if (!pLoadedData)
    {
        arNormal.x = 0.0f;
        arNormal.y = 0.0f;
        arNormal.z = 1.0f;
    }
    else
    {
        arNormal.x = pLoadedData->cNormals[aiBlock][aiVertidx][0] / 127.0f;
        arNormal.y = pLoadedData->cNormals[aiBlock][aiVertidx][1] / 127.0f;
        arNormal.z = pLoadedData->cNormals[aiBlock][aiVertidx][2] / 127.0f;
        arNormal.Unitize();
    }
}

// src: PC_PDB_2019 0x1403a53c0
bool TESObjectLAND::GetLandNormal(const COORD_DATA& cdata, NiPoint3& aNormal, NiPoint3& aFaceNormal)
{
    const int iVertidx = cdata.iVertidx;
    const int iBlock = cdata.iBlock;
    NiPoint2 kPos;
    kPos.x = (float)(GetCellX() * 4096);
    kPos.y = (float)(GetCellY() * 4096);
    kPos.x += (float)((iBlock & 1) << 11);
    kPos.y += (float)((iBlock & 2) << 10);
    kPos.x += (float)(((unsigned int)iVertidx % 17) << 7);
    kPos.y += (float)(((unsigned int)iVertidx / 17) << 7);

    // A vertex hit supplies both normals directly.
    {
        NiPoint3 v0;
        GetVertex(cdata.iBlock, cdata.iVertidx, v0);
        NiPoint3 center;
        center = NiPoint3((float)(GetCellX() * 4096) + 2048.0f, (float)(GetCellY() * 4096) + 2048.0f, 0.0f);
        const NiPoint3& kWorldVertex = v0 + center;
        if (kWorldVertex.x == kPos.x && kWorldVertex.y == kPos.y)
        {
            GetNormal(cdata.iBlock, cdata.iVertidx, aNormal);
            aFaceNormal = aNormal;
            return true;
        }
    }

    float fWeightX = fmodf(kPos.x, 128.0f) / 128.0f;
    float fWeightY = fmodf(kPos.y, 128.0f) / 128.0f;
    NiPoint3 kNormal = NiPoint3::UNIT_Z;

    NiPoint3 normal0;
    NiPoint3 normal1;
    NiPoint3 normal2;
    GetNormal(cdata.iBlock, cdata.iTrivertidx[0], normal0);
    GetNormal(cdata.iBlock, cdata.iTrivertidx[1], normal1);
    GetNormal(cdata.iBlock, cdata.iTrivertidx[2], normal2);

    if (!cdata.bTriright && !cdata.bTriupper)
    {
        kNormal = normal2 * fWeightY;
        kNormal = kNormal + (normal1 * (1.0f - fWeightX) + normal0 * fWeightX) * (1.0f - fWeightY);
    }
    if (!cdata.bTriright && cdata.bTriupper)
    {
        kNormal = (normal0 * (1.0f - fWeightX) + normal2 * fWeightX) * fWeightY + (1.0f - fWeightY) * normal1;
    }
    if (cdata.bTriright && !cdata.bTriupper)
    {
        kNormal = (normal0 * (1.0f - fWeightX) + normal1 * fWeightX) * (1.0f - fWeightY) + fWeightY * normal2;
    }
    if (cdata.bTriright && cdata.bTriupper)
    {
        kNormal = (normal2 * (1.0f - fWeightX) + normal0 * fWeightX) * fWeightY + (1.0f - fWeightY) * normal1;
    }
    aNormal = kNormal;
    aNormal.Unitize();

    NiPoint3 kEdge1;
    {
        NiPoint3 v1a;
        NiPoint3 v1b;
        GetVertex(cdata.iBlock, cdata.iTrivertidx[0], v1a);
        GetVertex(cdata.iBlock, cdata.iTrivertidx[1], v1b);
        kEdge1 = v1a - v1b;
    }
    NiPoint3 kEdge2;
    {
        NiPoint3 v2a;
        NiPoint3 v2b;
        GetVertex(cdata.iBlock, cdata.iTrivertidx[0], v2a);
        GetVertex(cdata.iBlock, cdata.iTrivertidx[2], v2b);
        kEdge2 = v2a - v2b;
    }
    // The winding depends on the orientation of the triangle.
    if ((cdata.bTriright && !cdata.bTriupper) || (!cdata.bTriright && cdata.bTriupper))
    {
        aFaceNormal = kEdge1.UnitCross(kEdge2);
        return true;
    }
    else
    {
        aFaceNormal = kEdge2.UnitCross(kEdge1);
    }
    return true;
}
}   // namespace f4m_1403a53c0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
