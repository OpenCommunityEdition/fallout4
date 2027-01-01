#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141eba720
// hclObjectSpaceMeshMeshDeformPNTBOperator::hclObjectSpaceMeshMeshDeformPNTBOperator   hclobjectspacemeshmeshdeformpntboperatorcpu.cpp:15
namespace f4m_141eba730 {
extern "C" {
    extern void* DAT_142e89418[];
    void __fastcall hclObjectSpaceMeshMeshDeformOperator_ctor(void* p, uint32_t id);
    void __fastcall hkStringPtr_op_assign(void* dst, const char* s);
}

struct _141eba730_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141eba730_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141eba730_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x98];
    _141eba730_Base(uint32_t id) { hclObjectSpaceMeshMeshDeformOperator_ctor(this, id); }
};

struct _141eba730_Mid : public _141eba730_Base {
    _141eba730_Mid(uint32_t id) : _141eba730_Base(id) {
        vtbl = DAT_142e89418;
    }
};

struct _141eba730_Op : public _141eba730_Mid {
    _141eba730_Arr a1;
    _141eba730_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141eba730_Op();
};

_141eba730_Op::_141eba730_Op() : _141eba730_Mid(0x21) {
    hkStringPtr_op_assign(nameSlot, "Object-Space Mesh Mesh Deform Operator (PNTB)");
}
}   // namespace f4m_141eba730

// @f4 0x141eba790
// hclObjectSpaceMeshMeshDeformPNTBOperator::~hclObjectSpaceMeshMeshDeformPNTBOperator   hclobjectspacemeshmeshdeformpntboperatorcpu.cpp:20
namespace f4m_141eba7a0 {
struct Operator_141eb7da0;

// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141eba7a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

// A heap block of items; the top bit of capacity marks storage that must not be freed.
struct HeapArray_141eba7a0 {
    void* items;            // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0c
};

struct Operator_141eba7a0 {
    const void* vtable;     // 0x00
    uint8_t unk08[0xa0];
    HeapArray_141eba7a0 second;   // 0xa8
    HeapArray_141eba7a0 first;    // 0xb8
};

extern const char DAT_142e89418;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hclObjectSpaceMeshMeshDeformOperator_dtor(Operator_141eb7da0*);

static inline MemoryAllocator_141eba7a0* Allocator_141eba7a0()
{
    return reinterpret_cast<MemoryAllocator_141eba7a0*>(hkContainerHeapAllocator_s_alloc);
}

static inline void Release_141eba7a0(HeapArray_141eba7a0* array, uint32_t stride)
{
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141eba7a0()->unk20(array->items, (capacity & 0x3fffffff) * stride);
    array->items = 0;
    array->capacity = 0x80000000;
}

void hclObjectSpaceMeshMeshDeformPNTBOperator_dtor(Operator_141eba7a0* self)
{
    self->vtable = &DAT_142e89418;
    Release_141eba7a0(&self->first, 1024);
    Release_141eba7a0(&self->second, 512);
    hclObjectSpaceMeshMeshDeformOperator_dtor((Operator_141eb7da0*)self);
}
}   // namespace f4m_141eba7a0

// @f4 0x141eba850
// hclObjectSpaceMeshMeshDeformPNTBOperator::spuElfsSupported   hclobjectspacemeshmeshdeformpntboperatorcpu.cpp:25
namespace f4m_141eba860 {
class hclObjectSpaceMeshMeshDeformPNTBOperator;

unsigned int hclObjectSpaceMeshMeshDeformPNTBOperator_spuElfsSupported(const hclObjectSpaceMeshMeshDeformPNTBOperator*)
{
    return 1u;
}
}   // namespace f4m_141eba860

