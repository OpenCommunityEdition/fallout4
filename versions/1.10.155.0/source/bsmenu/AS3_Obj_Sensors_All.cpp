#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>

// @f4 0x1424184e0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer,0,bool>::Func   as3_marshalling.h:2626
namespace f4m_1424184f0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1424184f0
{
    virtual ~NativeBaseA_1424184f0();
};

struct NativeBaseB_1424184f0
{
    virtual ~NativeBaseB_1424184f0();
};

struct NativeTarget_1424184f0 : NativeBaseA_1424184f0, NativeBaseB_1424184f0
{
};

extern void (NativeTarget_1424184f0::*AS3_ThunkFunc0_Method)(bool& result);

struct CallState_1424184f0
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs_1424184f0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1424184f0* target;  // 0x10
};

struct ResultValue_1424184f0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1424184f0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1424184f0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1424184f0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1424184f0* state;
    ResultSlot_1424184f0* out;
    bool result;
};

void AS3_ThunkFunc0_Func(void* self, CallState_1424184f0* state, CallArgs_1424184f0* args, ResultSlot_1424184f0* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1424184f0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1424184f0(flag);
    }
}
}   // namespace f4m_1424184f0

// @f4 0x142418550
// Scaleform::GFx::AS3::ClassTraits::fl_sensors::Accelerometer::MakeClassTraits   as3_obj_sensors_accelerometer.cpp:183
namespace f4m_142418560 {
struct SubObject {
    void* vtable;
};

struct ObjectAllocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual SubObject* Allocate(uint32_t size, uint32_t alignment);
};

struct ConstructionParams {
    uint8_t unknown_00[0x30];
    ObjectAllocator* allocator;
};

// Owning pointer to the object this function builds; returned by value.
struct ObjectHolder {
    explicit ObjectHolder(SubObject* object) : primary(object) {}

    SubObject* primary;
};

extern char AS3_fl_sensors_AccelerometerCI;
extern char DAT_142f19e90;
extern char DAT_142f19e10;
extern char DAT_142f19ef0;

void fl_events_EventDispatcher_ctor(SubObject* object, ConstructionParams* params, void* baseTable);
void fl_events_EventDispatcher_ctor_2(SubObject* object, ConstructionParams* params, void* baseTable);
void ClassTraits_Traits_SetInstanceTraits(SubObject* primary, SubObject* secondary);
void AS3_Class_ctor(SubObject* object, SubObject* primary);

// Builds the primary object and attaches two helper objects to it, all from the caller's allocator.
ObjectHolder fl_sensors_Accelerometer_MakeClassTraits(ConstructionParams* params)
{
    ObjectAllocator* allocator = params->allocator;

    SubObject* primary = allocator->Allocate(0xd0, 0);
    if (primary) {
        fl_events_EventDispatcher_ctor(primary, params, &AS3_fl_sensors_AccelerometerCI);
        primary->vtable = &DAT_142f19e90;
    }
    else
        primary = 0;
    ObjectHolder holder(primary);

    SubObject* secondary = allocator->Allocate(0xf0, 0);
    if (secondary) {
        fl_events_EventDispatcher_ctor_2(secondary, params, &AS3_fl_sensors_AccelerometerCI);
        secondary->vtable = &DAT_142f19e10;
    }
    else
        secondary = 0;
    ClassTraits_Traits_SetInstanceTraits(holder.primary, secondary);

    SubObject* detail = allocator->Allocate(0x50, 0);
    if (detail) {
        AS3_Class_ctor(detail, holder.primary);
        detail->vtable = &DAT_142f19ef0;
    }
    return holder;
}
}   // namespace f4m_142418560

// @f4 0x142418640
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer,1,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_142418650 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int DAT_146593bc0;
extern void (*AS3_ThunkFunc1_Method)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        AS3_ThunkFunc1_Method(DAT_146593bc0 + base, request.target, request.amount);
    }
}
}   // namespace f4m_142418650

// @f4 0x1424186d0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_sensors::Accelerometer,0,bool>::Func   as3_marshalling.h:2626
namespace f4m_1424186e0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1424186e0
{
    virtual ~NativeBaseA_1424186e0();
};

