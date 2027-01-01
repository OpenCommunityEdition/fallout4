#include "havok/cloth/cloth/constraint/stretchlink/hclstretchlinkconstraintset.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclStretchLinkConstraintSetClass;
extern const hkClass hclStretchLinkConstraintSetLinkClass;
extern const hkTypeInfo hclStretchLinkConstraintSetLinkTypeInfo;
extern const hkClass hclConstraintSetClass;
extern const hkTypeInfo hclStretchLinkConstraintSetTypeInfo;

static const hkInternalClassMember hclStretchLinkConstraintSet_LinkClass_Members[] = {
    {"particleA", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStretchLinkConstraintSet::Link, m_particleA), 0},
    {"particleB", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStretchLinkConstraintSet::Link, m_particleB), 0},
    {"restLength", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStretchLinkConstraintSet::Link, m_restLength), 0},
    {"stiffness", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStretchLinkConstraintSet::Link, m_stiffness), 0},
};

const hkClass hclStretchLinkConstraintSetLinkClass(
    "hclStretchLinkConstraintSetLink",
    0,
    sizeof(hclStretchLinkConstraintSet::Link),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStretchLinkConstraintSet_LinkClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hclStretchLinkConstraintSet::Link::staticClass() {
    return hclStretchLinkConstraintSetLinkClass;
}

static void cleanupLoadedObjecthclStretchLinkConstraintSetLink(void *p) {
    static_cast<hclStretchLinkConstraintSet::Link *>(p)->~Link();
}

const hkTypeInfo hclStretchLinkConstraintSetLinkTypeInfo(
    "hclStretchLinkConstraintSetLink",
    "!hclStretchLinkConstraintSet::Link",
    0,
    cleanupLoadedObjecthclStretchLinkConstraintSetLink,
    0,
    sizeof(hclStretchLinkConstraintSet::Link));

static const hkInternalClassMember hclStretchLinkConstraintSetClass_Members[] = {
    {"links", &hclStretchLinkConstraintSetLinkClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclStretchLinkConstraintSet, m_links), 0},
};

const hkClass hclStretchLinkConstraintSetClass(
    "hclStretchLinkConstraintSet",
    &hclConstraintSetClass,
    sizeof(hclStretchLinkConstraintSet),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStretchLinkConstraintSetClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hclStretchLinkConstraintSet::staticClass() {
    return hclStretchLinkConstraintSetClass;
}

static void cleanupLoadedObjecthclStretchLinkConstraintSet(void *p) {
    static_cast<hclStretchLinkConstraintSet *>(p)->~hclStretchLinkConstraintSet();
}

static const void *getVtablehclStretchLinkConstraintSet() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclStretchLinkConstraintSet)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclStretchLinkConstraintSet(f);
    return u.pointer;
}

static void finishLoadedObjecthclStretchLinkConstraintSet(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclStretchLinkConstraintSet(f);
}

const hkTypeInfo hclStretchLinkConstraintSetTypeInfo(
    "hclStretchLinkConstraintSet",
    "!hclStretchLinkConstraintSet",
    finishLoadedObjecthclStretchLinkConstraintSet,
    cleanupLoadedObjecthclStretchLinkConstraintSet,
    getVtablehclStretchLinkConstraintSet(),
    sizeof(hclStretchLinkConstraintSet));
