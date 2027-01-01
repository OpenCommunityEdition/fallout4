#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de75f0
// finishLoadedObjecthkbStateMachineInternalState   hkbstatemachineinternalstatereflection.cpp:81
namespace f4m_141de7600 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142de3b58;

void finishLoadedObjecthkbStateMachineInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de3b58;
    }
}
}   // namespace f4m_141de7600

// @f4 0x141de7610
// cleanupLoadedObjecthkbStateMachineInternalState   hkbstatemachineinternalstatereflection.cpp:87
namespace f4m_141de7620 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbStateMachineInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de7620

// @f4 0x141de7620
// getVtablehkbStateMachineInternalState   hkbstatemachineinternalstatereflection.cpp:91
namespace f4m_141de7630 {
extern unsigned char DAT_142de3b58[];

void* getVtablehkbStateMachineInternalState_f()
{
    return DAT_142de3b58;
}
}   // namespace f4m_141de7630

// @f4 0x141de7630
// hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator>::hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141de7640 {
struct Obj_141de7640
{
    void* hkArray_ctor();
};

void* Obj_141de7640::hkArray_ctor()
{
    return this;
}
}   // namespace f4m_141de7640

// @f4 0x141de7640
// hkArrayBase<hkbStateMachine::DelayedTransitionInfo>::hkArrayBase<hkbStateMachine::DelayedTransitionInfo>   hkarray.h:291
namespace f4m_141de7650 {
struct Obj_141de7650
{
    void* hkArrayBase_ctor();
};

void* Obj_141de7650::hkArrayBase_ctor()
{
    return this;
}
}   // namespace f4m_141de7650

// @f4 0x141de7650
// hkbStateMachineInternalState::hkbStateMachineInternalState   hkbstatemachineinternalstate.h:33
namespace f4m_141de7660 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142de3b58[];

Object* hkbStateMachineInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142de3b58;
    return apArg1;
}
}   // namespace f4m_141de7660

// @f4 0x141de7660
// hkbStateMachineInternalState::operator new   hkbstatemachineinternalstate.h:24
namespace f4m_141de7670 {
// src: PC_PDB_2019 0x141de7670
class hkbStateMachineInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbStateMachineInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de7670

// @f4 0x142affb40
// `dynamic initializer for 'hkbStateMachineInternalStateClass''   hkbstatemachineinternalstatereflection.cpp:71
namespace f4m_142affb50 {
extern unsigned char hkbStateMachineInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbStateMachineInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbStateMachineInternalStateClass()
{
    hkClass_ctor(hkbStateMachineInternalStateClass_f, "hkbStateMachineInternalState", hkReferencedObjectClass_f, 104, 0, 0, 0, 0, hkbStateMachineInternalStateClass_Members, 12, 0, 0, 0, 0);
}
}   // namespace f4m_142affb50

// @f4 0x142affbb0
// `dynamic initializer for 'hkbStateMachineInternalStateTypeInfo''   hkbstatemachineinternalstatereflection.cpp:113
namespace f4m_142affbc0 {
extern const void* hkbStateMachineInternalStateTypeInfo_f;
extern const void* DAT_146569718;
extern void (*DAT_146569720)();
extern void (*DAT_146569728)();
extern void* DAT_146569730;
extern unsigned __int64 DAT_146569738;
extern char DAT_142e5e010[];
extern char DAT_142e5e030[];
void* getVtablehkbStateMachineInternalState_f();
void finishLoadedObjecthkbStateMachineInternalState_f();
void cleanupLoadedObjecthkbStateMachineInternalState_f();

void init_hkbStateMachineInternalStateTypeInfo()
{
	void* pResult = getVtablehkbStateMachineInternalState_f();
	hkbStateMachineInternalStateTypeInfo_f = DAT_142e5e010;
	DAT_146569718 = DAT_142e5e030;
	DAT_146569720 = finishLoadedObjecthkbStateMachineInternalState_f;
	DAT_146569728 = cleanupLoadedObjecthkbStateMachineInternalState_f;
	DAT_146569730 = pResult;
	DAT_146569738 = 0x68;
}
}   // namespace f4m_142affbc0
