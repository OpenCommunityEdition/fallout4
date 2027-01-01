#include "havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclobjectspacemeshmeshdeformpnoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclObjectSpaceMeshMeshDeformPNOperatorClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockPNClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockUnpackedPNClass;
extern const hkClass hclObjectSpaceMeshMeshDeformOperatorClass;

extern const hkTypeInfo hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo;

static const hkInternalClassMember hclObjectSpaceMeshMeshDeformPNOperatorClass_Members[] = {
    {"localPNs", &hclObjectSpaceDeformerLocalBlockPNClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclObjectSpaceMeshMeshDeformPNOperator, m_localPNs), 0},
    {"localUnpackedPNs", &hclObjectSpaceDeformerLocalBlockUnpackedPNClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclObjectSpaceMeshMeshDeformPNOperator, m_localUnpackedPNs), 0},
};

const hkClass hclObjectSpaceMeshMeshDeformPNOperatorClass(
    "hclObjectSpaceMeshMeshDeformPNOperator",
    &hclObjectSpaceMeshMeshDeformOperatorClass,
    sizeof(hclObjectSpaceMeshMeshDeformPNOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceMeshMeshDeformPNOperatorClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hclObjectSpaceMeshMeshDeformPNOperator::staticClass() {
    return hclObjectSpaceMeshMeshDeformPNOperatorClass;
}

static void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator(void *p) {
    static_cast<hclObjectSpaceMeshMeshDeformPNOperator *>(p)->~hclObjectSpaceMeshMeshDeformPNOperator();
}


