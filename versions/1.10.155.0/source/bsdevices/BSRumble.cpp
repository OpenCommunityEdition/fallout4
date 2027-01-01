#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <emmintrin.h>

// @f4 0x141b25de0
// Rumble::AutoRumblePause::AutoRumblePause   bsrumble.cpp:323
namespace f4m_141b25df0 {
extern "C" int32_t DAT_145b5bdbc;
extern "C" void XInputSetState_f(void* a, void* b);

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[8];
};

// A one-word state block passed to the initialiser.  src: reasoned name
struct State
{
    int32_t m_nValue;
};

// src: reasoned name
Self* Rumble_AutoRumblePause_ctor(Self* self)
{
    ++DAT_145b5bdbc;
    State state = {};
    XInputSetState_f(NULL, &state);
    return self;
}
}   // namespace f4m_141b25df0

// @f4 0x141b25e10
// Rumble::AutoRumblePause::~AutoRumblePause   bsrumble.cpp:330
namespace f4m_141b25e20 {
extern uint32_t DAT_145b5bdbc;

void Rumble_AutoRumblePause_dtor()
{
    if (DAT_145b5bdbc != 0) {
        DAT_145b5bdbc--;
    }
}
}   // namespace f4m_141b25e20

// @f4 0x141b25e30
// Rumble::InitSDM   bsrumble.cpp:78
namespace f4m_141b25e40 {
extern uint32_t DAT_145b5bdb8;

void Rumble_InitSDM()
{
    DAT_145b5bdb8 = 0;
}
}   // namespace f4m_141b25e40

// @f4 0x141b25e50
// Rumble::KillSDM   bsrumble.cpp:84
namespace f4m_141b25e60 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);

extern "C" BSSpinLock DAT_145b5be50;
extern "C" BSTArrayHeapAllocator DAT_145b5bdc0;
extern "C" uint32_t DAT_145b5bdd0;
extern "C" BSTArrayHeapAllocator DAT_145b5bdd8;
extern "C" uint32_t DAT_145b5bde8;
extern "C" BSTArrayHeapAllocator DAT_145b5bdf0;
extern "C" uint32_t DAT_145b5be00;
extern "C" BSTArrayHeapAllocator DAT_145b5be08;
extern "C" uint32_t DAT_145b5be18;
extern "C" BSTArrayHeapAllocator DAT_145b5be20;
extern "C" uint32_t DAT_145b5be30;
extern "C" BSTArrayHeapAllocator DAT_145b5be38;
extern "C" uint32_t DAT_145b5be48;
extern "C" volatile long DAT_145b5be54;

extern "C" void Rumble_KillSDM()
{
    BSSpinLock_Lock(&DAT_145b5be50, 0);

    if (DAT_145b5bdc0.data != nullptr) {
        DAT_145b5bdc0.Deallocate();
        DAT_145b5bdd0 = 0;
    }
    if (DAT_145b5bdd8.data != nullptr) {
        DAT_145b5bdd8.Deallocate();
        DAT_145b5bde8 = 0;
    }
    if (DAT_145b5bdf0.data != nullptr) {
        DAT_145b5bdf0.Deallocate();
        DAT_145b5be00 = 0;
    }
    if (DAT_145b5be08.data != nullptr) {
        DAT_145b5be08.Deallocate();
        DAT_145b5be18 = 0;
    }
    if (DAT_145b5be20.data != nullptr) {
        DAT_145b5be20.Deallocate();
        DAT_145b5be30 = 0;
    }
    if (DAT_145b5be38.data != nullptr) {
        DAT_145b5be38.Deallocate();
        DAT_145b5be48 = 0;
    }

    long expected = DAT_145b5be54;
    if (expected - 1 == 0) {
        DAT_145b5be50.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145b5be54, 0, expected);
    } else {
        _InterlockedDecrement(&DAT_145b5be54);
    }
}
}   // namespace f4m_141b25e60

