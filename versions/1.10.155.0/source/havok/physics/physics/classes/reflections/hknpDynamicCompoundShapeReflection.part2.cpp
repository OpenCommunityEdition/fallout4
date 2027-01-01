#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>
#include <stdint.h>

// @f4 0x142ae20b0
// `dynamic initializer for 'hknpDynamicCompoundShapeClass''   hknpdynamiccompoundshapereflection.cpp:67
namespace f4m_142ae20c0 {
struct HkClass;
struct HkClassInterface;
struct HkClassEnum;
struct HkClassMember;
struct HkCustomAttributes;

extern HkClass hknpDynamicCompoundShapeClass_f;
extern HkClass hknpCompoundShapeClass;
extern const HkClassMember hknpDynamicCompoundShape_Members;
extern const HkCustomAttributes hknpDynamicCompoundShape_Attributes;

HkClass* hkClass_ctor(HkClass* descriptor, const char* name, const HkClass* parent, int32_t objectSize,
                      const HkClassInterface* interfaces, int32_t interfaceCount,
                      const HkClassEnum* enums, int32_t enumCount,
                      const HkClassMember* members, int32_t memberCount,
                      const void* defaults, const HkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void init_hknpDynamicCompoundShapeClass()
{
    hkClass_ctor(&hknpDynamicCompoundShapeClass_f, "hknpDynamicCompoundShape", &hknpCompoundShapeClass, 0xd0,
                  0, 0, 0, 0, &hknpDynamicCompoundShape_Members, 1, 0, &hknpDynamicCompoundShape_Attributes, 0, 1);
}
}   // namespace f4m_142ae20c0
