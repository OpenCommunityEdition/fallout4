#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f79c20
// hclBendLinkConstraintSetMx::hclBendLinkConstraintSetMx   hclbendlinkconstraintsetmxcpu.cpp:30
namespace f4m_141f79c30 {
template <class T>
struct hkArray {
    __forceinline hkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

class __declspec(novtable) hclConstraintSet {
public:
    __forceinline explicit hclConstraintSet(uint32_t type) {
        hclConstraintSet_ctor(type);
    }
    virtual ~hclConstraintSet();

    void hclConstraintSet_ctor(uint32_t type);

    uint8_t unk08[0x18];
};

class hclBendLinkConstraintSetMx : public hclConstraintSet {
public:
    __forceinline hclBendLinkConstraintSetMx() : hclConstraintSet(0xe) {}
    virtual ~hclBendLinkConstraintSetMx();

    hclBendLinkConstraintSetMx* hclBendLinkConstraintSetMx_ctor();

    hkArray<void*> batches;
    hkArray<void*> singles;
};

// Constructs the constraint set in place.
hclBendLinkConstraintSetMx* hclBendLinkConstraintSetMx::hclBendLinkConstraintSetMx_ctor() {
    this->hclBendLinkConstraintSetMx::hclBendLinkConstraintSetMx();
    return this;
}
}   // namespace f4m_141f79c30

// @f4 0x141f79c70
// hclBendLinkConstraintSetMx::spuSupported   hclbendlinkconstraintsetmxcpu.cpp:34
namespace f4m_141f79c80 {
unsigned char* hclBendLinkConstraintSetMx_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141f79c80

// @f4 0x141f79c80
// hclBendLinkConstraintSetMx::spuElfsSupported   hclbendlinkconstraintsetmxcpu.cpp:39
namespace f4m_141f79c90 {
class hclBendLinkConstraintSetMx;

unsigned int hclBendLinkConstraintSetMx_spuElfsSupported(const hclBendLinkConstraintSetMx*)
{
    return 0x1u;
}
}   // namespace f4m_141f79c90

// @f4 0x141f79c90
// hclBendLinkConstraintSetMx::apply   hclbendlinkconstraintsetmxcpu.cpp:45
namespace f4m_141f79ca0 {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
    extern unsigned long hkMonitorStream_m_instance;
    extern const char DAT_142c630d0[];
}

struct hkMonitorStream {
    struct Command {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    static hkMonitorStream& getInstance() {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    bool memoryAvailable() const {
        return m_end < m_capacityMinus16;
    }

