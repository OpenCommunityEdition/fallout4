#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141bcf330
// NiShadeProperty::CreateClone   nishadeproperty.cpp:27
namespace f4m_141bcf340 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e19308[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiObjectNET_ctor(void* mem);
void NiProperty_CopyMembers(void* self, void* prop, void* arg);
}

struct _141bcf340_Tls {
    uint32_t prev;
    _141bcf340_Tls(uint32_t v) : prev(etMemContextS) {
        etMemContextS = v;
    }
    ~_141bcf340_Tls() {
        etMemContextS = prev;
    }
};

struct _141bcf340_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_141bcf340(void* self, void* arg) {
    _141bcf340_Tls guard(0x3b);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _141bcf340_Obj* obj = (_141bcf340_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x28, 0, false);
    if (obj) {
        NiObjectNET_ctor(obj);
        obj->vtbl = DAT_142e19308;
    } else {
        obj = 0;
    }
    NiProperty_CopyMembers(self, obj, arg);
    return obj;
}
}   // namespace f4m_141bcf340

// @f4 0x141bcf400
// NiShadeProperty::CopyMembers   nishadeproperty.cpp:31
namespace f4m_141bcf410 {
void NiProperty_CopyMembers();

void NiShadeProperty_CopyMembers(void)
{
    NiProperty_CopyMembers();
    return;
}
}   // namespace f4m_141bcf410

// @f4 0x141bcf410
// NiShadeProperty::LoadBinary   nishadeproperty.cpp:42
namespace f4m_141bcf420 {
void NiProperty_LoadBinary();

void NiShadeProperty_LoadBinary(void)
{
    NiProperty_LoadBinary();
    return;
}
}   // namespace f4m_141bcf420

// @f4 0x141bcf420
// NiShadeProperty::LinkObject   nishadeproperty.cpp:54
namespace f4m_141bcf430 {
void NiProperty_LinkObject();

void NiShadeProperty_LinkObject(void)
{
    NiProperty_LinkObject();
    return;
}
}   // namespace f4m_141bcf430

// @f4 0x141bcf430
// NiShadeProperty::RegisterStreamables   nishadeproperty.cpp:59
namespace f4m_141bcf440 {
void NiProperty_RegisterStreamables();

void NiShadeProperty_RegisterStreamables(void)
{
    NiProperty_RegisterStreamables();
    return;
}
}   // namespace f4m_141bcf440

// @f4 0x141bcf440
// NiShadeProperty::SaveBinary   nishadeproperty.cpp:64
namespace f4m_141bcf450 {
void NiProperty_SaveBinary();

void NiShadeProperty_SaveBinary(void)
{
    NiProperty_SaveBinary();
    return;
}
}   // namespace f4m_141bcf450

// @f4 0x141bcf450
// NiShadeProperty::IsEqual   nishadeproperty.cpp:69
namespace f4m_141bcf460 {
void NiProperty_IsEqual();

void NiShadeProperty_IsEqual(void)
{
    NiProperty_IsEqual();
    return;
}
}   // namespace f4m_141bcf460

// @f4 0x141bcf460
// NiShadeProperty::CreateObject   nishadeproperty.cpp:39
namespace f4m_141bcf470 {

struct ShadeProperty
{
    const void* dispatch;
    uint32_t refCount;
    const void* name;
    void* controllers;
    void* extraData;
};

extern const char DAT_142e19308;
extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void NiObjectNET_ctor(ShadeProperty* property);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

ShadeProperty* NiShadeProperty_CreateObject()
{
    AllocationContext context;
    context.Enter(0x3b);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ShadeProperty* property = static_cast<ShadeProperty*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(ShadeProperty), 0, false));
    if (property)
    {
        NiObjectNET_ctor(property);
        property->dispatch = &DAT_142e19308;
        context.Leave();
        return property;
    }
    context.Leave();
    return property;
}
}   // namespace f4m_141bcf470

// @f4 0x141bcf510
// NiShadeProperty::SetupGeometry   nishadeproperty.cpp:83
namespace f4m_141bcf520 {
class NiShadeProperty;

bool NiShadeProperty_SetupGeometry(const NiShadeProperty*)
{
    return true;
}
}   // namespace f4m_141bcf520

