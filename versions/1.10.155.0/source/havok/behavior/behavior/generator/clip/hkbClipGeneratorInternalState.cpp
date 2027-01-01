#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x1419ac2b0
// hkbClipGenerator::createInternalState   hkbclipgeneratorinternalstate.cpp:16
namespace f4m_1419ac2c0 {
// src: PC_PDB_2019 0x1419ac2c0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

struct hkMemoryRouter
{
    unsigned char m_pad[0x58];
    hkMemoryAllocator* m_heap;

    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap()
    {
        return *m_heap;
    }
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject
{
public:
    unsigned int m_memSizeAndRefCount;

    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001u) {}
    virtual ~hkReferencedObject();

    static void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }
};

template <typename T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int>(0x80000000u)) {}
};

class hkbClipGeneratorInternalState : public hkReferencedObject
{
public:
    unsigned char m_pad0[0x40 - sizeof(hkReferencedObject)];
    hkArray<unsigned char> m_echos;
    unsigned char m_pad1[0x70 - 0x40 - sizeof(hkArray<unsigned char>)];

    hkbClipGeneratorInternalState() {}
    virtual ~hkbClipGeneratorInternalState();
};

class hkbNode : public hkReferencedObject
{
};

class hkbGenerator : public hkbNode
{
};

class hkbClipGenerator : public hkbGenerator
{
public:
    virtual hkReferencedObject* createInternalState();
};

hkReferencedObject* hkbClipGenerator::createInternalState()
{
    return new hkbClipGeneratorInternalState();
}
}   // namespace f4m_1419ac2c0

// @f4 0x1419ac310
// hkbClipGenerator::getInternalState   hkbclipgeneratorinternalstate.cpp:21
namespace f4m_1419ac320 {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ClipEchoAllocator
{
    __forceinline hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkbGenerator : public hkReferencedObject
{
    unsigned char m_generatorData[0x78];
};

class hkbClipGenerator : public hkbGenerator
{
public:
    struct Echo
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
        __declspec(align(16)) float m_values[4];
    };

    virtual void getInternalState(hkReferencedObject& internalStateOut) const;

private:
    unsigned char m_clipConfiguration[0x78];
    hkQsTransformf m_extractedMotion;
    hkArray<Echo, ClipEchoAllocator> m_echos;
    float m_localTime;
    float m_time;
    float m_previousUserControlledTimeFraction;
    int m_bufferSize;
    hkBool m_atEnd;
    hkBool m_ignoreStartTime;
    hkBool m_pingPongBackward;
};

class hkbClipGeneratorInternalState : public hkReferencedObject
{
public:
    hkQsTransformf m_extractedMotion;
    hkArray<hkbClipGenerator::Echo, ClipEchoAllocator> m_echos;
    float m_localTime;
    float m_time;
    float m_previousUserControlledTimeFraction;
    int m_bufferSize;
    hkBool m_atEnd;
    hkBool m_ignoreStartTime;
    hkBool m_pingPongBackward;
};

// src: PC_PDB_2019 0x1419ac320
void hkbClipGenerator::getInternalState(hkReferencedObject& internalStateOut) const
{
    hkbClipGeneratorInternalState& state = static_cast<hkbClipGeneratorInternalState&>(internalStateOut);
    state.m_extractedMotion = m_extractedMotion;
    state.m_echos = m_echos;
    state.m_localTime = m_localTime;
    state.m_time = m_time;
    state.m_previousUserControlledTimeFraction = m_previousUserControlledTimeFraction;
    state.m_bufferSize = m_bufferSize;
    state.m_atEnd = m_atEnd;
    state.m_ignoreStartTime = m_ignoreStartTime;
    state.m_pingPongBackward = m_pingPongBackward;
}
}   // namespace f4m_1419ac320

// @f4 0x1419ac560
// hkMemoryAllocator::_bufAlloc<hkbClipGenerator::Echo>   hkmemoryallocator.h:187
namespace f4m_1419ac570 {
class hkMemoryAllocator {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int& reqNumBytesInOut);   // src: reasoned (slot 3)

    template <class T> T* _bufAlloc(int& numElemsInOut);
};

class hkbClipGenerator {
public:
    struct Echo {
        char d[16];   // src: reasoned
    };
};

