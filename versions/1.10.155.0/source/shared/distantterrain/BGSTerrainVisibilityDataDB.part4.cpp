#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <cstdint>

// @f4 0x1407cbc90
// BGSTerrainVisibilityDataDB::DBTraits::Destroy   bgsterrainvisibilitydatadb.cpp:92
namespace f4m_1407cbca0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSTerrainVisibilityData_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BGSTerrainVisibilityDataDB_DBTraits_Destroy(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        BGSTerrainVisibilityData_dtor(obj);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
    else
    {
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_1407cbca0