// @f4 0x141b25f40
// Rumble::AddContinuousRumble   bsrumble.cpp:100
namespace f4m_141b25f50 {
struct Entry_1b25f50 {
    float val;
    uint32_t id;
};

struct Arr_1b25f50 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern BSSpinLock DAT_145b5be50;
extern uint32_t DAT_145b5bdb8;
extern Arr_1b25f50 DAT_145b5be08;
extern Arr_1b25f50 DAT_145b5bdf0;

uint32_t __fastcall target_141b25f50(uint32_t kind, float val) {
    DAT_145b5be50.Lock();
    uint32_t id = DAT_145b5bdb8;
    Entry_1b25f50 entry = { val, id };
    Entry_1b25f50* slot = 0;
    if (kind == 1) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_145b5be08.alloc);
        uint32_t idx = DAT_145b5be08.base.AddUninitialized(functor, DAT_145b5be08.alloc.capacity, sizeof(Entry_1b25f50));
        if (idx != static_cast<uint32_t>(-1)) {
            slot = static_cast<Entry_1b25f50*>(DAT_145b5be08.alloc.data) + idx;
        }
    } else {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_145b5bdf0.alloc);
        uint32_t idx = DAT_145b5bdf0.base.AddUninitialized(functor, DAT_145b5bdf0.alloc.capacity, sizeof(Entry_1b25f50));
        if (idx != static_cast<uint32_t>(-1)) {
            slot = static_cast<Entry_1b25f50*>(DAT_145b5bdf0.alloc.data) + idx;
        }
    }
    if (slot) {
        *slot = entry;
    }
    ++DAT_145b5bdb8;
    DAT_145b5be50.Unlock();
    return id;
}
}   // namespace f4m_141b25f50

// @f4 0x141b26480
// Rumble::SetRumble   bsrumble.cpp:184
namespace f4m_141b26490 {
extern unsigned char DAT_1438462e8;
void Rumble_SetRumble(unsigned char value)
{
    DAT_1438462e8 = value;
}
}   // namespace f4m_141b26490

// @f4 0x141b268b0
// Rumble::PauseRumble   bsrumble_xinput.cpp:53
namespace f4m_141b268c0 {
// The vibration record XInput takes: two 16-bit motor speeds.
// src: reasoned name (XINPUT_VIBRATION layout at the call site)
struct XInputVibration {
    unsigned short left;   // 0x00
    unsigned short right;  // 0x02
};

extern "C" unsigned long XInputSetState_f(unsigned long userIndex, XInputVibration* vibration);

// Stops the first controller's vibration by sending it an empty record.
// src: reasoned name (XInputSetState wrapper; see the other callers of the
// import thunk, which fill the same two 16-bit fields)
void XInput_StopVibration()
{
    XInputVibration vibration = {};
    XInputSetState_f(0, &vibration);
}
}   // namespace f4m_141b268c0

// @f4 0x141b268e0
// `anonymous namespace'::PlatformRumble   bsrumble_xinput.cpp:31
namespace f4m_141b268f0 {
// The object reached through the lookup.
struct Object
{
    void** vtable;            // 0x00
};

extern "C" uint32_t DAT_1438462e0;
extern "C" uint32_t DAT_1438462e4;
extern "C" void* DAT_145a5f668;
extern "C" Object* BSInputDeviceManager_QGamepad(void* global);

// Scales the two inputs and forwards them to the looked-up object.
extern "C" void PlatformRumble_f(float x, float y)
{
    uint16_t a = (uint16_t)((float)DAT_1438462e0 * x);
    uint16_t b = (uint16_t)((float)DAT_1438462e4 * y);

    Object* object = BSInputDeviceManager_QGamepad(DAT_145a5f668);
    if (object != 0)
        ((void (*)(Object*, float, float))object->vtable[6])(object, (float)a, (float)b);
}
}   // namespace f4m_141b268f0

