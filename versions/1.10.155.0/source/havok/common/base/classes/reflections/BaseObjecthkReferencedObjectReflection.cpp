#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1417b9d20
// hkReferencedObject::staticClass   baseobjecthkreferencedobjectreflection.cpp:62
namespace f4m_1417b9d30 {
extern unsigned char hkReferencedObjectClass_f[];

void* hkReferencedObject_staticClass()
{
    return hkReferencedObjectClass_f;
}
}   // namespace f4m_1417b9d30

// @f4 0x1417b9d30
// finishLoadedObjecthkReferencedObject   baseobjecthkreferencedobjectreflection.cpp:69
namespace f4m_1417b9d40 {
extern uint8_t DAT_142c4c910;

void finishLoadedObjecthkReferencedObject_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142c4c910;
    }
}
}   // namespace f4m_1417b9d40

// @f4 0x1417b9d50
// cleanupLoadedObjecthkReferencedObject   baseobjecthkreferencedobjectreflection.cpp:75
namespace f4m_1417b9d60 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkReferencedObject_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1417b9d60

// @f4 0x1417b9d60
// getVtablehkReferencedObject   baseobjecthkreferencedobjectreflection.cpp:79
namespace f4m_1417b9d70 {
extern unsigned char DAT_142c4c910[];

void* getVtablehkReferencedObject_f()
{
    return DAT_142c4c910;
}
}   // namespace f4m_1417b9d70

// @f4 0x1417b9d70
// hkReferencedObject::operator new   hkreferencedobject.h:29
namespace f4m_1417b9d80 {
// src: PC_PDB_2019 0x1417b9d80  static void* hkReferencedObject::operator new(unsigned __int64, void* p)
void* hkReferencedObject_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1417b9d80

// @f4 0x142ae1ad0
// `dynamic initializer for 'hkReferencedObjectClass''   baseobjecthkreferencedobjectreflection.cpp:59
namespace f4m_142ae1ae0 {
extern unsigned char hkReferencedObject_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkBaseObjectClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkReferencedObjectClass()
{
    hkClass_ctor(hkReferencedObjectClass_f, "hkReferencedObject", hkBaseObjectClass_f, 16, 0, 0, 0, 0, hkReferencedObject_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae1ae0

// @f4 0x142ae1b40
// `dynamic initializer for 'hkReferencedObjectTypeInfo''   baseobjecthkreferencedobjectreflection.cpp:101
namespace f4m_142ae1b50 {
extern const char* hkReferencedObjectTypeInfo_f;
extern const char* DAT_145b06e88;
extern void* DAT_145b06e90;
extern void* DAT_145b06e98;
extern void* DAT_145b06ea0;
extern unsigned __int64 DAT_145b06ea8;
void* getVtablehkReferencedObject_f();
void finishLoadedObjecthkReferencedObject_f(void* apObject);
void cleanupLoadedObjecthkReferencedObject_f(void* apObject);

void init_hkReferencedObjectTypeInfo()
{
	void* pType = getVtablehkReferencedObject_f();
	hkReferencedObjectTypeInfo_f = "hkReferencedObject";
	DAT_145b06e88 = "!hkReferencedObject";
	DAT_145b06e90 = finishLoadedObjecthkReferencedObject_f;
	DAT_145b06e98 = cleanupLoadedObjecthkReferencedObject_f;
	DAT_145b06ea0 = pType;
	DAT_145b06ea8 = 0x10;
}
}   // namespace f4m_142ae1b50
