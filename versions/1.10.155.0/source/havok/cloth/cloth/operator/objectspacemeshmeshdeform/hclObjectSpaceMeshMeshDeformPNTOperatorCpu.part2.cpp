#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <limits.h>
#include <intrin.h>

// @f4 0x141eb95b0
// hclObjectSpaceMeshMeshDeformPNTOperator::hclObjectSpaceMeshMeshDeformPNTOperator   hclobjectspacemeshmeshdeformpntoperatorcpu.cpp:15
namespace f4m_141eb95c0 {
extern "C" {
    extern void* DAT_142e89538[];
    void __fastcall hclObjectSpaceMeshMeshDeformOperator_ctor(void* p, uint32_t id);
    void __fastcall hkStringPtr_op_assign(void* dst, const char* s);
}

struct _141eb95c0_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141eb95c0_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141eb95c0_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x98];
    _141eb95c0_Base(uint32_t id) { hclObjectSpaceMeshMeshDeformOperator_ctor(this, id); }
};

struct _141eb95c0_Mid : public _141eb95c0_Base {
    _141eb95c0_Mid(uint32_t id) : _141eb95c0_Base(id) {
        vtbl = DAT_142e89538;
    }
};

struct _141eb95c0_Op : public _141eb95c0_Mid {
    _141eb95c0_Arr a1;
    _141eb95c0_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141eb95c0_Op();
};

_141eb95c0_Op::_141eb95c0_Op() : _141eb95c0_Mid(0x20) {
    hkStringPtr_op_assign(nameSlot, "Object-Space Mesh Mesh Deform Operator (PNT)");
}
}   // namespace f4m_141eb95c0

// @f4 0x141eb9620
// hclObjectSpaceMeshMeshDeformPNTOperator::~hclObjectSpaceMeshMeshDeformPNTOperator   hclobjectspacemeshmeshdeformpntoperatorcpu.cpp:20
namespace f4m_141eb9630 {
struct HavokAllocator
{
    virtual ~HavokAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* buffer, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* buffer, int32_t bytes);
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;
extern const void* const DAT_142e89538[];

struct DeformOperator
{
    const void* const* dispatch;
    unsigned char operatorState[0xa0];
};
void hclObjectSpaceMeshMeshDeformOperator_dtor(DeformOperator* op);

template <class Entry>
struct DeformationBuffer
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void ClearAndDeallocate()
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
        {
            HavokAllocator* heap = &hkContainerHeapAllocator_s_alloc;
            heap->BufferFree(entries, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Entry)));
        }
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct PositionNormalBlock { float values[96]; };
struct PositionNormalTangentBlock { float values[192]; };

struct MeshDeformPNTOperator : DeformOperator
{
    DeformationBuffer<PositionNormalBlock> positionNormalBlocks;
    DeformationBuffer<PositionNormalTangentBlock> positionNormalTangentBlocks;

    void hclObjectSpaceMeshMeshDeformPNTOperator_dtor();
};

void MeshDeformPNTOperator::hclObjectSpaceMeshMeshDeformPNTOperator_dtor()
{
    dispatch = DAT_142e89538;
    positionNormalTangentBlocks.ClearAndDeallocate();
    positionNormalBlocks.ClearAndDeallocate();
    hclObjectSpaceMeshMeshDeformOperator_dtor(this);
}
}   // namespace f4m_141eb9630

