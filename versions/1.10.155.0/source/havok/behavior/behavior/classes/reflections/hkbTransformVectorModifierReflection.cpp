#include "f4_common.h"
#include <cstdint>

// @f4 0x141de86d0
// finishLoadedObjecthkbTransformVectorModifier   hkbtransformvectormodifierreflection.cpp:185
namespace f4m_141de86e0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbTransformVectorModifier_ctor(void* apThis);

void finishLoadedObjecthkbTransformVectorModifier_f(void* apThis)
{
	if (apThis)
		hkbTransformVectorModifier_ctor(apThis);
}
}   // namespace f4m_141de86e0

// @f4 0x141de86f0
// cleanupLoadedObjecthkbTransformVectorModifier   hkbtransformvectormodifierreflection.cpp:191
namespace f4m_141de8700 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbTransformVectorModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de8700

// @f4 0x141de8700
// getVtablehkbTransformVectorModifier   hkbtransformvectormodifierreflection.cpp:195
namespace f4m_141de8710 {
// src: PC_PDB_2019 0x141de8710
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

// The flag Havok's finish-loaded constructors take.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int flag) : m_flag(flag) {}

    int m_flag; // 0x00
};

class hkbTransformVectorModifier
{
public:
    hkbTransformVectorModifier(hkFinishLoadedObjectFlag flag);

    void* m_pFirst;               // 0x00
    unsigned char m_rest[0xa0];   // 0x08
};

// Builds the modifier and yields its first word.
void* getVtablehkbTransformVectorModifier_f()
{
    hkbTransformVectorModifier modifier(hkFinishLoadedObjectFlag(0));
    return modifier.m_pFirst;
}
}   // namespace f4m_141de8710

// @f4 0x142b002a0
// `dynamic initializer for 'hkbTransformVectorModifierClass''   hkbtransformvectormodifierreflection.cpp:175
namespace f4m_142b002b0 {
extern const char hkbTransformVectorModifier_Default[];
extern unsigned char hkbTransformVectorModifierClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbTransformVectorModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, int);

void init_hkbTransformVectorModifierClass()
{
    hkClass_ctor(hkbTransformVectorModifierClass_f, "hkbTransformVectorModifier", hkbModifierClass, 176, 0, 0, 0, 0, hkbTransformVectorModifierClass_Members, 8, hkbTransformVectorModifier_Default, 0, 0, 0);
}
}   // namespace f4m_142b002b0

// @f4 0x142b00310
// `dynamic initializer for 'hkbTransformVectorModifierTypeInfo''   hkbtransformvectormodifierreflection.cpp:217
namespace f4m_142b00320 {
extern const void* hkbTransformVectorModifierTypeInfo_f;
extern const void* DAT_146569c88;
extern void (*DAT_146569c90)();
extern void (*DAT_146569c98)();
extern void* DAT_146569ca0;
extern unsigned __int64 DAT_146569ca8;
extern char DAT_142e5f088[];
extern char DAT_142e5f0a8[];
void* getVtablehkbTransformVectorModifier_f();
void finishLoadedObjecthkbTransformVectorModifier_f();
void cleanupLoadedObjecthkbTransformVectorModifier_f();

void init_hkbTransformVectorModifierTypeInfo()
{
	void* pResult = getVtablehkbTransformVectorModifier_f();
	hkbTransformVectorModifierTypeInfo_f = DAT_142e5f088;
	DAT_146569c88 = DAT_142e5f0a8;
	DAT_146569c90 = finishLoadedObjecthkbTransformVectorModifier_f;
	DAT_146569c98 = cleanupLoadedObjecthkbTransformVectorModifier_f;
	DAT_146569ca0 = pResult;
	DAT_146569ca8 = 0xb0;
}
}   // namespace f4m_142b00320
