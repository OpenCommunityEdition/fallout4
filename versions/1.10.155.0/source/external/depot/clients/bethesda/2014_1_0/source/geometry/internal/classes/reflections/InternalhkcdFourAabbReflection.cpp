#include "havok/common/base/reflection/hkclass.h"
#include "havok/geometry/internal/types/hkcdfouraabb.h"

extern hkClass hkcdFourAabbClass;

const hkClass &hkcdFourAabb::staticClass() {
    return hkcdFourAabbClass;
}
