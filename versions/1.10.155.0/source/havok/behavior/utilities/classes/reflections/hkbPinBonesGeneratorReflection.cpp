#include "havok/behavior/utilities/generator/pinbones/hkbpinbonesgenerator.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbPinBonesGeneratorClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbGeneratorClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbBoneIndexArrayClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkTypeInfo hkbPinBonesGeneratorTypeInfo;

static const hkDescriptionAttribute hkbPinBonesGenerator_referenceFrameGenerator_hkDescription = {"The generator from which the reference frame of the pinned bone be computed."};
static const hkInternalCustomAttributes::Attribute hkbPinBonesGenerator_referenceFrameGenerator_AttributesList[] = {
    {"hk.Description", &hkbPinBonesGenerator_referenceFrameGenerator_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbPinBonesGenerator_referenceFrameGenerator_Attributes = {hkbPinBonesGenerator_referenceFrameGenerator_AttributesList, 1};

static const hkDescriptionAttribute hkbPinBonesGenerator_pinnedGenerator_hkDescription = {"The animation from this generator is pinned."};
static const hkInternalCustomAttributes::Attribute hkbPinBonesGenerator_pinnedGenerator_AttributesList[] = {
    {"hk.Description", &hkbPinBonesGenerator_pinnedGenerator_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbPinBonesGenerator_pinnedGenerator_Attributes = {hkbPinBonesGenerator_pinnedGenerator_AttributesList, 1};

static const hkbRoleAttribute hkbPinBonesGenerator_boneIndices_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NOT_VARIABLE};
static const hkDescriptionAttribute hkbPinBonesGenerator_boneIndices_hkDescription = {"The bones that will be pinned."};
static const hkInternalCustomAttributes::Attribute hkbPinBonesGenerator_boneIndices_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbPinBonesGenerator_boneIndices_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbPinBonesGenerator_boneIndices_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbPinBonesGenerator_boneIndices_Attributes = {hkbPinBonesGenerator_boneIndices_AttributesList, 2};

static const hkRangeRealAttribute hkbPinBonesGenerator_fraction_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbPinBonesGenerator_fraction_hkDescription = {"Fraction to pin the bones. Set this to 1 to completely pin the bones."};
static const hkInternalCustomAttributes::Attribute hkbPinBonesGenerator_fraction_AttributesList[] = {
    {"hk.RangeReal", &hkbPinBonesGenerator_fraction_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbPinBonesGenerator_fraction_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbPinBonesGenerator_fraction_Attributes = {hkbPinBonesGenerator_fraction_AttributesList, 2};

static const hkInternalClassMember hkbPinBonesGeneratorClass_Members[] = {
    {"referenceFrameGenerator", &hkbGeneratorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbPinBonesGenerator, m_referenceFrameGenerator), &hkbPinBonesGenerator_referenceFrameGenerator_Attributes},
    {"pinnedGenerator", &hkbGeneratorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbPinBonesGenerator, m_pinnedGenerator), &hkbPinBonesGenerator_pinnedGenerator_Attributes},
    {"boneIndices", &hkbBoneIndexArrayClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbPinBonesGenerator, m_boneIndices), &hkbPinBonesGenerator_boneIndices_Attributes},
    {"fraction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbPinBonesGenerator, m_fraction), &hkbPinBonesGenerator_fraction_Attributes},
};

namespace {
struct hkbPinBonesGenerator_DefaultStruct {
    int s_defaultOffsets[4];
};
const hkbPinBonesGenerator_DefaultStruct hkbPinBonesGenerator_Default = {
    {-1, -1, -1, -2},
};
}  // namespace

const hkClass hkbPinBonesGeneratorClass(
    "hkbPinBonesGenerator",
    &hkbGeneratorClass,
    sizeof(hkbPinBonesGenerator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbPinBonesGeneratorClass_Members),
    4,
    &hkbPinBonesGenerator_Default,
    0,
    0,
    0);

const hkClass &hkbPinBonesGenerator::staticClass() {
    return hkbPinBonesGeneratorClass;
}

static void finishLoadedObjecthkbPinBonesGenerator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbPinBonesGenerator(f);
}

static void cleanupLoadedObjecthkbPinBonesGenerator(void *p) {
    static_cast<hkbPinBonesGenerator *>(p)->~hkbPinBonesGenerator();
}

static const void *getVtablehkbPinBonesGenerator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbPinBonesGenerator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbPinBonesGenerator(f);
    return u.pointer;
}

const hkTypeInfo hkbPinBonesGeneratorTypeInfo(
    "hkbPinBonesGenerator",
    "!hkbPinBonesGenerator",
    finishLoadedObjecthkbPinBonesGenerator,
    cleanupLoadedObjecthkbPinBonesGenerator,
    getVtablehkbPinBonesGenerator(),
    sizeof(hkbPinBonesGenerator));