// @f4 0x141bcf520
// NiShadeProperty::_SDMInit   nishadeproperty.cpp:90
namespace f4m_141bcf530 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, bool a, bool b);
extern "C" void NiObjectNET_ctor(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* NiShadeProperty_ms_spDefault;
extern "C" void* DAT_142e19308;

struct RefCounted_141bcf530 {
    void** vtbl;
    volatile long refCount;
};

extern "C" void NiShadeProperty_SDMInit()
{
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    RefCounted_141bcf530* obj = static_cast<RefCounted_141bcf530*>(MemoryManager_Allocate(&DAT_1438cc980, 0x28, false, false));
    if (obj != nullptr) {
        NiObjectNET_ctor(obj);
        obj->vtbl = reinterpret_cast<void**>(&DAT_142e19308);
    } else {
        obj = nullptr;
    }
    RefCounted_141bcf530* old = static_cast<RefCounted_141bcf530*>(NiShadeProperty_ms_spDefault);
    if (old != obj) {
        if (obj != nullptr) {
            _InterlockedIncrement(&obj->refCount);
        }
        NiShadeProperty_ms_spDefault = obj;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void** vtbl = old->vtbl;
                reinterpret_cast<void(*)(void*)>(vtbl[1])(old);
            }
        }
    }
}
}   // namespace f4m_141bcf530

// @f4 0x141bcf5c0
// NiShadeProperty::_SDMShutdown   nishadeproperty.cpp:96
namespace f4m_141bcf5d0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

extern RefCounted* NiShadeProperty_ms_spDefault;

void NiShadeProperty_SDMShutdown()
{
	RefCounted* pObject = NiShadeProperty_ms_spDefault;
	if (pObject)
	{
		NiShadeProperty_ms_spDefault = 0;
		if (_InterlockedDecrement(&pObject->iRefCount) == 0)
			pObject->DeleteThis();
	}
}
}   // namespace f4m_141bcf5d0

// @f4 0x141bcf5f0
// CreateNS_NiShadeProperty::Create   nishadeproperty.cpp:39
namespace f4m_141bcf600 {
void NiShadeProperty_CreateObject();

void CreateNS_NiShadeProperty_Create(void)
{
    NiShadeProperty_CreateObject();
    return;
}
}   // namespace f4m_141bcf600

// @f4 0x141bcf610
// NiShadeProperty::NiShadeProperty   nishadeproperty.inl:22
namespace f4m_141bcf620 {
struct DispatchObject141bcf620 { const void* dispatch; };
extern const char DAT_142e19308[];
void NiObjectNET_ctor(DispatchObject141bcf620* self);

DispatchObject141bcf620* NiShadeProperty_ctor(DispatchObject141bcf620* self)
{
    NiObjectNET_ctor(self);
    self->dispatch = DAT_142e19308;
    return self;
}
}   // namespace f4m_141bcf620

// @f4 0x141bcf6b0
// NiShadeProperty::`scalar deleting destructor'
namespace f4m_141bcf6c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiShadeProperty;

void NiObjectNET_dtor(NiShadeProperty* object);  // NiShadeProperty's destructor

// src: RTTI (slot 0 of NiShadeProperty's vtable, .?AVNiShadeProperty@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiShadeProperty* object, unsigned int flags)
{
    NiObjectNET_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bcf6c0

// @f4 0x142aefd10
// `dynamic initializer for 'NiShadeProperty::ms_RTTI''   nishadeproperty.cpp:20
namespace f4m_142aefd20 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiShadeProperty_ms_RTTI;
extern TypeInfo NiProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiShadeProperty type by name.  src: STRING "NiShadeProperty"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiShadeProperty_ms_RTTI, "NiShadeProperty", &NiProperty_ms_RTTI);
}
}   // namespace f4m_142aefd20

// @f4 0x142aefd30
// `dynamic initializer for 'NiShadeProperty::ms_spDefault''   nishadeproperty.cpp:22
namespace f4m_142aefd40 {
void destroy_ms_spDefault();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_ms_spDefault()
{
    atexit_f(destroy_ms_spDefault);
}
}   // namespace f4m_142aefd40

// @f4 0x142bfe0d0
// `dynamic atexit destructor for 'NiShadeProperty::ms_spDefault''
namespace f4m_142bfe0e0 {
struct RefObject_142bfe0e0
{
    virtual ~RefObject_142bfe0e0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bfe0e0* NiShadeProperty_ms_spDefault;

void destroy_ms_spDefault()
{
    RefObject_142bfe0e0* object = NiShadeProperty_ms_spDefault;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bfe0e0
