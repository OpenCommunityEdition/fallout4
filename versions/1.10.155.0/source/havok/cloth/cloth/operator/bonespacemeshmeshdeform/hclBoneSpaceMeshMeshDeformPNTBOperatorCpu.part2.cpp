#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>

// @f4 0x141eb6970
// hclBoneSpaceMeshMeshDeformPNTBOperator::hclBoneSpaceMeshMeshDeformPNTBOperator   hclbonespacemeshmeshdeformpntboperatorcpu.cpp:15
namespace f4m_141eb6980 {
extern "C" {
    extern void* DAT_142e85de8[];
    void __fastcall hclBoneSpaceMeshMeshDeformOperator_ctor(void* p, uint32_t id);
    void __fastcall hkStringPtr_op_assign(void* dst, const char* s);
}

struct _141eb6980_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141eb6980_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141eb6980_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x88];
    _141eb6980_Base(uint32_t id) { hclBoneSpaceMeshMeshDeformOperator_ctor(this, id); }
};

struct _141eb6980_Mid : public _141eb6980_Base {
    _141eb6980_Mid(uint32_t id) : _141eb6980_Base(id) {
        vtbl = DAT_142e85de8;
    }
};

struct _141eb6980_Op : public _141eb6980_Mid {
    _141eb6980_Arr a1;
    _141eb6980_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141eb6980_Op();
};

_141eb6980_Op::_141eb6980_Op() : _141eb6980_Mid(0x1d) {
    hkStringPtr_op_assign(nameSlot, "Bone-Space Mesh Mesh Deform Operator (PNTB)");
}
}   // namespace f4m_141eb6980

// @f4 0x141eb69e0
// hclBoneSpaceMeshMeshDeformPNTBOperator::~hclBoneSpaceMeshMeshDeformPNTBOperator   hclbonespacemeshmeshdeformpntboperatorcpu.cpp:20
namespace f4m_141eb69f0 {
// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc

struct Element0_141eb69f0
{
    char data[0x400];
};

struct Element1_141eb69f0
{
    char data[0x280];
};

// src: Havok SDK (hkArray layout and flags)
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

class hclOperator_FUN_141f7ef90
{
public:
    virtual ~hclOperator_FUN_141f7ef90() throw();
    char pad08[0x98 - 8];
};

class hclBoneSpaceMeshMeshDeformPNTBOperator : public hclOperator_FUN_141f7ef90
{
public:
    virtual ~hclBoneSpaceMeshMeshDeformPNTBOperator() throw();

    hkArray<Element1_141eb69f0> arrayB;     // 0x98
    hkArray<Element0_141eb69f0> arrayA;     // 0xa8
};

hclBoneSpaceMeshMeshDeformPNTBOperator::~hclBoneSpaceMeshMeshDeformPNTBOperator() throw()
{
    arrayA.clearAndDeallocate();
    arrayB.clearAndDeallocate();
}
}   // namespace f4m_141eb69f0

// @f4 0x141eb6aa0
// hclBoneSpaceMeshMeshDeformPNTBOperator::spuElfsSupported   hclbonespacemeshmeshdeformpntboperatorcpu.cpp:25
namespace f4m_141eb6ab0 {
class hclBoneSpaceMeshMeshDeformPNTBOperator;

unsigned int hclBoneSpaceMeshMeshDeformPNTBOperator_spuElfsSupported(const hclBoneSpaceMeshMeshDeformPNTBOperator*)
{
    return 1u;
}
}   // namespace f4m_141eb6ab0

