#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141c77d00
// NiPSysResetOnLoopCtlr::LoadBinary   nipsysresetonloopctlr.cpp:75
namespace f4m_141c77d10 {
void NiTimeController_LoadBinary();

void NiPSysResetOnLoopCtlr_LoadBinary(void)
{
    NiTimeController_LoadBinary();
    return;
}
}   // namespace f4m_141c77d10

// @f4 0x141c77d10
// NiPSysResetOnLoopCtlr::LinkObject   nipsysresetonloopctlr.cpp:80
namespace f4m_141c77d20 {
void NiTimeController_LinkObject();

void NiPSysResetOnLoopCtlr_LinkObject(void)
{
    NiTimeController_LinkObject();
    return;
}
}   // namespace f4m_141c77d20

// @f4 0x141c77d20
// NiPSysResetOnLoopCtlr::RegisterStreamables   nipsysresetonloopctlr.cpp:85
namespace f4m_141c77d30 {
void NiTimeController_RegisterStreamables();

void NiPSysResetOnLoopCtlr_RegisterStreamables(void)
{
    NiTimeController_RegisterStreamables();
    return;
}
}   // namespace f4m_141c77d30

// @f4 0x141c77d30
// NiPSysResetOnLoopCtlr::SaveBinary   nipsysresetonloopctlr.cpp:90
namespace f4m_141c77d40 {
void NiTimeController_SaveBinary();

void NiPSysResetOnLoopCtlr_SaveBinary(void)
{
    NiTimeController_SaveBinary();
    return;
}
}   // namespace f4m_141c77d40

// @f4 0x141c77d40
// NiPSysResetOnLoopCtlr::IsEqual   nipsysresetonloopctlr.cpp:95
namespace f4m_141c77d50 {
void NiTimeController_IsEqual();

void NiPSysResetOnLoopCtlr_IsEqual(void)
{
    NiTimeController_IsEqual();
    return;
}
}   // namespace f4m_141c77d50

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

// @f4 0x141c77ea0
// NiPSysResetOnLoopCtlr::TargetIsRequiredType   nipsysresetonloopctlr.cpp:52
namespace f4m_141c77eb0 {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiParticleSystem_ms_RTTI;

bool NiPSysResetOnLoopCtlr_TargetIsRequiredType(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &NiParticleSystem_ms_RTTI)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace f4m_141c77eb0

// @f4 0x141c77ef0
// CreateNS_NiPSysResetOnLoopCtlr::Create   nipsysresetonloopctlr.cpp:72
namespace f4m_141c77f00 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysResetOnLoopCtlr_CreateObject();

void CreateNS_NiPSysResetOnLoopCtlr_Create(void)
{
    NiPSysResetOnLoopCtlr_CreateObject();
    return;
}
}   // namespace f4m_141c77f00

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

// @f4 0x141c77f70
// NiPSysResetOnLoopCtlr::GetRTTI   nipsysresetonloopctlr.h:26
namespace f4m_141c77f80 {
struct NiRTTI;
extern const NiRTTI NiPSysResetOnLoopCtlr_ms_RTTI;

class NiPSysResetOnLoopCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysResetOnLoopCtlr::GetRTTI() const
{
    return &NiPSysResetOnLoopCtlr_ms_RTTI;
}
}   // namespace f4m_141c77f80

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
