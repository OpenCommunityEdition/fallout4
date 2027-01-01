#include "havok/cloth/cloth/constraint/compressiblelink/hclcompressiblelinkconstraintsetmx.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclCompressibleLinkConstraintSetMxClass;
extern const hkClass hclCompressibleLinkConstraintSetMxBatchClass;
extern const hkClass hclCompressibleLinkConstraintSetMxSingleClass;
extern const hkTypeInfo hclCompressibleLinkConstraintSetMxBatchTypeInfo;
extern const hkTypeInfo hclCompressibleLinkConstraintSetMxSingleTypeInfo;
extern const hkClass hclConstraintSetClass;
extern const hkTypeInfo hclCompressibleLinkConstraintSetMxTypeInfo;

static const hkInternalClassMember hclCompressibleLinkConstraintSetMx_BatchClass_Members[] = {
    {"restLengths", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclCompressibleLinkConstraintSetMx::Batch, m_restLengths), 0},
    {"compressionLengths", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclCompressibleLinkConstraintSetMx::Batch, m_compressionLengths), 0},
    {"stiffnessesA", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclCompressibleLinkConstraintSetMx::Batch, m_stiffnessesA), 0},
    {"stiffnessesB", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclCompressibleLinkConstraintSetMx::Batch, m_stiffnessesB), 0},
    {"particlesA", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclCompressibleLinkConstraintSetMx::Batch, m_particlesA), 0},
    {"particlesB", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclCompressibleLinkConstraintSetMx::Batch, m_particlesB), 0},
};

const hkClass hclCompressibleLinkConstraintSetMxBatchClass(
    "hclCompressibleLinkConstraintSetMxBatch",
    0,
    sizeof(hclCompressibleLinkConstraintSetMx::Batch),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclCompressibleLinkConstraintSetMx_BatchClass_Members),
    6,
    0,
    0,
    0,
    0);

const hkClass &hclCompressibleLinkConstraintSetMx::Batch::staticClass() {
    return hclCompressibleLinkConstraintSetMxBatchClass;
}

static void cleanupLoadedObjecthclCompressibleLinkConstraintSetMxBatch(void *p) {
    static_cast<hclCompressibleLinkConstraintSetMx::Batch *>(p)->~Batch();
}

const hkTypeInfo hclCompressibleLinkConstraintSetMxBatchTypeInfo(
    "hclCompressibleLinkConstraintSetMxBatch",
    "!hclCompressibleLinkConstraintSetMx::Batch",
    0,
    cleanupLoadedObjecthclCompressibleLinkConstraintSetMxBatch,
    0,
    sizeof(hclCompressibleLinkConstraintSetMx::Batch));

static const hkInternalClassMember hclCompressibleLinkConstraintSetMx_SingleClass_Members[] = {
    {"restLength", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCompressibleLinkConstraintSetMx::Single, m_restLength), 0},
    {"compressionLength", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCompressibleLinkConstraintSetMx::Single, m_compressionLength), 0},
    {"stiffnessA", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCompressibleLinkConstraintSetMx::Single, m_stiffnessA), 0},
    {"stiffnessB", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCompressibleLinkConstraintSetMx::Single, m_stiffnessB), 0},
    {"particleA", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCompressibleLinkConstraintSetMx::Single, m_particleA), 0},
    {"particleB", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCompressibleLinkConstraintSetMx::Single, m_particleB), 0},
};

const hkClass hclCompressibleLinkConstraintSetMxSingleClass(
    "hclCompressibleLinkConstraintSetMxSingle",
    0,
    sizeof(hclCompressibleLinkConstraintSetMx::Single),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclCompressibleLinkConstraintSetMx_SingleClass_Members),
    6,
    0,
    0,
    0,
    0);

const hkClass &hclCompressibleLinkConstraintSetMx::Single::staticClass() {
    return hclCompressibleLinkConstraintSetMxSingleClass;
}

static void cleanupLoadedObjecthclCompressibleLinkConstraintSetMxSingle(void *p) {
    static_cast<hclCompressibleLinkConstraintSetMx::Single *>(p)->~Single();
}

const hkTypeInfo hclCompressibleLinkConstraintSetMxSingleTypeInfo(
    "hclCompressibleLinkConstraintSetMxSingle",
    "!hclCompressibleLinkConstraintSetMx::Single",
    0,
    cleanupLoadedObjecthclCompressibleLinkConstraintSetMxSingle,
    0,
    sizeof(hclCompressibleLinkConstraintSetMx::Single));

static const hkInternalClassMember hclCompressibleLinkConstraintSetMxClass_Members[] = {
    {"batches", &hclCompressibleLinkConstraintSetMxBatchClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclCompressibleLinkConstraintSetMx, m_batches), 0},
    {"singles", &hclCompressibleLinkConstraintSetMxSingleClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclCompressibleLinkConstraintSetMx, m_singles), 0},
};

const hkClass hclCompressibleLinkConstraintSetMxClass(
    "hclCompressibleLinkConstraintSetMx",
    &hclConstraintSetClass,
    sizeof(hclCompressibleLinkConstraintSetMx),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclCompressibleLinkConstraintSetMxClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclCompressibleLinkConstraintSetMx::staticClass() {
    return hclCompressibleLinkConstraintSetMxClass;
}

static void cleanupLoadedObjecthclCompressibleLinkConstraintSetMx(void *p) {
    static_cast<hclCompressibleLinkConstraintSetMx *>(p)->~hclCompressibleLinkConstraintSetMx();
}

static const void *getVtablehclCompressibleLinkConstraintSetMx() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclCompressibleLinkConstraintSetMx)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclCompressibleLinkConstraintSetMx(f);
    return u.pointer;
}

static void finishLoadedObjecthclCompressibleLinkConstraintSetMx(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclCompressibleLinkConstraintSetMx(f);
}

const hkTypeInfo hclCompressibleLinkConstraintSetMxTypeInfo(
    "hclCompressibleLinkConstraintSetMx",
    "!hclCompressibleLinkConstraintSetMx",
    finishLoadedObjecthclCompressibleLinkConstraintSetMx,
    cleanupLoadedObjecthclCompressibleLinkConstraintSetMx,
    getVtablehclCompressibleLinkConstraintSetMx(),
    sizeof(hclCompressibleLinkConstraintSetMx));
