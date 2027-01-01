#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/custom/modifier/bstweener/bstweenermodifier.h"

extern const hkClass BSTweenerModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSTweenerModifierTypeInfo;

static const hkDescriptionAttribute BSTweenerModifier_tweenPosition_hkDescription = {"Whether or not to tween the position."};
static const hkInternalCustomAttributes::Attribute BSTweenerModifier_tweenPosition_AttributesList[] = {
    {"hk.Description", &BSTweenerModifier_tweenPosition_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSTweenerModifier_tweenPosition_Attributes = {BSTweenerModifier_tweenPosition_AttributesList, 1};

static const hkDescriptionAttribute BSTweenerModifier_tweenRotation_hkDescription = {"Whether or not to tween the rotation."};
static const hkInternalCustomAttributes::Attribute BSTweenerModifier_tweenRotation_AttributesList[] = {
    {"hk.Description", &BSTweenerModifier_tweenRotation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSTweenerModifier_tweenRotation_Attributes = {BSTweenerModifier_tweenRotation_AttributesList, 1};

static const hkDescriptionAttribute BSTweenerModifier_useTweenDuration_hkDescription = {"Whether or not to use the specified tween duration. If false, the tween will be applied for the duration of the modifier."};
static const hkInternalCustomAttributes::Attribute BSTweenerModifier_useTweenDuration_AttributesList[] = {
    {"hk.Description", &BSTweenerModifier_useTweenDuration_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSTweenerModifier_useTweenDuration_Attributes = {BSTweenerModifier_useTweenDuration_AttributesList, 1};

static const hkRangeRealAttribute BSTweenerModifier_tweenDuration_hkRangeReal(0.0f, 128.0f, 0.0f, 128.0f);
static const hkDescriptionAttribute BSTweenerModifier_tweenDuration_hkDescription = {"A user specified tween duration. This value is only applicable if m_useTweenDuration is enabled."};
static const hkInternalCustomAttributes::Attribute BSTweenerModifier_tweenDuration_AttributesList[] = {
    {"hk.RangeReal", &BSTweenerModifier_tweenDuration_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSTweenerModifier_tweenDuration_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSTweenerModifier_tweenDuration_Attributes = {BSTweenerModifier_tweenDuration_AttributesList, 2};

static const hkDescriptionAttribute BSTweenerModifier_targetPosition_hkDescription = {"The target position."};
static const hkInternalCustomAttributes::Attribute BSTweenerModifier_targetPosition_AttributesList[] = {
    {"hk.Description", &BSTweenerModifier_targetPosition_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSTweenerModifier_targetPosition_Attributes = {BSTweenerModifier_targetPosition_AttributesList, 1};

static const hkDescriptionAttribute BSTweenerModifier_targetRotation_hkDescription = {"The target rotation."};
static const hkInternalCustomAttributes::Attribute BSTweenerModifier_targetRotation_AttributesList[] = {
    {"hk.Description", &BSTweenerModifier_targetRotation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSTweenerModifier_targetRotation_Attributes = {BSTweenerModifier_targetRotation_AttributesList, 1};

static const hkInternalClassMember BSTweenerModifierClass_Members[] = {
    {"tweenPosition", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSTweenerModifier, m_tweenPosition), &BSTweenerModifier_tweenPosition_Attributes},
    {"tweenRotation", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSTweenerModifier, m_tweenRotation), &BSTweenerModifier_tweenRotation_Attributes},
    {"useTweenDuration", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSTweenerModifier, m_useTweenDuration), &BSTweenerModifier_useTweenDuration_Attributes},
    {"tweenDuration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSTweenerModifier, m_tweenDuration), &BSTweenerModifier_tweenDuration_Attributes},
    {"targetPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSTweenerModifier, m_targetPosition), &BSTweenerModifier_targetPosition_Attributes},
    {"targetRotation", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSTweenerModifier, m_targetRotation), &BSTweenerModifier_targetRotation_Attributes},
    {"duration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSTweenerModifier, m_duration), 0},
    {"startTransform", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSTweenerModifier, m_startTransform), 0},
    {"time", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSTweenerModifier, m_time), 0},
};

namespace {
struct BSTweenerModifier_DefaultStruct {
    int s_defaultOffsets[9];
    signed char m_tweenPosition;
    signed char m_tweenRotation;
    float m_targetPosition[4];
    float m_targetRotation[4];
};
const BSTweenerModifier_DefaultStruct BSTweenerModifier_Default = {
    {
        HK_OFFSET_OF(BSTweenerModifier_DefaultStruct, m_tweenPosition), HK_OFFSET_OF(BSTweenerModifier_DefaultStruct,
        m_tweenRotation), -2, -2, HK_OFFSET_OF(BSTweenerModifier_DefaultStruct, m_targetPosition),
        HK_OFFSET_OF(BSTweenerModifier_DefaultStruct, m_targetRotation), -1, -1, -1
    },
    1,
    1,
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 1.0f},
};
}  // namespace

const hkClass BSTweenerModifierClass(
    "BSTweenerModifier",
    &hkbModifierClass,
    sizeof(BSTweenerModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSTweenerModifierClass_Members),
    9,
    &BSTweenerModifier_Default,
    0,
    0,
    1);

const hkClass &BSTweenerModifier::staticClass() {
    return BSTweenerModifierClass;
}

static void finishLoadedObjectBSTweenerModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSTweenerModifier(f);
}

static void cleanupLoadedObjectBSTweenerModifier(void *p) {
    static_cast<BSTweenerModifier *>(p)->~BSTweenerModifier();
}

static const void *getVtableBSTweenerModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSTweenerModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSTweenerModifier(f);
    return u.pointer;
}

const hkTypeInfo BSTweenerModifierTypeInfo(
    "BSTweenerModifier",
    "!BSTweenerModifier",
    finishLoadedObjectBSTweenerModifier,
    cleanupLoadedObjectBSTweenerModifier,
    getVtableBSTweenerModifier(),
    sizeof(BSTweenerModifier));
