#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/geometryutilities/mesh/hkmeshbody.h"

extern const hkClass hkMeshBodyClass;
extern const hkClass hkReferencedObjectClass;

static const hkInternalClassEnumItem hkMeshBodyPickDataIdentifierEnumItems[] = {
    {1, "PICK_RIGID_BODY_WITH_BREAKABLE_BODY"},
    {4096, "PICK_USER"},
};

static const hkInternalClassEnum hkMeshBodyEnums[] = {
    {"PickDataIdentifier", hkMeshBodyPickDataIdentifierEnumItems, 2, 0, 0},
};

const hkClassEnum *hkMeshBodyPickDataIdentifierEnum = reinterpret_cast<const hkClassEnum *>(&hkMeshBodyEnums[0]);

const hkClass hkMeshBodyClass(
    "hkMeshBody",
    &hkReferencedObjectClass,
    sizeof(hkMeshBody),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkMeshBodyEnums),
    1,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkMeshBody::staticClass() {
    return hkMeshBodyClass;
}
