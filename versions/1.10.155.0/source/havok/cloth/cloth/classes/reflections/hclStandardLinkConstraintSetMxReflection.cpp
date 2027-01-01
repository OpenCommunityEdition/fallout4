#include "havok/cloth/cloth/constraint/standardlink/hclstandardlinkconstraintsetmx.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclStandardLinkConstraintSetMxClass;
extern const hkClass hclStandardLinkConstraintSetMxBatchClass;
extern const hkClass hclStandardLinkConstraintSetMxSingleClass;
extern const hkTypeInfo hclStandardLinkConstraintSetMxBatchTypeInfo;
extern const hkTypeInfo hclStandardLinkConstraintSetMxSingleTypeInfo;
extern const hkClass hclConstraintSetClass;
extern const hkTypeInfo hclStandardLinkConstraintSetMxTypeInfo;

static const hkInternalClassMember hclStandardLinkConstraintSetMx_BatchClass_Members[] = {
    {"restLengths", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclStandardLinkConstraintSetMx::Batch, m_restLengths), 0},
    {"stiffnessesA", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclStandardLinkConstraintSetMx::Batch, m_stiffnessesA), 0},
    {"stiffnessesB", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclStandardLinkConstraintSetMx::Batch, m_stiffnessesB), 0},
    {"particlesA", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclStandardLinkConstraintSetMx::Batch, m_particlesA), 0},
    {"particlesB", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclStandardLinkConstraintSetMx::Batch, m_particlesB), 0},
};

const hkClass hclStandardLinkConstraintSetMxBatchClass(
    "hclStandardLinkConstraintSetMxBatch",
    0,
    sizeof(hclStandardLinkConstraintSetMx::Batch),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStandardLinkConstraintSetMx_BatchClass_Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hclStandardLinkConstraintSetMx::Batch::staticClass() {
    return hclStandardLinkConstraintSetMxBatchClass;
}

static void cleanupLoadedObjecthclStandardLinkConstraintSetMxBatch(void *p) {
    static_cast<hclStandardLinkConstraintSetMx::Batch *>(p)->~Batch();
}

const hkTypeInfo hclStandardLinkConstraintSetMxBatchTypeInfo(
    "hclStandardLinkConstraintSetMxBatch",
    "!hclStandardLinkConstraintSetMx::Batch",
    0,
    cleanupLoadedObjecthclStandardLinkConstraintSetMxBatch,
    0,
    sizeof(hclStandardLinkConstraintSetMx::Batch));

static const hkInternalClassMember hclStandardLinkConstraintSetMx_SingleClass_Members[] = {
    {"restLength", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStandardLinkConstraintSetMx::Single, m_restLength), 0},
    {"stiffnessA", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStandardLinkConstraintSetMx::Single, m_stiffnessA), 0},
    {"stiffnessB", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStandardLinkConstraintSetMx::Single, m_stiffnessB), 0},
    {"particleA", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStandardLinkConstraintSetMx::Single, m_particleA), 0},
    {"particleB", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStandardLinkConstraintSetMx::Single, m_particleB), 0},
};

const hkClass hclStandardLinkConstraintSetMxSingleClass(
    "hclStandardLinkConstraintSetMxSingle",
    0,
    sizeof(hclStandardLinkConstraintSetMx::Single),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStandardLinkConstraintSetMx_SingleClass_Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hclStandardLinkConstraintSetMx::Single::staticClass() {
    return hclStandardLinkConstraintSetMxSingleClass;
}

static void cleanupLoadedObjecthclStandardLinkConstraintSetMxSingle(void *p) {
    static_cast<hclStandardLinkConstraintSetMx::Single *>(p)->~Single();
}

const hkTypeInfo hclStandardLinkConstraintSetMxSingleTypeInfo(
    "hclStandardLinkConstraintSetMxSingle",
    "!hclStandardLinkConstraintSetMx::Single",
    0,
    cleanupLoadedObjecthclStandardLinkConstraintSetMxSingle,
    0,
    sizeof(hclStandardLinkConstraintSetMx::Single));

static const hkInternalClassMember hclStandardLinkConstraintSetMxClass_Members[] = {
    {"batches", &hclStandardLinkConstraintSetMxBatchClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclStandardLinkConstraintSetMx, m_batches), 0},
    {"singles", &hclStandardLinkConstraintSetMxSingleClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclStandardLinkConstraintSetMx, m_singles), 0},
};

const hkClass hclStandardLinkConstraintSetMxClass(
    "hclStandardLinkConstraintSetMx",
    &hclConstraintSetClass,
    sizeof(hclStandardLinkConstraintSetMx),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStandardLinkConstraintSetMxClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclStandardLinkConstraintSetMx::staticClass() {
    return hclStandardLinkConstraintSetMxClass;
}

static void cleanupLoadedObjecthclStandardLinkConstraintSetMx(void *p) {
    static_cast<hclStandardLinkConstraintSetMx *>(p)->~hclStandardLinkConstraintSetMx();
}

static const void *getVtablehclStandardLinkConstraintSetMx() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclStandardLinkConstraintSetMx)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclStandardLinkConstraintSetMx(f);
    return u.pointer;
}

static void finishLoadedObjecthclStandardLinkConstraintSetMx(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclStandardLinkConstraintSetMx(f);
}

const hkTypeInfo hclStandardLinkConstraintSetMxTypeInfo(
    "hclStandardLinkConstraintSetMx",
    "!hclStandardLinkConstraintSetMx",
    finishLoadedObjecthclStandardLinkConstraintSetMx,
    cleanupLoadedObjecthclStandardLinkConstraintSetMx,
    getVtablehclStandardLinkConstraintSetMx(),
    sizeof(hclStandardLinkConstraintSetMx));
