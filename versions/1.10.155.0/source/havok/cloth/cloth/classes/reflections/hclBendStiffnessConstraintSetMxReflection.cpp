#include "havok/cloth/cloth/constraint/bendstiffness/hclbendstiffnessconstraintsetmx.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclBendStiffnessConstraintSetMxClass;
extern const hkClass hclBendStiffnessConstraintSetMxBatchClass;
extern const hkClass hclBendStiffnessConstraintSetMxSingleClass;
extern const hkTypeInfo hclBendStiffnessConstraintSetMxBatchTypeInfo;
extern const hkTypeInfo hclBendStiffnessConstraintSetMxSingleTypeInfo;
extern const hkClass hclConstraintSetClass;
extern const hkTypeInfo hclBendStiffnessConstraintSetMxTypeInfo;

static const hkInternalClassMember hclBendStiffnessConstraintSetMx_BatchClass_Members[] = {
    {"weightsA", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Batch, m_weightsA), 0},
    {"weightsB", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Batch, m_weightsB), 0},
    {"weightsC", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Batch, m_weightsC), 0},
    {"weightsD", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Batch, m_weightsD), 0},
    {"bendStiffnesses", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Batch, m_bendStiffnesses), 0},
    {"restCurvatures", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Batch, m_restCurvatures), 0},
    {"invMassesA", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Batch, m_invMassesA), 0},
    {"invMassesB", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Batch, m_invMassesB), 0},
    {"invMassesC", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Batch, m_invMassesC), 0},
    {"invMassesD", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Batch, m_invMassesD), 0},
    {"particlesA", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Batch, m_particlesA), 0},
    {"particlesB", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Batch, m_particlesB), 0},
    {"particlesC", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Batch, m_particlesC), 0},
    {"particlesD", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Batch, m_particlesD), 0},
};

const hkClass hclBendStiffnessConstraintSetMxBatchClass(
    "hclBendStiffnessConstraintSetMxBatch",
    0,
    sizeof(hclBendStiffnessConstraintSetMx::Batch),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBendStiffnessConstraintSetMx_BatchClass_Members),
    14,
    0,
    0,
    0,
    0);

const hkClass &hclBendStiffnessConstraintSetMx::Batch::staticClass() {
    return hclBendStiffnessConstraintSetMxBatchClass;
}

static void cleanupLoadedObjecthclBendStiffnessConstraintSetMxBatch(void *p) {
    static_cast<hclBendStiffnessConstraintSetMx::Batch *>(p)->~Batch();
}

const hkTypeInfo hclBendStiffnessConstraintSetMxBatchTypeInfo(
    "hclBendStiffnessConstraintSetMxBatch",
    "!hclBendStiffnessConstraintSetMx::Batch",
    0,
    cleanupLoadedObjecthclBendStiffnessConstraintSetMxBatch,
    0,
    sizeof(hclBendStiffnessConstraintSetMx::Batch));

static const hkInternalClassMember hclBendStiffnessConstraintSetMx_SingleClass_Members[] = {
    {"weightA", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Single, m_weightA), 0},
    {"weightB", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Single, m_weightB), 0},
    {"weightC", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Single, m_weightC), 0},
    {"weightD", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Single, m_weightD), 0},
    {"bendStiffness", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Single, m_bendStiffness), 0},
    {"restCurvature", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Single, m_restCurvature), 0},
    {"invMassA", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Single, m_invMassA), 0},
    {"invMassB", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Single, m_invMassB), 0},
    {"invMassC", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Single, m_invMassC), 0},
    {"invMassD", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Single, m_invMassD), 0},
    {"particleA", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Single, m_particleA), 0},
    {"particleB", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Single, m_particleB), 0},
    {"particleC", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Single, m_particleC), 0},
    {"particleD", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx::Single, m_particleD), 0},
};

const hkClass hclBendStiffnessConstraintSetMxSingleClass(
    "hclBendStiffnessConstraintSetMxSingle",
    0,
    sizeof(hclBendStiffnessConstraintSetMx::Single),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBendStiffnessConstraintSetMx_SingleClass_Members),
    14,
    0,
    0,
    0,
    0);

const hkClass &hclBendStiffnessConstraintSetMx::Single::staticClass() {
    return hclBendStiffnessConstraintSetMxSingleClass;
}

static void cleanupLoadedObjecthclBendStiffnessConstraintSetMxSingle(void *p) {
    static_cast<hclBendStiffnessConstraintSetMx::Single *>(p)->~Single();
}

const hkTypeInfo hclBendStiffnessConstraintSetMxSingleTypeInfo(
    "hclBendStiffnessConstraintSetMxSingle",
    "!hclBendStiffnessConstraintSetMx::Single",
    0,
    cleanupLoadedObjecthclBendStiffnessConstraintSetMxSingle,
    0,
    sizeof(hclBendStiffnessConstraintSetMx::Single));

static const hkInternalClassMember hclBendStiffnessConstraintSetMxClass_Members[] = {
    {"batches", &hclBendStiffnessConstraintSetMxBatchClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx, m_batches), 0},
    {"singles", &hclBendStiffnessConstraintSetMxSingleClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx, m_singles), 0},
    {"useRestPoseConfig", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessConstraintSetMx, m_useRestPoseConfig), 0},
};

const hkClass hclBendStiffnessConstraintSetMxClass(
    "hclBendStiffnessConstraintSetMx",
    &hclConstraintSetClass,
    sizeof(hclBendStiffnessConstraintSetMx),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBendStiffnessConstraintSetMxClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclBendStiffnessConstraintSetMx::staticClass() {
    return hclBendStiffnessConstraintSetMxClass;
}

static void cleanupLoadedObjecthclBendStiffnessConstraintSetMx(void *p) {
    static_cast<hclBendStiffnessConstraintSetMx *>(p)->~hclBendStiffnessConstraintSetMx();
}

static const void *getVtablehclBendStiffnessConstraintSetMx() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclBendStiffnessConstraintSetMx)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclBendStiffnessConstraintSetMx(f);
    return u.pointer;
}

static void finishLoadedObjecthclBendStiffnessConstraintSetMx(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclBendStiffnessConstraintSetMx(f);
}

const hkTypeInfo hclBendStiffnessConstraintSetMxTypeInfo(
    "hclBendStiffnessConstraintSetMx",
    "!hclBendStiffnessConstraintSetMx",
    finishLoadedObjecthclBendStiffnessConstraintSetMx,
    cleanupLoadedObjecthclBendStiffnessConstraintSetMx,
    getVtablehclBendStiffnessConstraintSetMx(),
    sizeof(hclBendStiffnessConstraintSetMx));
