#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/source/cloth/setup/setupmesh/hclsetupmeshsection.h"

extern const hkClass hclSetupMeshSectionTriangleClass;
extern hkClass hclSetupMeshSectionClass;

static const hkInternalClassMember hclSetupMeshSection_TriangleClass_Members[] = {
    {"indices", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 3, 0, HK_OFFSET_OF(hclSetupMeshSection::Triangle, m_indices), 0},
};

const hkClass hclSetupMeshSectionTriangleClass(
    "hclSetupMeshSectionTriangle",
    0,
    sizeof(hclSetupMeshSection::Triangle),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSetupMeshSection_TriangleClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hclSetupMeshSection::Triangle::staticClass() {
    return hclSetupMeshSectionTriangleClass;
}

const hkClass &hclSetupMeshSection::staticClass() {
    return hclSetupMeshSectionClass;
}
