#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <functional>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1428dc190
// NVFlex::DebrisInstanceData::DebrisInstanceData   debrisinstancedata.cpp:18
namespace f4m_1428dc1a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    void* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};


extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142c6b140[];
extern unsigned char DAT_14309eb30[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTAlignedHeapArrayAllocatorBase_ctor(void*);

void* NVFlex_DebrisInstanceData_ctor(Object* apArg1)
{
    StackObj20 tmp;
    apArg1->m8 = 0;
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->m0 = DAT_14309eb30;
    BSTAlignedHeapArrayAllocatorBase_ctor(&apArg1->m10);
    Object2* sub = (Object2*)&apArg1->m10;
    BSTArrayBase_ctor(&sub->m10);
    tmp.m0 = DAT_142c6b140;
    tmp.m8 = sub;
    BSTArrayBase_InitialReserve(&sub->m10, &tmp, 0x90 + 0x70, 0x90);
    apArg1->m28 = 0;
    return apArg1;
}
}   // namespace f4m_1428dc1a0

// @f4 0x1428dc2b0
// NVFlex::DebrisInstanceData::QEmpty   debrisinstancedata.cpp:32
namespace f4m_1428dc2c0 {
// NVFlex_DebrisInstanceData_QEmpty: whether the 32-bit value at +0x20 is zero.
// src: reasoned (name unknown)
struct Object_1428dc2c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20

    bool NVFlex_DebrisInstanceData_QEmpty();
};

bool Object_1428dc2c0::NVFlex_DebrisInstanceData_QEmpty()
{
    return value == 0;
}
}   // namespace f4m_1428dc2c0

// @f4 0x1428dc2c0
// NVFlex::DebrisInstanceData::Write   debrisinstancedata.cpp:43
namespace f4m_1428dc2d0 {
// src: reasoned (the callable inside a VS2012 std::function: call in slot 2, delete in slot 4)
class FuncImpl_1428dc2d0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Call(void* argument);      // slot 2
    virtual void Unk03();
    virtual void DeleteThis(bool deallocate); // slot 4
};

// src: reasoned (VS2012 std::function layout: small-object space, then the callable at 0x18)
struct Function_1428dc2d0
{
    uint8_t             space[0x18];
    FuncImpl_1428dc2d0* impl; // 0x18
};

// src: reasoned
struct Task_1428dc2d0
{
    int32_t NVFlex_DebrisInstanceData_Write(Function_1428dc2d0* function);

    uint8_t unk00[0x10];
    uint8_t argument[0x10]; // 0x10
    int32_t result;         // 0x20
};

// Runs the function on the argument and returns the result; the function (passed by value) is destroyed.
int32_t Task_1428dc2d0::NVFlex_DebrisInstanceData_Write(Function_1428dc2d0* function)
{
    if (!function->impl)
        std::_Xbad_function_call();
    function->impl->Call(argument);
    int32_t value = result;
    if (function->impl)
    {
        function->impl->DeleteThis(function->impl != reinterpret_cast<FuncImpl_1428dc2d0*>(function));
        function->impl = NULL;
    }
    if (function->impl)
    {
        function->impl->DeleteThis(function->impl != reinterpret_cast<FuncImpl_1428dc2d0*>(function));
        function->impl = NULL;
    }
    return value;
}
}   // namespace f4m_1428dc2d0

// @f4 0x1428dc340
// NVFlex::DebrisInstanceData::Read   debrisinstancedata.cpp:55
namespace f4m_1428dc350 {
class DispatchInterface1428dc350_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1428dc350_55 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(bool) = 0;
};
class DispatchInterface1428dc350_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(bool) = 0;
};

void NVFlex_DebrisInstanceData_Read(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value121 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
    if (!(value121 != 0)) {
        std::_Xbad_function_call();
    } else {
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value121);
        reinterpret_cast<DispatchInterface1428dc350_23*>(value121)->Invoke((arg1 + 16));
        const uint64_t value381 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
        if (!(value381 == 0)) {
            const uint64_t value471 = *reinterpret_cast<const uint64_t*>(value381);
            reinterpret_cast<DispatchInterface1428dc350_38*>(value381)->Invoke(value381 != arg2);
            *reinterpret_cast<uint64_t*>(arg2 + 0x18) = 0;
        }
        const uint64_t value671 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
        if (!(value671 == 0)) {
            const uint64_t value761 = *reinterpret_cast<const uint64_t*>(value671);
            reinterpret_cast<DispatchInterface1428dc350_55*>(value671)->Invoke(value671 != arg2);
            *reinterpret_cast<uint64_t*>(arg2 + 0x18) = 0;
        }
        return;
    }
}
}   // namespace f4m_1428dc350