// @f4 0x141eba860
// hclObjectSpaceMeshMeshDeformPNTBOperator::spuSupported   hclobjectspacemeshmeshdeformpntboperatorcpu.cpp:30
namespace f4m_141eba870 {
void hclObjectSpaceMeshMeshDeformOperator_spuSupported(void*, void*);

void* hclObjectSpaceMeshMeshDeformPNTBOperator_spuSupported(void* apArg1, void* apArg2)
{
    hclObjectSpaceMeshMeshDeformOperator_spuSupported(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141eba870

// @f4 0x141eba880
// hclObjectSpaceMeshMeshDeformPNTBOperator::getBufferUsage   hclobjectspacemeshmeshdeformpntboperatorcpu.cpp:106
namespace f4m_141eba890 {
struct Object;

struct Member50_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	char pad28[0x28];
	Member50_Object k50;
};

void hclBufferUsageTracker_flagTrianglesRead(unsigned __int64, unsigned int);
void hclBufferUsageTracker_flagAllVerticesRead(unsigned __int64, unsigned int, unsigned int);
void hclObjectSpaceDeformer_flagVerticesWritten(void*, unsigned __int64, unsigned int, unsigned int);

void hclObjectSpaceMeshMeshDeformPNTBOperator_getBufferUsage(Object* apThis, unsigned __int64 auiArg1)
{
	hclBufferUsageTracker_flagTrianglesRead(auiArg1, apThis->u20);
	hclBufferUsageTracker_flagAllVerticesRead(auiArg1, apThis->u20, 0);
	hclObjectSpaceDeformer_flagVerticesWritten(&apThis->k50, auiArg1, apThis->u24, 0);
	hclObjectSpaceDeformer_flagVerticesWritten(&apThis->k50, auiArg1, apThis->u24, 1);
	hclObjectSpaceDeformer_flagVerticesWritten(&apThis->k50, auiArg1, apThis->u24, 2);
	hclObjectSpaceDeformer_flagVerticesWritten(&apThis->k50, auiArg1, apThis->u24, 3);
}
}   // namespace f4m_141eba890

// @f4 0x141eba920
// hclObjectSpaceMeshMeshDeformPNTBOperator::executeCpu   hclobjectspacemeshmeshdeformpntboperatorcpu.cpp:46
namespace f4m_141eba930 {
struct MonitorEvent
{
    const char* name;
    uint32_t timestamp;
};

struct MonitorStream
{
    MonitorEvent* begin;
    MonitorEvent* head;
    MonitorEvent* limit;
    MonitorEvent* end;
    void Record(const char* name)
    {
        MonitorEvent* entry = head;
        if (entry < end)
        {
            entry->name = name;
            entry->timestamp = static_cast<uint32_t>(__rdtsc());
            head = entry + 1;
        }
    }
};

extern uint32_t hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

// Stand-in (layout not in the pack): names from PDB 1.10.155. The flag at +0x10 is read here as a sign-extended
// byte (movsx byte; and 1), so it is modelled as hkInt8; bytes 0x0d-0x0f are unknown.
struct hclVectorBuffer
{
    void* m_bufferStart;            // 0x00
    unsigned int m_numElements;     // 0x08
    unsigned char m_stride;         // 0x0c
    char unknown0d[3];              // 0x0d
    hkInt8 m_flags;                 // 0x10
};

struct hclTriangleBuffer
{
    void* m_bufferStart;            // 0x00
    unsigned int m_numElements;     // 0x08
    unsigned char m_stride;         // 0x0c
};

class hclBuffer
{
public:
    void* vtbl;                     // 0x00 (hkReferencedObject)
    unsigned int m_memSizeAndRefCount;  // 0x08
    hclVectorBuffer m_positions;    // 0x10
    hclTriangleBuffer m_triangles;  // 0x28
    hclVectorBuffer m_normals;      // 0x38
    hclVectorBuffer m_tangents;     // 0x50
    hclVectorBuffer m_biTangents;   // 0x68
};

namespace hclObjectSpaceDeformer
{
    struct LocalBlockPNTB;
    struct LocalBlockUnpackedPNTB;
}

namespace hclNSObjectSpaceDeformer
{
    struct PackedBlockData;
    struct UnpackedBlockData;
    struct FloatComponent;
    struct SIMDComponent;
}


class hclObjectSpaceMeshMeshDeformOperator
{
protected:
    template <class LocalBlockType, class BlockDataType, class P, class N, class T, class B>
    void _executeCpu(const LocalBlockType* localBlocks, const hclBuffer& inputMesh, const hclBuffer& bufferOut) const;
public:
    char pad00[0xa8];
};

class hclObjectSpaceMeshMeshDeformPNTBOperator : public hclObjectSpaceMeshMeshDeformOperator
{
public:
    void executeCpu(const hclBuffer& inputMesh, const hclBuffer& bufferOut) const;

    hkArray<hclObjectSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator> m_localPNTBs;                 // 0xa8
    hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator> m_localUnpackedPNTBs; // 0xb8
};

using namespace hclObjectSpaceDeformer;
using namespace hclNSObjectSpaceDeformer;

// src: PC_PDB_2019 0x141eba930
void hclObjectSpaceMeshMeshDeformPNTBOperator::executeCpu(const hclBuffer& inputMesh, const hclBuffer& bufferOut) const
{
    MonitorStream* stream = static_cast<MonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    {
        MonitorEvent* entry = stream->head;
        if (entry < stream->end)
        {
            entry->name = "TtObject-Space Mesh Mesh Deform (PNTB)";
            uint32_t t = static_cast<uint32_t>(__rdtsc());
            entry->timestamp = t;
            stream->head = entry + 1;
        }
    }
    const int key = ((bufferOut.m_positions.m_flags & 1) ? 0x1000 : 0) + ((bufferOut.m_normals.m_flags & 1) ? 0x100 : 0) + ((bufferOut.m_tangents.m_flags & 1) ? 0x10 : 0) + ((bufferOut.m_biTangents.m_flags & 1) ? 1 : 0);
    if (m_localPNTBs.getSize() > 0)
    {
        switch (key)
        {
        case 0x1000: _executeCpu<LocalBlockPNTB, PackedBlockData, SIMDComponent, FloatComponent, FloatComponent, FloatComponent>(m_localPNTBs.begin(), inputMesh, bufferOut); break;
        case 0x1100: _executeCpu<LocalBlockPNTB, PackedBlockData, SIMDComponent, SIMDComponent, FloatComponent, FloatComponent>(m_localPNTBs.begin(), inputMesh, bufferOut); break;
        case 0x1110: _executeCpu<LocalBlockPNTB, PackedBlockData, SIMDComponent, SIMDComponent, SIMDComponent, FloatComponent>(m_localPNTBs.begin(), inputMesh, bufferOut); break;
        case 0x1111: _executeCpu<LocalBlockPNTB, PackedBlockData, SIMDComponent, SIMDComponent, SIMDComponent, SIMDComponent>(m_localPNTBs.begin(), inputMesh, bufferOut); break;
        default: _executeCpu<LocalBlockPNTB, PackedBlockData, FloatComponent, FloatComponent, FloatComponent, FloatComponent>(m_localPNTBs.begin(), inputMesh, bufferOut); break;
        }
    }
    else
    {
        switch (key)
        {
        case 0x1000: _executeCpu<LocalBlockUnpackedPNTB, UnpackedBlockData, SIMDComponent, FloatComponent, FloatComponent, FloatComponent>(m_localUnpackedPNTBs.begin(), inputMesh, bufferOut); break;
        case 0x1100: _executeCpu<LocalBlockUnpackedPNTB, UnpackedBlockData, SIMDComponent, SIMDComponent, FloatComponent, FloatComponent>(m_localUnpackedPNTBs.begin(), inputMesh, bufferOut); break;
        case 0x1110: _executeCpu<LocalBlockUnpackedPNTB, UnpackedBlockData, SIMDComponent, SIMDComponent, SIMDComponent, FloatComponent>(m_localUnpackedPNTBs.begin(), inputMesh, bufferOut); break;
        case 0x1111: _executeCpu<LocalBlockUnpackedPNTB, UnpackedBlockData, SIMDComponent, SIMDComponent, SIMDComponent, SIMDComponent>(m_localUnpackedPNTBs.begin(), inputMesh, bufferOut); break;
        default: _executeCpu<LocalBlockUnpackedPNTB, UnpackedBlockData, FloatComponent, FloatComponent, FloatComponent, FloatComponent>(m_localUnpackedPNTBs.begin(), inputMesh, bufferOut); break;
        }
    }
    stream->Record(DAT_142c630d0);
}
}   // namespace f4m_141eba930

// @f4 0x141ebac50
// hclObjectSpaceMeshMeshDeformOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockPNTB,hclNSObjectSpaceDeformer::PackedBlockData,hclNSObjectSpaceDeformer::FloatComponent,hclNSObjectSpaceDeformer::Fl   hclobjectspacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141ebac60 {

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct Source {
    uint8_t pad[0x30];
    uint32_t count;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t field_c0;
};

struct Owner {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x14];
    uint8_t field_50;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(Owner* owner, Source* source, void* target, LocalArray* array);
void hclObjectSpaceDeformer_objectSpaceDeformCpu(void* owner, void* first, Element* data, Target* target);

void hclObjectSpaceMeshMeshDeformOperator_executeCpu(Owner* owner, void* first, Source* source, Target* target)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = source->count;
    }
    if (source->count != 0) {
        LocalArray array(count);
        array.size = count;
        hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, source, &target->field_c0, &array);
        hclObjectSpaceDeformer_objectSpaceDeformCpu(&owner->field_50, first, array.data, target);
    }
}
}   // namespace f4m_141ebac60

