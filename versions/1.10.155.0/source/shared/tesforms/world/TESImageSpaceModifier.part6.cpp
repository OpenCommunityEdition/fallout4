#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"

// @f4 0x14039be60
// NiPointer<NiColorInterpolator>::operator->   nismartpointer.h:137
namespace f4m_14039be70 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14039be70 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_op_arrow(Owner_14039be70* p) { return p->value; }
}   // namespace f4m_14039be70

// @f4 0x14039be70
// NiPointer<NiFloatInterpolator>::operator->   nismartpointer.h:137
namespace f4m_14039be80 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14039be80 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_op_arrow_2(Owner_14039be80* p) { return p->value; }
}   // namespace f4m_14039be80
