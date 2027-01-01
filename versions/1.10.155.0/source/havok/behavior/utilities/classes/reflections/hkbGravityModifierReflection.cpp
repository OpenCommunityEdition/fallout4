#include "havok/behavior/utilities/modifier/gravity/hkbgravitymodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbGravityModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbGravityModifierTypeInfo;

static const hkDescriptionAttribute hkbGravityModifier_initialVelocityInMS_hkDescription = {"The initial velocity of the world from model. X - character forward in model space , Y - character right in model space and Z - character up in model space."};
static const hkInternalCustomAttributes::Attribute hkbGravityModifier_initialVelocityInMS_AttributesList[] = {
    {"hk.Description", &hkbGravityModifier_initialVelocityInMS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbGravityModifier_initialVelocityInMS_Attributes = {hkbGravityModifier_initialVelocityInMS_AttributesList, 1};

static const hkRangeRealAttribute hkbGravityModifier_gravityConstant_hkRangeReal(-1000.0f, 1000.0f, -100.0f, 100.0f);
static const hkDescriptionAttribute hkbGravityModifier_gravityConstant_hkDescription = {"Gravity constant."};
static const hkInternalCustomAttributes::Attribute hkbGravityModifier_gravityConstant_AttributesList[] = {
    {"hk.RangeReal", &hkbGravityModifier_gravityConstant_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbGravityModifier_gravityConstant_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbGravityModifier_gravityConstant_Attributes = {hkbGravityModifier_gravityConstant_AttributesList, 2};

const hkInternalClassMember hkbGravityModifier::Members[] = {
    {"initialVelocityInMS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGravityModifier, m_initialVelocityInMS), &hkbGravityModifier_initialVelocityInMS_Attributes},
    {"gravityConstant", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGravityModifier, m_gravityConstant), &hkbGravityModifier_gravityConstant_Attributes},
    {"currentVelocityInMS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbGravityModifier, m_currentVelocityInMS), 0},
    {"secondsElapsed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbGravityModifier, m_secondsElapsed), 0},
};

namespace {
struct hkbGravityModifier_DefaultStruct {
    int s_defaultOffsets[4];
    float m_initialVelocityInMS[4];
    float m_gravityConstant;
};
const hkbGravityModifier_DefaultStruct hkbGravityModifier_Default = {
    {
        HK_OFFSET_OF(hkbGravityModifier_DefaultStruct, m_initialVelocityInMS), HK_OFFSET_OF(hkbGravityModifier_DefaultStruct,
        m_gravityConstant), -1, -1
    },
    {0.0f, 0.0f, 0.0f, 0.0f},
    9.8f,
};
}  // namespace

const hkClass hkbGravityModifierClass(
    "hkbGravityModifier",
    &hkbModifierClass,
    sizeof(hkbGravityModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbGravityModifier::Members),
    4,
    &hkbGravityModifier_Default,
    0,
    0,
    0);

const hkClass &hkbGravityModifier::staticClass() {
    return hkbGravityModifierClass;
}

static void finishLoadedObjecthkbGravityModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbGravityModifier(f);
}

static void cleanupLoadedObjecthkbGravityModifier(void *p) {
    static_cast<hkbGravityModifier *>(p)->~hkbGravityModifier();
}

static const void *getVtablehkbGravityModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbGravityModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbGravityModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbGravityModifierTypeInfo(
    "hkbGravityModifier",
    "!hkbGravityModifier",
    finishLoadedObjecthkbGravityModifier,
    cleanupLoadedObjecthkbGravityModifier,
    getVtablehkbGravityModifier(),
    sizeof(hkbGravityModifier));
