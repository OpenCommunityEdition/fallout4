#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <float.h>
#include <intrin.h>

// @f4 0x141c7d150
// BSStripPSysData::CopyMembers   bsstrippsysdata.cpp:152
namespace f4m_141c7d160 {
void* NiMalloc(size_t uiSize);

class NiCloningProcess;

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAdditionalGeometryData;
class NiPoint2;

template <class T> class NiPointer
{
public:
    T* m_pObject;
};

// Layout not in the pdb (8 bytes).
class BSReadWriteLock
{
public:
    unsigned long long uiUnknown00;   // meaning unknown
};

class NiGeometryData : public NiObject
{
public:
    // Layout not in the pdb (8 bytes).
    template <class T> class TPtrAllocation
    {
    public:
        unsigned long long uiUnknown00;   // meaning unknown
    };

    unsigned short m_usVertices;
    unsigned short m_usID;
    unsigned short m_usDirtyFlags;
    unsigned short m_usDataFlags;
    unsigned long long uiUnknown18;   // no field here in the pdb
    NiBound m_kBound;
    TPtrAllocation<NiPoint3> VertexA;
    TPtrAllocation<NiPoint3> NormalA;
    TPtrAllocation<NiColorA> ColorA;
    TPtrAllocation<NiPoint2> TextureA;
    BSReadWriteLock VBLock;
    unsigned int m_uiMaterialCRC;
    NiPointer<NiAdditionalGeometryData> m_spAdditionalGeomData;
    unsigned char m_ucKeepFlags;
    unsigned char m_ucCompressFlags;
    bool m_bSaveVertexData;
    bool m_bIgnoreKeepFlags;
};

// The pdb size of NiPSysData (176) needs 16-byte alignment.
class __declspec(align(16)) NiParticlesData : public NiGeometryData
{
public:
    unsigned long long uiUnknown70;   // meaning unknown
    unsigned long long uiUnknown78;   // meaning unknown
    unsigned long long uiUnknown80;   // meaning unknown
    unsigned long long uiUnknown88;   // meaning unknown
};

struct NiParticleInfo;

class NiPSysData : public NiParticlesData
{
public:
    void CopyMembers(NiPSysData* pkDest, NiCloningProcess& kCloning);

    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};

class BSStripPSysData : public NiPSysData
{
public:
    // One point of a strip (184 bytes, see UpdatePoints); type and field names are guesses.
    struct StripPoint
    {
        NiPoint3 kPosition;
        NiPoint3 kUnknown0C;   // meaning unknown
        NiPoint3 kUnknown18;   // meaning unknown
        NiPoint3 kUnknown24;   // meaning unknown
        NiPoint3 kUnknown30;   // meaning unknown
        NiPoint3 kUnknown3C;   // meaning unknown
        NiPoint3 kUnknown48;   // meaning unknown
        NiPoint3 kUnknown54;   // meaning unknown
        NiPoint3 kUnknown60;   // meaning unknown
        NiPoint3 kUnknown6C;   // meaning unknown
        NiPoint3 kUnknown78;   // meaning unknown
        NiPoint3 kUnknown84;   // meaning unknown
        NiPoint3 kUnknown90;   // meaning unknown
        NiColorA kColor;
        float fUnknownAC;      // meaning unknown
        float fUnknownB0;      // meaning unknown
        float fTime;
    };

    // Field names are guesses (from CreatePointData, GetPointCount and UpdatePoints).
    struct StripData
    {
        StripPoint* pPoints;
        int iPointCount;
        int iUnknown0C;        // meaning unknown
        int iMaxPointCount;
        int iUnknown14;        // meaning unknown
        int iUnknown18;        // meaning unknown
        float fLastUpdateTime;
        float fUnknown20;      // meaning unknown
    };

    void CopyMembers(BSStripPSysData* pkDest, NiCloningProcess& kCloning);

