#include "havok/cloth/cloth/constraint/stretchlink/hclstretchlinkconstraintsetmx.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclStretchLinkConstraintSetMxClass;
extern const hkClass hclStretchLinkConstraintSetMxBatchClass;
extern const hkClass hclStretchLinkConstraintSetMxSingleClass;
extern const hkTypeInfo hclStretchLinkConstraintSetMxBatchTypeInfo;
extern const hkTypeInfo hclStretchLinkConstraintSetMxSingleTypeInfo;
extern const hkClass hclConstraintSetClass;
extern const hkTypeInfo hclStretchLinkConstraintSetMxTypeInfo;

static const hkInternalClassMember hclStretchLinkConstraintSetMx_BatchClass_Members[] = {
    {"restLengths", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclStretchLinkConstraintSetMx::Batch, m_restLengths), 0},
    {"stiffnesses", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclStretchLinkConstraintSetMx::Batch, m_stiffnesses), 0},
    {"particlesA", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclStretchLinkConstraintSetMx::Batch, m_particlesA), 0},
    {"particlesB", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclStretchLinkConstraintSetMx::Batch, m_particlesB), 0},
};

const hkClass hclStretchLinkConstraintSetMxBatchClass(
    "hclStretchLinkConstraintSetMxBatch",
    0,
    sizeof(hclStretchLinkConstraintSetMx::Batch),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStretchLinkConstraintSetMx_BatchClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hclStretchLinkConstraintSetMx::Batch::staticClass() {
    return hclStretchLinkConstraintSetMxBatchClass;
}

static void cleanupLoadedObjecthclStretchLinkConstraintSetMxBatch(void *p) {
    static_cast<hclStretchLinkConstraintSetMx::Batch *>(p)->~Batch();
}

const hkTypeInfo hclStretchLinkConstraintSetMxBatchTypeInfo(
    "hclStretchLinkConstraintSetMxBatch",
    "!hclStretchLinkConstraintSetMx::Batch",
    0,
    cleanupLoadedObjecthclStretchLinkConstraintSetMxBatch,
    0,
    sizeof(hclStretchLinkConstraintSetMx::Batch));

static const hkInternalClassMember hclStretchLinkConstraintSetMx_SingleClass_Members[] = {
    {"restLength", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStretchLinkConstraintSetMx::Single, m_restLength), 0},
    {"stiffness", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStretchLinkConstraintSetMx::Single, m_stiffness), 0},
    {"particleA", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStretchLinkConstraintSetMx::Single, m_particleA), 0},
    {"particleB", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStretchLinkConstraintSetMx::Single, m_particleB), 0},
};

const hkClass hclStretchLinkConstraintSetMxSingleClass(
    "hclStretchLinkConstraintSetMxSingle",
    0,
    sizeof(hclStretchLinkConstraintSetMx::Single),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStretchLinkConstraintSetMx_SingleClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hclStretchLinkConstraintSetMx::Single::staticClass() {
    return hclStretchLinkConstraintSetMxSingleClass;
}

static void cleanupLoadedObjecthclStretchLinkConstraintSetMxSingle(void *p) {
    static_cast<hclStretchLinkConstraintSetMx::Single *>(p)->~Single();
}

const hkTypeInfo hclStretchLinkConstraintSetMxSingleTypeInfo(
    "hclStretchLinkConstraintSetMxSingle",
    "!hclStretchLinkConstraintSetMx::Single",
    0,
    cleanupLoadedObjecthclStretchLinkConstraintSetMxSingle,
    0,
    sizeof(hclStretchLinkConstraintSetMx::Single));

static const hkInternalClassMember hclStretchLinkConstraintSetMxClass_Members[] = {
    {"batches", &hclStretchLinkConstraintSetMxBatchClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclStretchLinkConstraintSetMx, m_batches), 0},
    {"singles", &hclStretchLinkConstraintSetMxSingleClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclStretchLinkConstraintSetMx, m_singles), 0},
};

const hkClass hclStretchLinkConstraintSetMxClass(
    "hclStretchLinkConstraintSetMx",
    &hclConstraintSetClass,
    sizeof(hclStretchLinkConstraintSetMx),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStretchLinkConstraintSetMxClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclStretchLinkConstraintSetMx::staticClass() {
    return hclStretchLinkConstraintSetMxClass;
}

static void cleanupLoadedObjecthclStretchLinkConstraintSetMx(void *p) {
    static_cast<hclStretchLinkConstraintSetMx *>(p)->~hclStretchLinkConstraintSetMx();
}

static const void *getVtablehclStretchLinkConstraintSetMx() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclStretchLinkConstraintSetMx)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclStretchLinkConstraintSetMx(f);
    return u.pointer;
}

static void finishLoadedObjecthclStretchLinkConstraintSetMx(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclStretchLinkConstraintSetMx(f);
}

const hkTypeInfo hclStretchLinkConstraintSetMxTypeInfo(
    "hclStretchLinkConstraintSetMx",
    "!hclStretchLinkConstraintSetMx",
    finishLoadedObjecthclStretchLinkConstraintSetMx,
    cleanupLoadedObjecthclStretchLinkConstraintSetMx,
    getVtablehclStretchLinkConstraintSetMx(),
    sizeof(hclStretchLinkConstraintSetMx));
