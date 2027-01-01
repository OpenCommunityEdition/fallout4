#include "f4_common.h"
#include <new>
#include "Actor.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "BSFixedString.h"
#include <type_traits>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <intrin.h>
#include "Setting.h"
#include "BSExtraData.h"
#include <float.h>
#include "BSTArray.h"
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include <functional>
#include <memory>
#include "BSScrapArray.h"
#include <atomic>
#include <xutility>
#include "NiObject.h"
#include <stdarg.h>
#include <stddef.h>
#include <emmintrin.h>
#include <algorithm>
#include <vector>

// @f4 0x14054b790
// BSTArrayConstIterator<TESQuestTarget::REF_DATA *>::operator*   bstarray.inl:1602
namespace f4m_14054b7a0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b7a0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayConstIterator_op_times(Owner_14054b7a0* p) { return p->value; }
}   // namespace f4m_14054b7a0

// @f4 0x14054b7a0
// BSTArrayConstIterator<BSScript::Variable>::operator*   bstarray.inl:1602
namespace f4m_14054b7b0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b7b0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayConstIterator_op_times_2(Owner_14054b7b0* p) { return p->value; }
}   // namespace f4m_14054b7b0

// @f4 0x14054b7b0
// BSTArrayIterator<BGSLocation *>::operator*   bstarray.inl:1707
namespace f4m_14054b7c0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b7c0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_op_times(Owner_14054b7c0* p) { return p->value; }
}   // namespace f4m_14054b7c0

// @f4 0x14054b7c0
// BSTArrayIterator<TESQuestTarget *>::operator*   bstarray.inl:1707
namespace f4m_14054b7d0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b7d0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_op_times_2(Owner_14054b7d0* p) { return p->value; }
}   // namespace f4m_14054b7d0

// @f4 0x14054b890
// BSTArrayConstIterator<TESQuestTarget::REF_DATA *>::operator++   bstarray.inl:1627
namespace f4m_14054b8a0 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayConstIterator_op_increment(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_14054b8a0

// @f4 0x14054b8a0
// BSTArrayConstIterator<BSScript::Variable>::operator++   bstarray.inl:1627
namespace f4m_14054b8b0 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayConstIterator_op_increment_2(Obj* self) { self->m_value += 0x10; return self; }
}   // namespace f4m_14054b8b0

// @f4 0x14054b8b0
// BSTArrayIterator<BGSLocation *>::operator++   bstarray.inl:1729
namespace f4m_14054b8c0 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_op_increment(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_14054b8c0

// @f4 0x14054b8c0
// BSTArrayIterator<TESQuestTarget *>::operator++   bstarray.inl:1729
namespace f4m_14054b8d0 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_op_increment_2(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_14054b8d0

// @f4 0x14054b920
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFi   bstscattertable.h:829
namespace f4m_14054b930 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Iterator
{
    uint8_t* current;
    uint8_t* end;
};

Iterator* BSTScatterTableBase_ConstIterator_op_increment_2(Iterator* object)
{
    uint8_t* end = object->end;
    do
    {
        object->current += 0x18;
    } while (object->current < end && ((Entry*)object->current)->unknown010 == 0);
    return object;
}
}   // namespace f4m_14054b930

// @f4 0x14054b960
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:829
namespace f4m_14054b970 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Iterator
{
    uint8_t* current;
    uint8_t* end;
};

Iterator* BSTScatterTableBase_ConstIterator_op_increment_4(Iterator* object)
{
    uint8_t* end = object->end;
    do
    {
        object->current += 0x18;
    } while (object->current < end && ((Entry*)object->current)->unknown010 == 0);
    return object;
}
}   // namespace f4m_14054b970
