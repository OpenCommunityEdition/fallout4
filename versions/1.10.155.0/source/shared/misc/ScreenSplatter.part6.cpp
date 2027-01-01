#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <type_traits>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x1401e6480
// NiPointer<NiCamera>::operator->   nismartpointer.h:137
namespace f4m_1401e6490 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1401e6490 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_op_arrow(Owner_1401e6490* p) { return p->value; }
}   // namespace f4m_1401e6490
