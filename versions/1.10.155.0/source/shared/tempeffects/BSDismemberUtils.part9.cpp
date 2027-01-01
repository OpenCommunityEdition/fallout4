#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include <emmintrin.h>
#include "NiRefObject.h"
#include <xmmintrin.h>
#include <new>
#include <stdint.h>
#include "BSScrapArray.h"
#include <functional>
#include <memory>
#include "BSSpinLock.h"
#include <string.h>
#include "MemoryManager.h"
#include <type_traits>
#include <float.h>
#include <utility>
#include <stdarg.h>
#include <stdio.h>
#include <vector>

// @f4 0x1402a0580
// NiPointer<BSSubIndexTriShape>::operator->   nismartpointer.h:137
namespace f4m_1402a0590 {
uint64_t NiPointer_op_arrow(const unsigned char* object)
{
    return *reinterpret_cast<const uint64_t*>(object);
}
}   // namespace f4m_1402a0590

// @f4 0x1402a0590
// BSTArrayConstIterator<NiTransform const *>::operator*   bstarray.inl:1602
namespace f4m_1402a05a0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402a05a0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayConstIterator_op_times(Owner_1402a05a0* p) { return p->value; }
}   // namespace f4m_1402a05a0

// @f4 0x1402a05a0
// BSTArrayIterator<BSDismember::ConnectedTRI>::operator*   bstarray.inl:1707
namespace f4m_1402a05b0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402a05b0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_op_times(Owner_1402a05b0* p) { return p->value; }
}   // namespace f4m_1402a05b0

// @f4 0x1402a0710
// BSTArrayConstIterator<NiTransform const *>::operator++   bstarray.inl:1627
namespace f4m_1402a0720 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayConstIterator_op_increment(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1402a0720

// @f4 0x1402a0720
// BSTArrayIterator<BSDismember::ConnectedTRI>::operator++   bstarray.inl:1729
namespace f4m_1402a0730 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_op_increment(Obj* self) { self->m_value += 0x30; return self; }
}   // namespace f4m_1402a0730
