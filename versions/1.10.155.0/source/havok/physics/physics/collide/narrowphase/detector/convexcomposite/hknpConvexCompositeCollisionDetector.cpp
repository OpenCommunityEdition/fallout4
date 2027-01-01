#include "havok/physics/physics/collide/narrowphase/detector/convexcomposite/hknpconvexcompositecollisiondetector.local.h"
#include "havok/source/physics/physics/collide/shape/hknpshapecollector.h"

namespace {

const hknpShapeCollector &LeafShapeIterator::getShapeCollector() const {
    return m_leafShapeCollector;
}

}  // namespace
