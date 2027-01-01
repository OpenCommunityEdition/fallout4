#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x141c3c1f0
// NiLightColorController::CopyMembers   nilightcolorcontroller.cpp:136
namespace f4m_141c3c200 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x50];
	unsigned short u50;
};

struct Arg1
{
	char pad00[0x50];
	unsigned short u50;
};

void NiPoint3InterpController_CopyMembers();

void NiLightColorController_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiPoint3InterpController_CopyMembers();
	unsigned short v0 = apThis->u50;
	apArg1->u50 = (unsigned short)v0;
}
}   // namespace f4m_141c3c200

// @f4 0x141c3c280
// NiLightColorController::RegisterStreamables   nilightcolorcontroller.cpp:160
namespace f4m_141c3c290 {
unsigned char NiPoint3InterpController_RegisterStreamables();

bool NiLightColorController_RegisterStreamables()
{
    unsigned char result = NiPoint3InterpController_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141c3c290

// @f4 0x141c3c330
// NiLightColorController::CreateObject   nilightcolorcontroller.cpp:145
namespace f4m_141c3c340 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kLightColorController = 0x74
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiPoint3InterpController : public NiObject
{
protected:
    __declspec(nothrow) NiPoint3InterpController();

private:
    char controllerState[64];
};

template <class T, class Owner>
class NiTFlags
{
public:
    NiTFlags() : flags(0) {}

private:
    T flags;
};

class NiLightColorController : public NiPoint3InterpController
{
public:
    static NiObject* CreateObject();
    virtual ~NiLightColorController();

private:
    NiLightColorController() : m_uFlags() {}

    NiTFlags<unsigned short, NiLightColorController> m_uFlags;
};

// src: PC_PDB_2019 0x141c3c340
NiObject* NiLightColorController::CreateObject()
{
    AutoMemContext context(kLightColorController);
    return new NiLightColorController;
}
}   // namespace f4m_141c3c340

// @f4 0x141c3c3f0
// NiLightColorController::NiLightColorController   nilightcolorcontroller.cpp:26
namespace f4m_141c3c400 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned short u50;
};
extern void* DAT_142e22548[];
void NiPoint3InterpController_ctor(Object* apThis);

Object* NiLightColorController_ctor(Object* apThis)
{
	NiPoint3InterpController_ctor(apThis);
	apThis->pVtable = DAT_142e22548;
	apThis->u50 = 0;
	return apThis;
}
}   // namespace f4m_141c3c400

// @f4 0x141c3c420
// NiLightColorController::~NiLightColorController   nilightcolorcontroller.cpp:33
namespace f4m_141c3c430 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	char pad08[0x40];
	NiRefObject* p48;
};
extern void* DAT_142e22548[];
void NiTimeController_dtor(Object* apThis);

void NiLightColorController_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142e22548;
	if (NiRefObject* p48 = apThis->p48)
	{
		if (_InterlockedDecrement(&p48->m_uiRefCount) == 0)
			p48->DeleteThis();
	}
	NiTimeController_dtor(apThis);
}
}   // namespace f4m_141c3c430

// @f4 0x141c3c600
// NiLightColorController::GetCtlrID   nilightcolorcontroller.cpp:120
namespace f4m_141c3c610 {
extern unsigned char DAT_142e22750[];
extern unsigned char DAT_142e22758[];

uint64_t NiLightColorController_GetCtlrID(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x50);
    if ((value1 & 1) != 0) {
        return reinterpret_cast<uintptr_t>(DAT_142e22750);
    }
    return reinterpret_cast<uintptr_t>(DAT_142e22758);
}
}   // namespace f4m_141c3c610