// @f4 0x1428dc3b0
// NVFlex::DebrisInstanceData::DeleteThis   debrisinstancedata.cpp:66
namespace f4m_1428dc3c0 {
class DispatchInterface1428dc3c0_4e {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
uint64_t NVFlex_DebrisInstanceDataOwner_RecycleInstanceData(uint64_t, uint64_t);
class DispatchInterface1428dc3c0_3d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NVFlex_DebrisInstanceData_DeleteThis(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value61 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value61)->value);
        const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(value191 == 0)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0;
        }
        const uint64_t callResult391 = NVFlex_DebrisInstanceDataOwner_RecycleInstanceData(value61, arg1);
        const uint32_t atomicValue441 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value61)->value));
        if (!(atomicValue441 != 0)) {
            const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value61);
            return reinterpret_cast<DispatchInterface1428dc3c0_3d*>(value61)->Invoke();
        } else {
            return callResult391;
        }
    } else {
        const uint64_t value651 = *reinterpret_cast<const uint64_t*>(arg1);
        return reinterpret_cast<DispatchInterface1428dc3c0_4e*>(arg1)->Invoke(1);
    }
}
}   // namespace f4m_1428dc3c0

// @f4 0x1428dc410
// NVFlex::DebrisInstanceDataOwner::DebrisInstanceDataOwner   debrisinstancedata.cpp:89
namespace f4m_1428dc420 {
// NVFlex::DebrisInstanceDataOwner's constructor: the base part, its vtable and an empty BSTArray.
// src: RTTI (??_7DebrisInstanceDataOwner@NVFlex@@6B@)
// The base constructor (0x141bb0bc0) and the array constructors are not bound yet, so they are called by
// placeholder and the vtable is stored explicitly in the order the game's constructor does it.

void BSGeometry_ctor(void* base);                         // the base class constructor
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* base);                 // BSTArrayBase's constructor

extern const uint8_t DAT_14309eb48[];   // NVFlex::DebrisInstanceDataOwner's vtable

struct Array1428dc420
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

inline void Construct1428dc420(Array1428dc420* array)
{
    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->base);
}

namespace NVFlex
{
    struct DebrisInstanceDataOwner
    {
        DebrisInstanceDataOwner();

        const void* vtbl;
        uint8_t unk008[0x160 - 0x08];
        Array1428dc420 instances;
    };

    DebrisInstanceDataOwner::DebrisInstanceDataOwner()
    {
        BSGeometry_ctor(this);
        vtbl = DAT_14309eb48;
        Construct1428dc420(&instances);
    }
}
}   // namespace f4m_1428dc420

// @f4 0x1428dc460
// NVFlex::DebrisInstanceDataOwner::~DebrisInstanceDataOwner   debrisinstancedata.cpp:101
namespace f4m_1428dc470 {
struct Member160
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x158];
	Member160 k160;
};
extern void* DAT_14309eb48[];
void BSTArray_dtor(void* apThis);
void BSGeometry_dtor(Object* apThis);

void NVFlex_DebrisInstanceDataOwner_dtor(Object* apThis)
{
	apThis->pVtable = DAT_14309eb48;
	BSTArray_dtor(&apThis->k160);
	BSGeometry_dtor(apThis);
}
}   // namespace f4m_1428dc470

