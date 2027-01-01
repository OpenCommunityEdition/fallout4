#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a89540
// cleanupLoadedObjecthknpConstraint   hknpconstraintreflection.cpp:111
namespace f4m_141a89550 {
// The reflection cleanup callback frees a loaded hknpConstraint object.
// The scalar deleting destructor is reached as a tail call with flag 0
// (deallocate only), matching the original's last-millisecond jump.

extern "C" void* hknpConstraint_scalar_deleting_destructor(void* p, unsigned int flags);

// src: PC_PDB_2019 0x141a89550
void* cleanupLoadedObjecthknpConstraint(void* p)
{
    return hknpConstraint_scalar_deleting_destructor(p, 0);
}
}   // namespace f4m_141a89550
