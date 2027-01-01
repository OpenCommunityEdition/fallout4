#include "havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformpoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclBoneSpaceMeshMeshDeformPOperatorClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockPClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockUnpackedPClass;
extern const hkClass hclBoneSpaceMeshMeshDeformOperatorClass;

extern const hkTypeInfo hclBoneSpaceMeshMeshDeformPOperatorTypeInfo;

static const hkInternalClassMember hclBoneSpaceMeshMeshDeformPOperatorClass_Members[] = {
    {"localPs", &hclBoneSpaceDeformerLocalBlockPClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBoneSpaceMeshMeshDeformPOperator, m_localPs), 0},
    {"localUnpackedPs", &hclBoneSpaceDeformerLocalBlockUnpackedPClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBoneSpaceMeshMeshDeformPOperator, m_localUnpackedPs), 0},
};

const hkClass hclBoneSpaceMeshMeshDeformPOperatorClass(
    "hclBoneSpaceMeshMeshDeformPOperator",
    &hclBoneSpaceMeshMeshDeformOperatorClass,
    sizeof(hclBoneSpaceMeshMeshDeformPOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceMeshMeshDeformPOperatorClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hclBoneSpaceMeshMeshDeformPOperator::staticClass() {
    return hclBoneSpaceMeshMeshDeformPOperatorClass;
}

static void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPOperator(void *p) {
    static_cast<hclBoneSpaceMeshMeshDeformPOperator *>(p)->~hclBoneSpaceMeshMeshDeformPOperator();
}