struct NativeBaseB_1424186e0
{
    virtual ~NativeBaseB_1424186e0();
};

struct NativeTarget_1424186e0 : NativeBaseA_1424186e0, NativeBaseB_1424186e0
{
};

extern void (NativeTarget_1424186e0::*AS3_ThunkFunc0_Method_2)(bool& result);

struct CallState_1424186e0
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs_1424186e0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1424186e0* target;  // 0x10
};

struct ResultValue_1424186e0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1424186e0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1424186e0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1424186e0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1424186e0* state;
    ResultSlot_1424186e0* out;
    bool result;
};

void AS3_ThunkFunc0_Func_2(void* self, CallState_1424186e0* state, CallArgs_1424186e0* args, ResultSlot_1424186e0* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_2)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1424186e0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1424186e0(flag);
    }
}
}   // namespace f4m_1424186e0

// @f4 0x142418740
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer>   as3_value.h:712
namespace f4m_142418750 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_142418750

// @f4 0x142418770
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer>   as3_value.h:675
namespace f4m_142418780 {
// AS3_Value_Pick_2: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_142418780 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_142418780 a_pred);

void AS3_Value_Pick_2(void* a_first, void* a_last, Less_142418780 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_142418780

// @f4 0x142418790
// Scaleform::GFx::AS3::ClassTraits::fl_sensors::Accelerometer::Accelerometer   as3_obj_sensors_accelerometer.cpp:176
namespace f4m_1424187a0 {
struct Object_1424187a0;

void fl_events_EventDispatcher_ctor(Object_1424187a0* object); // base class constructor

extern void* DAT_142f19e90[]; // the class's vtable (no RTTI name)

struct Object_1424187a0
{
    Object_1424187a0* fl_sensors_Accelerometer_ctor();

    void** vtable; // 0x00
};

// Constructor: builds the base, then installs the vtable.
Object_1424187a0* Object_1424187a0::fl_sensors_Accelerometer_ctor()
{
    fl_events_EventDispatcher_ctor(this);
    vtable = DAT_142f19e90;
    return this;
}
}   // namespace f4m_1424187a0

// @f4 0x1424187c0
// Scaleform::GFx::AS3::Classes::fl_sensors::Accelerometer::Accelerometer   as3_obj_sensors_accelerometer.cpp:142
namespace f4m_1424187d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f19ef0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_sensors_Accelerometer_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_sensors_Accelerometer_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f19ef0;
    return this;
}
}   // namespace f4m_1424187d0

// @f4 0x1424187f0
// Scaleform::GFx::AS3::InstanceTraits::fl_sensors::Accelerometer::Accelerometer   as3_obj_sensors_accelerometer.cpp:122
namespace f4m_142418800 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f19e10[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_sensors_Accelerometer_ctor_3();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_sensors_Accelerometer_ctor_3()
{
    fl_events_EventDispatcher_ctor_2(this);
    vftable = DAT_142f19e10;
    return this;
}
}   // namespace f4m_142418800

// @f4 0x142418820
// Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer::Accelerometer   as3_obj_sensors_accelerometer.cpp:44
namespace f4m_142418830 {
// The subsystem the object registers with.
struct System
{
    unsigned char m_pad000[0x10];  // 0x00
    void* m_field10;               // 0x10
};

// The owner the object hangs off; the system pointer sits far into it.
struct Owner
{
    unsigned char m_pad000[0x2d0];  // 0x000
    System* m_field2d0;             // 0x2d0
};

// The object under construction.
struct TrackedObject
{
    void* m_vtbl;                    // 0x00
    unsigned char m_pad008[0x38];    // 0x08
    Owner* m_field40;                // 0x40
    unsigned char m_pad048[0x10];    // 0x48
    unsigned int m_id;               // 0x58
};

extern "C" void* DAT_142f19d70[];
extern "C" unsigned int fl_sensors_Accelerometer_AccelerometerIdCount;

extern "C" void fl_events_EventDispatcher_ctor_3(TrackedObject* self, void* arg);
extern "C" void AS3_MovieRoot_AddToAccelerometers(System* system, TrackedObject* self);
extern "C" void GFx_MovieImpl_RegisterAccelerometer(void* target, unsigned int id);

// Builds the tracked object on top of its base and registers it with the
// subsystem of the owner it was given.
TrackedObject* fl_sensors_Accelerometer_ctor_4(TrackedObject* self, void* arg)
{
    fl_events_EventDispatcher_ctor_3(self, arg);
    self->m_vtbl = DAT_142f19d70;
    self->m_id = fl_sensors_Accelerometer_AccelerometerIdCount++;

    Owner* owner = self->m_field40;
    AS3_MovieRoot_AddToAccelerometers(owner->m_field2d0, self);
    GFx_MovieImpl_RegisterAccelerometer(owner->m_field2d0->m_field10, self->m_id);
    return self;
}
}   // namespace f4m_142418830

