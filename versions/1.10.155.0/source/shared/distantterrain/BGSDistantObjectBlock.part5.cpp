#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include <Windows.h>
#include "BSFixedString.h"
#include <utility>
#include "MemoryManager.h"
#include "TESForm.h"

// @f4 0x1407a7200
// BGSBtoDB::DBTraits::Destroy   bgsdistantobjectblock.cpp:611
namespace f4m_1407a7210 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BGSDistantObjectBlock_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BGSBtoDB_DBTraits_Destroy(void** self) {
    uint8_t* ptr = static_cast<uint8_t*>(self[0]);
    if (ptr != nullptr) {
        BGSDistantObjectBlock_dtor(ptr);
        HeapFree(ptr);
        self[0] = nullptr;
        return;
    }
    self[0] = nullptr;
}
}   // namespace f4m_1407a7210

// @f4 0x1407ab8a0
// BGSDistantObjectBlock::`scalar deleting destructor'
namespace f4m_1407ab8b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSDistantObjectBlock_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSDistantObjectBlock_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSDistantObjectBlock_dtor(apArg1, apArg2);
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
}   // namespace f4m_1407ab8b0