// @f4 0x1428dc4a0
// NVFlex::DebrisInstanceDataOwner::CreateInstanceData   debrisinstancedata.cpp:108
namespace f4m_1428dc4b0 {
// src: PC_PDB_2019 0x1428dc4b0

template <class T> class NiPointer {
public:
    T* object;

    NiPointer() : object(0) {}
    NiPointer(const NiPointer& other) : object(other.object) {
        if (object)
            object->IncRefCount();
    }
    NiPointer& operator=(T* other) {
        T* old = object;
        if (old != other) {
            if (other)
                other->IncRefCount();
            object = other;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return object; }
    T* operator->() const { return object; }
};

struct Transform {
    float rotation[3][4];
    float translation[3];
    float scale;
};

struct Bound {
    float center[3];
    float radius;
};

struct BSGeometry : NiRefObject { // src: RTTI
    const char* name;
    void* controller;
    void* extraData;
    void* parent;
    Transform local;
    Transform world;
    Bound worldBound;
    Transform previousWorld;
    void* collision;
    uint64_t flags;
    uint64_t userData;
    float fade;
    uint32_t updateState;
    Bound modelBound;
    void* properties[2];
    void* skin;
    void* renderData;
    uint64_t vertexDescriptor;
    uint16_t geometryType;
};

struct AlignedHeapStorage {
    void* data;
    uint32_t capacity;
};

struct InstanceBuffer : AlignedHeapStorage, BSTArrayBase {};

namespace NVFlex {
struct DebrisInstanceDataOwner;

class DebrisInstanceData : public NiRefObject { // src: RTTI
public:
    InstanceBuffer instances;
    NiPointer<DebrisInstanceDataOwner> owner;
};

struct DebrisArray : BSTArrayHeapAllocator, BSTArrayBase {
    DebrisInstanceData* Back() const {
        return static_cast<DebrisInstanceData**>(data)[size - 1];
    }
    void PopBack() {
        DebrisInstanceData* entry = Back();
        if (entry)
            entry->DecRefCount();
        --size;
    }
};

struct DebrisInstanceDataOwner : BSGeometry { // src: RTTI
    DebrisArray available;
protected:
    NiPointer<DebrisInstanceData> CreateInstanceData();
public:
};
}

static_assert(sizeof(BSGeometry) == 0x160, "geometry size");
static_assert(sizeof(NVFlex::DebrisInstanceData) == 0x30, "debris instance size");

struct MemoryManager;
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern "C" void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
extern "C" NVFlex::DebrisInstanceData* NVFlex_DebrisInstanceData_ctor(void*);

NiPointer<NVFlex::DebrisInstanceData> NVFlex::DebrisInstanceDataOwner::CreateInstanceData()
{
    NiPointer<DebrisInstanceData> instance;
    if (available.size) {
        instance = available.Back();
        available.PopBack();
    } else {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(DebrisInstanceData), 0, false);
        instance = storage ? NVFlex_DebrisInstanceData_ctor(storage) : 0;
    }

    if (instance)
        instance->owner = this;
    return instance;
}
}   // namespace f4m_1428dc4b0

// @f4 0x1428dc5d0
// NVFlex::DebrisInstanceDataOwner::RecycleInstanceData   debrisinstancedata.cpp:138
namespace f4m_1428dc5e0 {
extern unsigned char DAT_142c4a948[];
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

struct DebrisData
{
    uint8_t pad0[0x8];
    int refCount;
    uint8_t padc[0x1c];
    void* field28;
};

struct RefCounted
{
    virtual void vf0();
    virtual void vf1(DebrisData*);
    int refCount;
};

struct DebrisInstanceDataOwner
{
    uint8_t pad0[0x160];
    void* data;
    uint32_t capacity;
    uint32_t size;
    uint8_t allocator;
};

struct AllocatorFunctor
{
    void* vtbl;
    DebrisInstanceDataOwner* owner;
};

void NVFlex_DebrisInstanceDataOwner_RecycleInstanceData(DebrisInstanceDataOwner* owner, DebrisData* data)
{
    if (data != 0)
    {
        RefCounted* old = (RefCounted*)data->field28;
        if (old != 0)
        {
            data->field28 = 0;
            if (_InterlockedDecrement((long*)&old->refCount) == 0)
            {
                old->vf1(data);
            }
        }

        uint8_t* pool = (uint8_t*)owner + 0x160;
        AllocatorFunctor functor;
        functor.vtbl = DAT_142c4a948;
        functor.owner = (DebrisInstanceDataOwner*)pool;
        uint32_t index = BSTArrayBase_AddUninitialized((void*)(pool + 0x10), &functor, *(uint32_t*)(pool + 8), 8);
        if (index != 0xffffffff)
        {
            void** slot = (void**)((uint8_t*)owner->data + (uint64_t)index * 8);
            if (slot != 0)
            {
                *slot = data;
                _InterlockedIncrement((long*)&data->refCount);
            }
        }
    }
}
}   // namespace f4m_1428dc5e0

