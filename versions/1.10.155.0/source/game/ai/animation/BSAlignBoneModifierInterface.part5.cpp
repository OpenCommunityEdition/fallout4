#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <stdint.h>

// @f4 0x140833320
// BSAlignBoneModifierInterface::BSAlignBoneModifierInterface   bsalignbonemodifierinterface.cpp:76
namespace f4m_140833330 {
// The limb IK modifier utility's virtual table.
extern const void* const DAT_142d073a8[];

struct UtilityBase
{
    const void* const* vtable; // 0x00
};

struct UtilityPart
{
    uint64_t unk00;
};

// A limb IK modifier utility: the part singled out by the shared instance pointer follows the base.
struct LimbIKUtility_140833330
{
    UtilityBase base;          // 0x00
    UtilityPart part;          // 0x08
    uint64_t unk10;
};

extern LimbIKUtility_140833330* DAT_145a59060;

void BSIAlignBoneModifierSingleton_ctor(UtilityBase* base);

LimbIKUtility_140833330* BSAlignBoneModifierInterface_ctor(LimbIKUtility_140833330* object)
{
    BSIAlignBoneModifierSingleton_ctor(&object->base);
    UtilityPart* part = &object->part;
    DAT_145a59060 = part ? (LimbIKUtility_140833330*)(part - 1) : 0;
    object->base.vtable = DAT_142d073a8;
    return object;
}
}   // namespace f4m_140833330

// @f4 0x140833b60
// `anonymous namespace'::MirrorTransform   bsalignbonemodifierinterface.cpp:34
namespace f4m_140833b70 {
namespace
{
// src: PC_PDB_2019 0x140833b70
void MirrorTransform(const hkQsTransformf& arInC, hkQsTransformf& arOut)
{
    const hkQuaternionf invariantC(0.0f, 0.0f, 1.0f, 0.0f);
    hkQuaternionf rotation;
    rotation.setMulInverse(arInC.m_rotation, invariantC);
    arOut.m_rotation.setMul(invariantC, rotation);
    arOut.m_translation.setRotatedDir(invariantC, arInC.m_translation);
    arOut.m_translation.setNeg<4>(arOut.m_translation);
}
}
}   // namespace f4m_140833b70

// @f4 0x140834340
// NI2HKNS   bhkconvert.h:449
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_140834350 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class NiMatrix3
{
public:
    float m_pEntry[3][4];
};

class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;

    void NiQuaternion_FromRotation(const NiMatrix3& arRotation);  // FromRotation
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;     // 0x00
    float m_Translate[3];   // 0x30
    float m_fScale;         // 0x3c
};

// Translation, rotation and scale as laid out by hkQsTransformf.
struct QsTransformLayout
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

extern const __m128 DirectX_g_XMMask3;  // xyz lane mask

// NI2HKNS: converts a Gamebryo transform to a Havok translation/rotation/scale transform.
QsTransformLayout& NI2HKNS_f(QsTransformLayout& arhkTran, NiTransform const& arNiTran)
{
    NiQuaternion rotation;
    rotation.NiQuaternion_FromRotation(arNiTran.m_Rotate);

    arhkTran.m_rotation.m_vec(0) = rotation.m_fX;
    arhkTran.m_rotation.m_vec(1) = rotation.m_fY;
    arhkTran.m_rotation.m_vec(2) = rotation.m_fZ;
    arhkTran.m_rotation.m_vec(3) = rotation.m_fW;
    arhkTran.m_rotation.normalize();

    __m128 translateAndScale = *reinterpret_cast<const __m128*>(arNiTran.m_Translate);
    arhkTran.m_translation.m_quad = _mm_and_ps(DirectX_g_XMMask3, translateAndScale);
    arhkTran.m_scale.m_quad = _mm_shuffle_ps(translateAndScale, translateAndScale, 0xff);
    return arhkTran;
}
}   // namespace f4m_140834350
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x142a6e0f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a6e100 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a6e100

// @f4 0x142a6e190
// `anonymous namespace'::`dynamic initializer for 'WeaponForeGripTargetRootC''   bsalignbonemodifierinterface.cpp:26
namespace f4m_142a6e1a0 {
struct BSFixedString;
extern BSFixedString WeaponForeGripTargetRootC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void destroy_WeaponForeGripTargetRootC();
int atexit_f(void (*function)());

// Builds the global "P-Foregrip" string and schedules its release.  src: STRING "P-Foregrip"
int init_WeaponForeGripTargetRootC()
{
    BSFixedString_ctor(&WeaponForeGripTargetRootC_f, "P-Foregrip");
    return atexit_f(destroy_WeaponForeGripTargetRootC);
}
}   // namespace f4m_142a6e1a0

// @f4 0x142a6e1c0
// `anonymous namespace'::`dynamic initializer for 'WeaponGripTargetRootC''   bsalignbonemodifierinterface.cpp:25
namespace f4m_142a6e1d0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern FixedString WeaponGripTargetRootC_f;

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*function)());
void destroy_WeaponGripTargetRootC();

// Static initializer: builds the "P-Grip" name and registers its release at exit.
void init_WeaponGripTargetRootC()
{
    BSFixedString_ctor(&WeaponGripTargetRootC_f, "P-Grip");
    atexit_f(destroy_WeaponGripTargetRootC);
}
}   // namespace f4m_142a6e1d0

// @f4 0x142bc35e0
// `anonymous namespace'::`dynamic atexit destructor for 'WeaponForeGripTargetRootC''
namespace f4m_142bc35f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WeaponForeGripTargetRootC_f;
void BSFixedString_dtor(void *object);

void destroy_WeaponForeGripTargetRootC() { BSFixedString_dtor(&WeaponForeGripTargetRootC_f); }
}   // namespace f4m_142bc35f0

// @f4 0x142bc35f0
// `anonymous namespace'::`dynamic atexit destructor for 'WeaponGripTargetRootC''
namespace f4m_142bc3600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WeaponGripTargetRootC_f;
void BSFixedString_dtor(void *object);

void destroy_WeaponGripTargetRootC_2() { BSFixedString_dtor(&WeaponGripTargetRootC_f); }
}   // namespace f4m_142bc3600