// @f4 0x141eb6ab0
// hclBoneSpaceMeshMeshDeformPNTBOperator::spuSupported   hclbonespacemeshmeshdeformpntboperatorcpu.cpp:30
namespace f4m_141eb6ac0 {
void hclBoneSpaceMeshMeshDeformOperator_spuSupported(void*, void*);

void* hclBoneSpaceMeshMeshDeformPNTBOperator_spuSupported(void* apArg1, void* apArg2)
{
    hclBoneSpaceMeshMeshDeformOperator_spuSupported(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141eb6ac0

// @f4 0x141eb6ad0
// hclBoneSpaceMeshMeshDeformPNTBOperator::getBufferUsage   hclbonespacemeshmeshdeformpntboperatorcpu.cpp:105
namespace f4m_141eb6ae0 {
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

void hclBoneSpaceMeshMeshDeformPNTBOperator_getBufferUsage(Object* apThis, unsigned __int64 auiArg1)
{
	hclBufferUsageTracker_flagTrianglesRead(auiArg1, apThis->u20);
	hclBufferUsageTracker_flagAllVerticesRead(auiArg1, apThis->u20, 0);
	hclBoneSpaceDeformer_flagVerticesWritten(&apThis->k40, auiArg1, apThis->u24, 0);
	hclBoneSpaceDeformer_flagVerticesWritten(&apThis->k40, auiArg1, apThis->u24, 1);
	hclBoneSpaceDeformer_flagVerticesWritten(&apThis->k40, auiArg1, apThis->u24, 2);
	hclBoneSpaceDeformer_flagVerticesWritten(&apThis->k40, auiArg1, apThis->u24, 3);
}
}   // namespace f4m_141eb6ae0

// @f4 0x141eb6b70
// hclBoneSpaceMeshMeshDeformPNTBOperator::executeCpu   hclbonespacemeshmeshdeformpntboperatorcpu.cpp:46
namespace f4m_141eb6b80 {
extern "C" DWORD hkMonitorStream_m_instance;
extern "C" const char DAT_142c630d0[];

struct TimerEntry
{
    const char* m_name;
    uint32_t m_time;
    uint32_t m_pad;
};

struct TimerBuffer
{
    char m_pad0[8];
    TimerEntry* __restrict m_current;
    char m_pad1[8];
    TimerEntry* m_end;
};

static __forceinline void timer_begin(TimerBuffer* __restrict tls, const char* name)
{
    TimerEntry*& current = tls->m_current;
    if (current < tls->m_end)
    {
        current->m_name = name;
        unsigned long long stamp = __rdtsc();
        current->m_time = (uint32_t)stamp;
        current = current + 1;
    }
}

namespace hclBoneSpaceDeformer
{
    struct LocalBlockPNTB;
    struct LocalBlockUnpackedPNTB;
}

namespace hclNSBoneSpaceDeformer
{
    struct PackedBlockData;
    struct UnpackedBlockData;
    struct FloatComponent;
    struct SIMDComponent;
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

class hclBoneSpaceMeshMeshDeformPNTBOperator : public hclBoneSpaceMeshMeshDeformOperator
{
public:
    BlockArray<hclBoneSpaceDeformer::LocalBlockPNTB> m_localPNTBs;
    BlockArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB> m_localUnpackedPNTBs;

    void executeCpu(hclBuffer const& inputMesh, hclBuffer const& bufferOut) const;
};

// src: PC_PDB_2019 0x141eb6b80
void hclBoneSpaceMeshMeshDeformPNTBOperator::executeCpu(hclBuffer const& inputMesh, hclBuffer const& bufferOut) const
{
    TimerBuffer* __restrict tls = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    timer_begin(tls, "TtBone-Space Mesh Mesh Deform (PNTB)");

    unsigned int tangent = ((const char*)&bufferOut)[0x60];
    uint32_t normal = ((const char*)&bufferOut)[0x48];
    int component = ((const int8_t*)&bufferOut)[0x20];
    {
      unsigned int bitangent = ((const char*)&bufferOut)[0x78];
      tangent &= 1;
      normal &= 1;
      component &= 1;
      bitangent &= 1;
      component = (component << 12) + (normal << 8) + (tangent << 4) + bitangent;
    }

    if (m_localPNTBs.m_size > 0)
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPNTB,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 4096:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPNTB,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 0x1100:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPNTB,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 0x1110:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPNTB,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 0x1111u:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPNTB,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent>(
                m_localPNTBs.m_data, inputMesh, bufferOut);
            break;
        }
    }
    else
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localUnpackedPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 0x1000:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localUnpackedPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 0x1100:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localUnpackedPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 0x1110:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localUnpackedPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 0x1111u:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent>(
                m_localUnpackedPNTBs.m_data, inputMesh, bufferOut);
            break;
        }
    }

    timer_begin(tls, DAT_142c630d0);
}
}   // namespace f4m_141eb6b80