// src: PC_PDB_2019 0x14193b610
template <class T>
T* hkMemoryAllocator::_bufAlloc(int& numElemsInOut)
{
    int numBytes = numElemsInOut * (int)sizeof(T);
    T* p = (T*)bufAlloc(numBytes);
    numElemsInOut = numBytes / (int)sizeof(T);
    return p;
}

template hkbClipGenerator::Echo* hkMemoryAllocator::_bufAlloc<hkbClipGenerator::Echo>(int&);
}   // namespace f4m_1419ac570

// @f4 0x1419ac5e0
// hkbClipGeneratorInternalState::~hkbClipGeneratorInternalState
namespace f4m_1419ac5f0 {
class Allocator_1419ac5f0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
extern const void* const DAT_142c4a7c0[];

struct PairBuffer_1419ac5f0 {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* data;
    uint32_t unk48;
    int32_t count;
};

void hkbClipGeneratorInternalState_dtor(PairBuffer_1419ac5f0* buffer)
{
    int32_t count = buffer->count;
    buffer->unk48 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 16;
        Allocator_1419ac5f0* allocator = reinterpret_cast<Allocator_1419ac5f0*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_1419ac5f0

// @f4 0x1419ac640
// hkbClipGeneratorInternalState::operator new   hkbclipgeneratorinternalstate.h:24
namespace f4m_1419ac650 {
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

void hkbClipGeneratorInternalState_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1419ac650

// @f4 0x1419ac670
// hkbClipGeneratorInternalState::operator delete   hkbclipgeneratorinternalstate.h:24
namespace f4m_1419ac680 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbClipGeneratorInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419ac680

// @f4 0x1419ac6c0
// hkArray<hkbClipGenerator::Echo,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_1419ac6d0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return hkContainerHeapAllocator_s_alloc;
    }
};

namespace hkbClipGenerator
{
struct __declspec(align(16)) Echo
{
    float m_data[4];
};
}

template <class T>
class hkArrayBase
{
protected:
    enum { CAPACITY_MASK = 0x3fffffff };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1419ac6d0
template <>
hkArray<hkbClipGenerator::Echo, hkContainerHeapAllocator>&
hkArray<hkbClipGenerator::Echo, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < a.m_size)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator::get();
        if (m_capacityAndFlags >= 0)
            allocator.bufFree(m_data, capacity * static_cast<int>(sizeof(hkbClipGenerator::Echo)));

        int numBytes = a.m_size * static_cast<int>(sizeof(hkbClipGenerator::Echo));
        m_data = static_cast<hkbClipGenerator::Echo*>(allocator.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(hkbClipGenerator::Echo));
    }

    const int count = a.m_size;
    m_size = count;
    hkbClipGenerator::Echo* dest = m_data;
    const hkbClipGenerator::Echo* source = a.m_data;
    for (int i = 0; i < count; ++i)
        dest[i] = source[i];
    return *this;
}
}   // namespace f4m_1419ac6d0

// @f4 0x1419ac850
// hkArrayBase<hkbClipGenerator::Echo>::copyFromArray   hkarray.inl:119
namespace f4m_1419ac860 {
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

struct hkbClipGenerator { struct __declspec(align(16)) Echo { __m128 v; }; };

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkArrayBase<T>& copyFromArray_1419ac860(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<true>);
};

template <>
hkArrayBase<hkbClipGenerator::Echo>& hkArrayBase<hkbClipGenerator::Echo>::copyFromArray_1419ac860(hkMemoryAllocator& alloc, const hkArrayBase<hkbClipGenerator::Echo>& a, hkTrait::TraitBool<true>) {
    int oldCap = getCapacity();
    if (oldCap < a.m_size) {
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, oldCap * static_cast<int>(sizeof(hkbClipGenerator::Echo)));
        }
        int numBytes = a.m_size * static_cast<int>(sizeof(hkbClipGenerator::Echo));
        m_data = static_cast<hkbClipGenerator::Echo*>(alloc.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(hkbClipGenerator::Echo));
    }
    int n = a.m_size;
    m_size = n;
    hkbClipGenerator::Echo* dst = m_data;
    const hkbClipGenerator::Echo* src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_1419ac860
