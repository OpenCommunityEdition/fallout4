#include "havok/behavior/behavior/modifier/jiggler/hkbjigglergroup.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbJigglerGroupClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbBoneIndexArrayClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkbBindableClass;
extern const hkTypeInfo hkbJigglerGroupTypeInfo;

static const hkbRoleAttribute hkbJigglerGroup_boneIndices_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NOT_VARIABLE};
static const hkDescriptionAttribute hkbJigglerGroup_boneIndices_hkDescription = {"The bones that will be jiggled in this group."};
static const hkInternalCustomAttributes::Attribute hkbJigglerGroup_boneIndices_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbJigglerGroup_boneIndices_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbJigglerGroup_boneIndices_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbJigglerGroup_boneIndices_Attributes = {hkbJigglerGroup_boneIndices_AttributesList, 2};

static const hkRangeRealAttribute hkbJigglerGroup_mass_hkRangeReal(0.001f, 10000.0f, 0.001f, 100.0f);
static const hkDescriptionAttribute hkbJigglerGroup_mass_hkDescription = {"The mass of each jiggled bone point."};
static const hkInternalCustomAttributes::Attribute hkbJigglerGroup_mass_AttributesList[] = {
    {"hk.RangeReal", &hkbJigglerGroup_mass_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbJigglerGroup_mass_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbJigglerGroup_mass_Attributes = {hkbJigglerGroup_mass_AttributesList, 2};

static const hkRangeRealAttribute hkbJigglerGroup_stiffness_hkRangeReal(0.001f, 100000.0f, 0.001f, 1000.0f);
static const hkDescriptionAttribute hkbJigglerGroup_stiffness_hkDescription = {"The stiffness of the spring attaching each jiggled bone point to the animating skeleton.  Larger values will cause faster jiggles and more conformance to the incoming animation."};
static const hkInternalCustomAttributes::Attribute hkbJigglerGroup_stiffness_AttributesList[] = {
    {"hk.RangeReal", &hkbJigglerGroup_stiffness_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbJigglerGroup_stiffness_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbJigglerGroup_stiffness_Attributes = {hkbJigglerGroup_stiffness_AttributesList, 2};

static const hkRangeRealAttribute hkbJigglerGroup_damping_hkRangeReal(0.0f, 1000.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbJigglerGroup_damping_hkDescription = {"The damping of each spring.  Larger values will create slower, smoother motion."};
static const hkInternalCustomAttributes::Attribute hkbJigglerGroup_damping_AttributesList[] = {
    {"hk.RangeReal", &hkbJigglerGroup_damping_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbJigglerGroup_damping_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbJigglerGroup_damping_Attributes = {hkbJigglerGroup_damping_AttributesList, 2};

static const hkRangeRealAttribute hkbJigglerGroup_maxElongation_hkRangeReal(0.0f, 100.0f, 0.0f, 2.0f);
static const hkDescriptionAttribute hkbJigglerGroup_maxElongation_hkDescription = {"By what fraction of its original length the bone can stretch.  A value of 0 means that the bone cannot stretch at all.  A value of 1 means that it can stretch to twice its original length."};
static const hkInternalCustomAttributes::Attribute hkbJigglerGroup_maxElongation_AttributesList[] = {
    {"hk.RangeReal", &hkbJigglerGroup_maxElongation_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbJigglerGroup_maxElongation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbJigglerGroup_maxElongation_Attributes = {hkbJigglerGroup_maxElongation_AttributesList, 2};

static const hkRangeRealAttribute hkbJigglerGroup_maxCompression_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbJigglerGroup_maxCompression_hkDescription = {"By what fraction of its original length the bone can compress. A value of 0 means that it cannot shrink at all.  A value of 1 means that it can fully shrink to zero length."};
static const hkInternalCustomAttributes::Attribute hkbJigglerGroup_maxCompression_AttributesList[] = {
    {"hk.RangeReal", &hkbJigglerGroup_maxCompression_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbJigglerGroup_maxCompression_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbJigglerGroup_maxCompression_Attributes = {hkbJigglerGroup_maxCompression_AttributesList, 2};

static const hkDescriptionAttribute hkbJigglerGroup_propagateToChildren_hkDescription = {"The jiggling of the bone affects all its children when this is set to true."};
static const hkInternalCustomAttributes::Attribute hkbJigglerGroup_propagateToChildren_AttributesList[] = {
    {"hk.Description", &hkbJigglerGroup_propagateToChildren_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbJigglerGroup_propagateToChildren_Attributes = {hkbJigglerGroup_propagateToChildren_AttributesList, 1};

static const hkDescriptionAttribute hkbJigglerGroup_affectSiblings_hkDescription = {"The bone is jiggled by rotating its parent bone. The parent bone can have other children, siblings of the jiggled bone. If this is set to true then the rotation of the parent bone affects all its children. Otherwise it just affects the jiggled bone."};
static const hkInternalCustomAttributes::Attribute hkbJigglerGroup_affectSiblings_AttributesList[] = {
    {"hk.Description", &hkbJigglerGroup_affectSiblings_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbJigglerGroup_affectSiblings_Attributes = {hkbJigglerGroup_affectSiblings_AttributesList, 1};

static const hkDescriptionAttribute hkbJigglerGroup_rotateBonesForSkinning_hkDescription = {"If jiggling breaks skinning then this should be set to true."};
static const hkInternalCustomAttributes::Attribute hkbJigglerGroup_rotateBonesForSkinning_AttributesList[] = {
    {"hk.Description", &hkbJigglerGroup_rotateBonesForSkinning_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbJigglerGroup_rotateBonesForSkinning_Attributes = {hkbJigglerGroup_rotateBonesForSkinning_AttributesList, 1};

static const hkInternalClassMember hkbJigglerGroupClass_Members[] = {
    {"boneIndices", &hkbBoneIndexArrayClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbJigglerGroup, m_boneIndices), &hkbJigglerGroup_boneIndices_Attributes},
    {"mass", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbJigglerGroup, m_mass), &hkbJigglerGroup_mass_Attributes},
    {"stiffness", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbJigglerGroup, m_stiffness), &hkbJigglerGroup_stiffness_Attributes},
    {"damping", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbJigglerGroup, m_damping), &hkbJigglerGroup_damping_Attributes},
    {"maxElongation", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbJigglerGroup, m_maxElongation), &hkbJigglerGroup_maxElongation_Attributes},
    {"maxCompression", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbJigglerGroup, m_maxCompression), &hkbJigglerGroup_maxCompression_Attributes},
    {"propagateToChildren", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbJigglerGroup, m_propagateToChildren), &hkbJigglerGroup_propagateToChildren_Attributes},
    {"affectSiblings", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbJigglerGroup, m_affectSiblings), &hkbJigglerGroup_affectSiblings_Attributes},
    {"rotateBonesForSkinning", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbJigglerGroup, m_rotateBonesForSkinning), &hkbJigglerGroup_rotateBonesForSkinning_Attributes},
    {"pad", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 5, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbJigglerGroup, m_pad), 0},
};

namespace {
struct hkbJigglerGroup_DefaultStruct {
    int s_defaultOffsets[10];
    float m_mass;
    float m_stiffness;
    float m_damping;
    float m_maxElongation;
    float m_maxCompression;
    signed char m_propagateToChildren;
};
const hkbJigglerGroup_DefaultStruct hkbJigglerGroup_Default = {
    {
        -1, HK_OFFSET_OF(hkbJigglerGroup_DefaultStruct, m_mass), HK_OFFSET_OF(hkbJigglerGroup_DefaultStruct, m_stiffness),
        HK_OFFSET_OF(hkbJigglerGroup_DefaultStruct, m_damping), HK_OFFSET_OF(hkbJigglerGroup_DefaultStruct, m_maxElongation),
        HK_OFFSET_OF(hkbJigglerGroup_DefaultStruct, m_maxCompression), HK_OFFSET_OF(hkbJigglerGroup_DefaultStruct,
        m_propagateToChildren), -2, -2, -1
    },
    1.0f,
    100.0f,
    1.0f,
    1.0f,
    0.5f,
    1,
};
}  // namespace

const hkClass hkbJigglerGroupClass(
    "hkbJigglerGroup",
    &hkbBindableClass,
    sizeof(hkbJigglerGroup),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbJigglerGroupClass_Members),
    10,
    &hkbJigglerGroup_Default,
    0,
    0,
    1);

const hkClass &hkbJigglerGroup::staticClass() {
    return hkbJigglerGroupClass;
}

static void cleanupLoadedObjecthkbJigglerGroup(void *p) {
    static_cast<hkbJigglerGroup *>(p)->~hkbJigglerGroup();
}

static const void *getVtablehkbJigglerGroup() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbJigglerGroup)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbJigglerGroup(f);
    return u.pointer;
}

static void finishLoadedObjecthkbJigglerGroup(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbJigglerGroup(f);
}

const hkTypeInfo hkbJigglerGroupTypeInfo(
    "hkbJigglerGroup",
    "!hkbJigglerGroup",
    finishLoadedObjecthkbJigglerGroup,
    cleanupLoadedObjecthkbJigglerGroup,
    getVtablehkbJigglerGroup(),
    sizeof(hkbJigglerGroup));