// @f4 0x141eb6d80
// hclBoneSpaceMeshMeshDeformOperator::_executeCpu<hclBoneSpaceDeformer::LocalBlockPNTB,hclNSBoneSpaceDeformer::PackedBlockData,hclNSBoneSpaceDeformer::FloatComponent,hclNSBoneSpaceDeformer::FloatCompone   hclbonespacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141eb6d90 {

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
    uint8_t pad_3c[0x4];
    uint8_t field_40;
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
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(Owner* owner, Source* source, void* target, LocalArray* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu(Owner* owner, void* first, Source* source, Target* target)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = source->count;
    }
    if (source->count != 0) {
        LocalArray array(count);
        array.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, source, &target->field_c0, &array);
        hclBoneSpaceDeformer_boneSpaceDeformCpu(&owner->field_40, first, array.data, target);
    }
}
}   // namespace f4m_141eb6d90

// @f4 0x141eb6f10
// hclBoneSpaceMeshMeshDeformOperator::_executeCpu<hclBoneSpaceDeformer::LocalBlockPNTB,hclNSBoneSpaceDeformer::PackedBlockData,hclNSBoneSpaceDeformer::SIMDComponent,hclNSBoneSpaceDeformer::SIMDComponent   hclbonespacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141eb6f20 {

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
    uint8_t pad_3c[0x4];
    uint8_t field_40;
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
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(Owner* owner, Source* source, void* target, LocalArray* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_2(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_2(Owner* owner, void* first, Source* source, Target* target)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = source->count;
    }
    if (source->count != 0) {
        LocalArray array(count);
        array.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, source, &target->field_c0, &array);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_2(&owner->field_40, first, array.data, target);
    }
}
}   // namespace f4m_141eb6f20

// @f4 0x141eb70a0
// hclBoneSpaceMeshMeshDeformOperator::_executeCpu<hclBoneSpaceDeformer::LocalBlockPNTB,hclNSBoneSpaceDeformer::PackedBlockData,hclNSBoneSpaceDeformer::SIMDComponent,hclNSBoneSpaceDeformer::SIMDComponent   hclbonespacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141eb70b0 {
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
    uint8_t pad_3c[0x4];
    uint8_t field_40;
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
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(Owner* owner, Source* source, void* target, LocalArray* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_3(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_3(Owner* owner, void* first, Source* source, Target* target)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = source->count;
    }
    if (source->count != 0) {
        LocalArray array(count);
        array.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, source, &target->field_c0, &array);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_3(&owner->field_40, first, array.data, target);
    }
}
}   // namespace f4m_141eb70b0

// @f4 0x141eb7230
// hclBoneSpaceMeshMeshDeformOperator::_executeCpu<hclBoneSpaceDeformer::LocalBlockPNTB,hclNSBoneSpaceDeformer::PackedBlockData,hclNSBoneSpaceDeformer::SIMDComponent,hclNSBoneSpaceDeformer::SIMDComponent   hclbonespacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141eb7240 {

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
    uint8_t pad_3c[0x4];
    uint8_t field_40;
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
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(Owner* owner, Source* source, void* target, LocalArray* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_4(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_4(Owner* owner, void* first, Source* source, Target* target)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = source->count;
    }
    if (source->count != 0) {
        LocalArray array(count);
        array.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, source, &target->field_c0, &array);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_4(&owner->field_40, first, array.data, target);
    }
}
}   // namespace f4m_141eb7240

// @f4 0x141eb73c0
// hclBoneSpaceMeshMeshDeformOperator::_executeCpu<hclBoneSpaceDeformer::LocalBlockPNTB,hclNSBoneSpaceDeformer::PackedBlockData,hclNSBoneSpaceDeformer::SIMDComponent,hclNSBoneSpaceDeformer::FloatComponen   hclbonespacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141eb73d0 {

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
    uint8_t pad_3c[0x4];
    uint8_t field_40;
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
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(Owner* owner, Source* source, void* target, LocalArray* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_5(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_5(Owner* owner, void* first, Source* source, Target* target)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = source->count;
    }
    if (source->count != 0) {
        LocalArray array(count);
        array.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, source, &target->field_c0, &array);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_5(&owner->field_40, first, array.data, target);
    }
}
}   // namespace f4m_141eb73d0

