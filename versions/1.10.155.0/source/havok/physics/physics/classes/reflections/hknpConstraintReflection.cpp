#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a89530
// hknpConstraint::staticClass   hknpconstraintreflection.cpp:104
namespace f4m_141a89540 {
extern unsigned char hknpConstraintClass_f[];

void* hknpConstraint_staticClass()
{
    return hknpConstraintClass_f;
}
}   // namespace f4m_141a89540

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

// @f4 0x142ae9200
// `dynamic initializer for 'hknpConstraintClass''   hknpconstraintreflection.cpp:101
namespace f4m_142ae9210 {
extern unsigned char hknpConstraintEnums[];
extern unsigned char hknpConstraintClass_Members_f[];
extern unsigned char hknpConstraintClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpConstraintClass()
{
    hkClass_ctor(hknpConstraintClass_f, "hknpConstraint", 0, 56, 0, 0, hknpConstraintEnums, 1, hknpConstraintClass_Members_f, 15, 0, 0, 0, 0);
}
}   // namespace f4m_142ae9210

// @f4 0x142ae9270
// `dynamic initializer for 'hknpConstraintClass_Members''   hknpconstraintreflection.cpp:75
namespace f4m_142ae9280 {
extern uint64_t hknpConstraintFlagsEnumEnum;
extern uint64_t DAT_14383f7f8;
extern uint64_t hkpConstraintDataConstraintTypeEnum;
extern uint64_t DAT_14383f820;

// src: REASONED; Copies two static values in order.
void init_hknpConstraintClass_Members() {
    DAT_14383f7f8 = hknpConstraintFlagsEnumEnum;
    DAT_14383f820 = hkpConstraintDataConstraintTypeEnum;
}
}   // namespace f4m_142ae9280
