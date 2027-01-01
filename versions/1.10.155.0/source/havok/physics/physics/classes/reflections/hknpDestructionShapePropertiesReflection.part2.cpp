#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stddef.h>

// @f4 0x141e05e70
// hknpDestructionShapeProperties::staticClass   hknpdestructionshapepropertiesreflection.cpp:62
namespace f4m_141e05e80 {
extern unsigned char hknpDestructionShapePropertiesClass_f[];

void* hknpDestructionShapeProperties_staticClass()
{
    return hknpDestructionShapePropertiesClass_f;
}
}   // namespace f4m_141e05e80

// @f4 0x141e05e80
// finishLoadedObjecthknpDestructionShapeProperties   hknpdestructionshapepropertiesreflection.cpp:69
namespace f4m_141e05e90 {
void hknpDestructionShapeProperties_ctor(void* object);

void finishLoadedObjecthknpDestructionShapeProperties_f(void* object)
{
    if (object != 0)
        hknpDestructionShapeProperties_ctor(object);
}
}   // namespace f4m_141e05e90

// @f4 0x141e05ea0
// cleanupLoadedObjecthknpDestructionShapeProperties   hknpdestructionshapepropertiesreflection.cpp:75
namespace f4m_141e05eb0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpDestructionShapeProperties_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e05eb0

// @f4 0x141e05eb0
// getVtablehknpDestructionShapeProperties   hknpdestructionshapepropertiesreflection.cpp:79
namespace f4m_141e05ec0 {
void hknpDestructionShapeProperties_ctor(void* pObject, int flag);

void* getVtablehknpDestructionShapeProperties_f()
{
    char object[0x60];
    hknpDestructionShapeProperties_ctor(object, 0);
    return *(void**)object;
}
}   // namespace f4m_141e05ec0

// @f4 0x142b105c0
// `dynamic initializer for 'hknpDestructionShapePropertiesClass''   hknpdestructionshapepropertiesreflection.cpp:59
namespace f4m_142b105d0 {
extern unsigned char hknpDestructionShapePropertiesClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpDestructionShapePropertiesClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpDestructionShapePropertiesClass()
{
    hkClass_ctor(hknpDestructionShapePropertiesClass_f, "hknpDestructionShapeProperties", hkReferencedObjectClass_f, 96, 0, 0, 0, 0, hknpDestructionShapePropertiesClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b105d0

// @f4 0x142b10630
// `dynamic initializer for 'hknpDestructionShapePropertiesTypeInfo''   hknpdestructionshapepropertiesreflection.cpp:101
namespace f4m_142b10640 {
extern const char* hknpDestructionShapePropertiesTypeInfo_f;
extern const char* DAT_146574688;
extern void* DAT_146574690;
extern void* DAT_146574698;
extern void* DAT_1465746a0;
extern unsigned __int64 DAT_1465746a8;
void* getVtablehknpDestructionShapeProperties_f();
void finishLoadedObjecthknpDestructionShapeProperties_f(void* apObject);
void cleanupLoadedObjecthknpDestructionShapeProperties_f(void* apObject);

void init_hknpDestructionShapePropertiesTypeInfo()
{
	void* pType = getVtablehknpDestructionShapeProperties_f();
	hknpDestructionShapePropertiesTypeInfo_f = "hknpDestructionShapeProperties";
	DAT_146574688 = "!hknpDestructionShapeProperties";
	DAT_146574690 = finishLoadedObjecthknpDestructionShapeProperties_f;
	DAT_146574698 = cleanupLoadedObjecthknpDestructionShapeProperties_f;
	DAT_1465746a0 = pType;
	DAT_1465746a8 = 0x60;
}
}   // namespace f4m_142b10640