// @f4 0x1428dc660
// BSTArray<NiPointer<NVFlex::DebrisInstanceData>,BSTArrayHeapAllocator>::Add<NVFlex::DebrisInstanceData *>   bstarray.inl:629
namespace f4m_1428dc670 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1428dc670

// @f4 0x1428dc700
// BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:56
namespace f4m_1428dc710 {
struct AlignedArray;
struct ArrayStorage;

struct AlignedAllocator
{
    void* allocation;
    size_t capacity;
};

struct AllocatorBinding
{
    const void* dispatch;
    AlignedAllocator* allocator;
};

extern const char DAT_142c6b140;
void BSTAlignedHeapArrayAllocatorBase_ctor(AlignedAllocator* allocator);
void BSTArrayBase_ctor(ArrayStorage* storage);
void BSTArrayBase_InitialReserve(ArrayStorage* storage, AllocatorBinding* allocator, uint32_t capacity, uint32_t entrySize);

struct AlignedArray
{
    AlignedAllocator allocator;

    ArrayStorage* Storage()
    {
        return reinterpret_cast<ArrayStorage*>(this + 1);
    }

    AlignedArray(uint32_t capacity)
    {
        BSTAlignedHeapArrayAllocatorBase_ctor(&allocator);
        BSTArrayBase_ctor(Storage());
        AllocatorBinding binding = { &DAT_142c6b140, &allocator };
        BSTArrayBase_InitialReserve(Storage(), &binding, capacity, 0x90);
    }

    AlignedArray* BSTArray_ctor(uint32_t capacity);
};

AlignedArray* AlignedArray::BSTArray_ctor(uint32_t capacity)
{
    this->AlignedArray::AlignedArray(capacity);
    return this;
}
}   // namespace f4m_1428dc710

// @f4 0x1428dc760
// BSTArray<NiPointer<NVFlex::DebrisInstanceData>,BSTArrayHeapAllocator>::BSTArray<NiPointer<NVFlex::DebrisInstanceData>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1428dc770 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_2(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_1428dc770

