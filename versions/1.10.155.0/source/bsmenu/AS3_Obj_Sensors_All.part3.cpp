#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>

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
