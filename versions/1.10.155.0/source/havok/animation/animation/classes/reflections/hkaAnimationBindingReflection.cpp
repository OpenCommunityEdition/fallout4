#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"

extern const hkClass hkaAnimationBindingClass;
extern const hkClass hkaAnimationClass;
extern const hkClassEnum *hkaAnimationBindingBlendHintEnum;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkaAnimationBindingTypeInfo;

static const hkInternalClassEnumItem hkaAnimationBindingBlendHintEnumItems[] = {
    {0, "NORMAL"},
    {1, "ADDITIVE_DEPRECATED"},
    {2, "ADDITIVE"},
};

static const hkInternalClassEnum hkaAnimationBindingEnums[] = {
    {"BlendHint", hkaAnimationBindingBlendHintEnumItems, 3, 0, 0},
};

const hkClassEnum *hkaAnimationBindingBlendHintEnum = reinterpret_cast<const hkClassEnum *>(&hkaAnimationBindingEnums[0]);

static const hkInternalClassMember hkaAnimationBindingClass_Members[] = {
    {"originalSkeletonName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaAnimationBinding, m_originalSkeletonName), 0},
    {"animation", &hkaAnimationClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkaAnimationBinding, m_animation), 0},
    {"transformTrackToBoneIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkaAnimationBinding, m_transformTrackToBoneIndices), 0},
    {"floatTrackToFloatSlotIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkaAnimationBinding, m_floatTrackToFloatSlotIndices), 0},
    {"partitionIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkaAnimationBinding, m_partitionIndices), 0},
    {"blendHint", 0, hkaAnimationBindingBlendHintEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkaAnimationBinding, m_blendHint), 0},
};

namespace {
struct hkaAnimationBinding_DefaultStruct {
    int s_defaultOffsets[6];
    signed char m_blendHint;
};
const hkaAnimationBinding_DefaultStruct hkaAnimationBinding_Default = {
    {-1, -1, -1, -1, -1, HK_OFFSET_OF(hkaAnimationBinding_DefaultStruct, m_blendHint)},
    0,
};
}  // namespace

const hkClass hkaAnimationBindingClass(
    "hkaAnimationBinding",
    &hkReferencedObjectClass,
    sizeof(hkaAnimationBinding),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkaAnimationBindingEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkaAnimationBindingClass_Members),
    6,
    &hkaAnimationBinding_Default,
    0,
    0,
    3);

const hkClass &hkaAnimationBinding::staticClass() {
    return hkaAnimationBindingClass;
}

static void finishLoadedObjecthkaAnimationBinding(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaAnimationBinding(f);
}

static void cleanupLoadedObjecthkaAnimationBinding(void *p) {
    static_cast<hkaAnimationBinding *>(p)->~hkaAnimationBinding();
}

static const void *getVtablehkaAnimationBinding() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkaAnimationBinding)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkaAnimationBinding(f);
    return u.pointer;
}

const hkTypeInfo hkaAnimationBindingTypeInfo(
    "hkaAnimationBinding",
    "!hkaAnimationBinding",
    finishLoadedObjecthkaAnimationBinding,
    cleanupLoadedObjecthkaAnimationBinding,
    getVtablehkaAnimationBinding(),
    sizeof(hkaAnimationBinding));
