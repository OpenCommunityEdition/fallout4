#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8d30
// hkSweptTransformf::staticClass   hkswepttransformfreflection.cpp:62
namespace f4m_141de8d40 {
extern unsigned char hkSweptTransformfClass_f[];

void* hkSweptTransformf_staticClass()
{
    return hkSweptTransformfClass_f;
}
}   // namespace f4m_141de8d40

// @f4 0x141de8d40
// cleanupLoadedObjecthkSweptTransformf   hkswepttransformfreflection.cpp:69
namespace f4m_141de8d50 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkSweptTransformf_f() {
}
}   // namespace f4m_141de8d50

// @f4 0x142b00c30
// `dynamic initializer for 'hkSweptTransformfClass''   hkswepttransformfreflection.cpp:59
namespace f4m_142b00c40 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkSweptTransformfClass_f;
extern const hkClassMember hkSweptTransformfClass_Members[];

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
                      const hkClassInterface* interfaces, int32_t interfaceCount,
                      const hkClassEnum* enums, int32_t enumCount,
                      const hkClassMember* members, int32_t memberCount,
                      const void* defaults, const hkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void init_hkSweptTransformfClass()
{
    hkClass_ctor(&hkSweptTransformfClass_f, "hkSweptTransformf", nullptr, 0x50,
                  nullptr, 0, nullptr, 0, hkSweptTransformfClass_Members, 5, nullptr, nullptr, 0, 0);
}
}   // namespace f4m_142b00c40
