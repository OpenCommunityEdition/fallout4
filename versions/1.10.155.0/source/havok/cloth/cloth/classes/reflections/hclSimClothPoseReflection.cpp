#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothpose.h"

extern const hkClass hclSimClothPoseClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hclSimClothPoseTypeInfo;

static const hkInternalClassMember hclSimClothPoseClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothPose, m_name), 0},
    {"positions", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VECTOR4, 0, 0, HK_OFFSET_OF(hclSimClothPose, m_positions), 0},
};

const hkClass hclSimClothPoseClass(
    "hclSimClothPose",
    &hkReferencedObjectClass,
    sizeof(hclSimClothPose),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSimClothPoseClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclSimClothPose::staticClass() {
    return hclSimClothPoseClass;
}

static void finishLoadedObjecthclSimClothPose(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclSimClothPose(f);
}

static void cleanupLoadedObjecthclSimClothPose(void *p) {
    static_cast<hclSimClothPose *>(p)->~hclSimClothPose();
}

static const void *getVtablehclSimClothPose() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclSimClothPose)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclSimClothPose(f);
    return u.pointer;
}

const hkTypeInfo hclSimClothPoseTypeInfo(
    "hclSimClothPose",
    "!hclSimClothPose",
    finishLoadedObjecthclSimClothPose,
    cleanupLoadedObjecthclSimClothPose,
    getVtablehclSimClothPose(),
    sizeof(hclSimClothPose));
