#include "havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclobjectspacemeshmeshdeformpntoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclObjectSpaceMeshMeshDeformPNTOperatorClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockPNTClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockUnpackedPNTClass;
extern const hkClass hclObjectSpaceMeshMeshDeformOperatorClass;

extern const hkTypeInfo hclObjectSpaceMeshMeshDeformPNTOperatorTypeInfo;

static const hkInternalClassMember hclObjectSpaceMeshMeshDeformPNTOperatorClass_Members[] = {
    {"localPNTs", &hclObjectSpaceDeformerLocalBlockPNTClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclObjectSpaceMeshMeshDeformPNTOperator, m_localPNTs), 0},
    {"localUnpackedPNTs", &hclObjectSpaceDeformerLocalBlockUnpackedPNTClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclObjectSpaceMeshMeshDeformPNTOperator, m_localUnpackedPNTs), 0},
};

const hkClass hclObjectSpaceMeshMeshDeformPNTOperatorClass(
    "hclObjectSpaceMeshMeshDeformPNTOperator",
    &hclObjectSpaceMeshMeshDeformOperatorClass,
    sizeof(hclObjectSpaceMeshMeshDeformPNTOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceMeshMeshDeformPNTOperatorClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hclObjectSpaceMeshMeshDeformPNTOperator::staticClass() {
    return hclObjectSpaceMeshMeshDeformPNTOperatorClass;
}

static void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator(void *p) {
    static_cast<hclObjectSpaceMeshMeshDeformPNTOperator *>(p)->~hclObjectSpaceMeshMeshDeformPNTOperator();
}


