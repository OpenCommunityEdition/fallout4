#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/source/cloth/setup/setupmesh/hclsetupmesh.h"

extern const hkClass hclSetupMeshClass;
extern const hkClass hkReferencedObjectClass;

static const hkInternalClassEnumItem hclSetupMeshVertexChannelTypeEnumItems[] = {
    {0, "HCL_VERTEX_CHANNEL_INVALID"},
    {1, "HCL_VERTEX_CHANNEL_FLOAT"},
    {2, "HCL_VERTEX_CHANNEL_DISTANCE"},
    {3, "HCL_VERTEX_CHANNEL_ANGLE"},
    {4, "HCL_VERTEX_CHANNEL_SELECTION"},
};

static const hkInternalClassEnumItem hclSetupMeshTriangleChannelTypeEnumItems[] = {
    {0, "HCL_TRIANGLE_CHANNEL_INVALID"},
    {1, "HCL_TRIANGLE_CHANNEL_SELECTION"},
};

static const hkInternalClassEnumItem hclSetupMeshEdgeChannelTypeEnumItems[] = {
    {0, "HCL_EDGE_CHANNEL_INVALID"},
    {1, "HCL_EDGE_CHANNEL_SELECTION"},
};

static const hkInternalClassEnum hclSetupMeshEnums[] = {
    {"VertexChannelType", hclSetupMeshVertexChannelTypeEnumItems, 5, 0, 0},
    {"TriangleChannelType", hclSetupMeshTriangleChannelTypeEnumItems, 2, 0, 0},
    {"EdgeChannelType", hclSetupMeshEdgeChannelTypeEnumItems, 2, 0, 0},
};

const hkClassEnum *hclSetupMeshVertexChannelTypeEnum = reinterpret_cast<const hkClassEnum *>(&hclSetupMeshEnums[0]);
const hkClassEnum *hclSetupMeshTriangleChannelTypeEnum = reinterpret_cast<const hkClassEnum *>(&hclSetupMeshEnums[1]);
const hkClassEnum *hclSetupMeshEdgeChannelTypeEnum = reinterpret_cast<const hkClassEnum *>(&hclSetupMeshEnums[2]);

const hkClass hclSetupMeshClass(
    "hclSetupMesh",
    &hkReferencedObjectClass,
    sizeof(hclSetupMesh),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hclSetupMeshEnums),
    3,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hclSetupMesh::staticClass() {
    return hclSetupMeshClass;
}
