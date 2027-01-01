#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/cloth/cloth/operator/meshbonedeform/hclsimplemeshbonedeformoperator.h"

extern const hkClass hclSimpleMeshBoneDeformOperatorClass;
extern const hkClass hclSimpleMeshBoneDeformOperatorTriangleBonePairClass;
extern const hkTypeInfo hclSimpleMeshBoneDeformOperatorTriangleBonePairTypeInfo;
extern const hkClass hclOperatorClass;
extern const hkTypeInfo hclSimpleMeshBoneDeformOperatorTypeInfo;

static const hkInternalClassMember hclSimpleMeshBoneDeformOperator_TriangleBonePairClass_Members[] = {
    {"boneOffset", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimpleMeshBoneDeformOperator::TriangleBonePair, m_boneOffset), 0},
    {"triangleOffset", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimpleMeshBoneDeformOperator::TriangleBonePair, m_triangleOffset), 0},
};

const hkClass hclSimpleMeshBoneDeformOperatorTriangleBonePairClass(
    "hclSimpleMeshBoneDeformOperatorTriangleBonePair",
    0,
    sizeof(hclSimpleMeshBoneDeformOperator::TriangleBonePair),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSimpleMeshBoneDeformOperator_TriangleBonePairClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclSimpleMeshBoneDeformOperator::TriangleBonePair::staticClass() {
    return hclSimpleMeshBoneDeformOperatorTriangleBonePairClass;
}

static void cleanupLoadedObjecthclSimpleMeshBoneDeformOperatorTriangleBonePair(void *p) {
    static_cast<hclSimpleMeshBoneDeformOperator::TriangleBonePair *>(p)->~TriangleBonePair();
}

const hkTypeInfo hclSimpleMeshBoneDeformOperatorTriangleBonePairTypeInfo(
    "hclSimpleMeshBoneDeformOperatorTriangleBonePair",
    "!hclSimpleMeshBoneDeformOperator::TriangleBonePair",
    0,
    cleanupLoadedObjecthclSimpleMeshBoneDeformOperatorTriangleBonePair,
    0,
    sizeof(hclSimpleMeshBoneDeformOperator::TriangleBonePair));

static const hkInternalClassMember hclSimpleMeshBoneDeformOperatorClass_Members[] = {
    {"inputBufferIdx", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimpleMeshBoneDeformOperator, m_inputBufferIdx), 0},
    {"outputTransformSetIdx", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimpleMeshBoneDeformOperator, m_outputTransformSetIdx), 0},
    {"triangleBonePairs", &hclSimpleMeshBoneDeformOperatorTriangleBonePairClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclSimpleMeshBoneDeformOperator, m_triangleBonePairs), 0},
    {"localBoneTransforms", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_MATRIX4, 0, 0, HK_OFFSET_OF(hclSimpleMeshBoneDeformOperator, m_localBoneTransforms), 0},
};

const hkClass hclSimpleMeshBoneDeformOperatorClass(
    "hclSimpleMeshBoneDeformOperator",
    &hclOperatorClass,
    sizeof(hclSimpleMeshBoneDeformOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSimpleMeshBoneDeformOperatorClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hclSimpleMeshBoneDeformOperator::staticClass() {
    return hclSimpleMeshBoneDeformOperatorClass;
}

static void cleanupLoadedObjecthclSimpleMeshBoneDeformOperator(void *p) {
    static_cast<hclSimpleMeshBoneDeformOperator *>(p)->~hclSimpleMeshBoneDeformOperator();
}

static const void *getVtablehclSimpleMeshBoneDeformOperator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclSimpleMeshBoneDeformOperator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclSimpleMeshBoneDeformOperator(f);
    return u.pointer;
}

static void finishLoadedObjecthclSimpleMeshBoneDeformOperator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclSimpleMeshBoneDeformOperator(f);
}

const hkTypeInfo hclSimpleMeshBoneDeformOperatorTypeInfo(
    "hclSimpleMeshBoneDeformOperator",
    "!hclSimpleMeshBoneDeformOperator",
    finishLoadedObjecthclSimpleMeshBoneDeformOperator,
    cleanupLoadedObjecthclSimpleMeshBoneDeformOperator,
    getVtablehclSimpleMeshBoneDeformOperator(),
    sizeof(hclSimpleMeshBoneDeformOperator));
