#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/character/hkbboneindexarray.h"

extern const hkClass hkbBoneIndexArrayClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbBindableClass;
extern const hkTypeInfo hkbBoneIndexArrayTypeInfo;

static const hkbRoleAttribute hkbBoneIndexArray_boneIndices_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbBoneIndexArray_boneIndices_hkDescription = {"A list of bone indices."};
static const hkInternalCustomAttributes::Attribute hkbBoneIndexArray_boneIndices_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbBoneIndexArray_boneIndices_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbBoneIndexArray_boneIndices_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbBoneIndexArray_boneIndices_Attributes = {hkbBoneIndexArray_boneIndices_AttributesList, 2};

static const hkInternalClassMember hkbBoneIndexArrayClass_Members[] = {
    {"boneIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkbBoneIndexArray, m_boneIndices), &hkbBoneIndexArray_boneIndices_Attributes},
};

const hkClass hkbBoneIndexArrayClass(
    "hkbBoneIndexArray",
    &hkbBindableClass,
    sizeof(hkbBoneIndexArray),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbBoneIndexArrayClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbBoneIndexArray::staticClass() {
    return hkbBoneIndexArrayClass;
}

static void cleanupLoadedObjecthkbBoneIndexArray(void *p) {
    static_cast<hkbBoneIndexArray *>(p)->~hkbBoneIndexArray();
}

static const void *getVtablehkbBoneIndexArray() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbBoneIndexArray)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbBoneIndexArray(f);
    return u.pointer;
}

static void finishLoadedObjecthkbBoneIndexArray(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbBoneIndexArray(f);
}

const hkTypeInfo hkbBoneIndexArrayTypeInfo(
    "hkbBoneIndexArray",
    "!hkbBoneIndexArray",
    finishLoadedObjecthkbBoneIndexArray,
    cleanupLoadedObjecthkbBoneIndexArray,
    getVtablehkbBoneIndexArray(),
    sizeof(hkbBoneIndexArray));
