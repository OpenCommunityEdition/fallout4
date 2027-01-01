#include "f4_common.h"


// @f4 0x141df3300
// finishLoadedObjectBSLookAtModifierBoneData   bslookatmodifierbonedatareflection.cpp:372
namespace f4m_141df3310 {
void BSLookAtModifierBoneData_ctor(void* object);

void finishLoadedObjectBSLookAtModifierBoneData_f(void* object)
{
    if (object != 0)
        BSLookAtModifierBoneData_ctor(object);
}
}   // namespace f4m_141df3310

// @f4 0x141df3320
// cleanupLoadedObjectBSLookAtModifierBoneData   bslookatmodifierbonedatareflection.cpp:378
namespace f4m_141df3330 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjectBSLookAtModifierBoneData_f() {
}
}   // namespace f4m_141df3330

// @f4 0x141df3330
// BSLookAtModifierBoneData::operator new   bslookatmodifierbonedata.h:27
namespace f4m_141df3340 {
// src: PC_PDB_2019 0x141df3340
class BSLookAtModifierBoneData {
public:
    static void * operator new(unsigned __int64, void *);
};

void * BSLookAtModifierBoneData::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141df3340

// @f4 0x142b09590
// `dynamic initializer for 'BSLookAtModifierBoneDataClass''   bslookatmodifierbonedatareflection.cpp:362
namespace f4m_142b095a0 {
extern unsigned char BSLookAtModifierBoneDataEnums[];
extern unsigned char BSLookAtModifierBoneData_Default[];
extern unsigned char BSLookAtModifierBoneDataClass_Members_f[];
extern unsigned char BSLookAtModifierBoneDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSLookAtModifierBoneDataClass()
{
    hkClass_ctor(BSLookAtModifierBoneDataClass_f, "BSLookAtModifierBoneData", 0, 528, 0, 0, BSLookAtModifierBoneDataEnums, 1, BSLookAtModifierBoneDataClass_Members_f, 36, BSLookAtModifierBoneData_Default, 0, 0, 2);
}
}   // namespace f4m_142b095a0

// @f4 0x142b09610
// `dynamic initializer for 'BSLookAtModifierBoneDataClass_Members''   bslookatmodifierbonedatareflection.cpp:280
namespace f4m_142b09620 {
extern void* BSLookAtModifierBoneDataAXIS_COLOREnum;
extern void* DAT_14385ea40;
extern void* DAT_14385ea68;

void* init_BSLookAtModifierBoneDataClass_Members()
{
    DAT_14385ea40 = BSLookAtModifierBoneDataAXIS_COLOREnum;
    DAT_14385ea68 = BSLookAtModifierBoneDataAXIS_COLOREnum;
    return BSLookAtModifierBoneDataAXIS_COLOREnum;
}
}   // namespace f4m_142b09620