// @f4 0x141b26c40
// <lambda_586e44e5ab173532872be0059004f2b5>::operator()   bsrumble.cpp:264
namespace f4m_141b26c50 {
struct Pair_141b26c50
{
    float value;    // 0x00
    float time;     // 0x04
};

struct PairArray_141b26c50
{
    Pair_141b26c50* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10

    Pair_141b26c50* begin() { return base.size == 0 ? 0 : data; }
    Pair_141b26c50* end() { return base.size == 0 ? 0 : data + base.size; }

    Pair_141b26c50* Erase(Pair_141b26c50* it)
    {
        uint32_t size = base.size;
        uint32_t index = (uint32_t)(it - data);
        uint32_t count = 1;
        uint32_t remaining = size - index - 1;
        if (remaining < count)
            count = remaining;
        base.MoveItems(data, index, size - count, count, sizeof(Pair_141b26c50));
        --base.size;
        if (base.size == 0)
            return 0;
        return data + index;
    }
};

// Tracks the maximum value and ages every entry, dropping the ones that run out.
void lambda_586e44e5_op_call(const float* decay, float* maxValue, PairArray_141b26c50* array)
{
    Pair_141b26c50* it = array->base.size == 0 ? 0 : array->data;
    while (it != (array->base.size == 0 ? 0 : array->data + array->base.size))
    {
        float v = it->value;
        *maxValue = *maxValue > v ? *maxValue : v;
        if (it->time > *decay)
        {
            it->time -= *decay;
            ++it;
        }
        else
        {
            it = array->Erase(it);
        }
    }
}
}   // namespace f4m_141b26c50

// @f4 0x141b26df0
// BSTArray<`anonymous namespace'::Continuous,BSTArrayHeapAllocator>::BSTArray<`anonymous namespace'::Continuous,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141b26e00 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b26e00

// @f4 0x141b26e10
// BSTArray<`anonymous namespace'::Discrete,BSTArrayHeapAllocator>::BSTArray<`anonymous namespace'::Discrete,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141b26e20 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b26e20

// @f4 0x141b26e30
// BSTArray<`anonymous namespace'::Pattern,BSTArrayHeapAllocator>::BSTArray<`anonymous namespace'::Pattern,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141b26e40 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b26e40

// @f4 0x141b26f30
// BSTArray<`anonymous namespace'::Continuous,BSTArrayHeapAllocator>::~BSTArray<`anonymous namespace'::Continuous,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141b26f40 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141b26f40

// @f4 0x141b26f70
// BSTArray<`anonymous namespace'::Discrete,BSTArrayHeapAllocator>::~BSTArray<`anonymous namespace'::Discrete,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141b26f80 {
struct Anonymous_namespace_Discrete;  // `anonymous_namespace'::Discrete
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::Discrete, BSTArrayHeapAllocator>
struct Anonymous_namespace_DiscreteArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_DiscreteArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141b26f80

// @f4 0x141b26fb0
// BSTArray<`anonymous namespace'::Pattern,BSTArrayHeapAllocator>::~BSTArray<`anonymous namespace'::Pattern,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141b26fc0 {
struct Anonymous_namespace_Pattern;  // `anonymous_namespace'::Pattern
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::Pattern, BSTArrayHeapAllocator>
struct Anonymous_namespace_PatternArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_PatternArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141b26fc0

// @f4 0x141b27110
// BSTArray<`anonymous namespace'::Continuous,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141b27120 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_141b27120

// @f4 0x141b27170
// BSTArray<`anonymous namespace'::Discrete,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141b27180 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_2(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add_2(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_141b27180

// @f4 0x141b271d0
// BSTArray<`anonymous namespace'::Pattern,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141b271e0 {
// `anonymous_namespace'::Pattern
struct Anonymous_namespace_Pattern {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint32_t value4;
};

