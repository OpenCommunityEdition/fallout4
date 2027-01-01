#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSimpleList.h"
#include <math.h>
#include <float.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x140491770
// TESWorldSpace::LoadPartial   tesworldspace.cpp:789
namespace f4m_140491780 {
// src: PC_PDB_2019 0x140491780

extern unsigned int _tls_index;
extern __declspec(thread) uint32_t etMemContextS;

struct TESFile;
struct TESWorldSpace;

struct OFFSET_DATA
{
    uint8_t pad[0x10];
    uint64_t minCoords;
    uint64_t maxCoords;
};

struct ShortPoint
{
    float x;
    float y;
};

struct TESWorldSpace
{
    uint8_t pad[0x1d8];
    float minX;
    float minY;
    float maxX;
    float maxY;
    uint8_t rest[0x250];

    bool LoadPartial(TESFile* apFile);
};

extern "C" int TESFile_GetTESChunk(TESFile* file);
extern "C" bool TESFile_NextChunk(TESFile* file);
extern "C" bool TESFile_GetChunkData(TESFile* file, void* data, unsigned int size);
extern "C" bool TESFile_GetMaster(const unsigned int* flags);
extern "C" OFFSET_DATA* TESWorldSpace_CreateOffsetData(TESWorldSpace* self, TESFile* file);


inline float Lower2(float a, float b) { return (b >= a) ? b : a; }

inline float Upper2(float a, float b) { return (b <= a) ? b : a; }

struct MemoryContext
{
    uint32_t saved;
    MemoryContext() : saved(etMemContextS) { etMemContextS = 0x68; }
    ~MemoryContext() { etMemContextS = saved; }
};

bool TESWorldSpace::LoadPartial(TESFile* apFile)
{
    MemoryContext context;

    int chunk = TESFile_GetTESChunk(apFile);
    if (!chunk)
        return true;

    for (;;)
    {
        switch (chunk)
        {
        case 0x394d414e:
            ShortPoint highPoint;
            TESFile_GetChunkData(apFile, &highPoint, 8);
            maxX = (maxX > highPoint.x) ? maxX : highPoint.x;
            maxY = (maxY > highPoint.y) ? maxY : highPoint.y;
            if (TESFile_GetMaster((const unsigned int*)apFile))
            {
                OFFSET_DATA* data = TESWorldSpace_CreateOffsetData(this, apFile);
                data->maxCoords = *(uint64_t*)&highPoint;
            }
            break;
        case 0x304d414e:
            ShortPoint lowPoint;
            TESFile_GetChunkData(apFile, &lowPoint, 8);
            minX = (minX < lowPoint.x) ? minX : lowPoint.x;
            minY = (minY < lowPoint.y) ? minY : lowPoint.y;
            if (TESFile_GetMaster((const unsigned int*)apFile))
            {
                OFFSET_DATA* data = TESWorldSpace_CreateOffsetData(this, apFile);
                data->minCoords = *(uint64_t*)&lowPoint;
            }
            break;
        }

        if (!TESFile_NextChunk(apFile))
            break;
        chunk = TESFile_GetTESChunk(apFile);
        if (!chunk)
            break;
    }

    return true;
}
}   // namespace f4m_140491780

// @f4 0x140492e80
// TESWorldSpace::GetMinimumCellCoord   tesworldspace.cpp:4851
namespace f4m_140492e90 {
extern float DAT_142c48d60;

struct FloatPairSource
{
    uint8_t unk000[0x1d8];
    float x;
    float y;
};

void TESWorldSpace_GetMinimumCellCoord(const FloatPairSource* source, int32_t* outX, int32_t* outY)
{
    float value = source->x;
    float one = DAT_142c48d60;
    float zero = 0.0f;
    float whole = (float)(int32_t)value;
    float fraction = value - whole;
    if (fraction < zero)
        whole -= one;
    *outX = (int32_t)whole >> 12;

    value = source->y;
    whole = (float)(int32_t)value;
    fraction = value - whole;
    if (fraction < zero)
        whole -= one;
    *outY = (int32_t)whole >> 12;
}
}   // namespace f4m_140492e90

