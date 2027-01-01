#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1412b82d0
// UIBlurManager::~UIBlurManager   uiblurmanager.cpp:28
namespace f4m_1412b82e0 {
uint64_t DefaultObjectsReadyEvent_UnregisterSink();
uint64_t BSTEventSource_UnregisterSink(uint64_t, uint64_t);

extern unsigned char DAT_142d8d2f8[];
extern unsigned char DAT_142d8d310[];
extern uint64_t DAT_145adc510;
extern unsigned char DAT_142d8d2e0[];
extern unsigned char DAT_142d8d2c8[];
extern uint64_t DAT_145a73648;

uint64_t UIBlurManager_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d8d2f8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d8d310);
    DefaultObjectsReadyEvent_UnregisterSink();
    const uint64_t value4 = DAT_145adc510;
    if (value4 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d8d2e0);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d8d2c8);
        DAT_145a73648 = 0;
        return reinterpret_cast<uintptr_t>(DAT_142d8d2c8);
    }
    BSTEventSource_UnregisterSink((value4 + 16), arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d8d2e0);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d8d2c8);
    DAT_145a73648 = 0;
    return reinterpret_cast<uintptr_t>(DAT_142d8d2c8);
}
}   // namespace f4m_1412b82e0

// @f4 0x1412b8350
// UIBlurManager::ProcessEvent   uiblurmanager.cpp:36
namespace f4m_1412b8360 {
char* BSTSingletonImplicit_QInstance(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t UIBlurManager_ProcessEvent(char* p0)
{
    char* r1 = BSTSingletonImplicit_QInstance(p0);
    char* v2 = *reinterpret_cast<char**>((r1 + 0x6C8));
    *reinterpret_cast<char**>((p0 + 0x18)) = v2;
    return 0;
}
}   // namespace f4m_1412b8360

// @f4 0x1412b8c00
// UIBlurManager::`scalar deleting destructor'
namespace f4m_1412b8c10 {
class UIBlurManager;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void UIBlurManager_dtor(UIBlurManager* manager);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

UIBlurManager* UIBlurManager_scalar_deleting_destructor(UIBlurManager* manager, uint32_t deleteFlags)
{
    UIBlurManager_dtor(manager);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, manager, false);
    }
    return manager;
}
}   // namespace f4m_1412b8c10