// @f4 0x142418880
// Scaleform::GFx::AS3::ClassTraits::fl_sensors::Accelerometer::~Accelerometer
namespace f4m_142418890 {
struct MovieBinding
{
    unsigned char bindingState[0x20];
    uint32_t refsAndFlags;
};

struct MovieInstance
{
    unsigned char movieState[0xc8];
    uintptr_t taggedBinding;
};

void AS3_Traits_dtor(MovieInstance* movie);
void AS3_RefCountBaseGC_ReleaseInternal(MovieBinding* binding);

void fl_sensors_Accelerometer_dtor(MovieInstance* movie)
{
    const uintptr_t tagged = movie->taggedBinding;
    if (tagged)
    {
        if (tagged & 1)
        {
            movie->taggedBinding = tagged - 1;
            return AS3_Traits_dtor(movie);
        }

        MovieBinding* binding = reinterpret_cast<MovieBinding*>(tagged);
        const uint32_t refsAndFlags = binding->refsAndFlags;
        if (refsAndFlags & 0x3fffff)
        {
            binding->refsAndFlags = refsAndFlags - 1;
            AS3_RefCountBaseGC_ReleaseInternal(binding);
        }
    }
    return AS3_Traits_dtor(movie);
}
}   // namespace f4m_142418890

// @f4 0x142418900
// Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer::~Accelerometer   as3_obj_sensors_accelerometer.cpp:77
namespace f4m_142418910 {
struct Object;
struct Type1_40;
struct Type2_2d0;

struct Object
{
	char* p0;
	char pad08[0x38];
	Type1_40* p40;
	char pad48[0x10];
	unsigned int u58;
};

struct Type1_40
{
	char pad00[0x9];
	unsigned char u9;
	char pad0a[0x2c6];
	Type2_2d0* p2d0;
};

struct Type2_2d0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

extern char DAT_142f19d70[];
void AS3_MovieRoot_RemoveFromAccelerometers(unsigned int, Object*);
void GFx_MovieImpl_UnregisterAccelerometer(unsigned __int64, unsigned int);
void fl_events_EventDispatcher_dtor(Object*);

void fl_sensors_Accelerometer_dtor_2(Object* apThis)
{
	Type1_40* v0 = apThis->p40;
	apThis->p0 = DAT_142f19d70;
	if (!v0->u9)
	{
	if (!v0->p2d0)
	{
	AS3_MovieRoot_RemoveFromAccelerometers(0, apThis);
	}
	unsigned __int64 v1 = v0->p2d0->u10;
	if (v1)
	{
	unsigned int v2 = apThis->u58;
	GFx_MovieImpl_UnregisterAccelerometer(v1, apThis->u58);
	}
	}
	fl_events_EventDispatcher_dtor(apThis);
}
}   // namespace f4m_142418910

// @f4 0x142418960
// Scaleform::GFx::AS3::ClassTraits::fl_sensors::Accelerometer::`scalar deleting destructor'
namespace f4m_142418970 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_sensors_Accelerometer_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142418970

// @f4 0x1424189d0
// Scaleform::GFx::AS3::Classes::fl_sensors::Accelerometer::`scalar deleting destructor'
namespace f4m_1424189e0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_sensors_Accelerometer_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424189e0