// @f4 0x140492ef0
// TESWorldSpace::GetMaximumCellCoord   tesworldspace.cpp:4860
namespace f4m_140492f00 {
extern float DAT_142c48d60;

struct FixedPointSource
{
    uint8_t unk000[0x1e0];
    float xPos;      
    float yPos;      
};

void TESWorldSpace_GetMaximumCellCoord(FixedPointSource* source, int32_t* outX, int32_t* outY)
{
    float value = source->xPos;
    float one = DAT_142c48d60;
    int32_t truncated = (int32_t)value;
    float fraction = value - (float)truncated;
    float whole = (float)truncated;
    if (fraction < 0.0f)
        whole = whole - one;
    *outX = (int32_t)whole >> 12;

    value = source->yPos;
    truncated = (int32_t)value;
    fraction = value - (float)truncated;
    whole = (float)truncated;
    if (fraction < 0.0f)
        whole = whole - one;
    *outY = (int32_t)whole >> 12;
}
}   // namespace f4m_140492f00

// @f4 0x140493640
// TESWorldSpace::GetHideMapMarkers   tesworldspace.cpp:2638
namespace f4m_140493650 {
extern "C" float DAT_142c4b1f0;

struct FUN_140493650_Struct {
    uint8_t unk000[0x1bc];
    float unk1bc;
    float unk1c0;
    float unk1c4;
    float unk1c8;
};

extern "C" bool TESWorldSpace_GetHideMapMarkers(FUN_140493650_Struct* self)
{
    if (self->unk1c0 != 0.0f)
        goto fail;
    if (self->unk1c4 != 0.0f)
        goto fail;
    if (self->unk1c8 != 0.0f)
        goto fail;
    if (self->unk1bc != DAT_142c4b1f0)
        goto fail;
    return true;
fail:
    return false;
}
}   // namespace f4m_140493650

// @f4 0x1404936c0
// TESWorldSpace::AdjustMapMarkerCoord   tesworldspace.cpp:4256
namespace f4m_1404936d0 {
// src: PC_PDB_2019 0x1404936d0
// Applies world-map offset and scale to a map marker coordinate.

// Q5: private types the shared headers lack; layouts from the PDB.
struct NiPoint2 {
	float x;
	float y;
};

struct WORLD_MAP_OFFSET_DATA {
	float fMapScale;
	float fOffsetX;
	float fOffsetY;
	float fOffsetZ;
};

extern const float g_142c48d60;
extern const float g_142c4b1a0;

class TESWorldSpace {
public:
	void AdjustMapMarkerCoord(NiPoint3& aMapCoord, bool abInverse);

private:
	uint8_t _pad0[0x1bc];
	WORLD_MAP_OFFSET_DATA WorldMapOffsetData;
	uint8_t _pad1[0x1d8 - 0x1cc];
	NiPoint2 MinimumCoords;
	NiPoint2 MaximumCoords;
};

void TESWorldSpace::AdjustMapMarkerCoord(NiPoint3& aMapCoord, bool abInverse)
{
	if (abInverse) {
		aMapCoord.x -= WorldMapOffsetData.fOffsetX;
		aMapCoord.y -= WorldMapOffsetData.fOffsetY;
		aMapCoord.z -= WorldMapOffsetData.fOffsetZ;
	}

	float fScale = WorldMapOffsetData.fMapScale;
	if (fScale != g_142c48d60 && fScale != 0.0f) {
		NiPoint3 kCenter;
		kCenter.x = MinimumCoords.x + MaximumCoords.x;
		kCenter.y = MinimumCoords.y + MaximumCoords.y;
		kCenter.z = 0.0f;
		kCenter.x *= g_142c4b1a0;
		kCenter.y *= g_142c4b1a0;

		NiPoint3 kDelta;
		kDelta.x = aMapCoord.x - kCenter.x;
		kDelta.y = aMapCoord.y - kCenter.y;
		kDelta.z = aMapCoord.z - kCenter.z;

		float fFactor = abInverse ? (g_142c48d60 / fScale) : fScale;
		kDelta.x *= fFactor;
		kDelta.y *= fFactor;
		kDelta.z *= fFactor;

		aMapCoord.x = kCenter.x + kDelta.x;
		aMapCoord.y = kCenter.y + kDelta.y;
		aMapCoord.z = kCenter.z + kDelta.z;
	}

	if (!abInverse) {
		aMapCoord.x += WorldMapOffsetData.fOffsetX;
		aMapCoord.y += WorldMapOffsetData.fOffsetY;
		aMapCoord.z += WorldMapOffsetData.fOffsetZ;
	}
}
}   // namespace f4m_1404936d0

// @f4 0x1404939e0
// TESWorldSpace::GetMapNameForLocation   tesworldspace.cpp:2695
namespace f4m_1404939f0 {
#define NIPOINT3_SPECIAL_MEMBERS

class BSFixedStringCS {
public:
    BSFixedStringCS& operator=(const BSFixedStringCS& arString);

