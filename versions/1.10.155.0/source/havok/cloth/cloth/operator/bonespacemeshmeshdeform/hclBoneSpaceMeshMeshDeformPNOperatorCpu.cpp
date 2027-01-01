#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x141eb4c40
// hclBoneSpaceMeshMeshDeformPNOperator::hclBoneSpaceMeshMeshDeformPNOperator   hclbonespacemeshmeshdeformpnoperatorcpu.cpp:15
namespace f4m_141eb4c50 {
extern "C" {
    extern void* DAT_142e85ca8[];
    void __fastcall hclBoneSpaceMeshMeshDeformOperator_ctor(void* p, uint32_t id);
    void __fastcall hkStringPtr_op_assign(void* dst, const char* s);
}

struct _141eb4c50_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141eb4c50_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141eb4c50_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x88];
    _141eb4c50_Base(uint32_t id) { hclBoneSpaceMeshMeshDeformOperator_ctor(this, id); }
};

struct _141eb4c50_Mid : public _141eb4c50_Base {
    _141eb4c50_Mid(uint32_t id) : _141eb4c50_Base(id) {
        vtbl = DAT_142e85ca8;
    }
};

struct _141eb4c50_Op : public _141eb4c50_Mid {
    _141eb4c50_Arr a1;
    _141eb4c50_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141eb4c50_Op();
};

_141eb4c50_Op::_141eb4c50_Op() : _141eb4c50_Mid(0x1b) {
    hkStringPtr_op_assign(nameSlot, "Bone-Space Mesh Mesh Deform Operator (PN)");
}
}   // namespace f4m_141eb4c50

// @f4 0x141eb4cb0
// hclBoneSpaceMeshMeshDeformPNOperator::~hclBoneSpaceMeshMeshDeformPNOperator   hclbonespacemeshmeshdeformpnoperatorcpu.cpp:20
namespace f4m_141eb4cc0 {
struct Operator_141eb4350;

// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141eb4cc0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

// A heap block of items; the top bit of capacity marks storage that must not be freed.
struct HeapArray_141eb4cc0 {
    void* items;            // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0c
};

struct Operator_141eb4cc0 {
    const void* vtable;     // 0x00
    uint8_t unk08[0x90];
    HeapArray_141eb4cc0 second;   // 0x98
    HeapArray_141eb4cc0 first;    // 0xa8
};

extern const char DAT_142e85ca8;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hclBoneSpaceMeshMeshDeformOperator_dtor(Operator_141eb4350*);

static inline MemoryAllocator_141eb4cc0* Allocator_141eb4cc0()
{
    return reinterpret_cast<MemoryAllocator_141eb4cc0*>(hkContainerHeapAllocator_s_alloc);
}

static inline void Release_141eb4cc0(HeapArray_141eb4cc0* array, uint32_t stride)
{
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141eb4cc0()->unk20(array->items, (capacity & 0x3fffffff) * stride);
    array->items = 0;
    array->capacity = 0x80000000;
}

void hclBoneSpaceMeshMeshDeformPNOperator_dtor(Operator_141eb4cc0* self)
{
    self->vtable = &DAT_142e85ca8;
    Release_141eb4cc0(&self->first, 512);
    Release_141eb4cc0(&self->second, 384);
    hclBoneSpaceMeshMeshDeformOperator_dtor((Operator_141eb4350*)self);
}
}   // namespace f4m_141eb4cc0

