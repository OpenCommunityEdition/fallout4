#include "havok/cloth/cloth/constraint/standardlink/hclstandardlinkconstraintset.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclStandardLinkConstraintSetClass;
extern const hkClass hclStandardLinkConstraintSetLinkClass;
extern const hkTypeInfo hclStandardLinkConstraintSetLinkTypeInfo;
extern const hkClass hclConstraintSetClass;
extern const hkTypeInfo hclStandardLinkConstraintSetTypeInfo;

static const hkInternalClassMember hclStandardLinkConstraintSet_LinkClass_Members[] = {
    {"particleA", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStandardLinkConstraintSet::Link, m_particleA), 0},
    {"particleB", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStandardLinkConstraintSet::Link, m_particleB), 0},
    {"restLength", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStandardLinkConstraintSet::Link, m_restLength), 0},
    {"stiffness", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStandardLinkConstraintSet::Link, m_stiffness), 0},
};

const hkClass hclStandardLinkConstraintSetLinkClass(
    "hclStandardLinkConstraintSetLink",
    0,
    sizeof(hclStandardLinkConstraintSet::Link),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStandardLinkConstraintSet_LinkClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hclStandardLinkConstraintSet::Link::staticClass() {
    return hclStandardLinkConstraintSetLinkClass;
}

static void cleanupLoadedObjecthclStandardLinkConstraintSetLink(void *p) {
    static_cast<hclStandardLinkConstraintSet::Link *>(p)->~Link();
}

const hkTypeInfo hclStandardLinkConstraintSetLinkTypeInfo(
    "hclStandardLinkConstraintSetLink",
    "!hclStandardLinkConstraintSet::Link",
    0,
    cleanupLoadedObjecthclStandardLinkConstraintSetLink,
    0,
    sizeof(hclStandardLinkConstraintSet::Link));

static const hkInternalClassMember hclStandardLinkConstraintSetClass_Members[] = {
    {"links", &hclStandardLinkConstraintSetLinkClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclStandardLinkConstraintSet, m_links), 0},
};

const hkClass hclStandardLinkConstraintSetClass(
    "hclStandardLinkConstraintSet",
    &hclConstraintSetClass,
    sizeof(hclStandardLinkConstraintSet),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStandardLinkConstraintSetClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hclStandardLinkConstraintSet::staticClass() {
    return hclStandardLinkConstraintSetClass;
}

static void cleanupLoadedObjecthclStandardLinkConstraintSet(void *p) {
    static_cast<hclStandardLinkConstraintSet *>(p)->~hclStandardLinkConstraintSet();
}

static const void *getVtablehclStandardLinkConstraintSet() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclStandardLinkConstraintSet)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclStandardLinkConstraintSet(f);
    return u.pointer;
}

static void finishLoadedObjecthclStandardLinkConstraintSet(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclStandardLinkConstraintSet(f);
}

const hkTypeInfo hclStandardLinkConstraintSetTypeInfo(
    "hclStandardLinkConstraintSet",
    "!hclStandardLinkConstraintSet",
    finishLoadedObjecthclStandardLinkConstraintSet,
    cleanupLoadedObjecthclStandardLinkConstraintSet,
    getVtablehclStandardLinkConstraintSet(),
    sizeof(hclStandardLinkConstraintSet));
