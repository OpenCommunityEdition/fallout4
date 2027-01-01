#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <new>
#include "BSTSmallArrayHeapAllocator_8.h"
#include <string.h>
#include <stdint.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x140035400
// BSTArrayConstIterator<SubGraphData>::operator*   bstarray.inl:1602
namespace f4m_140035400 {
// Object read by this accessor: the pointer it holds sits at 0.
struct BackLink
{
    void* unk00;
};

void* BSTArrayConstIterator_op_times_2(BackLink* self)
{
    return self->unk00;
}
}   // namespace f4m_140035400

// @f4 0x140035410
// BSTArrayIterator<BGSKeyword const *>::operator*   bstarray.inl:1707
namespace f4m_140035410 {
// The object this reads from; only the pointer it returns is known.
struct SlotObject
{
    void* unk00;
};

void* BSTArrayIterator_op_times(SlotObject* self)
{
    return self->unk00;
}
}   // namespace f4m_140035410

// @f4 0x140035420
// BSTArrayIterator<SubGraphData>::operator*   bstarray.inl:1707
namespace f4m_140035420 {
// src: reasoned; reads the pointer the object starts with.
void* BSTArrayIterator_op_times_2(void* const* self)
{
    return self[0];
}
}   // namespace f4m_140035420

// @f4 0x140035430
// BSTArrayIterator<RaceSubGraphData>::operator*   bstarray.inl:1707
namespace f4m_140035430 {
// Holds one pointer as its first member.
struct FirstPointer
{
    void* unk00;   // 00
};

void* BSTArrayIterator_op_times_3(FirstPointer* self)
{
    return self->unk00;
}
}   // namespace f4m_140035430

// @f4 0x140035460
// BSTArrayConstIterator<SubGraphData>::operator++   bstarray.inl:1627
namespace f4m_140035460 {
// Advances the stride counter by a full record and returns the owning block.
unsigned long long* BSTArrayConstIterator_op_increment_2(unsigned long long* self)
{
    *self += 0x70;
    return self;
}
}   // namespace f4m_140035460

// @f4 0x140035470
// BSTArrayIterator<BGSKeyword const *>::operator++   bstarray.inl:1729
namespace f4m_140035470 {
// Steps a cursor over 8-byte entries to the next entry and hands the cursor back.
void*** BSTArrayIterator_op_increment(void*** cursor)
{
    ++*cursor;
    return cursor;
}
}   // namespace f4m_140035470

// @f4 0x140035480
// BSTArrayIterator<SubGraphData>::operator++   bstarray.inl:1729
namespace f4m_140035480 {
// Second instance of the record-stride bump for its own block type.
unsigned long long* BSTArrayIterator_op_increment_2(unsigned long long* self)
{
    *self += 0x70;
    return self;
}
}   // namespace f4m_140035480

// @f4 0x140035490
// BSTArrayIterator<RaceSubGraphData>::operator++   bstarray.inl:1729
namespace f4m_140035490 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};



Object* BSTArrayIterator_op_increment_3(Object* apThis)
{
	apThis->u0 = apThis->u0 + 0x200;
	return apThis;
}
}   // namespace f4m_140035490