// @f4 0x141ebade0
// hclObjectSpaceMeshMeshDeformOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockPNTB,hclNSObjectSpaceDeformer::PackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDeformer::SIM   hclobjectspacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141ebadf0 {

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct Source {
    uint8_t pad[0x30];
    uint32_t count;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t field_c0;
};

struct Owner {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x14];
    uint8_t field_50;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(Owner* owner, Source* source, void* target, LocalArray* array);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_2(void* owner, void* first, Element* data, Target* target);

void hclObjectSpaceMeshMeshDeformOperator_executeCpu_2(Owner* owner, void* first, Source* source, Target* target)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = source->count;
    }
    if (source->count != 0) {
        LocalArray array(count);
        array.size = count;
        hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, source, &target->field_c0, &array);
        hclObjectSpaceDeformer_objectSpaceDeformCpu_2(&owner->field_50, first, array.data, target);
    }
}
}   // namespace f4m_141ebadf0

// @f4 0x141ebaf70
// hclObjectSpaceMeshMeshDeformOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockPNTB,hclNSObjectSpaceDeformer::PackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDeformer::SIM   hclobjectspacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141ebaf80 {

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct Source {
    uint8_t pad[0x30];
    uint32_t count;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t field_c0;
};

struct Owner {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x14];
    uint8_t field_50;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(Owner* owner, Source* source, void* target, LocalArray* array);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_3(void* owner, void* first, Element* data, Target* target);

