#include "havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformpnoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclBoneSpaceMeshMeshDeformPNOperatorClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockPNClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockUnpackedPNClass;
extern const hkClass hclBoneSpaceMeshMeshDeformOperatorClass;

extern const hkTypeInfo hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo;

static const hkInternalClassMember hclBoneSpaceMeshMeshDeformPNOperatorClass_Members[] = {
    {"localPNs", &hclBoneSpaceDeformerLocalBlockPNClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBoneSpaceMeshMeshDeformPNOperator, m_localPNs), 0},
    {"localUnpackedPNs", &hclBoneSpaceDeformerLocalBlockUnpackedPNClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBoneSpaceMeshMeshDeformPNOperator, m_localUnpackedPNs), 0},
};

const hkClass hclBoneSpaceMeshMeshDeformPNOperatorClass(
    "hclBoneSpaceMeshMeshDeformPNOperator",
    &hclBoneSpaceMeshMeshDeformOperatorClass,
    sizeof(hclBoneSpaceMeshMeshDeformPNOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceMeshMeshDeformPNOperatorClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hclBoneSpaceMeshMeshDeformPNOperator::staticClass() {
    return hclBoneSpaceMeshMeshDeformPNOperatorClass;
}

static void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator(void *p) {
    static_cast<hclBoneSpaceMeshMeshDeformPNOperator *>(p)->~hclBoneSpaceMeshMeshDeformPNOperator();
}


