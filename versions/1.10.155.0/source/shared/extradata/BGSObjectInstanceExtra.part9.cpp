#include "f4_common.h"
#include "BSTArray.h"
#include "BSExtraData.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include <atomic>
#include "NiObject.h"
#include <stdarg.h>
#include <stdio.h>
#include <wchar.h>
#include <memory>

// @f4 0x140042c10
// BSTArrayConstIterator<BSFadeNode::FlattenedGeometryData>::operator*   bstarray.inl:1602
namespace f4m_140042c10 {
// Object whose first member is a pointer, returned as-is.
struct PointerHolderB
{
    void* first;
};

void* BSTArrayConstIterator_op_times_2(PointerHolderB* self)
{
    return self->first;
}
}   // namespace f4m_140042c10

// @f4 0x140042c50
// BSTArrayConstIterator<BSFadeNode::FlattenedGeometryData>::operator++   bstarray.inl:1627
namespace f4m_140042c50 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayConstIterator_op_increment_2(Obj* self) { self->m_value += 0x20; return self; }
}   // namespace f4m_140042c50
