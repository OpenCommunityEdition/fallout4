#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "BSFixedString.h"
#include <string.h>
#include <atomic>
#include <Windows.h>
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1417119a0
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::Add<BSFixedString const &>   bstarray.inl:629
namespace f4m_1417119b0 {
extern "C" void* DAT_142c4a948;
extern "C" void* DAT_142c496c8;
extern "C" void BSFixedString_ctor_2(void* dst, void* src);

struct Cls_140bd1e20 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

extern "C" uint32_t BSTArray_Add(Cls_140bd1e20* self, void* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    functor.allocator = reinterpret_cast<BSTArrayHeapAllocator*>(self);
    *reinterpret_cast<void**>(&functor) = &DAT_142c4a948;
    uint32_t index = reinterpret_cast<BSTArrayBase*>(&self->size)->AddUninitialized(functor, self->capacity, 8);
    *reinterpret_cast<void**>(&functor) = &DAT_142c496c8;
    if (index != 0xFFFFFFFFU) {
        void* slot = reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(index) * 8;
        if (slot != nullptr) {
            BSFixedString_ctor_2(slot, item);
        }
    }
    return index;
}
}   // namespace f4m_1417119b0

// @f4 0x141711b70
// BSCRC32::CRC<SubgraphHandle>   bscrc32.h:107
namespace f4m_141711b80 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141711b80

// @f4 0x141711b90
// BSCRC32::CRC<SubgraphHandle>   bscrc32.h:96
namespace f4m_141711ba0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_2(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_141711ba0

// @f4 0x1417129b0
// BSTArray<unsigned char,BSTArrayHeapAllocator>::BSTArray<unsigned char,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_1417129c0 {
// A byte array: the heap block and its capacity, followed by the element count.
struct ByteArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Constructs one of the two parts above in place.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* storage);
void BSTArrayBase_ctor(BSTArrayBase* base);

// Reserves room for `capacity` bytes.
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                   uint32_t capacity, uint32_t itemSize);

// Builds a byte array with the requested capacity.
ByteArray* BSTArray_ctor(ByteArray* object, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(&object->storage);
    BSTArrayBase_ctor(&object->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&object->storage);
    BSTArrayBase_InitialReserve(&object->base, &allocator, capacity, sizeof(uint8_t));
    return object;
}
}   // namespace f4m_1417129c0

// @f4 0x141713e20
// BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_141713e30 {
class hkReferencedObject_141713e30 {
public:
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Destroy();
    union {
        volatile long referenceState;
        struct { unsigned short count; unsigned short memSizeAndFlags; };
    };
    void AddReference() {
        if (memSizeAndFlags) {
            long expected;
            long updated;
            do {
                expected = referenceState;
                updated = expected ^ (((expected + 1) ^ expected) & 0xffff);
            } while (_InterlockedCompareExchange(&referenceState, updated, expected) != expected);
        }
    }
    void RemoveReference() {
        if (memSizeAndFlags) {
            long expected;
            long updated;
            do {
                expected = referenceState;
                updated = expected ^ (((expected - 1) ^ expected) & 0xffff);
            } while (_InterlockedCompareExchange(&referenceState, updated, expected) != expected);
            if (static_cast<unsigned short>(updated) == 0)
                Destroy();
        }
    }
};

struct Reference_141713e30 {
    hkReferencedObject_141713e30* object;
    Reference_141713e30* BSTSmartPointer_op_assign_2(hkReferencedObject_141713e30* incoming);
};

Reference_141713e30* Reference_141713e30::BSTSmartPointer_op_assign_2(hkReferencedObject_141713e30* incoming)
{
    hkReferencedObject_141713e30* old = object;
    if (incoming != old)
    {
        if (incoming)
            incoming->AddReference();
        object = incoming;
        if (old)
            old->RemoveReference();
    }
    return this;
}
}   // namespace f4m_141713e30

// @f4 0x141714fb0
// BSTArray<unsigned char,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141714fc0 {
// BSTArray<uchar, BSTArrayHeapAllocator>
struct UcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const uint8_t& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t UcharArray::Add(const uint8_t& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(uint8_t));
    if (index != (uint32_t)-1) {
        new (&static_cast<uint8_t*>(data)[index]) uint8_t(item);
    }
    return index;
}
}   // namespace f4m_141714fc0

// @f4 0x141715160
// BSTArray<unsigned char,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141715170 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 1);
}
}   // namespace f4m_141715170

// @f4 0x141715ca0
// BSTScatterTableDefaultHashPolicy<SubgraphHandle>::Hash   bstscattertable.h:1634
namespace f4m_141715cb0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_141715cb0

// @f4 0x141715d60
// BSTSingletonSDM<BSSubBehaviorGraphSingleton,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141715d70 {
extern unsigned char DAT_145b04790[];
extern void* DAT_145b03590;
void* BSSubBehaviorGraphSingleton_ctor(void*);

void BSTSingletonSDM_InitSDM_2()
{
    if (DAT_145b03590 == 0)
    {
        DAT_145b03590 = BSSubBehaviorGraphSingleton_ctor(DAT_145b04790);
    }
}
}   // namespace f4m_141715d70

// @f4 0x141715dc0
// BSTSingletonSDMBase<BSTSDMTraits<BSSubBehaviorGraphSingleton,BSTSingletonSDMOpStaticBuffer<BSSubBehaviorGraphSingleton> > >::InitSDM   bstsingleton.h:101
namespace f4m_141715dd0 {
extern unsigned char DAT_145b04790[];
extern void* DAT_145b03590;
void* BSSubBehaviorGraphSingleton_ctor(void*);

void BSTSingletonSDMBase_InitSDM_2()
{
    if (DAT_145b03590 == 0)
    {
        DAT_145b03590 = BSSubBehaviorGraphSingleton_ctor(DAT_145b04790);
    }
}
}   // namespace f4m_141715dd0

// @f4 0x141715df0
// BSTArray<unsigned char,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141715e00 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 1);
}
}   // namespace f4m_141715e00

// @f4 0x142ae11f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ae1200 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ae1200

// @f4 0x142ae1210
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ae1220 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ae1220

// @f4 0x142ae1230
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ae1240 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ae1240
