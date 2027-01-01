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