// @f4 0x142418a10
// Scaleform::GFx::AS3::InstanceTraits::fl_sensors::Accelerometer::`scalar deleting destructor'
namespace f4m_142418a20 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_142418a20(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142418a20

// @f4 0x142418a50
// Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer::`scalar deleting destructor'
namespace f4m_142418a60 {
struct Object;
struct Type1_40;
struct Type2_2d0;
class Type_146577eb0;

struct Object
{
	char* p0;
	char pad08[0x38];
	Type1_40* p40;
	char pad48[0x10];
	unsigned int u58;
};

struct Type1_40
{
	char pad00[0x9];
	unsigned char u9;
	char pad0a[0x2c6];
	Type2_2d0* p2d0;
};

struct Type2_2d0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern char DAT_142f19d70[];
extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;
void AS3_MovieRoot_RemoveFromAccelerometers(unsigned int, Object*);
void GFx_MovieImpl_UnregisterAccelerometer(unsigned __int64, unsigned int);
void fl_events_EventDispatcher_dtor(Object*);

Object* fl_sensors_Accelerometer_scalar_deleting_destructor_3(Object* apThis, unsigned int auiArg1)
{
	Type1_40* v0 = apThis->p40;
	apThis->p0 = DAT_142f19d70;
	if (!v0->u9)
	{
	if (!v0->p2d0)
	{
	AS3_MovieRoot_RemoveFromAccelerometers(0, apThis);
	}
	unsigned __int64 v1 = v0->p2d0->u10;
	if (v1)
	{
	GFx_MovieImpl_UnregisterAccelerometer(v1, apThis->u58);
	}
	}
	fl_events_EventDispatcher_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_142418a60

// @f4 0x142418af0
// Scaleform::GFx::AS3::InstanceTraits::fl_sensors::Accelerometer::MakeInstance   as3_obj_sensors_accelerometer.h:139
namespace f4m_142418b00 {
uint64_t AS3_Traits_Alloc(uint64_t);
uint64_t fl_events_EventDispatcher_ctor_3(uint64_t, uint64_t);
uint64_t AS3_MovieRoot_AddToAccelerometers(uint64_t, uint64_t);
uint64_t GFx_MovieImpl_RegisterAccelerometer(uint64_t, uint32_t);

extern unsigned char DAT_142f19d70[];
extern uint32_t fl_sensors_Accelerometer_AccelerometerIdCount;

uint64_t fl_sensors_Accelerometer_MakeInstance(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = AS3_Traits_Alloc(arg2);
    if (!(callResult1 == 0)) {
        fl_events_EventDispatcher_ctor_3(callResult1, arg2);
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(DAT_142f19d70);
        const uint32_t value4 = fl_sensors_Accelerometer_AccelerometerIdCount;
        *reinterpret_cast<uint32_t*>(callResult1 + 0x58) = value4;
        fl_sensors_Accelerometer_AccelerometerIdCount = (fl_sensors_Accelerometer_AccelerometerIdCount + 1);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x40);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value7 + 0x2d0);
        AS3_MovieRoot_AddToAccelerometers(value8, callResult1);
        const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value7 + 0x2d0);
        const uint32_t value11 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x58);
        const uint64_t value12 = *reinterpret_cast<const uint64_t*>(value10 + 0x10);
        GFx_MovieImpl_RegisterAccelerometer(value12, value11);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace f4m_142418b00

// @f4 0x142418b90
// Scaleform::GFx::AS3::InstanceTraits::fl_sensors::Accelerometer::MakeObject   as3_obj_sensors_accelerometer.cpp:129
namespace f4m_142418ba0 {
struct Result0;
struct Type1_40;
struct Type2_2d0;

struct Result0
{
	char* p0;
	char pad08[0x38];
	Type1_40* p40;
	char pad48[0x10];
	unsigned int u58;
};

struct Type1_40
{
	char pad00[0x2d0];
	Type2_2d0* p2d0;
};

struct Type2_2d0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

extern char DAT_142f19d70[];
extern unsigned int fl_sensors_Accelerometer_AccelerometerIdCount;
Result0* AS3_Traits_Alloc(unsigned __int64);
void fl_events_EventDispatcher_ctor_3(Result0*, unsigned __int64);
void AS3_MovieRoot_AddToAccelerometers(Type2_2d0*, Result0*);
void GFx_MovieImpl_RegisterAccelerometer(unsigned __int64, unsigned int);
void AS3_Value_Pick(unsigned __int64, Result0*);

void fl_sensors_Accelerometer_MakeObject(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = AS3_Traits_Alloc(auiArg2);
	Result0* v1;
	if (r0)
	{
	fl_events_EventDispatcher_ctor_3(r0, auiArg2);
	r0->p0 = DAT_142f19d70;
	r0->u58 = fl_sensors_Accelerometer_AccelerometerIdCount;
	++fl_sensors_Accelerometer_AccelerometerIdCount;
	Type1_40* v0 = r0->p40;
	AS3_MovieRoot_AddToAccelerometers(v0->p2d0, r0);
	GFx_MovieImpl_RegisterAccelerometer(v0->p2d0->u10, r0->u58);
	v1 = r0;
	}
	else
	{
	v1 = 0;
	}
	AS3_Value_Pick(auiArg1, v1);
}
}   // namespace f4m_142418ba0

// @f4 0x142418c20
// Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer::addEventListener   as3_obj_sensors_accelerometer.cpp:92
namespace f4m_142418c30 {
struct DisplayObject;
struct DisplayObjectList;
struct ObjectClass;
struct ObjectInitData;

struct ClassReference
{
    ObjectClass* value;
};

struct MovieClasses
{
    unsigned char stateBeforeTrackedClass[0x1e0];
    ObjectClass* trackedClass;
};

struct MovieContext
{
    unsigned char stateBeforeClasses[0x10];
    MovieClasses* classes;
    unsigned char stateBeforeTracker[0x2b8];
    DisplayObjectList* trackedObjects;
};

struct DisplayObject
{
    unsigned char stateBeforeMovie[0x40];
    MovieContext* movie;

    void fl_sensors_Accelerometer_addEventListener(void* parent, const ClassReference& objectClass, ObjectInitData* init,
                       bool initialize, uint32_t flags, bool update);
};

void fl_events_EventDispatcher_addEventListener(DisplayObject* object, void* parent, const ClassReference& objectClass,
                   ObjectInitData* init, bool initialize, uint32_t flags, bool update);
void AS3_MovieRoot_AddToAccelerometers(DisplayObjectList* list, DisplayObject* object);

void DisplayObject::fl_sensors_Accelerometer_addEventListener(void* parent, const ClassReference& objectClass,
                                 ObjectInitData* init, bool initialize, uint32_t flags, bool update)
{
    fl_events_EventDispatcher_addEventListener(this, parent, objectClass, init, initialize, flags, update);
    if (movie->classes->trackedClass == objectClass.value)
        AS3_MovieRoot_AddToAccelerometers(movie->trackedObjects, this);
}
}   // namespace f4m_142418c30

// @f4 0x142418c80
// Scaleform::GFx::AS3::Classes::fl_sensors::Accelerometer::isSupportedGet   as3_obj_sensors_accelerometer.cpp:147
namespace f4m_142418c90 {
uint64_t GFx_MovieImpl_IsAccelerometerSupported(uint64_t);

uint64_t fl_sensors_Accelerometer_isSupportedGet(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x80);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x2d0);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x10);
    const uint64_t callResult1 = GFx_MovieImpl_IsAccelerometerSupported(value4);
    *reinterpret_cast<uint8_t*>(arg2) = static_cast<uint8_t>(callResult1);
    return callResult1;
}
}   // namespace f4m_142418c90