void hclObjectSpaceMeshMeshDeformOperator_executeCpu_3(Owner* owner, void* first, Source* source, Target* target)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = source->count;
    }
    if (source->count != 0) {
        LocalArray array(count);
        array.size = count;
        hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, source, &target->field_c0, &array);
        hclObjectSpaceDeformer_objectSpaceDeformCpu_3(&owner->field_50, first, array.data, target);
    }
}
}   // namespace f4m_141ebaf80

// @f4 0x141ebb100
// hclObjectSpaceMeshMeshDeformOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockPNTB,hclNSObjectSpaceDeformer::PackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDeformer::SIM   hclobjectspacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141ebb110 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct Source {
    uint8_t pad[0x30];
    uint32_t count;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t field_c0;
};

struct Owner {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x14];
    uint8_t field_50;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(Owner* owner, Source* source, void* target, LocalArray* array);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_4(void* owner, void* first, Element* data, Target* target);

void hclObjectSpaceMeshMeshDeformOperator_executeCpu_4(Owner* owner, void* first, Source* source, Target* target)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = source->count;
    }
    if (source->count != 0) {
        LocalArray array(count);
        array.size = count;
        hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, source, &target->field_c0, &array);
        hclObjectSpaceDeformer_objectSpaceDeformCpu_4(&owner->field_50, first, array.data, target);
    }
}
}   // namespace f4m_141ebb110

// @f4 0x141ebb290
// hclObjectSpaceMeshMeshDeformOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockPNTB,hclNSObjectSpaceDeformer::PackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDeformer::Flo   hclobjectspacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141ebb2a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct Source {
    uint8_t pad[0x30];
    uint32_t count;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t field_c0;
};

struct Owner {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x14];
    uint8_t field_50;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(Owner* owner, Source* source, void* target, LocalArray* array);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_5(void* owner, void* first, Element* data, Target* target);

void hclObjectSpaceMeshMeshDeformOperator_executeCpu_5(Owner* owner, void* first, Source* source, Target* target)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = source->count;
    }
    if (source->count != 0) {
        LocalArray array(count);
        array.size = count;
        hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, source, &target->field_c0, &array);
        hclObjectSpaceDeformer_objectSpaceDeformCpu_5(&owner->field_50, first, array.data, target);
    }
}
}   // namespace f4m_141ebb2a0

// @f4 0x141ebb420
// hclObjectSpaceMeshMeshDeformOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,hclNSObjectSpaceDeformer::UnpackedBlockData,hclNSObjectSpaceDeformer::FloatComponent,hclNSObjectSpaceDe   hclobjectspacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141ebb430 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct Source {
    uint8_t pad[0x30];
    uint32_t count;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t field_c0;
};

