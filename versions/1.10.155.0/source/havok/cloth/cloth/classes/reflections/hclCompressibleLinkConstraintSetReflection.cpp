#include "havok/cloth/cloth/constraint/compressiblelink/hclcompressiblelinkconstraintset.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclCompressibleLinkConstraintSetClass;
extern const hkClass hclCompressibleLinkConstraintSetLinkClass;
extern const hkTypeInfo hclCompressibleLinkConstraintSetLinkTypeInfo;
extern const hkClass hclConstraintSetClass;
extern const hkTypeInfo hclCompressibleLinkConstraintSetTypeInfo;

static const hkInternalClassMember hclCompressibleLinkConstraintSet_LinkClass_Members[] = {
    {"particleA", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCompressibleLinkConstraintSet::Link, m_particleA), 0},
    {"particleB", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCompressibleLinkConstraintSet::Link, m_particleB), 0},
    {"restLength", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCompressibleLinkConstraintSet::Link, m_restLength), 0},
    {"compressionLength", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCompressibleLinkConstraintSet::Link, m_compressionLength), 0},
    {"stiffness", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCompressibleLinkConstraintSet::Link, m_stiffness), 0},
};

const hkClass hclCompressibleLinkConstraintSetLinkClass(
    "hclCompressibleLinkConstraintSetLink",
    0,
    sizeof(hclCompressibleLinkConstraintSet::Link),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclCompressibleLinkConstraintSet_LinkClass_Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hclCompressibleLinkConstraintSet::Link::staticClass() {
    return hclCompressibleLinkConstraintSetLinkClass;
}

static void cleanupLoadedObjecthclCompressibleLinkConstraintSetLink(void *p) {
    static_cast<hclCompressibleLinkConstraintSet::Link *>(p)->~Link();
}

const hkTypeInfo hclCompressibleLinkConstraintSetLinkTypeInfo(
    "hclCompressibleLinkConstraintSetLink",
    "!hclCompressibleLinkConstraintSet::Link",
    0,
    cleanupLoadedObjecthclCompressibleLinkConstraintSetLink,
    0,
    sizeof(hclCompressibleLinkConstraintSet::Link));

static const hkInternalClassMember hclCompressibleLinkConstraintSetClass_Members[] = {
    {"links", &hclCompressibleLinkConstraintSetLinkClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclCompressibleLinkConstraintSet, m_links), 0},
};

const hkClass hclCompressibleLinkConstraintSetClass(
    "hclCompressibleLinkConstraintSet",
    &hclConstraintSetClass,
    sizeof(hclCompressibleLinkConstraintSet),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclCompressibleLinkConstraintSetClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hclCompressibleLinkConstraintSet::staticClass() {
    return hclCompressibleLinkConstraintSetClass;
}

static void cleanupLoadedObjecthclCompressibleLinkConstraintSet(void *p) {
    static_cast<hclCompressibleLinkConstraintSet *>(p)->~hclCompressibleLinkConstraintSet();
}

static const void *getVtablehclCompressibleLinkConstraintSet() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclCompressibleLinkConstraintSet)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclCompressibleLinkConstraintSet(f);
    return u.pointer;
}

static void finishLoadedObjecthclCompressibleLinkConstraintSet(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclCompressibleLinkConstraintSet(f);
}

const hkTypeInfo hclCompressibleLinkConstraintSetTypeInfo(
    "hclCompressibleLinkConstraintSet",
    "!hclCompressibleLinkConstraintSet",
    finishLoadedObjecthclCompressibleLinkConstraintSet,
    cleanupLoadedObjecthclCompressibleLinkConstraintSet,
    getVtablehclCompressibleLinkConstraintSet(),
    sizeof(hclCompressibleLinkConstraintSet));
