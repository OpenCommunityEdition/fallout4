#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1429769e0
// BSDynamicLines::LoadBinary   bsdynamiclines.cpp:166
namespace f4m_1429769f0 {
class NiStream;

class NiBinaryStream
{
public:
    void* vtable;
    uint64_t position; // src: PDB 1.10.155 -- m_uiAbsoluteCurrentPos at +8
};

class NiStream
{
public:
    uint8_t pad0[0x398];
    NiBinaryStream* inputStream; // src: PDB 1.10.155 -- m_pkIstr
};

class BSGeometry
{
public:
    virtual void LoadBinary(NiStream& kStream);
    uint64_t GetVertexDesc() const;
    void SetRendererData(void* data);
};

class BSDynamicLines : public BSGeometry
{
public:
    virtual void LoadBinary(NiStream& kStream); // src: PC_PDB_2019 0x1429769f0
    uint8_t pad8[0x158];
    uint16_t usVertexCount; // src: PDB 1.10.155
    uint16_t usLineCount; // src: PDB 1.10.155
    uint8_t pad164[0xc];
    union
    {
        volatile uint32_t uiDynamicDataSize; // src: PDB 1.10.155
        uint32_t uiDynamicDataSizeCurrent;
    };
    uint8_t pad174[0xc];
    void* pDynamicData; // src: PDB 1.10.155
};

struct IRendererResourceManager
{
    void** vtable;
};

extern unsigned __int64 IRendererResourceManager_pInstance;

void* NiMalloc(uint64_t size); // src: PDB 1.10.155 -- _NiMalloc
void NiFree(void* ptr); // src: PDB 1.10.155 -- _NiAlignedFree
void BSGeometry_SetRendererData(BSDynamicLines* obj, void* data); // BSGeometry::SetRendererData

typedef void* (__fastcall* CreateLineShapeFn)(IRendererResourceManager*, NiStream&, uint64_t, uint32_t, uint32_t);
typedef uint64_t (__fastcall* ReadFn)(NiBinaryStream*, void*, uint64_t);

// src: PC_PDB_2019 0x1429769f0
void BSDynamicLines::LoadBinary(NiStream& kStream)
{
    BSGeometry::LoadBinary(kStream);

    NiBinaryStream* stream = kStream.inputStream;
    uint64_t read = ((ReadFn)((void**)stream->vtable)[5])(stream, (void*)&uiDynamicDataSize, 4);
    stream->position += read;

    uint32_t size = uiDynamicDataSize;
    if (size != uiDynamicDataSizeCurrent)
    {
        NiFree(pDynamicData);
        pDynamicData = NiMalloc(size);
    }

    void* data = pDynamicData;
    uiDynamicDataSize = size;

    stream = kStream.inputStream;
    read = ((ReadFn)((void**)stream->vtable)[5])(stream, data, size);
    stream->position += read;

    IRendererResourceManager* manager = (IRendererResourceManager*)IRendererResourceManager_pInstance;
    void** vtable = manager->vtable;
    uint32_t vertexCount = usVertexCount * 2;
    uint32_t lineCount = usLineCount;
    uint64_t desc = BSGeometry::GetVertexDesc();
    void* result = ((CreateLineShapeFn)vtable[20])((IRendererResourceManager*)IRendererResourceManager_pInstance, kStream, desc, lineCount, vertexCount);
    BSGeometry_SetRendererData(this, result);
}
}   // namespace f4m_1429769f0

// @f4 0x142976dd0
// BSDynamicLines::UnlockDynamicData   bsdynamiclines.cpp:81
namespace f4m_142976de0 {
// The object whose spin lock is released.  src: reasoned name
struct LockOwner
{
    char pad0[0x174];
    BSSpinLock m_lock;  // +0x174
};

// Releases the lock, taking the owning-thread field with the last count.
// src: reasoned name
void BSDynamicLines_UnlockDynamicData(LockOwner* self)
{
    BSSpinLock* lock = &self->m_lock;
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}
}   // namespace f4m_142976de0

// @f4 0x142976e60
// BSDynamicLines::UpdateDynamicPositions   bsdynamiclines.cpp:102
namespace f4m_142976e70 {
namespace DirectX
{
    namespace PackedVector
    {
        typedef uint16_t HALF;

