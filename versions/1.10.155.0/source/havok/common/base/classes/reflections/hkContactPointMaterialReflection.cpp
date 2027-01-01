#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpointmaterial.h"

extern hkClass hkContactPointMaterialClass;

const hkClass &hkContactPointMaterial::staticClass() {
    return hkContactPointMaterialClass;
}
