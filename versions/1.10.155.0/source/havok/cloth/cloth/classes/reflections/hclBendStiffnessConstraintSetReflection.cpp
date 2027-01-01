#include "havok/cloth/cloth/constraint/bendstiffness/hclbendstiffnessconstraintset.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclBendStiffnessConstraintSetClass;
extern const hkClass hclBendStiffnessConstraintSetLinkClass;
extern const hkTypeInfo hclBendStiffnessConstraintSetLinkTypeInfo;
extern const hkClass hclConstraintSetClass;
extern const hkTypeInfo hclBendStiffnessConstraintSetTypeInfo;

static const hkInternalClassMember hclBendStiffnessConstraintSet_LinkClass_Members[] = {
    {"weightA", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSet::Link, m_weightA), 0},
    {"weightB", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSet::Link, m_weightB), 0},
    {"weightC", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSet::Link, m_weightC), 0},
    {"weightD", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSet::Link, m_weightD), 0},
    {"bendStiffness", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSet::Link, m_bendStiffness), 0},
    {"restCurvature", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSet::Link, m_restCurvature), 0},
    {"particleA", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSet::Link, m_particleA), 0},
    {"particleB", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSet::Link, m_particleB), 0},
    {"particleC", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSet::Link, m_particleC), 0},
    {"particleD", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSet::Link, m_particleD), 0},
};

const hkClass hclBendStiffnessConstraintSetLinkClass(
    "hclBendStiffnessConstraintSetLink",
    0,
    sizeof(hclBendStiffnessConstraintSet::Link),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBendStiffnessConstraintSet_LinkClass_Members),
    10,
    0,
    0,
    0,
    1);

const hkClass &hclBendStiffnessConstraintSet::Link::staticClass() {
    return hclBendStiffnessConstraintSetLinkClass;
}

static void cleanupLoadedObjecthclBendStiffnessConstraintSetLink(void *p) {
    static_cast<hclBendStiffnessConstraintSet::Link *>(p)->~Link();
}

const hkTypeInfo hclBendStiffnessConstraintSetLinkTypeInfo(
    "hclBendStiffnessConstraintSetLink",
    "!hclBendStiffnessConstraintSet::Link",
    0,
    cleanupLoadedObjecthclBendStiffnessConstraintSetLink,
    0,
    sizeof(hclBendStiffnessConstraintSet::Link));

static const hkInternalClassMember hclBendStiffnessConstraintSetClass_Members[] = {
    {"links", &hclBendStiffnessConstraintSetLinkClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSet, m_links), 0},
    {"useRestPoseConfig", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSet, m_useRestPoseConfig), 0},
};

const hkClass hclBendStiffnessConstraintSetClass(
    "hclBendStiffnessConstraintSet",
    &hclConstraintSetClass,
    sizeof(hclBendStiffnessConstraintSet),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBendStiffnessConstraintSetClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hclBendStiffnessConstraintSet::staticClass() {
    return hclBendStiffnessConstraintSetClass;
}

static void cleanupLoadedObjecthclBendStiffnessConstraintSet(void *p) {
    static_cast<hclBendStiffnessConstraintSet *>(p)->~hclBendStiffnessConstraintSet();
}

static const void *getVtablehclBendStiffnessConstraintSet() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclBendStiffnessConstraintSet)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclBendStiffnessConstraintSet(f);
    return u.pointer;
}

static void finishLoadedObjecthclBendStiffnessConstraintSet(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclBendStiffnessConstraintSet(f);
}

const hkTypeInfo hclBendStiffnessConstraintSetTypeInfo(
    "hclBendStiffnessConstraintSet",
    "!hclBendStiffnessConstraintSet",
    finishLoadedObjecthclBendStiffnessConstraintSet,
    cleanupLoadedObjecthclBendStiffnessConstraintSet,
    getVtablehclBendStiffnessConstraintSet(),
    sizeof(hclBendStiffnessConstraintSet));
