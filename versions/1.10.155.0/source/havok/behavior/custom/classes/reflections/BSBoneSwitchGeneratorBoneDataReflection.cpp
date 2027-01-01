#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/custom/generator/bsboneswitch/bsboneswitchgeneratorbonedata.h"

extern const hkClass BSBoneSwitchGeneratorBoneDataClass;
extern const hkClass hkbGeneratorClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbBoneWeightArrayClass;
extern const hkClass hkbBindableClass;
extern const hkTypeInfo BSBoneSwitchGeneratorBoneDataTypeInfo;

static const hkbRoleAttribute BSBoneSwitchGeneratorBoneData_spBoneWeight_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NOT_VARIABLE};
static const hkInternalCustomAttributes::Attribute BSBoneSwitchGeneratorBoneData_spBoneWeight_AttributesList[] = {
    {"hkb.RoleAttribute", &BSBoneSwitchGeneratorBoneData_spBoneWeight_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes BSBoneSwitchGeneratorBoneData_spBoneWeight_Attributes = {BSBoneSwitchGeneratorBoneData_spBoneWeight_AttributesList, 1};

static const hkInternalClassMember BSBoneSwitchGeneratorBoneDataClass_Members[] = {
    {"pGenerator", &hkbGeneratorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(BSBoneSwitchGeneratorBoneData, m_pGenerator), 0},
    {"spBoneWeight", &hkbBoneWeightArrayClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(BSBoneSwitchGeneratorBoneData, m_spBoneWeight), &BSBoneSwitchGeneratorBoneData_spBoneWeight_Attributes},
};

const hkClass BSBoneSwitchGeneratorBoneDataClass(
    "BSBoneSwitchGeneratorBoneData",
    &hkbBindableClass,
    sizeof(BSBoneSwitchGeneratorBoneData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSBoneSwitchGeneratorBoneDataClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &BSBoneSwitchGeneratorBoneData::staticClass() {
    return BSBoneSwitchGeneratorBoneDataClass;
}

static void finishLoadedObjectBSBoneSwitchGeneratorBoneData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSBoneSwitchGeneratorBoneData(f);
}

static void cleanupLoadedObjectBSBoneSwitchGeneratorBoneData(void *p) {
    static_cast<BSBoneSwitchGeneratorBoneData *>(p)->~BSBoneSwitchGeneratorBoneData();
}

static const void *getVtableBSBoneSwitchGeneratorBoneData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSBoneSwitchGeneratorBoneData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSBoneSwitchGeneratorBoneData(f);
    return u.pointer;
}

const hkTypeInfo BSBoneSwitchGeneratorBoneDataTypeInfo(
    "BSBoneSwitchGeneratorBoneData",
    "!BSBoneSwitchGeneratorBoneData",
    finishLoadedObjectBSBoneSwitchGeneratorBoneData,
    cleanupLoadedObjectBSBoneSwitchGeneratorBoneData,
    getVtableBSBoneSwitchGeneratorBoneData(),
    sizeof(BSBoneSwitchGeneratorBoneData));
