#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

extern hkClass hknpBodyReferenceClass;

const hkClass &hknpBodyReference::staticClass() {
    return hknpBodyReferenceClass;
}