struct Owner {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x14];
    uint8_t field_50;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(Owner* owner, Source* source, void* target, LocalArray* array);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_6(void* owner, void* first, Element* data, Target* target);

void hclObjectSpaceMeshMeshDeformOperator_executeCpu_6(Owner* owner, void* first, Source* source, Target* target)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = source->count;
    }
    if (source->count != 0) {
        LocalArray array(count);
        array.size = count;
        hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, source, &target->field_c0, &array);
        hclObjectSpaceDeformer_objectSpaceDeformCpu_6(&owner->field_50, first, array.data, target);
    }
}
}   // namespace f4m_141ebb430

// @f4 0x141ebb5b0
// hclObjectSpaceMeshMeshDeformOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,hclNSObjectSpaceDeformer::UnpackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDef   hclobjectspacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141ebb5c0 {

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct Source {
    uint8_t pad[0x30];
    uint32_t count;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t field_c0;
};

struct Owner {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x14];
    uint8_t field_50;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(Owner* owner, Source* source, void* target, LocalArray* array);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_7(void* owner, void* first, Element* data, Target* target);

void hclObjectSpaceMeshMeshDeformOperator_executeCpu_7(Owner* owner, void* first, Source* source, Target* target)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = source->count;
    }
    if (source->count != 0) {
        LocalArray array(count);
        array.size = count;
        hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, source, &target->field_c0, &array);
        hclObjectSpaceDeformer_objectSpaceDeformCpu_7(&owner->field_50, first, array.data, target);
    }
}
}   // namespace f4m_141ebb5c0

// @f4 0x141ebb740
// hclObjectSpaceMeshMeshDeformOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,hclNSObjectSpaceDeformer::UnpackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDef   hclobjectspacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141ebb750 {

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct Source {
    uint8_t pad[0x30];
    uint32_t count;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t field_c0;
};

struct Owner {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x14];
    uint8_t field_50;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(Owner* owner, Source* source, void* target, LocalArray* array);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_8(void* owner, void* first, Element* data, Target* target);

void hclObjectSpaceMeshMeshDeformOperator_executeCpu_8(Owner* owner, void* first, Source* source, Target* target)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = source->count;
    }
    if (source->count != 0) {
        LocalArray array(count);
        array.size = count;
        hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, source, &target->field_c0, &array);
        hclObjectSpaceDeformer_objectSpaceDeformCpu_8(&owner->field_50, first, array.data, target);
    }
}
}   // namespace f4m_141ebb750

// @f4 0x141ebb8d0
// hclObjectSpaceMeshMeshDeformOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,hclNSObjectSpaceDeformer::UnpackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDef   hclobjectspacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141ebb8e0 {

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct Source {
    uint8_t pad[0x30];
    uint32_t count;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t field_c0;
};

struct Owner {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x14];
    uint8_t field_50;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(Owner* owner, Source* source, void* target, LocalArray* array);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_9(void* owner, void* first, Element* data, Target* target);

void hclObjectSpaceMeshMeshDeformOperator_executeCpu_9(Owner* owner, void* first, Source* source, Target* target)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = source->count;
    }
    if (source->count != 0) {
        LocalArray array(count);
        array.size = count;
        hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, source, &target->field_c0, &array);
        hclObjectSpaceDeformer_objectSpaceDeformCpu_9(&owner->field_50, first, array.data, target);
    }
}
}   // namespace f4m_141ebb8e0

// @f4 0x141ebba60
// hclObjectSpaceMeshMeshDeformOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,hclNSObjectSpaceDeformer::UnpackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDef   hclobjectspacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141ebba70 {

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct Source {
    uint8_t pad[0x30];
    uint32_t count;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t field_c0;
};

struct Owner {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x14];
    uint8_t field_50;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(Owner* owner, Source* source, void* target, LocalArray* array);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_10(void* owner, void* first, Element* data, Target* target);

void hclObjectSpaceMeshMeshDeformOperator_executeCpu_10(Owner* owner, void* first, Source* source, Target* target)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = source->count;
    }
    if (source->count != 0) {
        LocalArray array(count);
        array.size = count;
        hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, source, &target->field_c0, &array);
        hclObjectSpaceDeformer_objectSpaceDeformCpu_10(&owner->field_50, first, array.data, target);
    }
}
}   // namespace f4m_141ebba70
