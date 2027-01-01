#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/character/hkbmirroredskeletoninfo.h"

extern const hkClass hkbMirroredSkeletonInfoClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbMirroredSkeletonInfoTypeInfo;

static const hkbRoleAttribute hkbMirroredSkeletonInfo_mirrorAxis_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NORMALIZED};
static const hkInternalCustomAttributes::Attribute hkbMirroredSkeletonInfo_mirrorAxis_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbMirroredSkeletonInfo_mirrorAxis_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbMirroredSkeletonInfo_mirrorAxis_Attributes = {hkbMirroredSkeletonInfo_mirrorAxis_AttributesList, 1};

static const hkInternalClassMember hkbMirroredSkeletonInfoClass_Members[] = {
    {"mirrorAxis", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbMirroredSkeletonInfo, m_mirrorAxis), &hkbMirroredSkeletonInfo_mirrorAxis_Attributes},
    {"bonePairMap", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkbMirroredSkeletonInfo, m_bonePairMap), 0},
    {"partitionPairMap", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkbMirroredSkeletonInfo, m_partitionPairMap), 0},
};

namespace {
struct hkbMirroredSkeletonInfo_DefaultStruct {
    int s_defaultOffsets[3];
    float m_mirrorAxis[4];
};
const hkbMirroredSkeletonInfo_DefaultStruct hkbMirroredSkeletonInfo_Default = {
    {HK_OFFSET_OF(hkbMirroredSkeletonInfo_DefaultStruct, m_mirrorAxis), -1, -1},
    {1.0f, 0.0f, 0.0f, 0.0f},
};
}  // namespace

const hkClass hkbMirroredSkeletonInfoClass(
    "hkbMirroredSkeletonInfo",
    &hkReferencedObjectClass,
    sizeof(hkbMirroredSkeletonInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbMirroredSkeletonInfoClass_Members),
    3,
    &hkbMirroredSkeletonInfo_Default,
    0,
    0,
    1);

const hkClass &hkbMirroredSkeletonInfo::staticClass() {
    return hkbMirroredSkeletonInfoClass;
}

static void finishLoadedObjecthkbMirroredSkeletonInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbMirroredSkeletonInfo(f);
}

static void cleanupLoadedObjecthkbMirroredSkeletonInfo(void *p) {
    static_cast<hkbMirroredSkeletonInfo *>(p)->~hkbMirroredSkeletonInfo();
}

static const void *getVtablehkbMirroredSkeletonInfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbMirroredSkeletonInfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbMirroredSkeletonInfo(f);
    return u.pointer;
}

const hkTypeInfo hkbMirroredSkeletonInfoTypeInfo(
    "hkbMirroredSkeletonInfo",
    "!hkbMirroredSkeletonInfo",
    finishLoadedObjecthkbMirroredSkeletonInfo,
    cleanupLoadedObjecthkbMirroredSkeletonInfo,
    getVtablehkbMirroredSkeletonInfo(),
    sizeof(hkbMirroredSkeletonInfo));
