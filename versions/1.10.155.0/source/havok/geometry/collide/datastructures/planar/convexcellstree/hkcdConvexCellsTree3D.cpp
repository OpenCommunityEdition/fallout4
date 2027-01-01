#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.h"
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree3d.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdplanargeometry.h"
#include "havok/geometry/collide/datastructures/planar/hkcdplanarentity.h"

hkcdConvexCellsTree3D::~hkcdConvexCellsTree3D() {
    m_mesh = 0;
}