    StripData* pStripList;
    float fStartCapSize;
    float fEndCapSize;
    float fPointAge;
    unsigned short usMaxPointCount;
    bool bDoZPrePass;
};

// src: PC_PDB_2019 0x141c7d160
void BSStripPSysData::CopyMembers(BSStripPSysData* pkDest, NiCloningProcess& kCloning)
{
    NiPSysData::CopyMembers(pkDest, kCloning);

    pkDest->usMaxPointCount = usMaxPointCount;
    pkDest->fStartCapSize = fStartCapSize;
    pkDest->fEndCapSize = fEndCapSize;
    pkDest->bDoZPrePass = bDoZPrePass;
    pkDest->fPointAge = fPointAge;

    unsigned short usStripCount = m_usID;
    StripData* pNewList = (StripData*)NiMalloc(usStripCount * sizeof(StripData));
    for (unsigned int i = 0; i < usStripCount; i++)
    {
        pNewList[i].fLastUpdateTime = pStripList[i].fLastUpdateTime;
        pNewList[i].iPointCount = pStripList[i].iPointCount;
        pNewList[i].iUnknown0C = pStripList[i].iUnknown0C;
        pNewList[i].iMaxPointCount = pStripList[i].iMaxPointCount;
        pNewList[i].iUnknown14 = pStripList[i].iUnknown14;
        pNewList[i].iUnknown18 = pStripList[i].iUnknown18;
        pNewList[i].pPoints = (StripPoint*)NiMalloc(pNewList[i].iMaxPointCount * sizeof(StripPoint));
        memcpy(pNewList[i].pPoints, pStripList[i].pPoints, pStripList[i].iPointCount * sizeof(StripPoint));
    }
    pkDest->pStripList = pNewList;
}
}   // namespace f4m_141c7d160

// @f4 0x141c7d2b0
// BSStripPSysData::LoadBinary   bsstrippsysdata.cpp:206
namespace f4m_141c7d2c0 {
// src: PC_PDB_2019 0x141c7d2c0
// BSStripPSysData::LoadBinary(NiStream&)

class NiStream;

class NiBinaryStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual size_t Read(void* pvBuffer, size_t uiSize);
    size_t m_uiBytesRead;
};

class NiStream
{
public:
    void Read(void* pvBuffer, size_t uiSize)
    {
        NiBinaryStream* pkReader = m_pkReader;
        pkReader->m_uiBytesRead += pkReader->Read(pvBuffer, uiSize);
    }
private:
    uint8_t m_pad[0x398];
    NiBinaryStream* m_pkReader;
};

class NiPSysData
{
public:
    virtual void LoadBinary(NiStream& kStream);
protected:
    uint8_t m_pad0[0xA];
    uint16_t m_usNumVertices;
    uint32_t m_uiPadding;
};

struct StripPointData
{
    float m_fValue[10];
};

class BSStripPSysData : public NiPSysData
{
public:
    virtual void LoadBinary(NiStream& kStream);
protected:
    void CreatePointData(uint16_t usCount);
    uint8_t m_pad18[0xB0 - 0x18];
    StripPointData* m_pkPointData;
    uint32_t m_uiDataFlags;
    uint32_t m_uiDataCount;
    float m_fPointSpacing;
    uint16_t m_usPointCount;
    uint8_t m_ucStripFlags;
};

extern void* NiMalloc(size_t uiSize);

void BSStripPSysData::LoadBinary(NiStream& kStream)
{
    NiPSysData::LoadBinary(kStream);

    kStream.Read(&m_usPointCount, 2);
    kStream.Read(&m_uiDataFlags, 4);
    kStream.Read(&m_uiDataCount, 4);
    kStream.Read(&m_ucStripFlags, 1);

    uint16_t usNumVertices = m_usNumVertices;

    m_fPointSpacing = (float)m_usPointCount * (1.0f / 60.0f);
    m_usPointCount += 3;

    m_pkPointData = (StripPointData*)NiMalloc(sizeof(StripPointData) * usNumVertices);
    CreatePointData(usNumVertices);
}
}   // namespace f4m_141c7d2c0

// @f4 0x141c7dfb0
// BSStripPSysData::GetPointColor   bsstrippsysdata.cpp:649
namespace f4m_141c7dfc0 {
extern "C" void* NiColorA_WHITE;

extern "C" void* BSStripPSysData_GetPointColor(void* self, uint16_t a, uint16_t b)
{
    if (*(void**)((uint8_t*)self + 0x40) != nullptr) {
        uint64_t idx = (uint64_t)a + (uint64_t)a * 4;
        uint8_t* base = *(uint8_t**)((uint8_t*)self + 0xB0);
        uint8_t* entry = *(uint8_t**)(base + idx * 8);
        uint64_t offset = (uint64_t)b * 0xB8 + 0x9C;
        return entry + offset;
    }
    return &NiColorA_WHITE;
}
}   // namespace f4m_141c7dfc0

// @f4 0x142af3ee0
// `dynamic initializer for 'BSStripPSysData::ms_RTTI''   bsstrippsysdata.cpp:12
namespace f4m_142af3ef0 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSStripPSysData_ms_RTTI;
extern uint8_t NiPSysData_ms_RTTI;
}

// src: string BSStripPSysData; registers this Gamebryo type.
void RegisterType_BSStripPSysData()
{
    NiRTTI_ctor(&BSStripPSysData_ms_RTTI, "BSStripPSysData", &NiPSysData_ms_RTTI);
}
}   // namespace f4m_142af3ef0
