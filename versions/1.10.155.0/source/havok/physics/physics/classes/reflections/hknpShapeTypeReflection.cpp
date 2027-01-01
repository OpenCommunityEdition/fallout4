#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1417b9e80
// hknpShapeType::staticClass   hknpshapetypereflection.cpp:146
namespace f4m_1417b9e90 {
extern unsigned char hknpShapeTypeClass_f[];

void* hknpShapeType_staticClass()
{
    return hknpShapeTypeClass_f;
}
}   // namespace f4m_1417b9e90

// @f4 0x1417b9e90
// hknpCollisionDispatchType::staticClass   hknpshapetypereflection.cpp:71
namespace f4m_1417b9ea0 {
extern unsigned char hknpCollisionDispatchTypeClass_f[];

void* hknpCollisionDispatchType_staticClass()
{
    return hknpCollisionDispatchTypeClass_f;
}
}   // namespace f4m_1417b9ea0

// @f4 0x1417b9ea0
// cleanupLoadedObjecthknpCollisionDispatchType   hknpshapetypereflection.cpp:78
namespace f4m_1417b9eb0 {
// src: PC_PDB_2019 0x1417b9eb0
extern "C" void cleanupLoadedObjecthknpCollisionDispatchType_f(void* p)
{
}
}   // namespace f4m_1417b9eb0

// @f4 0x1417b9eb0
// cleanupLoadedObjecthknpShapeType   hknpshapetypereflection.cpp:153
namespace f4m_1417b9ec0 {
// src: PC_PDB_2019 0x1417b9ec0
extern "C" void cleanupLoadedObjecthknpShapeType_f(void* p)
{
}
}   // namespace f4m_1417b9ec0

// @f4 0x142ae1c70
// `dynamic initializer for 'hknpCollisionDispatchTypeClass''   hknpshapetypereflection.cpp:68
namespace f4m_142ae1c80 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hknpCollisionDispatchTypeEnums[];
extern unsigned char hknpCollisionDispatchTypeClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hknpCollisionDispatchTypeClass()
{
    hkClass_ctor(hknpCollisionDispatchTypeClass_f, "hknpCollisionDispatchType", 0, 1,
                  0, 0, hknpCollisionDispatchTypeEnums, 1, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae1c80

// @f4 0x142ae1cd0
// `dynamic initializer for 'hknpShapeTypeClass''   hknpshapetypereflection.cpp:143
namespace f4m_142ae1ce0 {
extern char hknpShapeTypeClass_f;
extern char hknpShapeTypeEnums;
void hkClass_ctor(void *registry, const char *name, void *parent, int count, void *data,
                   int flags, void *items, int itemCount, void *attributes, int attributeCount,
                   void *defaults, void *interfaces, int version, int reserved);

void init_hknpShapeTypeClass()
{
    hkClass_ctor(&hknpShapeTypeClass_f, "hknpShapeType", 0, 1, 0, 0, &hknpShapeTypeEnums,
                  1, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae1ce0
