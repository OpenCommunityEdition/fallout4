#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>

// @f4 0x1419bc0f0
// cleanupLoadedObjecthkbRoleAttribute   hkbattributesreflection.cpp:107
namespace f4m_1419bc100 {
// A type whose only operation is the cleanup hook; the body has no work to do.
class hkBaseObject {
public:
    virtual void cleanupLoadedObjecthkbRoleAttribute();
};

// src: PC_PDB_2019 0x1419bc100
void hkBaseObject::cleanupLoadedObjecthkbRoleAttribute() {}
}   // namespace f4m_1419bc100

// @f4 0x142ae59c0
// `dynamic initializer for 'hkbRoleAttributeClass''   hkbattributesreflection.cpp:97
namespace f4m_142ae59d0 {
extern unsigned char hkbRoleAttributeEnums[];
extern unsigned char hkbRoleAttributeClass_Members_f[];
extern unsigned char hkbRoleAttributeClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbRoleAttributeClass()
{
    hkClass_ctor(hkbRoleAttributeClass_f, "hkbRoleAttribute", 0, 4, 0, 0, hkbRoleAttributeEnums, 2, hkbRoleAttributeClass_Members_f, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae59d0

// @f4 0x142ae5a30
// `dynamic initializer for 'hkbRoleAttributeClass_Members''   hkbattributesreflection.cpp:79
namespace f4m_142ae5a40 {
extern uint64_t hkbRoleAttributeRoleEnum;
extern uint64_t DAT_14383a290;
extern uint64_t hkbRoleAttributeRoleFlagsEnum;
extern uint64_t DAT_14383a2b8;

// src: REASONED; Copies two static values in order.
void init_hkbRoleAttributeClass_Members() {
    DAT_14383a290 = hkbRoleAttributeRoleEnum;
    DAT_14383a2b8 = hkbRoleAttributeRoleFlagsEnum;
}
}   // namespace f4m_142ae5a40
