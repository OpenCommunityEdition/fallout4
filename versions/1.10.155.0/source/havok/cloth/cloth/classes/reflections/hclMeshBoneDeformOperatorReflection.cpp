#include "havok/cloth/cloth/operator/meshbonedeform/hclmeshbonedeformoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclMeshBoneDeformOperatorClass;
extern const hkClass hclMeshBoneDeformOperatorTriangleBonePairClass;
extern const hkTypeInfo hclMeshBoneDeformOperatorTriangleBonePairTypeInfo;
extern const hkClass hclOperatorClass;
extern const hkTypeInfo hclMeshBoneDeformOperatorTypeInfo;

static const hkInternalClassMember hclMeshBoneDeformOperator_TriangleBonePairClass_Members[] = {
    {"localBoneTransform", 0, 0, hkClassMember::TYPE_MATRIX4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshBoneDeformOperator::TriangleBonePair, m_localBoneTransform), 0},
    {"weight", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshBoneDeformOperator::TriangleBonePair, m_weight), 0},
    {"triangleIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshBoneDeformOperator::TriangleBonePair, m_triangleIndex), 0},
};

const hkClass hclMeshBoneDeformOperatorTriangleBonePairClass(
    "hclMeshBoneDeformOperatorTriangleBonePair",
    0,
    sizeof(hclMeshBoneDeformOperator::TriangleBonePair),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclMeshBoneDeformOperator_TriangleBonePairClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclMeshBoneDeformOperator::TriangleBonePair::staticClass() {
    return hclMeshBoneDeformOperatorTriangleBonePairClass;
}

static void cleanupLoadedObjecthclMeshBoneDeformOperatorTriangleBonePair(void *p) {
    static_cast<hclMeshBoneDeformOperator::TriangleBonePair *>(p)->~TriangleBonePair();
}

const hkTypeInfo hclMeshBoneDeformOperatorTriangleBonePairTypeInfo(
    "hclMeshBoneDeformOperatorTriangleBonePair",
    "!hclMeshBoneDeformOperator::TriangleBonePair",
    0,
    cleanupLoadedObjecthclMeshBoneDeformOperatorTriangleBonePair,
    0,
    sizeof(hclMeshBoneDeformOperator::TriangleBonePair));

static const hkInternalClassMember hclMeshBoneDeformOperatorClass_Members[] = {
    {"inputBufferIdx", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshBoneDeformOperator, m_inputBufferIdx), 0},
    {"outputTransformSetIdx", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshBoneDeformOperator, m_outputTransformSetIdx), 0},
    {"triangleBonePairs", &hclMeshBoneDeformOperatorTriangleBonePairClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclMeshBoneDeformOperator, m_triangleBonePairs), 0},
    {"triangleBoneStartForBone", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hclMeshBoneDeformOperator, m_triangleBoneStartForBone), 0},
};

const hkClass hclMeshBoneDeformOperatorClass(
    "hclMeshBoneDeformOperator",
    &hclOperatorClass,
    sizeof(hclMeshBoneDeformOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclMeshBoneDeformOperatorClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hclMeshBoneDeformOperator::staticClass() {
    return hclMeshBoneDeformOperatorClass;
}

static void cleanupLoadedObjecthclMeshBoneDeformOperator(void *p) {
    static_cast<hclMeshBoneDeformOperator *>(p)->~hclMeshBoneDeformOperator();
}

static const void *getVtablehclMeshBoneDeformOperator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclMeshBoneDeformOperator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclMeshBoneDeformOperator(f);
    return u.pointer;
}

static void finishLoadedObjecthclMeshBoneDeformOperator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclMeshBoneDeformOperator(f);
}

const hkTypeInfo hclMeshBoneDeformOperatorTypeInfo(
    "hclMeshBoneDeformOperator",
    "!hclMeshBoneDeformOperator",
    finishLoadedObjecthclMeshBoneDeformOperator,
    cleanupLoadedObjecthclMeshBoneDeformOperator,
    getVtablehclMeshBoneDeformOperator(),
    sizeof(hclMeshBoneDeformOperator));
