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
