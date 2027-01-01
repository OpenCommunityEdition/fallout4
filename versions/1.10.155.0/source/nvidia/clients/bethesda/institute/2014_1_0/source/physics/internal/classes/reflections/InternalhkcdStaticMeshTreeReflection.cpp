#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h"
#include "havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h"

extern const hkClass hkcdStaticMeshTreeBasePrimitiveDataRunBasehknpCompressedMeshShapeTreeDataRunDataClass;
extern const hkClass hkcdStaticMeshTreeBaseClass;
extern const hkClass hknpCompressedMeshShapeTreeDataRunClass;
extern const hkClass hkcdStaticMeshTreehkcdStaticMeshTreeCommonConfigunsignedintunsignedlonglong1121hknpCompressedMeshShapeTreeDataRunClass;

const hkClass hkcdStaticMeshTreeBasePrimitiveDataRunBasehknpCompressedMeshShapeTreeDataRunDataClass("hkcdStaticMeshTreeBasePrimitiveDataRunBasehknpCompressedMeshShapeTreeDataRunData", 0, sizeof(hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>), 0, 0, 0, 0, reinterpret_cast<const hkClassMember *>(hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>::Members), 3, 0, 0, 0, 0);

const hkInternalClassEnumItem hkcdStaticMeshTreehkcdStaticMeshTreeCommonConfigunsignedintunsignedlonglong1121hknpCompressedMeshShapeTreeDataRunTriangleMaterialEnumItems[] = {
    { 0, "TM_SET_FROM_TRIANGLE_DATA_TYPE" },
    { 1, "TM_SET_FROM_PRIMITIVE_KEY" },
};

const hkInternalClassEnum hkcdStaticMeshTreehkcdStaticMeshTreeCommonConfigunsignedintunsignedlonglong1121hknpCompressedMeshShapeTreeDataRunEnums[] = {
    { "TriangleMaterial",
        hkcdStaticMeshTreehkcdStaticMeshTreeCommonConfigunsignedintunsignedlonglong1121hknpCompressedMeshShapeTreeDataRunTriangleMaterialEnumItems, 2, 0, 0 },
};

const hkInternalClassMember hkcdStaticMeshTreehkcdStaticMeshTreeCommonConfigunsignedintunsignedlonglong1121hknpCompressedMeshShapeTreeDataRun_typenameClass_Members[] = {
    { "packedVertices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, hkClassMember::FLAGS_NONE, 112, 0 },
    { "sharedVertices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT64, 0, hkClassMember::FLAGS_NONE, 128, 0 },
    { "primitiveDataRuns", &hknpCompressedMeshShapeTreeDataRunClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0,
        hkClassMember::FLAGS_NONE, 144, 0 },
};

const hkClass hkcdStaticMeshTreehkcdStaticMeshTreeCommonConfigunsignedintunsignedlonglong1121hknpCompressedMeshShapeTreeDataRunClass("hkcdStaticMeshTreehkcdStaticMeshTreeCommonConfigunsignedintunsignedlonglong1121hknpCompressedMeshShapeTreeDataRun", &hkcdStaticMeshTreeBaseClass, 160, 0, 0, reinterpret_cast<const hkClassEnum *>(hkcdStaticMeshTreehkcdStaticMeshTreeCommonConfigunsignedintunsignedlonglong1121hknpCompressedMeshShapeTreeDataRunEnums), 1, reinterpret_cast<const hkClassMember *>(hkcdStaticMeshTreehkcdStaticMeshTreeCommonConfigunsignedintunsignedlonglong1121hknpCompressedMeshShapeTreeDataRun_typenameClass_Members), 3, 0, 0, 0, 0);
