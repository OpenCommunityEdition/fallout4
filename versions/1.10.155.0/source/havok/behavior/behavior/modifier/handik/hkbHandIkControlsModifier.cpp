#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x141edf840
// hkbHandIkControlsModifier::deactivate   hkbhandikcontrolsmodifier.cpp:33
namespace f4m_141edf850 {
// src: PC_PDB_2019 0x141edf850
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void getClass();
    virtual void getStatistics();
    virtual void deleteThis();
    union { volatile long references; struct { unsigned short count, allocatedSize; }; };
    void removeReference() {
        if (!allocatedSize) return;
        long before,after;
        do {
            before=references;
            union PackedCount { long word; struct { unsigned count : 16; unsigned allocation : 16; }; } next;
            next.word = before;
            --next.count;
            after = next.word;
        } while (_InterlockedCompareExchange(&references,after,before)!=before);
        if (!static_cast<unsigned short>(after)) deleteThis();
    }
};
class hkbContext;
class hkbHandIkControlsModifier {
    struct Hand { char controls[48]; hkReferencedObject* target; char handState[56]; };
    char modifierState[0x50];
    Hand* hands; int count;
public:
    virtual void deactivate(const hkbContext&);
};
void hkbHandIkControlsModifier::deactivate(const hkbContext&) {
    for (int i=0; i<count; ++i) {
        if (hands[i].target) {
            hands[i].target->removeReference();
            hands[i].target=0;
        }
    }
}
}   // namespace f4m_141edf850

// @f4 0x141edfa30
// hkbHandIkControlsModifier::cloneNode   hkbhandikcontrolsmodifier.cpp:79
namespace f4m_141edfa40 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbHandIkControlsModifier_ctor(uint64_t, uint64_t);

void hkbHandIkControlsModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x68));
  if (value1 == 0) {
    return;
  }
  hkbHandIkControlsModifier_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141edfa40

// @f4 0x141edfa80
// hkbHandIkControlsModifier::modify   hkbhandikcontrolsmodifier.cpp:84
namespace f4m_141edfa90 {
void hkbHandIkControlsModifierUtils_modifyInternal(void*, void*, void*);

void hkbHandIkControlsModifier_modify(void* apArg1, void* apArg2, void* apArg3)
{
    hkbHandIkControlsModifierUtils_modifyInternal(apArg1, apArg3, apArg3);
}
}   // namespace f4m_141edfa90

// @f4 0x141edfa90
// hkbHandIkControlsModifier::hkbHandIkControlsModifier   hkbhandikcontrolsmodifier.cpp:25
namespace f4m_141edfaa0 {
// src: PC_PDB_2019 141edfaa0 hkbHandIkControlsModifier::hkbHandIkControlsModifier
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x3b];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
class hkbHandIkControlsModifier : public hkbModifier {
public:
  virtual ~hkbHandIkControlsModifier();
  hkbHandIkControlsModifier(hkFinishLoadedObjectFlag f);
};
hkbHandIkControlsModifier::hkbHandIkControlsModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x4e;
}
}   // namespace f4m_141edfaa0

// @f4 0x141edffb0
// hkArray<hkbHandIkControlsModifier::Hand,hkContainerHeapAllocator>::~hkArray<hkbHandIkControlsModifier::Hand,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141edffc0 {
// addr: 0x1400603a0
// src: reasoned name

class Allocator_1400603a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1400603a0 hkContainerHeapAllocator_s_alloc;

struct Buffer_1400603a0 {
    void* data;
    uint32_t field08;
    int32_t count;
};


void hkArray_dtor(Buffer_1400603a0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        Allocator_1400603a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141edffc0

// @f4 0x141ee0020
// hkbHandIkControlsModifier::~hkbHandIkControlsModifier
namespace f4m_141ee0030 {
class Object_141ee8730;

class Allocator_141ee0030 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_141ee8730 hkContainerHeapAllocator_s_alloc;

void hkbNode_dtor(void* object);

struct Object_141ee0030 {
    uint8_t unk000[0x58];
    void* data;
    uint32_t unk60;
    int32_t count;
};

void hkbHandIkControlsModifier_dtor(Object_141ee0030* object)
{
    int32_t count = object->count;
    object->unk60 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        Allocator_141ee0030* allocator = reinterpret_cast<Allocator_141ee0030*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(object->data, bytes);
    }
    object->data = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    hkbNode_dtor(object);
}
}   // namespace f4m_141ee0030

