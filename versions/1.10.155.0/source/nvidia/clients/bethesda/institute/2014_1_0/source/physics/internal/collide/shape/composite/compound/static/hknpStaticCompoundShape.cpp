#include "havok/physics/internal/collide/shape/composite/compound/static/hknpstaticcompoundshapeinternals.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/static/hknpstaticcompoundshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapekeymask.h"

hknpShapeKeyMask *hknpStaticCompoundShape::createShapeKeyMask() const {
    return new hknpStaticCompoundShapeKeyMask(this);
}
