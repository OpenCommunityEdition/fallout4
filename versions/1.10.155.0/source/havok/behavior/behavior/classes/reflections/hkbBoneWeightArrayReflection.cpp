#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/character/hkbboneweightarray.h"

extern const hkClass hkbBoneWeightArrayClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbBindableClass;
extern const hkTypeInfo hkbBoneWeightArrayTypeInfo;

static const hkDescriptionAttribute hkbBoneWeightArray_boneWeights_hkDescription = {"A weight for each bone. If the list is too short, missing bones are assumed to have weight 1."};
static const hkInternalCustomAttributes::Attribute hkbBoneWeightArray_boneWeights_AttributesList[] = {
    {"hk.Description", &hkbBoneWeightArray_boneWeights_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbBoneWeightArray_boneWeights_Attributes = {hkbBoneWeightArray_boneWeights_AttributesList, 1};

static const hkInternalClassMember hkbBoneWeightArrayClass_Members[] = {
    {"boneWeights", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkbBoneWeightArray, m_boneWeights), &hkbBoneWeightArray_boneWeights_Attributes},
};

const hkClass hkbBoneWeightArrayClass(
    "hkbBoneWeightArray",
    &hkbBindableClass,
    sizeof(hkbBoneWeightArray),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbBoneWeightArrayClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbBoneWeightArray::staticClass() {
    return hkbBoneWeightArrayClass;
}

static void cleanupLoadedObjecthkbBoneWeightArray(void *p) {
    static_cast<hkbBoneWeightArray *>(p)->~hkbBoneWeightArray();
}

static const void *getVtablehkbBoneWeightArray() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbBoneWeightArray)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbBoneWeightArray(f);
    return u.pointer;
}

static void finishLoadedObjecthkbBoneWeightArray(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbBoneWeightArray(f);
}

const hkTypeInfo hkbBoneWeightArrayTypeInfo(
    "hkbBoneWeightArray",
    "!hkbBoneWeightArray",
    finishLoadedObjecthkbBoneWeightArray,
    cleanupLoadedObjecthkbBoneWeightArray,
    getVtablehkbBoneWeightArray(),
    sizeof(hkbBoneWeightArray));