// BSTArray<`anonymous_namespace'::Pattern, BSTArrayHeapAllocator>
struct Anonymous_namespace_PatternArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const Anonymous_namespace_Pattern& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t Anonymous_namespace_PatternArray::Add(const Anonymous_namespace_Pattern& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_Pattern));
    if (index != (uint32_t)-1) {
        new (&static_cast<Anonymous_namespace_Pattern*>(data)[index]) Anonymous_namespace_Pattern(item);
    }
    return index;
}
}   // namespace f4m_141b271e0

// @f4 0x141b27250
// BSTArray<`anonymous namespace'::Continuous,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141b27260 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_141b27260

// @f4 0x141b27290
// BSTArray<`anonymous namespace'::Discrete,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141b272a0 {
struct Anonymous_namespace_Discrete;  // `anonymous_namespace'::Discrete

// BSTArray<`anonymous_namespace'::Discrete, BSTArrayHeapAllocator>
struct Anonymous_namespace_DiscreteArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_DiscreteArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(`anonymous_namespace'::Discrete) */);
}
}   // namespace f4m_141b272a0

// @f4 0x141b272d0
// BSTArray<`anonymous namespace'::Pattern,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141b272e0 {
struct Anonymous_namespace_Pattern;  // `anonymous_namespace'::Pattern

// BSTArray<`anonymous_namespace'::Pattern, BSTArrayHeapAllocator>
struct Anonymous_namespace_PatternArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_PatternArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 20  /* sizeof(`anonymous_namespace'::Pattern) */);
}
}   // namespace f4m_141b272e0

// @f4 0x141b27310
// BSTArray<`anonymous namespace'::Continuous,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141b27320 {
struct Anonymous_namespace_Continuous;  // `anonymous_namespace'::Continuous

// BSTArray<`anonymous_namespace'::Continuous, BSTArrayHeapAllocator>
struct Anonymous_namespace_ContinuousArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_ContinuousArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b27320

// @f4 0x141b27340
// BSTArray<`anonymous namespace'::Discrete,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141b27350 {
struct Anonymous_namespace_Discrete;  // `anonymous_namespace'::Discrete

// BSTArray<`anonymous_namespace'::Discrete, BSTArrayHeapAllocator>
struct Anonymous_namespace_DiscreteArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_DiscreteArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b27350

// @f4 0x141b27370
// BSTArray<`anonymous namespace'::Pattern,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141b27380 {
struct Anonymous_namespace_Pattern;  // `anonymous_namespace'::Pattern

// BSTArray<`anonymous_namespace'::Pattern, BSTArrayHeapAllocator>
struct Anonymous_namespace_PatternArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_PatternArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b27380

// @f4 0x141b273a0
// BSTArray<`anonymous namespace'::Continuous,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141b273b0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_141b273b0

// @f4 0x141b273b0
// BSTArray<`anonymous namespace'::Discrete,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141b273c0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_141b273c0

// @f4 0x141b273c0
// BSTArray<`anonymous namespace'::Pattern,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141b273d0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_141b273d0

// @f4 0x141b273d0
// BSTArray<`anonymous namespace'::Discrete,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_141b273e0 {
int64_t BSTArray_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_141b273e0

// @f4 0x141b273e0
// BSTArray<`anonymous namespace'::Pattern,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_141b273f0 {
struct FUN_141b273f0_Element
{
    uint8_t data[20];
};

// Reasoned: the number of 20-byte elements between two iterators.
ptrdiff_t BSTArray_GetIndex_2(FUN_141b273f0_Element* const* first, FUN_141b273f0_Element* const* last)
{
    return *last - *first;
}
}   // namespace f4m_141b273f0

// @f4 0x141b27410
// BSTArray<`anonymous namespace'::Discrete,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141b27420 {
struct Anonymous_namespace_Discrete;  // `anonymous_namespace'::Discrete

