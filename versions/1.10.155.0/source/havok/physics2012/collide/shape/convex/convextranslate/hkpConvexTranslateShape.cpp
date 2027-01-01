#include "havok/physics2012/collide/shape/convex/convextranslate/hkpconvextranslateshape.h"
#include "havok/physics2012/collide/shape/convex/hkpconvexshape.h"
#include "havok/physics2012/collide/shape/hkpshapecontainer.h"

const hkpShapeContainer *hkpConvexTranslateShape::getContainer() const {
    return &m_childShape;
}
