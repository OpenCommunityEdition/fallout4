#include "havok/cloth/cloth/constraint/bendlink/hclbendlinkconstraintsetmx.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclBendLinkConstraintSetMxClass;
extern const hkClass hclBendLinkConstraintSetMxBatchClass;
extern const hkClass hclBendLinkConstraintSetMxSingleClass;
extern const hkTypeInfo hclBendLinkConstraintSetMxBatchTypeInfo;
extern const hkTypeInfo hclBendLinkConstraintSetMxSingleTypeInfo;
extern const hkClass hclConstraintSetClass;
extern const hkTypeInfo hclBendLinkConstraintSetMxTypeInfo;

static const hkInternalClassMember hclBendLinkConstraintSetMx_BatchClass_Members[] = {
    {"bendMinLengths", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBendLinkConstraintSetMx::Batch, m_bendMinLengths), 0},
    {"stretchMaxLengths", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBendLinkConstraintSetMx::Batch, m_stretchMaxLengths), 0},
    {"stretchStiffnesses", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBendLinkConstraintSetMx::Batch, m_stretchStiffnesses), 0},
    {"bendStiffnesses", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBendLinkConstraintSetMx::Batch, m_bendStiffnesses), 0},
    {"invMassesA", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBendLinkConstraintSetMx::Batch, m_invMassesA), 0},
    {"invMassesB", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBendLinkConstraintSetMx::Batch, m_invMassesB), 0},
    {"particlesA", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBendLinkConstraintSetMx::Batch, m_particlesA), 0},
    {"particlesB", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBendLinkConstraintSetMx::Batch, m_particlesB), 0},
};

const hkClass hclBendLinkConstraintSetMxBatchClass(
    "hclBendLinkConstraintSetMxBatch",
    0,
    sizeof(hclBendLinkConstraintSetMx::Batch),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBendLinkConstraintSetMx_BatchClass_Members),
    8,
    0,
    0,
    0,
    0);

const hkClass &hclBendLinkConstraintSetMx::Batch::staticClass() {
    return hclBendLinkConstraintSetMxBatchClass;
}

static void cleanupLoadedObjecthclBendLinkConstraintSetMxBatch(void *p) {
    static_cast<hclBendLinkConstraintSetMx::Batch *>(p)->~Batch();
}

const hkTypeInfo hclBendLinkConstraintSetMxBatchTypeInfo(
    "hclBendLinkConstraintSetMxBatch",
    "!hclBendLinkConstraintSetMx::Batch",
    0,
    cleanupLoadedObjecthclBendLinkConstraintSetMxBatch,
    0,
    sizeof(hclBendLinkConstraintSetMx::Batch));

static const hkInternalClassMember hclBendLinkConstraintSetMx_SingleClass_Members[] = {
    {"bendMinLength", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendLinkConstraintSetMx::Single, m_bendMinLength), 0},
    {"stretchMaxLength", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendLinkConstraintSetMx::Single, m_stretchMaxLength), 0},
    {"stretchStiffness", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendLinkConstraintSetMx::Single, m_stretchStiffness), 0},
    {"bendStiffness", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendLinkConstraintSetMx::Single, m_bendStiffness), 0},
    {"invMassA", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendLinkConstraintSetMx::Single, m_invMassA), 0},
    {"invMassB", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendLinkConstraintSetMx::Single, m_invMassB), 0},
    {"particleA", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendLinkConstraintSetMx::Single, m_particleA), 0},
    {"particleB", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendLinkConstraintSetMx::Single, m_particleB), 0},
};

const hkClass hclBendLinkConstraintSetMxSingleClass(
    "hclBendLinkConstraintSetMxSingle",
    0,
    sizeof(hclBendLinkConstraintSetMx::Single),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBendLinkConstraintSetMx_SingleClass_Members),
    8,
    0,
    0,
    0,
    0);

const hkClass &hclBendLinkConstraintSetMx::Single::staticClass() {
    return hclBendLinkConstraintSetMxSingleClass;
}

static void cleanupLoadedObjecthclBendLinkConstraintSetMxSingle(void *p) {
    static_cast<hclBendLinkConstraintSetMx::Single *>(p)->~Single();
}

const hkTypeInfo hclBendLinkConstraintSetMxSingleTypeInfo(
    "hclBendLinkConstraintSetMxSingle",
    "!hclBendLinkConstraintSetMx::Single",
    0,
    cleanupLoadedObjecthclBendLinkConstraintSetMxSingle,
    0,
    sizeof(hclBendLinkConstraintSetMx::Single));

static const hkInternalClassMember hclBendLinkConstraintSetMxClass_Members[] = {
    {"batches", &hclBendLinkConstraintSetMxBatchClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBendLinkConstraintSetMx, m_batches), 0},
    {"singles", &hclBendLinkConstraintSetMxSingleClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBendLinkConstraintSetMx, m_singles), 0},
};

const hkClass hclBendLinkConstraintSetMxClass(
    "hclBendLinkConstraintSetMx",
    &hclConstraintSetClass,
    sizeof(hclBendLinkConstraintSetMx),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBendLinkConstraintSetMxClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclBendLinkConstraintSetMx::staticClass() {
    return hclBendLinkConstraintSetMxClass;
}

static void cleanupLoadedObjecthclBendLinkConstraintSetMx(void *p) {
    static_cast<hclBendLinkConstraintSetMx *>(p)->~hclBendLinkConstraintSetMx();
}

static const void *getVtablehclBendLinkConstraintSetMx() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclBendLinkConstraintSetMx)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclBendLinkConstraintSetMx(f);
    return u.pointer;
}

static void finishLoadedObjecthclBendLinkConstraintSetMx(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclBendLinkConstraintSetMx(f);
}

const hkTypeInfo hclBendLinkConstraintSetMxTypeInfo(
    "hclBendLinkConstraintSetMx",
    "!hclBendLinkConstraintSetMx",
    finishLoadedObjecthclBendLinkConstraintSetMx,
    cleanupLoadedObjecthclBendLinkConstraintSetMx,
    getVtablehclBendLinkConstraintSetMx(),
    sizeof(hclBendLinkConstraintSetMx));