// BSTArray<`anonymous_namespace'::Discrete, BSTArrayHeapAllocator>
struct Anonymous_namespace_DiscreteArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_DiscreteArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(`anonymous_namespace'::Discrete) */);
}
}   // namespace f4m_141b27420

// @f4 0x141b27440
// BSTArray<`anonymous namespace'::Pattern,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141b27450 {
struct Anonymous_namespace_Pattern;  // `anonymous_namespace'::Pattern

// BSTArray<`anonymous_namespace'::Pattern, BSTArrayHeapAllocator>
struct Anonymous_namespace_PatternArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_PatternArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 20  /* sizeof(`anonymous_namespace'::Pattern) */);
}
}   // namespace f4m_141b27450

// @f4 0x141b27470
// BSTArray<`anonymous namespace'::Discrete,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_141b27480 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveFast(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveFast(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_141b27480

// @f4 0x141b27500
// BSTArray<`anonymous namespace'::Discrete,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141b27510 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141b27510

// @f4 0x141b27560
// BSTArray<`anonymous namespace'::Pattern,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_141b27570 {
struct Item_141b27570 {
    uint8_t unk00[0x14];
};

struct Arr_141b27570 {
    Item_141b27570* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

Item_141b27570** BSTArray_RemoveFast_3(Arr_141b27570* arr, Item_141b27570** out, Item_141b27570** pos) {
    uint32_t size = arr->base.size;
    intptr_t idx = *pos - arr->data;
    uint32_t moveCount = 1;
    if (size - (uint32_t)idx - 1 < moveCount) {
        moveCount = size - (uint32_t)idx - 1;
    }
    arr->base.MoveItems(arr->data, (uint32_t)idx, size - moveCount, moveCount, sizeof(Item_141b27570));
    arr->base.size--;
    if (arr->base.size == 0) {
        *out = 0;
    } else {
        *out = &arr->data[(uint32_t)idx];
    }
    return out;
}
}   // namespace f4m_141b27570

// @f4 0x141b27610
// BSTArray<`anonymous namespace'::Pattern,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141b27620 {
void BSTArray_RemoveFast_4(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 20);
    array->elements.size -= count;
}
}   // namespace f4m_141b27620