    void* pData;
};

class BGSLocalizedString : public BSFixedStringCS {
public:
    BGSLocalizedString() throw();
    BGSLocalizedString(const char* apString) throw();
    ~BGSLocalizedString();
    void SetString(const char* apString);
    unsigned int QLength() const;

    static const BGSLocalizedString& QEmptyString() {
        static BGSLocalizedString empty("");
        return empty;
    }
};

enum REGION_DATA_ID {
    RDT_MAP = 4
};

class TESRegionData {
public:
    virtual ~TESRegionData();

    bool bOverride;
    unsigned char cFlags;
    unsigned char cPriority;
};

class TESRegionDataMap : public TESRegionData {
public:
    BGSLocalizedString MapName;
};

class TESRegionDataManager {
public:
    virtual ~TESRegionDataManager();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual TESRegionDataMap* GetAsMap(TESRegionData* apData);
};

class TESRegionDataList {
public:
    TESRegionData* Find(REGION_DATA_ID aeType);
};

class TESRegionPoint {
public:
    float x;
    float y;
};

class TESRegionPointList {
public:
    bool IsInsideRegion(const TESRegionPoint* apPoint) const;
};

class TESWorldSpace;

class TESRegion {
public:
    virtual ~TESRegion();

    char pad08[0x8];
    unsigned int iFormFlags;
    char pad14[0xc];
    TESRegionDataList* pDataList;
    BSSimpleList<TESRegionPointList*>* pPointLists;
    TESWorldSpace* pWorldSpace;

    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
};

class TESRegionList : public BSSimpleList<TESRegion*> {
public:
    virtual ~TESRegionList();

    TESRegionData* GetDerivedData(REGION_DATA_ID aeType, const NiPoint3& arPoint, const TESWorldSpace* apWorld);
};

class TESObjectCELL {
public:
    char pad00[0x28];
    BGSLocalizedString FullName;

    TESRegionList* GetRegionList(bool abCreate);
};

class TESDataHandler {
public:
    char pad0000[0xf50];
    TESRegionList* pRegionList;
    char pad0f58[0xc0];
    TESRegionDataManager* pRegionDataManager;

    TESObjectCELL* GetCellFromWorldCoord(float afX, float afY, TESWorldSpace* apWorld, bool abCreate);
};

class TESWorldSpace {
public:
    char pad00[0x28];
    BGSLocalizedString FullName;

    const BGSLocalizedString& GetMapNameForLocation(const NiPoint3& arWorldLoc) const;
};

extern TESDataHandler* DAT_1458cf080;
extern const char* DAT_1436e9b10;

unsigned int* CopyDword0To0And4To4_1402967c0(unsigned int* apDest, const unsigned int* apSrc);

// src: PC_PDB_2019 0x1404939f0
const BGSLocalizedString& TESWorldSpace::GetMapNameForLocation(const NiPoint3& arWorldLoc) const {
    static BGSLocalizedString lastMapName;
    static NiPoint3 lastWorldLoc;
    static const TESWorldSpace* plastWorldSpace = 0;

    if (!DAT_1458cf080)
        return BGSLocalizedString::QEmptyString();

    if (plastWorldSpace != this || lastWorldLoc.x != arWorldLoc.x || lastWorldLoc.y != arWorldLoc.y || lastWorldLoc.z != arWorldLoc.z) {
        lastWorldLoc = arWorldLoc;
        plastWorldSpace = this;
        lastMapName = BGSLocalizedString::QEmptyString();

        TESObjectCELL* pCell = DAT_1458cf080->GetCellFromWorldCoord(arWorldLoc.x, arWorldLoc.y, const_cast<TESWorldSpace*>(this), false);
        if (pCell) {
            TESRegionDataMap* pMap = 0;
            if (pCell->GetRegionList(true)) {
                TESRegionDataManager* pManager = DAT_1458cf080->pRegionDataManager;
                pMap = pManager->GetAsMap(pCell->GetRegionList(true)->GetDerivedData(RDT_MAP, arWorldLoc, this));
            }
            if (pMap)
                lastMapName = pMap->MapName;
            else
                lastMapName = pCell->FullName;
        } else {
            BSSimpleList<TESRegion*>* pNode = DAT_1458cf080->pRegionList;
            TESRegionPoint regpt;
            CopyDword0To0And4To4_1402967c0(reinterpret_cast<unsigned int*>(&regpt), reinterpret_cast<const unsigned int*>(&arWorldLoc));
            int iPriority = -1;
            bool bFoundOverride = false;
            while (pNode && pNode->m_item) {
                TESRegion* pRegion = pNode->m_item;
                if (pRegion->IsDeleted() || pRegion->pWorldSpace != this)
                    { pNode = pNode->m_pkNext; continue; }
                BSSimpleList<TESRegionPointList*>* pPoints = pRegion->pPointLists;
                if (!pPoints || (!pPoints->m_pkNext && !pPoints->m_item))
                    { pNode = pNode->m_pkNext; continue; }
                TESRegionDataManager* pManager = DAT_1458cf080->pRegionDataManager;
                TESRegionDataList* pDataList = pRegion->pDataList;
                TESRegionDataMap* pMap = pManager->GetAsMap(pDataList->Find(RDT_MAP));
                if (!pMap)
                    { pNode = pNode->m_pkNext; continue; }
                for (BSSimpleList<TESRegionPointList*>* pIter = pRegion->pPointLists; pIter && pIter->m_item; pIter = pIter->m_pkNext) {
                    if (pIter->m_item->IsInsideRegion(&regpt)) {
                        bool bOverride = pMap->bOverride;
                        if ((bOverride && (!bFoundOverride || pMap->cPriority > iPriority)) || (!bOverride && !bFoundOverride && pMap->cPriority > iPriority)) {
                            iPriority = pMap->cPriority;
                            bFoundOverride = bOverride;
                            lastMapName = pMap->MapName;
                        }
                        break;
                    }
                }
                pNode = pNode->m_pkNext;
            }
        }

        if (!lastMapName.QLength()) {
            lastMapName = FullName;
            if (!lastMapName.QLength())
                lastMapName.SetString(DAT_1436e9b10);
        }
    }
    return lastMapName;
}
}   // namespace f4m_1404939f0