        HALF* XMConvertFloatToHalfStream(HALF* pOutputStream, size_t OutputStride, const float* pInputStream,
                                         size_t InputStride, size_t FloatCount);
    }
}

// src: PC_PDB_2019 (NiBound)
class NiBound
{
public:
    void ComputeFromData(int aiQuantity, const NiPoint3* apData);

    NiPoint3 kCenter;   // +00
    float fRadius;      // +0C
};

// src: PC_PDB_2019 (BSDynamicLines, fields of BSGeometry / BSTriShape it uses)
class BSDynamicLines
{
public:
    void UpdateDynamicPositions(NiPoint3* apPositions, bool abComputeBound);

    unsigned int GetDynamicVertexSize() const { return (unsigned int)(vertexDesc >> 2) & 0x3c; }

    char unk000[0x120];
    NiBound kModelBound;            // +120
    char unk130[0x20];
    uint64_t vertexDesc;            // +150
    char unk158[0xa];
    uint16_t usVertexCount;         // +162
    char unk164[0x1c];
    void* pDynamicData;             // +180
};

// src: PC_PDB_2019 0x142976e70
void BSDynamicLines::UpdateDynamicPositions(NiPoint3* apPositions, bool abComputeBound)
{
    using namespace DirectX::PackedVector;

    HALF* pData = (HALF*)pDynamicData;
    unsigned int uiStride = GetDynamicVertexSize();
    XMConvertFloatToHalfStream(pData, uiStride, &apPositions->x, sizeof(NiPoint3), usVertexCount);
    XMConvertFloatToHalfStream(pData + 1, uiStride, &apPositions->y, sizeof(NiPoint3), usVertexCount);
    XMConvertFloatToHalfStream(pData + 2, uiStride, &apPositions->z, sizeof(NiPoint3), usVertexCount);
    if (abComputeBound)
        kModelBound.ComputeFromData(usVertexCount, apPositions);
}
}   // namespace f4m_142976e70

// @f4 0x142976f40
// BSDynamicLines::UpdateDynamicColors   bsdynamiclines.cpp:118
namespace f4m_142976f50 {
struct NiColorA {
    float r;
    float g;
    float b;
    float a;
};

struct BSDynamicLines {
    uint8_t pad0[0x150];
    uint64_t uiVertexDesc;
    uint8_t pad158[0xa];
    uint16_t usVertexCount;
    uint8_t pad164[0x1c];
    void* pDynamicData;

    void BSDynamicLines_UpdateDynamicColors(NiColorA* apColors) const;
};

void BSGraphics_Utility_ConvertFloatToUByteStream(uint8_t*, uint32_t, float*, uint32_t, uint32_t, float, float, uint16_t*);

void BSDynamicLines::BSDynamicLines_UpdateDynamicColors(NiColorA* apColors) const
{
    uint32_t stride = (uint32_t)(uiVertexDesc >> 2) & 0x3c;
    uint32_t offset = (uint32_t)(uiVertexDesc >> 0x16) & 0x3c;
    uint8_t* data = (uint8_t*)pDynamicData;
    BSGraphics_Utility_ConvertFloatToUByteStream(data + offset, stride, &apColors->r, 0x10, usVertexCount, 0.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertFloatToUByteStream(data + offset + 1, stride, &apColors->g, 0x10, usVertexCount, 0.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertFloatToUByteStream(data + offset + 2, stride, &apColors->b, 0x10, usVertexCount, 0.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertFloatToUByteStream(data + offset + 3, stride, &apColors->a, 0x10, usVertexCount, 0.0f, 1.0f, 0);
}
}   // namespace f4m_142976f50

// @f4 0x142b514d0
// `dynamic initializer for 'BSDynamicLines::ms_RTTI''   bsdynamiclines.cpp:24
namespace f4m_142b514e0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSDynamicLines_ms_RTTI;
extern TypeInfo BSLines_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDynamicLines type by name.  src: STRING "BSDynamicLines"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSDynamicLines_ms_RTTI, "BSDynamicLines", &BSLines_ms_RTTI);
}
}   // namespace f4m_142b514e0
