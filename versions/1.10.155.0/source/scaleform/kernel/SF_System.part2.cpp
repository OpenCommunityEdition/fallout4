#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <string.h>

// @f4 0x142040900
// Scaleform::System::Destroy   sf_system.cpp:81
namespace f4m_142040910 {
struct Manager_142040910 {
    virtual void unk00();
    virtual void unk08();
    virtual bool unk10();
};

extern Manager_142040910* System_pSysAlloc;
extern bool Scaleform_System_HasMemoryLeaks;

void Scaleform_Thread_FinishAllThreads();
void Scaleform_Timer_shutdownTimerSystem();

void Scaleform_System_Destroy()
{
    if (System_pSysAlloc != 0) {
        Scaleform_Thread_FinishAllThreads();
        Manager_142040910* manager = System_pSysAlloc;
        bool result = manager->unk10();
        System_pSysAlloc = 0;
        Scaleform_System_HasMemoryLeaks = !result;
        Scaleform_Timer_shutdownTimerSystem();
    }
}
}   // namespace f4m_142040910

// @f4 0x142040950
// Scaleform::System::Init   sf_system.cpp:55
namespace f4m_142040960 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*);
};

extern void* System_pSysAlloc;
void Scaleform_Timer_initializeTimerSystem(void*, void*);

void Scaleform_System_Init(void* apArg1, Object* apArg2)
{
    if (System_pSysAlloc == 0)
    {
        Scaleform_Timer_initializeTimerSystem(apArg1, apArg2);
        apArg2->vf1(apArg1);
        System_pSysAlloc = apArg2;
    }
}
}   // namespace f4m_142040960