// @f4 0x140497310
// TESWorldSpace::GetMaxHeightAtPoint   tesworldspace.cpp:4738
namespace f4m_140497320 {
class TESObjectCELL {
public:
    bool GetMaxHeightAtPoint(const NiPoint3& aPoint, float& afOutMaxHeight) const;
};

extern const float HALF_CELL_WIDTH_FLOAT;
extern int TESWorldSpace_iMinLowResMaxHeight;

static inline short GetCellCoord(float afCoord) {
    float fwhole = float(int(afCoord));
    return short(int(afCoord - fwhole >= 0 ? fwhole : fwhole - 1.0f) >> 12);
}

class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
    bool GetMaxHeightAtPoint(const NiPoint3& aPoint, float& afOutMaxHeight) const;

    char pad[0x2c8];
    unsigned char* pMaxHeightData;
};

// src: PC_PDB_2019 0x140497320
bool TESWorldSpace::GetMaxHeightAtPoint(const NiPoint3& aPoint, float& afOutMaxHeight) const {
    short x = GetCellCoord(aPoint.x);
    short y = GetCellCoord(aPoint.y);
    TESObjectCELL* pcell = GetCellFromKey((unsigned(x) << 16) | static_cast<unsigned short>(y));
    if (pcell && pcell->GetMaxHeightAtPoint(aPoint, afOutMaxHeight))
        return true;
    const short* pheader = reinterpret_cast<const short*>(pMaxHeightData);
    const unsigned int* pdata = pMaxHeightData ? reinterpret_cast<const unsigned int*>(pMaxHeightData + 8) : 0;
    if (!pheader || !pdata)
        return false;
    if (x >= pheader[0] && x <= pheader[2] && y >= pheader[1] && y <= pheader[3]) {
        unsigned int uilowresdata = pdata[(x - pheader[0]) * (pheader[3] - pheader[1] + 1) + y - pheader[1]];
        float fscale = 1.0f / HALF_CELL_WIDTH_FLOAT;
        int iy = int(fmodf(fabsf(aPoint.y), 4096.0f) * fscale);
        int ix = int(fmodf(fabsf(aPoint.x), 4096.0f) * fscale);
        afOutMaxHeight = float((reinterpret_cast<const char*>(&uilowresdata)[iy * 2 + ix] << 8) + TESWorldSpace_iMinLowResMaxHeight);
    }
    return true;
}
}   // namespace f4m_140497320