// @f4 0x141eb96e0
// hclObjectSpaceMeshMeshDeformPNTOperator::spuElfsSupported   hclobjectspacemeshmeshdeformpntoperatorcpu.cpp:25
namespace f4m_141eb96f0 {
class hclObjectSpaceMeshMeshDeformPNTOperator;

unsigned int hclObjectSpaceMeshMeshDeformPNTOperator_spuElfsSupported(const hclObjectSpaceMeshMeshDeformPNTOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141eb96f0

// @f4 0x141eb96f0
// hclObjectSpaceMeshMeshDeformPNTOperator::spuSupported   hclobjectspacemeshmeshdeformpntoperatorcpu.cpp:30
namespace f4m_141eb9700 {
void hclObjectSpaceMeshMeshDeformOperator_spuSupported(void*, void*);

void* hclObjectSpaceMeshMeshDeformPNTOperator_spuSupported(void* apArg1, void* apArg2)
{
    hclObjectSpaceMeshMeshDeformOperator_spuSupported(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141eb9700

// @f4 0x141eb9710
// hclObjectSpaceMeshMeshDeformPNTOperator::getBufferUsage   hclobjectspacemeshmeshdeformpntoperatorcpu.cpp:98
namespace f4m_141eb9720 {
struct UsageCollector141eb9720;
// Register the read usage of a buffer, and its usage by component.
void hclBufferUsageTracker_flagTrianglesRead(UsageCollector141eb9720* collector, uint32_t buffer);
void hclBufferUsageTracker_flagAllVerticesRead(UsageCollector141eb9720* collector, uint32_t buffer, uint32_t component);
// Register one output component of the deform.
void hclObjectSpaceDeformer_flagVerticesWritten(void* deformer, UsageCollector141eb9720* collector, uint32_t buffer, uint32_t component);

// Stand-in for hclObjectSpaceMeshMeshDeformPNTOperator.
struct MeshDeformOperator141eb9720 {
    char pad00[0x20];
    uint32_t inputBuffer;   // 20
    uint32_t outputBuffer;  // 24
    char pad28[0x28];
    char deformer[0x10];    // 50

    void hclObjectSpaceMeshMeshDeformPNTOperator_getBufferUsage(UsageCollector141eb9720* collector);
};

// src: RTTI - hclObjectSpaceMeshMeshDeformPNTOperator, virtual function slot 7: register buffer usage
// (input buffer, then position, normal and tangent of the output buffer).
void MeshDeformOperator141eb9720::hclObjectSpaceMeshMeshDeformPNTOperator_getBufferUsage(UsageCollector141eb9720* collector)
{
    hclBufferUsageTracker_flagTrianglesRead(collector, inputBuffer);
    hclBufferUsageTracker_flagAllVerticesRead(collector, inputBuffer, 0);
    hclObjectSpaceDeformer_flagVerticesWritten(deformer, collector, outputBuffer, 0);
    hclObjectSpaceDeformer_flagVerticesWritten(deformer, collector, outputBuffer, 1);
    hclObjectSpaceDeformer_flagVerticesWritten(deformer, collector, outputBuffer, 2);
}
}   // namespace f4m_141eb9720

// @f4 0x141eb97a0
// hclObjectSpaceMeshMeshDeformPNTOperator::executeCpu   hclobjectspacemeshmeshdeformpntoperatorcpu.cpp:46
namespace f4m_141eb97b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

struct ProfileEntry_141eb97b0
{
    const char* name;
    uint32_t cycles;
};

struct ProfileContext_141eb97b0
{
    uint64_t unk00;
    ProfileEntry_141eb97b0* writePos;
    uint64_t unk10;
    ProfileEntry_141eb97b0* endPos;

    void Push(const char* name)
    {
        ProfileEntry_141eb97b0* entry = writePos;
        if (entry < endPos)
        {
            entry->name = name;
            uint32_t t = (uint32_t)__rdtsc();
            ProfileEntry_141eb97b0* next = entry + 1;
            entry->cycles = t;
            writePos = next;
        }
    }
};

struct MeshObject_141eb97b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    void* unkA8;
    int32_t unkB0;
    uint32_t unkB4;
    void* unkB8;
};

struct FlagsObject_141eb97b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int8_t unk20;
    uint8_t unk21;
    uint16_t unk22;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    int8_t unk48;
    uint8_t unk49;
    uint16_t unk4A;
    uint32_t unk4C;
    uint64_t unk50;
    uint64_t unk58;
    int8_t unk60;
};

extern uint32_t hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];

void hclObjectSpaceMeshMeshDeformOperator_executeCpu(MeshObject_141eb97b0* mesh, void* data, void* arg2, FlagsObject_141eb97b0* arg3);
void hclObjectSpaceMeshMeshDeformOperator_executeCpu_2(MeshObject_141eb97b0* mesh, void* data, void* arg2, FlagsObject_141eb97b0* arg3);
void hclObjectSpaceMeshMeshDeformOperator_executeCpu_3(MeshObject_141eb97b0* mesh, void* data, void* arg2, FlagsObject_141eb97b0* arg3);
void hclObjectSpaceMeshMeshDeformOperator_executeCpu_4(MeshObject_141eb97b0* mesh, void* data, void* arg2, FlagsObject_141eb97b0* arg3);
void hclObjectSpaceMeshMeshDeformOperator_executeCpu_5(MeshObject_141eb97b0* mesh, void* data, void* arg2, FlagsObject_141eb97b0* arg3);
void hclObjectSpaceMeshMeshDeformOperator_executeCpu_6(MeshObject_141eb97b0* mesh, void* data, void* arg2, FlagsObject_141eb97b0* arg3);
void hclObjectSpaceMeshMeshDeformOperator_executeCpu_7(MeshObject_141eb97b0* mesh, void* data, void* arg2, FlagsObject_141eb97b0* arg3);
void hclObjectSpaceMeshMeshDeformOperator_executeCpu_8(MeshObject_141eb97b0* mesh, void* data, void* arg2, FlagsObject_141eb97b0* arg3);

void hclObjectSpaceMeshMeshDeformPNTOperator_executeCpu(MeshObject_141eb97b0* mesh, void* arg2, FlagsObject_141eb97b0* arg3)
{
    ProfileContext_141eb97b0* context = (ProfileContext_141eb97b0*)TlsGetValue(hkMonitorStream_m_instance);
    context->Push("TtObject-Space Mesh Mesh Deform (PNT)");

    unsigned code = (arg3->unk48 & 1) << 4;
    code += (arg3->unk20 & 1) << 8;
    code += arg3->unk60 & 1;

    if (mesh->unkB0 > 0)
    {
        void* data = mesh->unkA8;
        switch (code)
        {
        case 0x100:
            hclObjectSpaceMeshMeshDeformOperator_executeCpu_4(mesh, data, arg2, arg3);
            break;
        case 0x110:
            hclObjectSpaceMeshMeshDeformOperator_executeCpu_3(mesh, data, arg2, arg3);
            break;
        case 0x111:
            hclObjectSpaceMeshMeshDeformOperator_executeCpu_2(mesh, data, arg2, arg3);
            break;
        default:
            hclObjectSpaceMeshMeshDeformOperator_executeCpu(mesh, data, arg2, arg3);
            break;
        }
    }
    else
    {
        void* data = mesh->unkB8;
        switch (code)
        {
        case 0x100:
            hclObjectSpaceMeshMeshDeformOperator_executeCpu_8(mesh, data, arg2, arg3);
            break;
        case 0x110:
            hclObjectSpaceMeshMeshDeformOperator_executeCpu_7(mesh, data, arg2, arg3);
            break;
        case 0x111:
            hclObjectSpaceMeshMeshDeformOperator_executeCpu_6(mesh, data, arg2, arg3);
            break;
        default:
            hclObjectSpaceMeshMeshDeformOperator_executeCpu_5(mesh, data, arg2, arg3);
            break;
        }
    }

    context->Push(DAT_142c630d0);
}
}   // namespace f4m_141eb97b0

// @f4 0x141eb9aa0
// hclObjectSpaceMeshMeshDeformOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockPNT,hclNSObjectSpaceDeformer::PackedBlockData,hclNSObjectSpaceDeformer::FloatComponent,hclNSObjectSpaceDeformer::Flo   hclobjectspacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141eb9ab0 {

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
}   // namespace f4m_141eb9ab0

