#include "f4_common.h"
#include "BSTArray.h"
#include <stdlib.h>
#include <new>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <memory>
#include <intrin.h>
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <functional>

// @f4 0x142714750
// BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>::BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScr   bstobjectarena.h:145
namespace f4m_142714760 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_142714760
