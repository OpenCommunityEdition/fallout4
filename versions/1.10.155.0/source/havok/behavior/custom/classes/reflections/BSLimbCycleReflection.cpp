#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1710
// finishLoadedObjectBSLimbCycleModifier   bslimbcyclereflection.cpp:121
namespace f4m_141df1720 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSLimbCycleModifier_ctor(void* apThis);

void finishLoadedObjectBSLimbCycleModifier_f(void* apThis)
{
	if (apThis)
		BSLimbCycleModifier_ctor(apThis);
}
}   // namespace f4m_141df1720

// @f4 0x141df1730
// cleanupLoadedObjectBSLimbCycleModifier   bslimbcyclereflection.cpp:127
namespace f4m_141df1740 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSLimbCycleModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1740

// @f4 0x141df1740
// getVtableBSLimbCycleModifier   bslimbcyclereflection.cpp:131
namespace f4m_141df1750 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0xa8];
};

void BSLimbCycleModifier_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSLimbCycleModifier_f()
{
    Result result;
    BSLimbCycleModifier_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df1750

// @f4 0x142b07710
// `dynamic initializer for 'BSLimbCycleModifierClass''   bslimbcyclereflection.cpp:111
namespace f4m_142b07720 {
extern uint8_t BSLimbCycleModifierClass_f[];   // descriptor of the registered type
extern uint8_t hkbModifierClass[];   // the type it derives from
extern uint8_t BSLimbCycleModifierClass_Members[];   // its member layout table

// Fills a type descriptor from the parts of its definition.  src: reasoned name
void hkClass_ctor(void* descriptor, const char* name, void* base, uint32_t typeSize, void* reserved, uint32_t field14,
                   void* field18, uint32_t field20, void* layout, uint32_t field30, void* field38, void* field40,
                   uint32_t field48, uint32_t field4C);

// Registers the BSLimbCycleModifier type with the descriptor table.  src: STRING "BSLimbCycleModifier"
void initLimbCycleModifier()
{
    hkClass_ctor(BSLimbCycleModifierClass_f, "BSLimbCycleModifier", hkbModifierClass, 0xa8, 0, 0, 0, 0, BSLimbCycleModifierClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b07720

// @f4 0x142b07780
// `dynamic initializer for 'BSLimbCycleModifierTypeInfo''   bslimbcyclereflection.cpp:153
namespace f4m_142b07790 {
extern const void* BSLimbCycleModifierTypeInfo_f;
extern const void* DAT_14656e818;
extern void (*DAT_14656e820)();
extern void (*DAT_14656e828)();
extern void* DAT_14656e830;
extern unsigned __int64 DAT_14656e838;
extern char DAT_142e78ec8[];
extern char DAT_142e78ee0[];
void* getVtableBSLimbCycleModifier_f();
void finishLoadedObjectBSLimbCycleModifier_f();
void cleanupLoadedObjectBSLimbCycleModifier_f();

void init_BSLimbCycleModifierTypeInfo()
{
	void* pResult = getVtableBSLimbCycleModifier_f();
	BSLimbCycleModifierTypeInfo_f = DAT_142e78ec8;
	DAT_14656e818 = DAT_142e78ee0;
	DAT_14656e820 = finishLoadedObjectBSLimbCycleModifier_f;
	DAT_14656e828 = cleanupLoadedObjectBSLimbCycleModifier_f;
	DAT_14656e830 = pResult;
	DAT_14656e838 = 0xa8;
}
}   // namespace f4m_142b07790
