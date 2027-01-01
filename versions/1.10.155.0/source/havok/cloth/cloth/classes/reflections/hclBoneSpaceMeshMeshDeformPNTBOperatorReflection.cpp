#include "havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformpntboperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclBoneSpaceMeshMeshDeformPNTBOperatorClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockPNTBClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockUnpackedPNTBClass;
extern const hkClass hclBoneSpaceMeshMeshDeformOperatorClass;

extern const hkTypeInfo hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo;

static const hkInternalClassMember hclBoneSpaceMeshMeshDeformPNTBOperatorClass_Members[] = {
    {"localPNTBs", &hclBoneSpaceDeformerLocalBlockPNTBClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBoneSpaceMeshMeshDeformPNTBOperator, m_localPNTBs), 0},
    {"localUnpackedPNTBs", &hclBoneSpaceDeformerLocalBlockUnpackedPNTBClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBoneSpaceMeshMeshDeformPNTBOperator, m_localUnpackedPNTBs), 0},
};

const hkClass hclBoneSpaceMeshMeshDeformPNTBOperatorClass(
    "hclBoneSpaceMeshMeshDeformPNTBOperator",
    &hclBoneSpaceMeshMeshDeformOperatorClass,
    sizeof(hclBoneSpaceMeshMeshDeformPNTBOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceMeshMeshDeformPNTBOperatorClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hclBoneSpaceMeshMeshDeformPNTBOperator::staticClass() {
    return hclBoneSpaceMeshMeshDeformPNTBOperatorClass;
}

static void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator(void *p) {
    static_cast<hclBoneSpaceMeshMeshDeformPNTBOperator *>(p)->~hclBoneSpaceMeshMeshDeformPNTBOperator();
}