// @f4 0x141c3c670
// NiLightColorController::GetTargetPoint3Value   nilightcolorcontroller.cpp:99
namespace f4m_141c3c680 {
class NiLightColorData
{
public:
    char pad00[0x120];
    float target0[3];
    float target1[3];
};

class NiLightColorController
{
public:
    virtual void GetTargetPoint3Value(NiPoint3& kValue);

private:
    char pad00[0x30];
    NiLightColorData* data;
    char pad40[0x10];
    unsigned short flags;
};

// src: PC_PDB_2019 0x141c3c680
void NiLightColorController::GetTargetPoint3Value(NiPoint3& kValue)
{
    NiLightColorData* lightData = data;
    if (lightData != 0)
    {
        if ((flags & 1) != 0)
        {
            NiPoint3 value;
            value.x = lightData->target0[0];
            value.y = lightData->target0[1];
            value.z = lightData->target0[2];
            kValue = value;
        }
        else
        {
            NiPoint3 value;
            value.x = lightData->target1[0];
            value.y = lightData->target1[1];
            value.z = lightData->target1[2];
            kValue = value;
        }
    }
}
}   // namespace f4m_141c3c680

// @f4 0x141c3c7a0
// NiPoint3InterpController::~NiPoint3InterpController
namespace f4m_141c3c7b0 {
struct RefCounted
{
	virtual ~RefCounted() {}
	virtual void DeleteThis() {}
	long refCount;

	void DecRef()
	{
		if ( _InterlockedDecrement( &refCount ) == 0 )
		{
			DeleteThis();
		}
	}
};

struct Container
{
	uint64_t unk_field_1;
	uint64_t unk_field_2;
	uint64_t unk_field_3;
	uint64_t unk_field_4;
	uint64_t unk_field_5;
	uint64_t unk_field_6;
	uint64_t unk_field_7;
	uint64_t unk_field_8;
	uint64_t unk_field_9;
	RefCounted* refCountedPtr;
};

extern "C" void NiTimeController_dtor(void* param);

void NiPoint3InterpController_dtor(Container* container)
{
	RefCounted* ptr = container->refCountedPtr;
	if ( ptr )
	{
		ptr->DecRef();
	}
	NiTimeController_dtor(container);
}
}   // namespace f4m_141c3c7b0

// @f4 0x141c3c7e0
// NiLightColorController::`scalar deleting destructor'
namespace f4m_141c3c7f0 {
extern const unsigned char DAT_142e22548[]; // NiLightColorController vftable
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* initFence);
void MemoryManager_Deallocate(unsigned char* cbuffer, void* block, bool aligned);
void NiTimeController_dtor(void* self); // NiTimeController::~NiTimeController // src: PDB 1.10.155

// NiInterpolator intrusive-refcount base. // src: PDB 1.10.155
struct NiInterpolator
{
    virtual void dtr_NiRefObject(); // vtable slot 0
    virtual void DeleteThis();      // vtable slot 1
    volatile long m_uiRefCount;     // +0x08
};

// NiLightColorController, only the fields this destructor touches. // src: PDB 1.10.155
struct NiLightColorController
{
    const unsigned char* vftable;      // +0x00
    char pad[0x40];                    // +0x08..+0x47
    NiInterpolator* m_spInterpolator;  // +0x48
};

// NiLightColorController::`scalar deleting destructor' // src: PDB 1.10.155
NiLightColorController* NiLightColorController_scalar_deleting_destructor(NiLightColorController* thisObj, int flags)
{
    thisObj->vftable = DAT_142e22548;

    NiInterpolator* interpolator = thisObj->m_spInterpolator;
    if (interpolator != nullptr && _InterlockedDecrement(&interpolator->m_uiRefCount) == 0)
        interpolator->DeleteThis();

    NiTimeController_dtor(thisObj);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, thisObj, false);
    }

    return thisObj;
}
}   // namespace f4m_141c3c7f0

// @f4 0x142af1870
// `dynamic initializer for 'NiLightColorController::ms_RTTI''   nilightcolorcontroller.cpp:22
namespace f4m_142af1880 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiLightColorController_ms_RTTI;
extern TypeInfo NiPoint3InterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLightColorController type by name.  src: STRING "NiLightColorController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiLightColorController_ms_RTTI, "NiLightColorController", &NiPoint3InterpController_ms_RTTI);
}
}   // namespace f4m_142af1880
