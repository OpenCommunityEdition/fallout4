#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.local.h"
#include "havok/source/common/base/types/hkhandle.h"

namespace hkcdBspImpl {

hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant> &Job::input() {
    return *m_arrays;
}

hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant> &Job::output() {
    return m_arrays[3];
}

unsigned int MatPoly::less(const MatPoly &arMatPoly, const MatPoly &arMatPoly2) {
    return arMatPoly.m_matId < arMatPoly2.m_matId ? 1 : 0;
}

}  // namespace hkcdBspImpl
