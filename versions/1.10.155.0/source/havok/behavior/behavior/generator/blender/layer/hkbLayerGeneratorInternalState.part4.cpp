#include "f4_common.h"
#include "havok_base.h"

// @f4 0x141fcd6f0
// hkMemoryAllocator::_bufAlloc<hkbLayerGenerator::LayerInternalState>   hkmemoryallocator.h:187
namespace f4m_141fcd700 {
class hkbLayerGenerator {
public:
    struct LayerInternalState {
        float m_weight;
        float m_timeElapsed;
        float m_onFraction;
        signed char m_fadingState;
        uint8_t m_useMotion;
        uint8_t m_syncNextFrame;
        uint8_t m_isActive;
    };
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;

    template <typename TYPE>
    TYPE* _bufAlloc(int& reqNumInOut);
};

// src: PC_PDB_2019 0x141fcd700
template <typename TYPE>
TYPE* hkMemoryAllocator::_bufAlloc(int& reqNumInOut) {
    int n = reqNumInOut * static_cast<int>(sizeof(TYPE));
    void* p = bufAlloc(n);
    reqNumInOut = n / static_cast<int>(sizeof(TYPE));
    return static_cast<TYPE*>(p);
}

template hkbLayerGenerator::LayerInternalState* hkMemoryAllocator::_bufAlloc<hkbLayerGenerator::LayerInternalState>(int& reqNumInOut);
}   // namespace f4m_141fcd700

// @f4 0x141fcd770
// hkbLayerGeneratorInternalState::operator new   hkblayergeneratorinternalstate.h:24
namespace f4m_141fcd780 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbLayerGeneratorInternalState_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fcd780

// @f4 0x141fcd7a0
// hkArray<hkbLayerGenerator::LayerInternalState,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141fcd7b0 {
class Allocator;

class Allocator_141fcd7b0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* Allocate(uint32_t* size);
    virtual void Free(void* block, uint32_t size);
};

struct Item_141fcd7b0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

struct ItemList_141fcd7b0 {
    Item_141fcd7b0* data;   
    uint32_t size;          
    uint32_t capacity;      
};

extern Allocator hkContainerHeapAllocator_s_alloc;

static inline Allocator_141fcd7b0* GlobalAllocator_141fcd7b0()
{
    return reinterpret_cast<Allocator_141fcd7b0*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

ItemList_141fcd7b0* hkArray_op_assign(ItemList_141fcd7b0* dest, ItemList_141fcd7b0* source)
{
    uint32_t capacity = dest->capacity;
    uint32_t used = capacity & 0x3fffffff;

    if ((int)used < (int)source->size) {
        if ((int)capacity >= 0)
            GlobalAllocator_141fcd7b0()->Free(dest->data, used * 16);

        uint32_t allocSize = source->size * 16;
        dest->data = (Item_141fcd7b0*)GlobalAllocator_141fcd7b0()->Allocate(&allocSize);
        dest->capacity = (int)allocSize / 16;
    }

    int count = (int)source->size;
    dest->size = (uint32_t)count;
    Item_141fcd7b0* src = source->data;
    Item_141fcd7b0* dst = dest->data;
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];

    return dest;
}
}   // namespace f4m_141fcd7b0

// @f4 0x141fcd8b0
// hkArrayBase<hkbLayerGenerator::LayerInternalState>::copyFromArray   hkarray.inl:119
namespace f4m_141fcd8c0 {
// src: PDB 1.10.155

struct hkTrait {
    template <bool B> struct TraitBool {};
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkbLayerGenerator { struct LayerInternalState { uint32_t a; uint32_t b; uint32_t c; uint32_t d; }; };

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkArrayBase<T>& copyFromArray_141fcd8c0(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<true>);
};

template <>
hkArrayBase<hkbLayerGenerator::LayerInternalState>& hkArrayBase<hkbLayerGenerator::LayerInternalState>::copyFromArray_141fcd8c0(hkMemoryAllocator& alloc, const hkArrayBase<hkbLayerGenerator::LayerInternalState>& a, hkTrait::TraitBool<true>) {
    int oldCap = getCapacity();
    if (oldCap < a.m_size) {
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, oldCap * static_cast<int>(sizeof(hkbLayerGenerator::LayerInternalState)));
        }
        int numBytes = a.m_size * static_cast<int>(sizeof(hkbLayerGenerator::LayerInternalState));
        m_data = static_cast<hkbLayerGenerator::LayerInternalState*>(alloc.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(hkbLayerGenerator::LayerInternalState));
    }
    int n = a.m_size;
    m_size = n;
    hkbLayerGenerator::LayerInternalState* dst = m_data;
    const hkbLayerGenerator::LayerInternalState* src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141fcd8c0
