#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x14064afc0
// NiPointer<NiCamera>::operator*   nismartpointer.h:131
namespace f4m_14064afd0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14064afd0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_op_times(Owner_14064afd0* p) { return p->value; }
}   // namespace f4m_14064afd0
