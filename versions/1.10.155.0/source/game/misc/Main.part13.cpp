#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <time.h>
#include <windows.h>
#include "Setting.h"
#include <stdlib.h>
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <atomic>
#include "BSScrapArray.h"
#include <cstdint>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140d3e550
// MainStatus::RegisterForStageEvents   main.cpp:1335
namespace f4m_140d3e560 {
void* BSTSingletonImplicit_QInstance(void*);
void BSTEventSource_RegisterSink(void*, void*);

void MainStatus_RegisterForStageEvents(void* object)
{
    if (object != 0) {
        BSTEventSource_RegisterSink(BSTSingletonImplicit_QInstance(object), object);
    }
}
}   // namespace f4m_140d3e560

// @f4 0x140d3e580
// MainStatus::UnregisterForStageEvents   main.cpp:1341
namespace f4m_140d3e590 {
void* BSTSingletonImplicit_QInstance(void*);
void BSTEventSource_UnregisterSink(void*, void*);

void MainStatus_UnregisterForStageEvents(void* object)
{
    if (object != 0) {
        BSTEventSource_UnregisterSink(BSTSingletonImplicit_QInstance(object), object);
    }
}
}   // namespace f4m_140d3e590

// @f4 0x140d3e5d0
// `anonymous namespace'::WaitOnUIUpdate   main.cpp:997
namespace f4m_140d3e5e0 {
extern unsigned char BSGraphics_gRenderer[];
void BSThreadStagesManager_WaitOnThreadStage(int, int);
void BSGraphics_Renderer_Lock(void*);
void BSGraphics_Renderer_Unlock(void*);

void WaitOnUIUpdate_f()
{
    BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);
    BSThreadStagesManager_WaitOnThreadStage(0, 1);
    BSGraphics_Renderer_Lock(BSGraphics_gRenderer);
}
}   // namespace f4m_140d3e5e0

// @f4 0x140d3ee50
// `anonymous namespace'::Main_InitFileCache   main.cpp:7495
namespace f4m_140d3ee60 {
extern "C" uint8_t DAT_14378e660;
extern "C" void* DAT_14378e678;
extern "C" void* DAT_14378e690;
extern "C" void Main_EnableTextureUpdate();
extern "C" void AppResourceCaching_Enable(uint8_t flag);
extern "C" void AppResourceCaching_RegisterFileList(void* ptr);

extern "C" void Main_InitFileCache_f()
{
    uint8_t flag = DAT_14378e660;
    if (flag == 0) {
        Main_EnableTextureUpdate();
        flag = DAT_14378e660;
    }
    AppResourceCaching_Enable(flag);
    AppResourceCaching_RegisterFileList(DAT_14378e678);
    AppResourceCaching_RegisterFileList(DAT_14378e690);
}
}   // namespace f4m_140d3ee60

// @f4 0x140d3fae0
// `anonymous namespace'::Main_InitCompanion   main.cpp:8241
namespace f4m_140d3faf0 {
extern uint8_t DAT_14378e510;
extern void* DAT_145a5fe10;
extern void* DAT_145aa46f0;

void PipboyCompanionService_InitSDM();
void BSCompanionAutodiscover_InitSDM();
void BSSocket_InitSDM();

void Main_InitCompanion_f()
{
    if (DAT_14378e510 != 0) {
        BSSocket_InitSDM();
        if (DAT_14378e510 != 0) {
            if (DAT_145aa46f0 == 0) {
                BSCompanionAutodiscover_InitSDM();
            }
            if (DAT_145a5fe10 == 0) {
                PipboyCompanionService_InitSDM();
                return;
            }
        }
    }
}
}   // namespace f4m_140d3faf0

// @f4 0x140d3fbb0
// `anonymous namespace'::Main_OnCompanionEnabledSettingChanged   main.cpp:8312
namespace f4m_140d3fbc0 {
extern "C" void BSCompanionAutodiscover_KillSDM();
extern "C" void BSSocket_KillSDM();
extern "C" void PipboyCompanionService_KillSDM();
extern "C" void* DAT_145aa46f0;
extern "C" void* DAT_145a5fe10;

extern "C" void Main_OnCompanionEnabledSettingChanged_f(void* self)
{
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self) + 8) != 0) {
        return;
    }
    if (DAT_145aa46f0 != nullptr) {
        BSCompanionAutodiscover_KillSDM();
    }
    if (DAT_145a5fe10 != nullptr) {
        BSSocket_KillSDM();
        PipboyCompanionService_KillSDM();
    }
}
}   // namespace f4m_140d3fbc0

// @f4 0x140d49310
// BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_140d49320 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
int BSInputEnableLayer_DecRef(void*, int);

Object* BSTSmartPointer_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value = apArg1->m0;
    if (apArg1->m0 != 0 && (BSInputEnableLayer_DecRef(apArg1->m0, apArg2)) == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value, 0);
    }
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
}   // namespace f4m_140d49320

// @f4 0x140d51800
// MovementAvoidBoxEventAdapter::ProcessEvent   main.cpp:1850
namespace f4m_140d51810 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_140d51810
{
    explicit ScopedMemoryContext_140d51810(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140d51810() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Event_140d51810
{
    uint32_t type;
};

struct Manager_140d51810;
extern Manager_140d51810* DAT_145a6bda8;
void MovementAvoidBoxManager_RemoveAllPendingOperations(Manager_140d51810* manager, uint32_t flag) throw();

// src: RTTI (class name)
class MovementAvoidBoxEventAdapter
{
public:
    virtual void Slot0();
    virtual uint32_t MovementAvoidBoxEventAdapter_ProcessEvent(const Event_140d51810* event);
};

uint32_t MovementAvoidBoxEventAdapter::MovementAvoidBoxEventAdapter_ProcessEvent(const Event_140d51810* event)
{
    ScopedMemoryContext_140d51810 scope(0x47);
    if (event->type == 3)
        MovementAvoidBoxManager_RemoveAllPendingOperations(DAT_145a6bda8, 1);
    return 0;
}
}   // namespace f4m_140d51810
