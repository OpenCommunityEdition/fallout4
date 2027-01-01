#include "havok/cloth/cloth/constraint/bendlink/hclbendlinkconstraintset.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclBendLinkConstraintSetClass;
extern const hkClass hclBendLinkConstraintSetLinkClass;
extern const hkTypeInfo hclBendLinkConstraintSetLinkTypeInfo;
extern const hkClass hclConstraintSetClass;
extern const hkTypeInfo hclBendLinkConstraintSetTypeInfo;

static const hkInternalClassMember hclBendLinkConstraintSet_LinkClass_Members[] = {
    {"particleA", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendLinkConstraintSet::Link, m_particleA), 0},
    {"particleB", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendLinkConstraintSet::Link, m_particleB), 0},
    {"bendMinLength", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendLinkConstraintSet::Link, m_bendMinLength), 0},
    {"stretchMaxLength", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendLinkConstraintSet::Link, m_stretchMaxLength), 0},
    {"bendStiffness", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendLinkConstraintSet::Link, m_bendStiffness), 0},
    {"stretchStiffness", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendLinkConstraintSet::Link, m_stretchStiffness), 0},
};

const hkClass hclBendLinkConstraintSetLinkClass(
    "hclBendLinkConstraintSetLink",
    0,
    sizeof(hclBendLinkConstraintSet::Link),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBendLinkConstraintSet_LinkClass_Members),
    6,
    0,
    0,
    0,
    0);

const hkClass &hclBendLinkConstraintSet::Link::staticClass() {
    return hclBendLinkConstraintSetLinkClass;
}

static void cleanupLoadedObjecthclBendLinkConstraintSetLink(void *p) {
    static_cast<hclBendLinkConstraintSet::Link *>(p)->~Link();
}

const hkTypeInfo hclBendLinkConstraintSetLinkTypeInfo(
    "hclBendLinkConstraintSetLink",
    "!hclBendLinkConstraintSet::Link",
    0,
    cleanupLoadedObjecthclBendLinkConstraintSetLink,
    0,
    sizeof(hclBendLinkConstraintSet::Link));

static const hkInternalClassMember hclBendLinkConstraintSetClass_Members[] = {
    {"links", &hclBendLinkConstraintSetLinkClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBendLinkConstraintSet, m_links), 0},
};

const hkClass hclBendLinkConstraintSetClass(
    "hclBendLinkConstraintSet",
    &hclConstraintSetClass,
    sizeof(hclBendLinkConstraintSet),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBendLinkConstraintSetClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hclBendLinkConstraintSet::staticClass() {
    return hclBendLinkConstraintSetClass;
}

static void cleanupLoadedObjecthclBendLinkConstraintSet(void *p) {
    static_cast<hclBendLinkConstraintSet *>(p)->~hclBendLinkConstraintSet();
}

static const void *getVtablehclBendLinkConstraintSet() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclBendLinkConstraintSet)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclBendLinkConstraintSet(f);
    return u.pointer;
}

static void finishLoadedObjecthclBendLinkConstraintSet(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclBendLinkConstraintSet(f);
}

const hkTypeInfo hclBendLinkConstraintSetTypeInfo(
    "hclBendLinkConstraintSet",
    "!hclBendLinkConstraintSet",
    finishLoadedObjecthclBendLinkConstraintSet,
    cleanupLoadedObjecthclBendLinkConstraintSet,
    getVtablehclBendLinkConstraintSet(),
    sizeof(hclBendLinkConstraintSet));
