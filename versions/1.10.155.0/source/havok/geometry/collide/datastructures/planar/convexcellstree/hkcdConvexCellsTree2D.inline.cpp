// The inline functions and templates of headers that the original's compiler wrote out for hkcdConvexCellsTree2D.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkcdConvexCellsTree2D;

#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/largeint/hksimdint.h"
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.h"
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree2d.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdplanargeometry.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/source/common/base/types/hkhandle.h"

int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
unsigned int (*phkMath_max2_unsigned_int_unsigned___int64)(unsigned int, unsigned __int64) = &hkMath::max2<unsigned int, unsigned __int64>;
unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
template void hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkcdPlanarGeometry>::operator delete(void *, unsigned __int64);
