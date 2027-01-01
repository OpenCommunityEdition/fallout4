#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140577400
// BGSQuestObjective::InitItem   bgsquestobjective.cpp:86
namespace f4m_140577410 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void** items;
    uint32_t count;
    uint8_t unknown01c[0x2];
    uint8_t unknown01e;
};

void TESQuestTarget_InitItem(void* item, void* value);

void BGSQuestObjective_InitItem(Object* object, void* value)
{
    if (object->unknown01e == 0)
    {
        object->unknown008 = value;
        for (uint32_t i = 0; i < object->count; ++i)
            TESQuestTarget_InitItem(object->items[i], value);
        object->unknown01e = 1;
    }
}
}   // namespace f4m_140577410
