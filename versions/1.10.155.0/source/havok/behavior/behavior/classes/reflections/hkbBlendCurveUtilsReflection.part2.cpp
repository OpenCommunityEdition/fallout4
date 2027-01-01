#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a6a560
// hkbBlendCurveUtils::staticClass   hkbblendcurveutilsreflection.cpp:68
namespace f4m_141a6a570 {
extern unsigned char hkbBlendCurveUtilsClass_f[];

void* hkbBlendCurveUtils_staticClass()
{
    return hkbBlendCurveUtilsClass_f;
}
}   // namespace f4m_141a6a570

// @f4 0x141a6a570
// cleanupLoadedObjecthkbBlendCurveUtils   hkbblendcurveutilsreflection.cpp:75
namespace f4m_141a6a580 {
class hkBaseObject {
public:
    virtual void cleanupLoadedObjecthkbBlendCurveUtils();
};

// src: PC_PDB_2019 0x141a6a580
void hkBaseObject::cleanupLoadedObjecthkbBlendCurveUtils() {}
}   // namespace f4m_141a6a580

// @f4 0x142ae8300
// `dynamic initializer for 'hkbBlendCurveUtilsClass''   hkbblendcurveutilsreflection.cpp:65
namespace f4m_142ae8310 {
extern char hkbBlendCurveUtilsEnums[];
extern char hkbBlendCurveUtilsClass_f[];
void hkClass_ctor(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hkbBlendCurveUtils (hkClass_ctor).
void init_hkbBlendCurveUtilsClass()
{
    hkClass_ctor(hkbBlendCurveUtilsClass_f, "hkbBlendCurveUtils", 0, 1, 0, 0, hkbBlendCurveUtilsEnums, 1, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8310