// @f4 0x142418cb0
// Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer::mutedGet   as3_obj_sensors_accelerometer.cpp:53
namespace f4m_142418cc0 {
struct Object;
struct Type1_40;
struct Type2_2d0;
struct Arg1;

struct Object
{
	char pad00[0x40];
	Type1_40* p40;
};

struct Type1_40
{
	char pad00[0x2d0];
	Type2_2d0* p2d0;
};

struct Type2_2d0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg1
{
	unsigned char u0;
};

unsigned char GFx_MovieImpl_IsAccelerometerMuted(unsigned __int64);

void fl_sensors_Accelerometer_mutedGet(Object* apThis, Arg1* apArg1)
{
	Type1_40* v0 = apThis->p40;
	unsigned char r0 = GFx_MovieImpl_IsAccelerometerMuted(apThis->p40->p2d0->u10);
	unsigned __int64 v1 = r0;
	apArg1->u0 = (unsigned char)v1;
}
}   // namespace f4m_142418cc0

// @f4 0x142418ce0
// Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer::setRequestedUpdateInterval   as3_obj_sensors_accelerometer.cpp:60
namespace f4m_142418cf0 {
// The Scaleform value the conversion reads.  src: reasoned name (RTTI family)
struct LookupValue {
    int32_t type;      // +0x00
    uint32_t pad04;    // +0x04
    uint64_t payload;  // +0x08
    double number;     // +0x10
};

// Converts the value and reports the result.  src: traced callee
extern "C" bool* AS3_Value_Convert2Int32(LookupValue* value, bool* converted, int32_t* number);

// Releases the value's payload.  src: traced callee
extern "C" void AS3_Value_ReleaseWeakRef(LookupValue* value);
extern "C" void AS3_Value_ReleaseInternal(LookupValue* value);

// Forwards the converted number to the value sink.  src: traced callee
extern "C" void GFx_MovieImpl_SetAccelerometerInterval(void* sink, int32_t id, int32_t number);

// The object that owns the value sink.  src: reasoned name
struct ValueOwner {
    char pad00[0x40];
    void* field40;   // +0x40
    char pad48[0x10];
    int32_t field58; // +0x58
};

// Converts a double to the owner's number slot and forwards it.  src: reasoned name
void fl_sensors_Accelerometer_setRequestedUpdateInterval(ValueOwner* self, double unused, double number)
{
    LookupValue value;
    value.number = number;
    value.type = 4;
    value.payload = 0;

    bool converted;
    int32_t result;
    bool ok = *AS3_Value_Convert2Int32(&value, &converted, &result);

    if ((value.type & 0x1f) > 9) {
        // Bit 9 of the tag selects which release path the payload needs.
        uint8_t flags = (uint8_t)((uint32_t)value.type >> 9);
        if (flags & 1)
            AS3_Value_ReleaseWeakRef(&value);
        else
            AS3_Value_ReleaseInternal(&value);
    }

    if (ok) {
        void* manager = *reinterpret_cast<void**>(static_cast<char*>(self->field40) + 0x2d0);
        void* sink = *reinterpret_cast<void**>(static_cast<char*>(manager) + 0x10);
        GFx_MovieImpl_SetAccelerometerInterval(sink, self->field58, result);
    }
}
}   // namespace f4m_142418cf0

// @f4 0x142b37ce0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b37cf0 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b37cf0()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b37cf0

// @f4 0x142b37d20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_sensors::Accelerometer,0,bool>::Method''   as3_obj_sensors_accelerometer.cpp:160
namespace f4m_142b37d30 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_sensors_Accelerometer_isSupportedGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method()
{
	AS3_ThunkFunc0_Method_2 = &MemberOwner::fl_sensors_Accelerometer_isSupportedGet;
}
}   // namespace f4m_142b37d30

// @f4 0x142b37d50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer,0,bool>::Method''   as3_obj_sensors_accelerometer.cpp:34
namespace f4m_142b37d60 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_sensors_Accelerometer_mutedGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_2()
{
	AS3_ThunkFunc0_Method = &MemberOwner::fl_sensors_Accelerometer_mutedGet;
}
}   // namespace f4m_142b37d60

// @f4 0x142b37d80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer,1,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_sensors_accelerometer.cpp:35
namespace f4m_142b37d90 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_sensors_Accelerometer_setRequestedUpdateInterval();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_3()
{
	AS3_ThunkFunc1_Method = &MemberOwner::fl_sensors_Accelerometer_setRequestedUpdateInterval;
}
}   // namespace f4m_142b37d90
