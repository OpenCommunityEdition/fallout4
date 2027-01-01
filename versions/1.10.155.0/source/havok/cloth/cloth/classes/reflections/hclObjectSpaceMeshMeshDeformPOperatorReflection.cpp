#include "havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclobjectspacemeshmeshdeformpoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclObjectSpaceMeshMeshDeformPOperatorClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockPClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockUnpackedPClass;
extern const hkClass hclObjectSpaceMeshMeshDeformOperatorClass;

extern const hkTypeInfo hclObjectSpaceMeshMeshDeformPOperatorTypeInfo;

static const hkInternalClassMember hclObjectSpaceMeshMeshDeformPOperatorClass_Members[] = {
    {"localPs", &hclObjectSpaceDeformerLocalBlockPClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclObjectSpaceMeshMeshDeformPOperator, m_localPs), 0},
    {"localUnpackedPs", &hclObjectSpaceDeformerLocalBlockUnpackedPClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclObjectSpaceMeshMeshDeformPOperator, m_localUnpackedPs), 0},
};

const hkClass hclObjectSpaceMeshMeshDeformPOperatorClass(
    "hclObjectSpaceMeshMeshDeformPOperator",
    &hclObjectSpaceMeshMeshDeformOperatorClass,
    sizeof(hclObjectSpaceMeshMeshDeformPOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceMeshMeshDeformPOperatorClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hclObjectSpaceMeshMeshDeformPOperator::staticClass() {
    return hclObjectSpaceMeshMeshDeformPOperatorClass;
}

static void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPOperator(void *p) {
    static_cast<hclObjectSpaceMeshMeshDeformPOperator *>(p)->~hclObjectSpaceMeshMeshDeformPOperator();
}