// @f4 0x142aed050
// `anonymous namespace'::`dynamic initializer for 'BigMotorContinuousA''   bsrumble.cpp:65
namespace f4m_142aed060 {
extern unsigned char DAT_145b5bdf0[];
extern unsigned char DAT_145b5be00[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_BigMotorContinuousA();

void init_BigMotorContinuousA()
{
    BSTArrayHeapAllocator_ctor(DAT_145b5bdf0);
    BSTArrayBase_ctor(DAT_145b5be00);
    atexit_f(destroy_BigMotorContinuousA);
}
}   // namespace f4m_142aed060

// @f4 0x142aed080
// `anonymous namespace'::`dynamic initializer for 'BigMotorDiscreteA''   bsrumble.cpp:63
namespace f4m_142aed090 {
extern unsigned char DAT_145b5bdc0[];
extern unsigned char DAT_145b5bdd0[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_BigMotorDiscreteA();

void init_BigMotorDiscreteA()
{
    BSTArrayHeapAllocator_ctor(DAT_145b5bdc0);
    BSTArrayBase_ctor(DAT_145b5bdd0);
    atexit_f(destroy_BigMotorDiscreteA);
}
}   // namespace f4m_142aed090

// @f4 0x142aed0b0
// `anonymous namespace'::`dynamic initializer for 'BigMotorPatternA''   bsrumble.cpp:67
namespace f4m_142aed0c0 {
extern unsigned char DAT_145b5be20[];
extern unsigned char DAT_145b5be30[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_BigMotorPatternA();

void init_BigMotorPatternA()
{
    BSTArrayHeapAllocator_ctor(DAT_145b5be20);
    BSTArrayBase_ctor(DAT_145b5be30);
    atexit_f(destroy_BigMotorPatternA);
}
}   // namespace f4m_142aed0c0

// @f4 0x142aed0e0
// `anonymous namespace'::`dynamic initializer for 'RumbleLock''   bsrumble.cpp:70
namespace f4m_142aed0f0 {
extern uint32_t DAT_145b5be54;

void init_RumbleLock()
{
    DAT_145b5be54 = 0;
}
}   // namespace f4m_142aed0f0

// @f4 0x142aed0f0
// `anonymous namespace'::`dynamic initializer for 'SmallMotorContinuousA''   bsrumble.cpp:66
namespace f4m_142aed100 {
// anonymous namespace dynamic initializer for 'SmallMotorContinuousA'  // src: PDB 1.10.155

extern unsigned char DAT_145b5be08[];
extern unsigned char DAT_145b5be18[];

void BSTArrayBase_ctor(__int64);    // BSTArrayBase::BSTArrayBase
void BSTArrayHeapAllocator_ctor(__int64);    // BSTArrayHeapAllocator::BSTArrayHeapAllocator
__int64 atexit_f(__int64); // register an atexit callback
void destroy_SmallMotorContinuousA();           // dynamic atexit destructor for 'SmallMotorContinuousA'  // src: PDB 1.10.155

__int64 init_SmallMotorContinuousA()
{
    BSTArrayHeapAllocator_ctor((__int64)DAT_145b5be08);
    BSTArrayBase_ctor((__int64)DAT_145b5be18);
    return atexit_f((__int64)destroy_SmallMotorContinuousA);
}
}   // namespace f4m_142aed100

// @f4 0x142aed120
// `anonymous namespace'::`dynamic initializer for 'SmallMotorDiscreteA''   bsrumble.cpp:64
namespace f4m_142aed130 {
extern unsigned char DAT_145b5bdd8[];
extern unsigned char DAT_145b5bde8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_SmallMotorDiscreteA();

void init_SmallMotorDiscreteA()
{
    BSTArrayHeapAllocator_ctor(DAT_145b5bdd8);
    BSTArrayBase_ctor(DAT_145b5bde8);
    atexit_f(destroy_SmallMotorDiscreteA);
}
}   // namespace f4m_142aed130

// @f4 0x142aed150
// `anonymous namespace'::`dynamic initializer for 'SmallMotorPatternA''   bsrumble.cpp:68
namespace f4m_142aed160 {
extern unsigned char DAT_145b5be38[];
extern unsigned char DAT_145b5be48[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_SmallMotorPatternA();

void init_SmallMotorPatternA()
{
    BSTArrayHeapAllocator_ctor(DAT_145b5be38);
    BSTArrayBase_ctor(DAT_145b5be48);
    atexit_f(destroy_SmallMotorPatternA);
}
}   // namespace f4m_142aed160

// @f4 0x142bfd410
// `anonymous namespace'::`dynamic atexit destructor for 'BigMotorContinuousA''
namespace f4m_142bfd420 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145b5bdf0;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void destroy_BigMotorContinuousA()
{
    if (DAT_145b5bdf0.heap.data) {
        BSTArray_DestructItems(&DAT_145b5bdf0, 0, DAT_145b5bdf0.base.size);
        DAT_145b5bdf0.heap.Deallocate();
        DAT_145b5bdf0.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145b5bdf0.base);
    BSTArrayHeapAllocator_dtor(&DAT_145b5bdf0.heap);
}
}   // namespace f4m_142bfd420

// @f4 0x142bfd470
// `anonymous namespace'::`dynamic atexit destructor for 'BigMotorDiscreteA''
namespace f4m_142bfd480 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145b5bdc0;
void BSTArray_DestructItems_2(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void destroy_BigMotorDiscreteA()
{
    if (DAT_145b5bdc0.heap.data) {
        BSTArray_DestructItems_2(&DAT_145b5bdc0, 0, DAT_145b5bdc0.base.size);
        DAT_145b5bdc0.heap.Deallocate();
        DAT_145b5bdc0.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145b5bdc0.base);
    BSTArrayHeapAllocator_dtor(&DAT_145b5bdc0.heap);
}
}   // namespace f4m_142bfd480

// @f4 0x142bfd4d0
// `anonymous namespace'::`dynamic atexit destructor for 'BigMotorPatternA''
namespace f4m_142bfd4e0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145b5be20;
void BSTArray_DestructItems_3(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void destroy_BigMotorPatternA()
{
    if (DAT_145b5be20.heap.data) {
        BSTArray_DestructItems_3(&DAT_145b5be20, 0, DAT_145b5be20.base.size);
        DAT_145b5be20.heap.Deallocate();
        DAT_145b5be20.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145b5be20.base);
    BSTArrayHeapAllocator_dtor(&DAT_145b5be20.heap);
}
}   // namespace f4m_142bfd4e0

// @f4 0x142bfd530
// `anonymous namespace'::`dynamic atexit destructor for 'SmallMotorContinuousA''
namespace f4m_142bfd540 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145b5be08;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void destroy_SmallMotorContinuousA()
{
    if (DAT_145b5be08.heap.data) {
        BSTArray_DestructItems(&DAT_145b5be08, 0, DAT_145b5be08.base.size);
        DAT_145b5be08.heap.Deallocate();
        DAT_145b5be08.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145b5be08.base);
    BSTArrayHeapAllocator_dtor(&DAT_145b5be08.heap);
}
}   // namespace f4m_142bfd540

// @f4 0x142bfd590
// `anonymous namespace'::`dynamic atexit destructor for 'SmallMotorDiscreteA''
namespace f4m_142bfd5a0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145b5bdd8;
void BSTArray_DestructItems_2(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void destroy_SmallMotorDiscreteA()
{
    if (DAT_145b5bdd8.heap.data) {
        BSTArray_DestructItems_2(&DAT_145b5bdd8, 0, DAT_145b5bdd8.base.size);
        DAT_145b5bdd8.heap.Deallocate();
        DAT_145b5bdd8.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145b5bdd8.base);
    BSTArrayHeapAllocator_dtor(&DAT_145b5bdd8.heap);
}
}   // namespace f4m_142bfd5a0

// @f4 0x142bfd5f0
// `anonymous namespace'::`dynamic atexit destructor for 'SmallMotorPatternA''
namespace f4m_142bfd600 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145b5be38;
void BSTArray_DestructItems_3(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void destroy_SmallMotorPatternA()
{
    if (DAT_145b5be38.heap.data) {
        BSTArray_DestructItems_3(&DAT_145b5be38, 0, DAT_145b5be38.base.size);
        DAT_145b5be38.heap.Deallocate();
        DAT_145b5be38.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145b5be38.base);
    BSTArrayHeapAllocator_dtor(&DAT_145b5be38.heap);
}
}   // namespace f4m_142bfd600

// @f4 0x142bfd650
// `anonymous namespace'::`dynamic atexit destructor for 'fBigVibrationFactor''
namespace f4m_142bfd660 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143846308;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBigVibrationFactor:Controls" (the key of the setting at DAT_143846308)
void DestroyINISetting_fBigVibrationFactor_Controls()
{
	DAT_143846308 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143846308));
	Setting_dtor(&DAT_143846308);
}
}   // namespace f4m_142bfd660

// @f4 0x142bfd690
// `anonymous namespace'::`dynamic atexit destructor for 'fSmallVibrationFactor''
namespace f4m_142bfd6a0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438462f0;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSmallVibrationFactor:Controls" (the key of the setting at DAT_1438462f0)
void DestroyINISetting_fSmallVibrationFactor_Controls()
{
	DAT_1438462f0 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438462f0));
	Setting_dtor(&DAT_1438462f0);
}
}   // namespace f4m_142bfd6a0
