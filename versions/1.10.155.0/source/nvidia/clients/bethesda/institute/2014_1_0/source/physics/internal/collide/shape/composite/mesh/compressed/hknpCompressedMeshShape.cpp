#include "havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.local.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"

namespace {

CustomGeometryConverter::CustomGeometryConverter(hknpShape::ConvexRadiusDisplayMode radiusMode, float defaultConvexRadius) : m_radiusMode(radiusMode), m_defaultConvexRadius(defaultConvexRadius) {}

}  // namespace