// @f4 0x141ee0080
// hkbHandIkControlsModifier::operator new   hkbhandikcontrolsmodifier.h:24
namespace f4m_141ee0090 {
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

void hkbHandIkControlsModifier_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ee0090

// @f4 0x141ee00b0
// hkbHandIkControlsModifier::operator delete   hkbhandikcontrolsmodifier.h:24
namespace f4m_141ee00c0 {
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

void hkbHandIkControlsModifier_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ee00c0

// @f4 0x141ee0100
// hkArray<hkbHandIkControlsModifier::Hand,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141ee0110 {
class hkbHandle;

struct hkbHandIkControlData {
    enum HandleChangeMode { HANDLE_CHANGE_MODE_ABRUPT = 0, HANDLE_CHANGE_MODE_CONSTANT_VELOCITY };

    hkVector4f m_targetPosition;
    hkQuaternionf m_targetRotation;
    hkVector4f m_targetNormal;
    hkbHandle* m_targetHandle;
    hkReal m_transformOnFraction;
    hkReal m_normalOnFraction;
    hkReal m_fadeInDuration;
    hkReal m_fadeOutDuration;
    hkReal m_extrapolationTimeStep;
    hkReal m_handleChangeSpeed;
    hkEnum<HandleChangeMode, hkInt8> m_handleChangeMode;
    hkBool m_fixUp;
};

class hkbHandIkControlsModifier {
public:
    struct Hand {
        hkbHandIkControlData m_controlData;
        hkInt32 m_handIndex;
        hkBool m_enable;
    };
};

typedef hkArray<hkbHandIkControlsModifier::Hand, hkContainerHeapAllocator> HandArray;

// src: PC_PDB_2019 0x141ee0110
HandArray& hkArray_op_assign(HandArray* self, const HandArray& a)
{
    *self = a;
    return *self;
}
}   // namespace f4m_141ee0110

// @f4 0x141ee09f0
// hkArrayBase<hkbHandIkControlsModifier::Hand>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141ee0a00 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbHandIkControlsModifier
{
public:
    struct Hand
    {
    public:
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
        void* unk40;
        void* unk48;
        void* unk50;
        void* unk58;
        void* unk60;
        void* unk68;
    };
};

// src: PC_PDB_2019 0x141ee0a00
template <>
void hkArrayBase<hkbHandIkControlsModifier::Hand>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<hkbHandIkControlsModifier::Hand>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141ee0a00

// @f4 0x141ee0a50
// hkArrayBase<hkbHandIkControlsModifier::Hand>::_reserve   hkarray.inl:76
namespace f4m_141ee0a60 {
struct HashSlot_141ee0a60
{
    uint32_t value;
};

struct HashTable_141ee0a60
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141ee0a60* slot, void* key, HashTable_141ee0a60* table, int capacity, int mode);

HashSlot_141ee0a60* hkArrayBase_reserve(HashTable_141ee0a60* table, HashSlot_141ee0a60* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x70);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141ee0a60

// @f4 0x141ee0ac0
// hkArray<hkbHandIkControlsModifier::Hand,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141ee0ad0 {
// addr: 0x1400603a0
// src: reasoned name

class Allocator_1400603a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1400603a0 hkContainerHeapAllocator_s_alloc;

struct Buffer_1400603a0 {
    void* data;
    uint32_t field08;
    int32_t count;
};


void hkArray_clearAndDeallocate(Buffer_1400603a0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        Allocator_1400603a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141ee0ad0

// @f4 0x141ee0b20
// hkArrayBase<hkbHandIkControlsModifier::Hand>::copy   hkarray.inl:99
namespace f4m_141ee0b30 {
typedef uint8_t hkUint8;
typedef int8_t hkInt8;
typedef uint32_t hkUint32;

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; }

    hkVector4f m_vec;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

class hkBool
{
public:
    char m_bool;
};

template<typename T>
class hkArrayBase
{
public:
    // Element-wise assignment of n objects.
    // src: PC_PDB_2019 0x141ee0b30
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbHandle;

struct hkbHandIkControlData
{
    enum HandleChangeMode
    {
    };

    hkVector4f m_targetPosition;
    hkQuaternionf m_targetRotation;
    hkVector4f m_targetNormal;
    hkbHandle* m_targetHandle;
    float m_transformOnFraction;
    float m_normalOnFraction;
    float m_fadeInDuration;
    float m_fadeOutDuration;
    float m_extrapolationTimeStep;
    float m_handleChangeSpeed;
    hkEnum<HandleChangeMode, hkInt8> m_handleChangeMode;
    hkBool m_fixUp;
};

class hkbHandIkControlsModifier
{
public:
    struct Hand
    {
        hkbHandIkControlData m_controlData;
        int m_handIndex;
        hkBool m_enable;
    };
};

template void hkArrayBase<hkbHandIkControlsModifier::Hand>::copy(hkbHandIkControlsModifier::Hand* dst, const hkbHandIkControlsModifier::Hand* src, int n);
}   // namespace f4m_141ee0b30
