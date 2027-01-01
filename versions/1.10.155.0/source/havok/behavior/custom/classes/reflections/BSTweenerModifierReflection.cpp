#include "f4_common.h"


// @f4 0x141df2c00
// finishLoadedObjectBSTweenerModifier   bstweenermodifierreflection.cpp:166
namespace f4m_141df2c10 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSTweenerModifier_ctor(void* apThis);

void finishLoadedObjectBSTweenerModifier_f(void* apThis)
{
	if (apThis)
		BSTweenerModifier_ctor(apThis);
}
}   // namespace f4m_141df2c10

// @f4 0x141df2c20
// cleanupLoadedObjectBSTweenerModifier   bstweenermodifierreflection.cpp:172
namespace f4m_141df2c30 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSTweenerModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df2c30

// @f4 0x141df2c30
// getVtableBSTweenerModifier   bstweenermodifierreflection.cpp:176
namespace f4m_141df2c40 {
// src: PC_PDB_2019 0x141df2c40

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class BSTweenerModifier
{
public:
    BSTweenerModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xd0];
};

void* getVtableBSTweenerModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    BSTweenerModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141df2c40

// @f4 0x142b08f20
// `dynamic initializer for 'BSTweenerModifierClass''   bstweenermodifierreflection.cpp:156
namespace f4m_142b08f30 {
extern unsigned char BSTweenerModifierClass_Members[];
extern const char BSTweenerModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSTweenerModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_BSTweenerModifierClass()
{
    hkClass_ctor(BSTweenerModifierClass_f, "BSTweenerModifier", hkbModifierClass, 208, 0, 0, 0, 0, BSTweenerModifierClass_Members, 9, BSTweenerModifier_Default, 0, 0, 1);
}
}   // namespace f4m_142b08f30

// @f4 0x142b08f90
// `dynamic initializer for 'BSTweenerModifierTypeInfo''   bstweenermodifierreflection.cpp:198
namespace f4m_142b08fa0 {
extern const void* BSTweenerModifierTypeInfo_f;
extern const void* DAT_14656f758;
extern void (*DAT_14656f760)();
extern void (*DAT_14656f768)();
extern void* DAT_14656f770;
extern unsigned __int64 DAT_14656f778;
extern char DAT_142e7f308[];
extern char DAT_142e7f320[];
void* getVtableBSTweenerModifier_f();
void finishLoadedObjectBSTweenerModifier_f();
void cleanupLoadedObjectBSTweenerModifier_f();

void init_BSTweenerModifierTypeInfo()
{
	void* pResult = getVtableBSTweenerModifier_f();
	BSTweenerModifierTypeInfo_f = DAT_142e7f308;
	DAT_14656f758 = DAT_142e7f320;
	DAT_14656f760 = finishLoadedObjectBSTweenerModifier_f;
	DAT_14656f768 = cleanupLoadedObjectBSTweenerModifier_f;
	DAT_14656f770 = pResult;
	DAT_14656f778 = 0xd0;
}
}   // namespace f4m_142b08fa0