// @f4 0x141eb9c30
// hclObjectSpaceMeshMeshDeformOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockPNT,hclNSObjectSpaceDeformer::PackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDeformer::SIMD   hclobjectspacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141eb9c40 {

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
}   // namespace f4m_141eb9c40

// @f4 0x141eb9dc0
// hclObjectSpaceMeshMeshDeformOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockPNT,hclNSObjectSpaceDeformer::PackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDeformer::SIMD   hclobjectspacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141eb9dd0 {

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
}   // namespace f4m_141eb9dd0

// @f4 0x141eb9f50
// hclObjectSpaceMeshMeshDeformOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockPNT,hclNSObjectSpaceDeformer::PackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDeformer::Floa   hclobjectspacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141eb9f60 {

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
}   // namespace f4m_141eb9f60

// @f4 0x141eba0e0
// hclObjectSpaceMeshMeshDeformOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPNT,hclNSObjectSpaceDeformer::UnpackedBlockData,hclNSObjectSpaceDeformer::FloatComponent,hclNSObjectSpaceDef   hclobjectspacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141eba0f0 {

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
}   // namespace f4m_141eba0f0

// @f4 0x141eba270
// hclObjectSpaceMeshMeshDeformOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPNT,hclNSObjectSpaceDeformer::UnpackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDefo   hclobjectspacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141eba280 {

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
}   // namespace f4m_141eba280

// @f4 0x141eba400
// hclObjectSpaceMeshMeshDeformOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPNT,hclNSObjectSpaceDeformer::UnpackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDefo   hclobjectspacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141eba410 {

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
}   // namespace f4m_141eba410

// @f4 0x141eba590
// hclObjectSpaceMeshMeshDeformOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPNT,hclNSObjectSpaceDeformer::UnpackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDefo   hclobjectspacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141eba5a0 {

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
}   // namespace f4m_141eba5a0