    void timerBegin(const char* name) {
        if (memoryAvailable()) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = name;
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    void timerEnd() {
        if (memoryAvailable()) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = DAT_142c630d0;
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
};

template <class T>
struct hclMxBatchReaderCpu {};

class hclClothInstance;

class hclSimClothInstance {
public:
    uint8_t pad00[0x18];
    hkVector4f* m_particlePositions;
};

class hclBendLinkConstraintSetMx {
public:
    struct Batch {};
    struct Single {};

    virtual void apply(hclSimClothInstance* simClothInstance, hclClothInstance const* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const;

private:
    template <class T>
    void _solveBatches(hkVector4f* positions, hkSimdFloat32 const& stiffness) const;
    void _solveSingles(hkVector4f* positions, hkSimdFloat32 const& stiffness) const;
};

// src: PC_PDB_2019 0x141f79ca0
void hclBendLinkConstraintSetMx::apply(hclSimClothInstance* simClothInstance, hclClothInstance const* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const {
    (void)clothInstance;
    (void)index;
    (void)preserveVelocity;

    if (constraintStiffness > 0.0f) {
        hkVector4f* positions = simClothInstance->m_particlePositions;
        hkMonitorStream& stream = hkMonitorStream::getInstance();
        stream.timerBegin("TtBend Links MX");

        __m128 s = _mm_set1_ps(constraintStiffness);
        {
            hkSimdFloat32 stiffness;
            stiffness.m_real = s;
            _solveBatches<hclMxBatchReaderCpu<Batch> >(positions, stiffness);
        }
        {
            hkSimdFloat32 stiffness;
            stiffness.m_real = s;
            _solveSingles(positions, stiffness);
        }

        stream.timerEnd();
    }
}
}   // namespace f4m_141f79ca0

// @f4 0x141f7a5e0
// hkAllocateStack<hkMxVectorf<4> >   hkmemoryrouter.h:372
namespace f4m_141f7a5f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[8]; };

Elem* hkAllocateStack_f(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace f4m_141f7a5f0

// @f4 0x141f7a630
// hkDeallocateStack<hkMxVectorf<4> >   hkmemoryrouter.h:385
namespace f4m_141f7a640 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct ThreadScrapBlock_141f7a640
{
    uint64_t unk00;
    uint64_t unk08;
    int32_t maxSize;
    uint32_t unk14;
    char* top;
    uint64_t unk20;
    char* base;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkLifoAllocator_slowBlockFree(ThreadScrapBlock_141f7a640* block, void* mem, int size);

void hkDeallocateStack_f(void* mem, int count)
{
    int size = (count * 64 + 127) & ~127;
    ThreadScrapBlock_141f7a640* block = (ThreadScrapBlock_141f7a640*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (size + 15) & ~15;
    if (size <= block->maxSize && (char*)mem + aligned == block->top && block->base != mem)
    {
        block->top = (char*)mem;
        return;
    }
    hkLifoAllocator_slowBlockFree(block, mem, aligned);
}
}   // namespace f4m_141f7a640

// @f4 0x141f7a6c0
// hkMxVectorf<4>::scatter<16>   hkmxvectorf.inl:1090
namespace f4m_141f7a6d0 {
class hkVector4f {
public:
    __m128 m_quad;
};

template <int N>
class hkMxVectorfStorage {
public:
    hkVector4f m_vec[N];
};

template <int N>
class hkMxVectorf {
public:
    hkMxVectorfStorage<N> m_vec;

    template <int I>
    void scatter(hkVector4f* base, unsigned short const* indices) const;
};

// src: PC_PDB_2019 0x141f7a6d0
template <>
template <>
void hkMxVectorf<4>::scatter<16>(hkVector4f* base, unsigned short const* indices) const
{
    __m128* d3 = reinterpret_cast<__m128*>(reinterpret_cast<char*>(base) + (unsigned(indices[3]) << 4));
    __m128* d2 = reinterpret_cast<__m128*>(reinterpret_cast<char*>(base) + (unsigned(indices[2]) << 4));
    __m128* d1 = reinterpret_cast<__m128*>(reinterpret_cast<char*>(base) + (unsigned(indices[1]) << 4));
    __m128* d0 = reinterpret_cast<__m128*>(reinterpret_cast<char*>(base) + (unsigned(indices[0]) << 4));
    *d0 = m_vec.m_vec[0].m_quad;
    *d1 = m_vec.m_vec[1].m_quad;
    *d2 = m_vec.m_vec[2].m_quad;
    *d3 = m_vec.m_vec[3].m_quad;
}
}   // namespace f4m_141f7a6d0

// @f4 0x141f7a870
// hkArray<hkMxVectorf<4>,hkContainerHeapAllocator>::~hkArray<hkMxVectorf<4>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f7a880 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141f7a880

// @f4 0x141f7a8e0
// hkLocalArray<hkMxVectorf<4> >::~hkLocalArray<hkMxVectorf<4> >   hklocalarray.h:54
namespace f4m_141f7a8f0 {
// src: placeholder name for hkLocalArray destructor hkLocalArray_dtor (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub_141f7a8f0 {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub_141f7a8f0();
};
hkLocalArrayStub_141f7a8f0::~hkLocalArrayStub_141f7a8f0()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (1 << 6) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (1 << 6));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141f7a8f0

// @f4 0x141f7a9b0
// hkArrayBase<hkMxVectorf<4> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f7a9c0 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141f7a9c0

// @f4 0x141f7af90
// hkArray<hkMxVectorf<4>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f7afa0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141f7afa0