// @f4 0x140497b10
// TESWorldSpace::EnumReferencesCloseToPoint   tesworldspace.cpp:3993
namespace f4m_140497b20 {
class TESObjectREFR;
class TESObjectCELL {
public:
    bool EnumReferencesCloseToPoint(const NiPoint3& arPoint1, float afRadius1, const NiPoint3& arPoint2, float afRadius2,
                                    bool (*apfnEnumFunc)(TESObjectREFR*, __int64), __int64 aiEnumData);
    float GetDistanceFromPoint(const NiPoint3& arPoint);
};

inline int GetCellCoordinate(float afCoordinate)
{
    float fFloor = (float)(int)afCoordinate;
    return (int)(afCoordinate - fFloor >= 0.0f ? fFloor : fFloor - 1.0f) >> 12;

}

class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
    void EnumReferencesCloseToPoint(const NiPoint3& aPoint1, float afRadius1, const NiPoint3& aPoint2, float afRadius2,
                                    bool (*apfnEnumFunc)(TESObjectREFR*, __int64), __int64 aiEnumData);

    static unsigned int GetCellKey(int aiX, int aiY) { return ((int)(short)aiX << 16) | (unsigned short)aiY; }

    unsigned char Data[0x70];
    TESObjectCELL* pPersistentCell;
};

// src: PC_PDB_2019 0x140497b20
void TESWorldSpace::EnumReferencesCloseToPoint(const NiPoint3& aPoint1, float afRadius1, const NiPoint3& aPoint2, float afRadius2,
                                               bool (*apfnEnumFunc)(TESObjectREFR*, __int64), __int64 aiEnumData)
{
    if (!apfnEnumFunc)
        return;

    int iSize = 0;
    int iX = GetCellCoordinate(aPoint1.x);
    int iY = GetCellCoordinate(aPoint1.y);
    TESObjectCELL* pCell = GetCellFromKey(GetCellKey(iX, iY));
    if (pCell && !pCell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData))
        return;

    int iFound;
    do {
        iSize += 2;
        --iX;
        --iY;
        iFound = 0;
        for (int i = 0; i < iSize; ++i, ++iX) {
            pCell = GetCellFromKey(GetCellKey(iX, iY));
            if (pCell
                && (afRadius1 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint1) < afRadius1)
                && (afRadius2 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint2) < afRadius2)) {
                ++iFound;
                if (!pCell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData))
                    return;
            }
        }
        for (int i = 0; i < iSize; ++i, ++iY) {
            pCell = GetCellFromKey(GetCellKey(iX, iY));
            if (pCell
                && (afRadius1 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint1) < afRadius1)
                && (afRadius2 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint2) < afRadius2)) {
                ++iFound;
                if (!pCell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData))
                    return;
            }
        }
        for (int i = 0; i < iSize; ++i, --iX) {
            pCell = GetCellFromKey(GetCellKey(iX, iY));
            if (pCell
                && (afRadius1 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint1) < afRadius1)
                && (afRadius2 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint2) < afRadius2)) {
                ++iFound;
                if (!pCell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData))
                    return;
            }
        }
        for (int i = 0; i < iSize; ++i, --iY) {
            pCell = GetCellFromKey(GetCellKey(iX, iY));
            if (pCell
                && (afRadius1 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint1) < afRadius1)
                && (afRadius2 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint2) < afRadius2)) {
                ++iFound;
                if (!pCell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData))
                    return;
            }
        }
    } while (iFound);

    if (pPersistentCell)
        pPersistentCell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData);
}
}   // namespace f4m_140497b20

// @f4 0x14049bb90
// FindClosestPerchFunctor::operator()   tesworldspace.cpp:3536
namespace f4m_14049bba0 {
struct Object
{
    float x;
    float y;
    float z;
    float radius;
    void* target;
};

struct Other
{
    uint8_t unknown000[0xd0];
    __m128 position;
};

bool FindClosestPerchFunctor_op_call(Object* object, Other* other)
{
    __m128 objectPosition;
    objectPosition.m128_f32[0] = object->x;
    objectPosition.m128_f32[1] = object->y;
    objectPosition.m128_f32[2] = object->z;
    __m128 difference = _mm_sub_ps(other->position, objectPosition);
    float distanceSquared = difference.m128_f32[0] * difference.m128_f32[0] +
                            difference.m128_f32[1] * difference.m128_f32[1] +
                            difference.m128_f32[2] * difference.m128_f32[2];
    if (distanceSquared < object->radius)
    {
        object->radius = distanceSquared;
        object->target = other;
    }
    return true;
}
}   // namespace f4m_14049bba0