// @f4 0x141eb4d70
// hclBoneSpaceMeshMeshDeformPNOperator::spuElfsSupported   hclbonespacemeshmeshdeformpnoperatorcpu.cpp:25
namespace f4m_141eb4d80 {
class hclBoneSpaceMeshMeshDeformPNOperator;

unsigned int hclBoneSpaceMeshMeshDeformPNOperator_spuElfsSupported(const hclBoneSpaceMeshMeshDeformPNOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141eb4d80

// @f4 0x141eb4d80
// hclBoneSpaceMeshMeshDeformPNOperator::spuSupported   hclbonespacemeshmeshdeformpnoperatorcpu.cpp:30
namespace f4m_141eb4d90 {
void hclBoneSpaceMeshMeshDeformOperator_spuSupported(void*, void*);

void* hclBoneSpaceMeshMeshDeformPNOperator_spuSupported(void* apArg1, void* apArg2)
{
    hclBoneSpaceMeshMeshDeformOperator_spuSupported(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141eb4d90

// @f4 0x141eb4da0
// hclBoneSpaceMeshMeshDeformPNOperator::getBufferUsage   hclbonespacemeshmeshdeformpnoperatorcpu.cpp:90
namespace f4m_141eb4db0 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	char pad28[0x18];
	Member40_Object k40;
};

void hclBufferUsageTracker_flagTrianglesRead(unsigned __int64, unsigned int);
void hclBufferUsageTracker_flagAllVerticesRead(unsigned __int64, unsigned int, unsigned int);
void hclBoneSpaceDeformer_flagVerticesWritten(void*, unsigned __int64, unsigned int, unsigned int);

void hclBoneSpaceMeshMeshDeformPNOperator_getBufferUsage(Object* apThis, unsigned __int64 auiArg1)
{
	hclBufferUsageTracker_flagTrianglesRead(auiArg1, apThis->u20);
	hclBufferUsageTracker_flagAllVerticesRead(auiArg1, apThis->u20, 0);
	hclBoneSpaceDeformer_flagVerticesWritten(&apThis->k40, auiArg1, apThis->u24, 0);
	hclBoneSpaceDeformer_flagVerticesWritten(&apThis->k40, auiArg1, apThis->u24, 1);
}
}   // namespace f4m_141eb4db0

// @f4 0x141eb4e10
// hclBoneSpaceMeshMeshDeformPNOperator::executeCpu   hclbonespacemeshmeshdeformpnoperatorcpu.cpp:45
namespace f4m_141eb4e20 {
extern "C" DWORD hkMonitorStream_m_instance;
extern "C" const char DAT_142c630d0[];

struct TimerEntry
{
    const char* m_name;
    unsigned int m_time;
    unsigned int m_pad;
};

struct TimerBuffer
{
    char m_pad0[8];
    TimerEntry* m_current;
    char m_pad1[8];
    TimerEntry* m_end;
};

static __forceinline void timer_begin(TimerBuffer* tls, const char* name)
{
    TimerEntry*& current = tls->m_current;
    if (current < tls->m_end)
    {
        current->m_name = name;
        unsigned long long stamp = __rdtsc();
        current->m_time = (unsigned int)stamp;
        current = current + 1;
    }
}

namespace hclBoneSpaceDeformer
{
    struct LocalBlockPN;
    struct LocalBlockUnpackedPN;
}

namespace hclNSBoneSpaceDeformer
{
    struct PackedBlockData;
    struct UnpackedBlockData;
    struct FloatComponent;
    struct SIMDComponent;
    struct IgnoreComponent;
}

class hclBuffer;

class hclBoneSpaceMeshMeshDeformOperator
{
    char m_baseData[152];

protected:
    template <class A, class B, class C, class D, class E, class F>
    void _executeCpu(A const*, hclBuffer const&, hclBuffer const&) const;
};

template <class T>
struct BlockArray
{
    T* m_data;
    int m_size;
    int m_capacity;
};

class hclBuffer
{
    char m_data[272];
};

class hclBoneSpaceMeshMeshDeformPNOperator : public hclBoneSpaceMeshMeshDeformOperator
{
public:
    BlockArray<hclBoneSpaceDeformer::LocalBlockPN> m_localPNs;
    BlockArray<hclBoneSpaceDeformer::LocalBlockUnpackedPN> m_localUnpackedPNs;

    void executeCpu(hclBuffer const& inputMesh, hclBuffer const& bufferOut) const;
};

// src: PC_PDB_2019 0x141eb4e20
void hclBoneSpaceMeshMeshDeformPNOperator::executeCpu(hclBuffer const& inputMesh, hclBuffer const& bufferOut) const
{
    TimerBuffer* __restrict tls = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    timer_begin(tls, "TtBone-Space Mesh Mesh Deform (PN)");

    int component = ((const char*)&bufferOut)[0x20];
    component &= 1;
    int normal = ((const char*)&bufferOut)[0x48];
    normal &= 1;
    component = (component << 4) + normal;

    if (m_localPNs.m_size > 0)
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPN,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x10:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPN,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x11:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPN,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localPNs.m_data, inputMesh, bufferOut);
            break;
        }
    }
    else
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localUnpackedPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x10:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localUnpackedPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x11:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localUnpackedPNs.m_data, inputMesh, bufferOut);
            break;
        }
    }

    timer_begin(tls, DAT_142c630d0);
}
}   // namespace f4m_141eb4e20
