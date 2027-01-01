#include "havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformpntoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclBoneSpaceMeshMeshDeformPNTOperatorClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockPNTClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockUnpackedPNTClass;
extern const hkClass hclBoneSpaceMeshMeshDeformOperatorClass;

extern const hkTypeInfo hclBoneSpaceMeshMeshDeformPNTOperatorTypeInfo;

static const hkInternalClassMember hclBoneSpaceMeshMeshDeformPNTOperatorClass_Members[] = {
    {"localPNTs", &hclBoneSpaceDeformerLocalBlockPNTClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBoneSpaceMeshMeshDeformPNTOperator, m_localPNTs), 0},
    {"localUnpackedPNTs", &hclBoneSpaceDeformerLocalBlockUnpackedPNTClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBoneSpaceMeshMeshDeformPNTOperator, m_localUnpackedPNTs), 0},
};

const hkClass hclBoneSpaceMeshMeshDeformPNTOperatorClass(
    "hclBoneSpaceMeshMeshDeformPNTOperator",
    &hclBoneSpaceMeshMeshDeformOperatorClass,
    sizeof(hclBoneSpaceMeshMeshDeformPNTOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceMeshMeshDeformPNTOperatorClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hclBoneSpaceMeshMeshDeformPNTOperator::staticClass() {
    return hclBoneSpaceMeshMeshDeformPNTOperatorClass;
}

static void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator(void *p) {
    static_cast<hclBoneSpaceMeshMeshDeformPNTOperator *>(p)->~hclBoneSpaceMeshMeshDeformPNTOperator();
}


