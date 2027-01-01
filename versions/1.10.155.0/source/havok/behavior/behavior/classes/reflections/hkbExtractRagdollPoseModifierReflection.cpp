#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de3510
// finishLoadedObjecthkbExtractRagdollPoseModifier   hkbextractragdollposemodifierreflection.cpp:148
namespace f4m_141de3520 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbExtractRagdollPoseModifier_ctor(void* apThis);

void finishLoadedObjecthkbExtractRagdollPoseModifier_f(void* apThis)
{
	if (apThis)
		hkbExtractRagdollPoseModifier_ctor(apThis);
}
}   // namespace f4m_141de3520

// @f4 0x141de3530
// cleanupLoadedObjecthkbExtractRagdollPoseModifier   hkbextractragdollposemodifierreflection.cpp:154
namespace f4m_141de3540 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbExtractRagdollPoseModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de3540

// @f4 0x141de3540
// getVtablehkbExtractRagdollPoseModifier   hkbextractragdollposemodifierreflection.cpp:158
namespace f4m_141de3550 {
// src: REASONED 0x141de3550

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbExtractRagdollPoseModifier
{
public:
    hkbExtractRagdollPoseModifier(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[88];
};

void* getDefaulthkbExtractRagdollPoseModifierName()
{
    hkbExtractRagdollPoseModifier data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}
}   // namespace f4m_141de3550

// @f4 0x142afc160
// `dynamic initializer for 'hkbExtractRagdollPoseModifierClass''   hkbextractragdollposemodifierreflection.cpp:138
namespace f4m_142afc170 {
extern unsigned char hkbExtractRagdollPoseModifierClass_Members[];
extern unsigned char hkbExtractRagdollPoseModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbExtractRagdollPoseModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbExtractRagdollPoseModifierClass()
{
    hkClass_ctor(hkbExtractRagdollPoseModifierClass_f, "hkbExtractRagdollPoseModifier", hkbModifierClass, 96, 0, 0, 0, 0, hkbExtractRagdollPoseModifierClass_Members, 4, hkbExtractRagdollPoseModifier_Default, 0, 0, 1);
}
}   // namespace f4m_142afc170

// @f4 0x142afc1d0
// `dynamic initializer for 'hkbExtractRagdollPoseModifierTypeInfo''   hkbextractragdollposemodifierreflection.cpp:180
namespace f4m_142afc1e0 {
extern const char* hkbExtractRagdollPoseModifierTypeInfo_f;
extern const char* DAT_146567268;
extern void* DAT_146567270;
extern void* DAT_146567278;
extern void* DAT_146567280;
extern unsigned __int64 DAT_146567288;
void* getVtablehkbExtractRagdollPoseModifier_f();
void finishLoadedObjecthkbExtractRagdollPoseModifier_f(void* apObject);
void cleanupLoadedObjecthkbExtractRagdollPoseModifier_f(void* apObject);

void init_hkbExtractRagdollPoseModifierTypeInfo()
{
	void* pType = getVtablehkbExtractRagdollPoseModifier_f();
	hkbExtractRagdollPoseModifierTypeInfo_f = "hkbExtractRagdollPoseModifier";
	DAT_146567268 = "!hkbExtractRagdollPoseModifier";
	DAT_146567270 = finishLoadedObjecthkbExtractRagdollPoseModifier_f;
	DAT_146567278 = cleanupLoadedObjecthkbExtractRagdollPoseModifier_f;
	DAT_146567280 = pType;
	DAT_146567288 = 0x60;
}
}   // namespace f4m_142afc1e0
