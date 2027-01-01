#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"

hknpCollisionQueryContext::hknpCollisionQueryContext() : m_dispatcher(0), m_shapeTagCodec(0), m_externallyAllocatedTriangles(0) {
    m_queryTriangle = hknpTriangleShape::createEmptyTriangleShape(0.0f);
    m_targetTriangle = hknpTriangleShape::createEmptyTriangleShape(0.0f);
}