// @f4 0x141eb7550
// hclBoneSpaceMeshMeshDeformOperator::_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,hclNSBoneSpaceDeformer::UnpackedBlockData,hclNSBoneSpaceDeformer::FloatComponent,hclNSBoneSpaceDeformer::Fl   hclbonespacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141eb7560 {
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
    uint8_t pad_3c[0x4];
    uint8_t field_40;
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
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(Owner* owner, Source* source, void* target, LocalArray* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_6(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_6(Owner* owner, void* first, Source* source, Target* target)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = source->count;
    }
    if (source->count != 0) {
        LocalArray array(count);
        array.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, source, &target->field_c0, &array);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_6(&owner->field_40, first, array.data, target);
    }
}
}   // namespace f4m_141eb7560

// @f4 0x141eb76e0
// hclBoneSpaceMeshMeshDeformOperator::_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,hclNSBoneSpaceDeformer::UnpackedBlockData,hclNSBoneSpaceDeformer::SIMDComponent,hclNSBoneSpaceDeformer::SIM   hclbonespacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141eb76f0 {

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
    uint8_t pad_3c[0x4];
    uint8_t field_40;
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
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(Owner* owner, Source* source, void* target, LocalArray* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_7(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_7(Owner* owner, void* first, Source* source, Target* target)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = source->count;
    }
    if (source->count != 0) {
        LocalArray array(count);
        array.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, source, &target->field_c0, &array);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_7(&owner->field_40, first, array.data, target);
    }
}
}   // namespace f4m_141eb76f0

// @f4 0x141eb7870
// hclBoneSpaceMeshMeshDeformOperator::_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,hclNSBoneSpaceDeformer::UnpackedBlockData,hclNSBoneSpaceDeformer::SIMDComponent,hclNSBoneSpaceDeformer::SIM   hclbonespacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141eb7880 {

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
    uint8_t pad_3c[0x4];
    uint8_t field_40;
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
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(Owner* owner, Source* source, void* target, LocalArray* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_8(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_8(Owner* owner, void* first, Source* source, Target* target)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = source->count;
    }
    if (source->count != 0) {
        LocalArray array(count);
        array.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, source, &target->field_c0, &array);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_8(&owner->field_40, first, array.data, target);
    }
}
}   // namespace f4m_141eb7880

// @f4 0x141eb7a00
// hclBoneSpaceMeshMeshDeformOperator::_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,hclNSBoneSpaceDeformer::UnpackedBlockData,hclNSBoneSpaceDeformer::SIMDComponent,hclNSBoneSpaceDeformer::SIM   hclbonespacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141eb7a10 {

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
    uint8_t pad_3c[0x4];
    uint8_t field_40;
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
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(Owner* owner, Source* source, void* target, LocalArray* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_9(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_9(Owner* owner, void* first, Source* source, Target* target)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = source->count;
    }
    if (source->count != 0) {
        LocalArray array(count);
        array.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, source, &target->field_c0, &array);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_9(&owner->field_40, first, array.data, target);
    }
}
}   // namespace f4m_141eb7a10

// @f4 0x141eb7b90
// hclBoneSpaceMeshMeshDeformOperator::_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,hclNSBoneSpaceDeformer::UnpackedBlockData,hclNSBoneSpaceDeformer::SIMDComponent,hclNSBoneSpaceDeformer::Flo   hclbonespacemeshmeshdeformoperatorcpu.cxx:13
namespace f4m_141eb7ba0 {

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
    uint8_t pad_3c[0x4];
    uint8_t field_40;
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
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(Owner* owner, Source* source, void* target, LocalArray* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_10(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_10(Owner* owner, void* first, Source* source, Target* target)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = source->count;
    }
    if (source->count != 0) {
        LocalArray array(count);
        array.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, source, &target->field_c0, &array);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_10(&owner->field_40, first, array.data, target);
    }
}
}   // namespace f4m_141eb7ba0
