#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141c77d50
// NiPSysResetOnLoopCtlr::CreateObject   nipsysresetonloopctlr.cpp:72
namespace f4m_141c77d60 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern __declspec(thread) int32_t etMemContextS;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct TimeController
{
    const void* const* vtable;
    uint32_t refCount;
    uint32_t controllerId;
    uint16_t flags;
    float frequency;
    float phase;
    float startTime;
    float stopTime;
    float lastTime;
    float scaledTime;
    float currentTime;
    float previousTime;
    TimeController* next;
    void* target;
};

struct NiPSysResetOnLoopCtlr : TimeController
{
    float lastResetTime;
};

extern const void* DAT_142e2c208[];
TimeController* NiTimeController_ctor(TimeController* controller);

struct AllocationContextScope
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

NiPSysResetOnLoopCtlr* NiPSysResetOnLoopCtlr_CreateObject()
{
    AllocationContextScope scope;
    scope.Enter(0x3e);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    NiPSysResetOnLoopCtlr* controller = static_cast<NiPSysResetOnLoopCtlr*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysResetOnLoopCtlr), 0, false));
    if (controller)
    {
        NiTimeController_ctor(controller);
        controller->lastResetTime = -FLT_MAX;
        controller->vtable = DAT_142e2c208;
    }
    scope.Leave();
    return controller;
}
}   // namespace f4m_141c77d60

// @f4 0x141c77e00
// NiPSysResetOnLoopCtlr::NiPSysResetOnLoopCtlr   nipsysresetonloopctlr.cpp:25
namespace f4m_141c77e10 {
struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned int uiValue;
};
extern void* DAT_142e2c208[];
void NiTimeController_ctor(Object* apThis);

Object* NiPSysResetOnLoopCtlr_ctor(Object* apThis)
{
	NiTimeController_ctor(apThis);
	apThis->pVtable = DAT_142e2c208;
	apThis->uiValue = 0xff7fffff;
	return apThis;
}
}   // namespace f4m_141c77e10

// @f4 0x141c77f10
// NiPSysResetOnLoopCtlr::`scalar deleting destructor'
namespace f4m_141c77f20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiTimeController_dtor(void*, int);

void* NiPSysResetOnLoopCtlr_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiTimeController_dtor(apArg1, apArg2);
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
}   // namespace f4m_141c77f20

// @f4 0x142af3bd0
// `dynamic initializer for 'NiPSysResetOnLoopCtlr::ms_RTTI''   nipsysresetonloopctlr.cpp:20
namespace f4m_142af3be0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysResetOnLoopCtlr_ms_RTTI;
extern TypeInfo NiTimeController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysResetOnLoopCtlr type by name.  src: STRING "NiPSysResetOnLoopCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysResetOnLoopCtlr_ms_RTTI, "NiPSysResetOnLoopCtlr", &NiTimeController_ms_RTTI);
}
}   // namespace f4m_142af3be0