// @f4 0x1428dc7d0
// BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:155
namespace f4m_1428dc7e0 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_2(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_1428dc7e0

// @f4 0x1428dc810
// BSTArray<NiPointer<NVFlex::DebrisInstanceData>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<NVFlex::DebrisInstanceData>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1428dc820 {
struct RefBase_1428dc820 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1428dc820 { RefBase_1428dc820* obj; };

struct ScrapArr_1428dc820 {
    Elem_1428dc820* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1428dc820::BSTArray_dtor() {
    Elem_1428dc820* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_1428dc820

// @f4 0x1428dc8a0
// NiPointer<NVFlex::DebrisInstanceDataOwner>::operator=   nismartpointer.h:155
namespace f4m_1428dc8b0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1428dc8b0

// @f4 0x1428dc900
// std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:515
namespace f4m_1428dc910 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_op_call(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_1428dc910

// @f4 0x1428dc920
// std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:515
namespace f4m_1428dc930 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_op_call_2(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_1428dc930

// @f4 0x1428dc940
// NiPointer<NVFlex::DebrisInstanceData>::`scalar deleting destructor'
namespace f4m_1428dc950 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct RefCounted {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder {
    RefCounted* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* NiPointer_scalar_deleting_destructor(Holder* holder, uint32_t flags)
{
    RefCounted* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, holder, 0);
    }

    return holder;
}
}   // namespace f4m_1428dc950

// @f4 0x1428dc9b0
// NVFlex::DebrisInstanceData::`scalar deleting destructor'
namespace f4m_1428dc9c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NVFlex_DebrisInstanceData_dtor(void*, int);

void* NVFlex_DebrisInstanceData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NVFlex_DebrisInstanceData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428dc9c0

// @f4 0x1428dca10
// NVFlex::DebrisInstanceDataOwner::`scalar deleting destructor'
namespace f4m_1428dca20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x158];
    unsigned char m160; // +0x160
};

extern int DAT_1438cce00;
extern unsigned char DAT_14309eb48[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSGeometry_dtor(void*);
void* BSTArray_dtor(void*, int);

void* NVFlex_DebrisInstanceDataOwner_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_14309eb48;
    BSTArray_dtor(&apArg1->m160, apArg2);
    BSGeometry_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_1428dca20

// @f4 0x1428dcaa0
// BSTArray<NiPointer<NVFlex::DebrisInstanceData>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1428dcab0 {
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
}   // namespace f4m_1428dcab0

// @f4 0x1428dcae0
// BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_1428dcaf0 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_1428dcaf0

// @f4 0x1428dcb10
// BSTArray<NiPointer<NVFlex::DebrisInstanceData>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1428dcb20 {
struct RefBase_1428dcb20 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1428dcb20 {
    RefBase_1428dcb20* obj;
};
struct Elem16_1428dcb20 {
    RefBase_1428dcb20* obj;
    uint64_t unk08;
};

struct ScrapArr_1428dcb20 {
    Elem8_1428dcb20* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_2(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1428dcb20::BSTArray_Clear_2(bool freeMem) {
    Elem8_1428dcb20* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1428dcb20

// @f4 0x1428dcba0
// BSTArray<NiPointer<NVFlex::DebrisInstanceData>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1428dcbb0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1428dcbb0

// @f4 0x1428dcc00
// NVFlex::DebrisInstanceDataOwner::GetRTTI   debrisinstancedata.h:106
namespace f4m_1428dcc10 {
extern char NVFlex_DebrisInstanceDataOwner_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* NVFlex_DebrisInstanceDataOwner_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::NVFlex_DebrisInstanceDataOwner_GetRTTI() const
{
    return &NVFlex_DebrisInstanceDataOwner_ms_RTTI;
}
}   // namespace f4m_1428dcc10

// @f4 0x1428dcc10
// BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1428dcc20 {
// src: RTTI (BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor): an array allocator for 16-byte aligned heap
// blocks, with its functor.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 00
    uint32_t capacity;  // 08
};

// A BSTArray on 16-byte aligned heap blocks, seen as its allocator and base parts.
struct AlignedHeapArrayParts {
    BSTAlignedHeapArrayAllocator<16> allocator;  // 00
    BSTArrayBase base;                           // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T, BSTAlignedHeapArrayAllocator<16>>::reserve, one instance of the template). Makes
// room for count items of 0x90 bytes through a temporary allocator functor.
void BSTArray_InitialReserve(AlignedHeapArrayParts* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor(&array->allocator), count, 0x90);
}
}   // namespace f4m_1428dcc20

// @f4 0x1428dcc70
// BSTArray<NiPointer<NVFlex::DebrisInstanceData>,BSTArrayHeapAllocator>::RemoveLast   bstarray.inl:1173
namespace f4m_1428dcc80 {
class Ref_1428dcc80 {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // slot 1
    volatile long refCount;     // 08
};
struct Stack_1428dcc80 {
    Ref_1428dcc80** items;  // 00
    char pad08[8];
    uint32_t count;         // 10
};

// Pops the top reference, releasing it.
void BSTArray_RemoveLast(Stack_1428dcc80* stack)
{
    Ref_1428dcc80* top = stack->items[stack->count - 1];
    if (top && _InterlockedDecrement(&top->refCount) == 0) {
        top->DeleteThis();
    }
    --stack->count;
}
}   // namespace f4m_1428dcc80

// @f4 0x142b502a0
// `dynamic initializer for 'NVFlex::DebrisInstanceDataOwner::ms_RTTI''   debrisinstancedata.cpp:95
namespace f4m_142b502b0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NVFlex_DebrisInstanceDataOwner_ms_RTTI;
extern TypeInfo BSGeometry_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the DebrisInstanceDataOwner type by name.  src: STRING "DebrisInstanceDataOwner"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NVFlex_DebrisInstanceDataOwner_ms_RTTI, "DebrisInstanceDataOwner", &BSGeometry_ms_RTTI);
}
}   // namespace f4m_142b502b0
