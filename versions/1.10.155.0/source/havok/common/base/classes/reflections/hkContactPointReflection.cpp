#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"

extern hkClass hkContactPointClass;

const hkClass &hkContactPoint::staticClass() {
    return hkContactPointClass;
}
