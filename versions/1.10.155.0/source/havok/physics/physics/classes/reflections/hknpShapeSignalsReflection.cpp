#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/hknpshapesignals.h"

extern hkClass hknpShapeSignalsClass;

const hkClass &hknpShapeSignals::staticClass() {
    return hknpShapeSignalsClass;
}
