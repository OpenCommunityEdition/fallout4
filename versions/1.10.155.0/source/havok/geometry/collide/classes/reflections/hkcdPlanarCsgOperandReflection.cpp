#include "havok/common/base/reflection/hkclass.h"
#include "havok/geometry/collide/datastructures/planar/csg/hkcdplanarcsgoperand.h"

extern hkClass hkcdPlanarCsgOperandClass;
extern hkClass hkcdPlanarCsgOperandGeomSourceClass;

const hkClass &hkcdPlanarCsgOperand::GeomSource::staticClass() {
    return hkcdPlanarCsgOperandGeomSourceClass;
}

const hkClass &hkcdPlanarCsgOperand::staticClass() {
    return hkcdPlanarCsgOperandClass;
}
