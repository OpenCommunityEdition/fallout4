#include "havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclobjectspacemeshmeshdeformpntboperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclObjectSpaceMeshMeshDeformPNTBOperatorClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockPNTBClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockUnpackedPNTBClass;
extern const hkClass hclObjectSpaceMeshMeshDeformOperatorClass;

extern const hkTypeInfo hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo;

static const hkInternalClassMember hclObjectSpaceMeshMeshDeformPNTBOperatorClass_Members[] = {
    {"localPNTBs", &hclObjectSpaceDeformerLocalBlockPNTBClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclObjectSpaceMeshMeshDeformPNTBOperator, m_localPNTBs), 0},
    {"localUnpackedPNTBs", &hclObjectSpaceDeformerLocalBlockUnpackedPNTBClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclObjectSpaceMeshMeshDeformPNTBOperator, m_localUnpackedPNTBs), 0},
};

const hkClass hclObjectSpaceMeshMeshDeformPNTBOperatorClass(
    "hclObjectSpaceMeshMeshDeformPNTBOperator",
    &hclObjectSpaceMeshMeshDeformOperatorClass,
    sizeof(hclObjectSpaceMeshMeshDeformPNTBOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceMeshMeshDeformPNTBOperatorClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hclObjectSpaceMeshMeshDeformPNTBOperator::staticClass() {
    return hclObjectSpaceMeshMeshDeformPNTBOperatorClass;
}

static void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator(void *p) {
    static_cast<hclObjectSpaceMeshMeshDeformPNTBOperator *>(p)->~hclObjectSpaceMeshMeshDeformPNTBOperator();
}


