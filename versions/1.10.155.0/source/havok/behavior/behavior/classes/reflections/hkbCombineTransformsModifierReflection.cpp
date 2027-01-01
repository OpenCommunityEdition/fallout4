#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de0cc0
// hkbCombineTransformsModifier::staticClass   hkbcombinetransformsmodifierreflection.cpp:196
namespace f4m_141de0cd0 {
extern unsigned char hkbCombineTransformsModifierClass_f[];

void* hkbCombineTransformsModifier_staticClass()
{
    return hkbCombineTransformsModifierClass_f;
}
}   // namespace f4m_141de0cd0

// @f4 0x141de0cd0
// finishLoadedObjecthkbCombineTransformsModifier   hkbcombinetransformsmodifierreflection.cpp:203
namespace f4m_141de0ce0 {
void hkbCombineTransformsModifier_ctor(void* object);

void finishLoadedObjecthkbCombineTransformsModifier_f(void* object)
{
    if (object != 0)
        hkbCombineTransformsModifier_ctor(object);
}
}   // namespace f4m_141de0ce0

// @f4 0x141de0cf0
// cleanupLoadedObjecthkbCombineTransformsModifier   hkbcombinetransformsmodifierreflection.cpp:209
namespace f4m_141de0d00 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbCombineTransformsModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de0d00

// @f4 0x141de0d00
// getVtablehkbCombineTransformsModifier   hkbcombinetransformsmodifierreflection.cpp:213
namespace f4m_141de0d10 {
// src: REASONED 0x141de0d10
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbCombineTransformsModifier
{
public:
	hkbCombineTransformsModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0xc8];
};

void* getVtablehkbCombineTransformsModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbCombineTransformsModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de0d10

// @f4 0x142afa5d0
// `dynamic initializer for 'hkbCombineTransformsModifierClass''   hkbcombinetransformsmodifierreflection.cpp:193
namespace f4m_142afa5e0 {
extern unsigned char hkbCombineTransformsModifierClass_Members[];
extern const char hkbCombineTransformsModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbCombineTransformsModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, int);

void init_hkbCombineTransformsModifierClass()
{
    hkClass_ctor(hkbCombineTransformsModifierClass_f, "hkbCombineTransformsModifier", hkbModifierClass, 208, 0, 0, 0, 0, hkbCombineTransformsModifierClass_Members, 9, hkbCombineTransformsModifier_Default, 0, 0, 0);
}
}   // namespace f4m_142afa5e0

// @f4 0x142afa640
// `dynamic initializer for 'hkbCombineTransformsModifierTypeInfo''   hkbcombinetransformsmodifierreflection.cpp:235
namespace f4m_142afa650 {
extern const void* hkbCombineTransformsModifierTypeInfo_f;
extern const void* DAT_146566188;
extern void (*DAT_146566190)();
extern void (*DAT_146566198)();
extern void* DAT_1465661a0;
extern unsigned __int64 DAT_1465661a8;
extern char DAT_142e4b980[];
extern char DAT_142e4b9a0[];
void* getVtablehkbCombineTransformsModifier_f();
void finishLoadedObjecthkbCombineTransformsModifier_f();
void cleanupLoadedObjecthkbCombineTransformsModifier_f();

void init_hkbCombineTransformsModifierTypeInfo()
{
	void* pResult = getVtablehkbCombineTransformsModifier_f();
	hkbCombineTransformsModifierTypeInfo_f = DAT_142e4b980;
	DAT_146566188 = DAT_142e4b9a0;
	DAT_146566190 = finishLoadedObjecthkbCombineTransformsModifier_f;
	DAT_146566198 = cleanupLoadedObjecthkbCombineTransformsModifier_f;
	DAT_1465661a0 = pResult;
	DAT_1465661a8 = 0xd0;
}
}   // namespace f4m_142afa650
