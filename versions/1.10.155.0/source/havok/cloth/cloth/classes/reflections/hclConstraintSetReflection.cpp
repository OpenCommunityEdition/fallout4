#include "f4_common.h"


// @f4 0x142b0a790
// `dynamic initializer for 'hclConstraintSetClass''   hclconstraintsetreflection.cpp:70
namespace f4m_142b0a7a0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hclConstraintSetClass_f;
extern const hkClass hkReferencedObjectClass_f;
extern const hkClassMember hclConstraintSet_Members;
extern const hkClassEnum hclConstraintSetEnums;

hkClass* hkClass_ctor(hkClass* descriptor, const char* name, const hkClass* parent,
                       int32_t objectSize, const hkClass* const* interfaces,
                       int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
                       const hkClassMember* members, int32_t memberCount, const void* defaults,
                       const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hclConstraintSetClass()
{
    hkClass_ctor(&hclConstraintSetClass_f, "hclConstraintSet", &hkReferencedObjectClass_f,
                  0x20, 0, 0, &hclConstraintSetEnums, 1, &hclConstraintSet_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a7a0
