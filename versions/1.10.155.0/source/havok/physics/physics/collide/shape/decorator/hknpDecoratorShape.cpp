#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/geometryutilities/inertia/hkcompressedinertiatensor.h"
#include "havok/source/geometry/internal/algorithms/gsk/hkcdgskdata.h"
#include "havok/source/geometry/internal/types/hkcdvertex.h"
#include "havok/source/physics/physics/collide/hknpcdbody.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/decorator/hknpdecoratorshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapecollector.h"
#include "havok/source/physics/physics/collide/shape/hknpshapekeymask.h"
#include "havok/source/physics/physics/collide/shape/hknpshapesignals.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolverinfo.h"
#include "havok/source/physics/physics/hknptypes.h"

hknpDecoratorShape::hknpDecoratorShape(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hknpShape(aFinishLoadedObjectFlag) {}

void hknpDecoratorShape::calcAabb(const hkTransformf &arTransformf, hkAabb &arAabb) const {
    m_coreShape->calcAabb(arTransformf, arAabb);
}

int hknpDecoratorShape::getNumberOfSupportVertices() const {
    return m_coreShape->getNumberOfSupportVertices();
}

const hkcdVertex *hknpDecoratorShape::getSupportVertices(hkcdVertex *apHkcdVertex, int aiValue) const {
    return m_coreShape->getSupportVertices(apHkcdVertex, aiValue);
}

void hknpDecoratorShape::getSupportingVertex(const hkVector4f &arVector4f, hkcdVertex *apHkcdVertex) const {
    m_coreShape->getSupportingVertex(arVector4f, apHkcdVertex);
}

void hknpDecoratorShape::convertVertexIdsToVertices(const unsigned char *apValue, int aiValue, hkcdVertex *apHkcdVertex) const {
    m_coreShape->convertVertexIdsToVertices(apValue, aiValue, apHkcdVertex);
}

int hknpDecoratorShape::getNumberOfFaces() const {
    return m_coreShape->getNumberOfFaces();
}

void hknpDecoratorShape::getFaceInfo(int aiValue, hkVector4f &arVector4f, int &arValue) const {
    m_coreShape->getFaceInfo(aiValue, arVector4f, arValue);
}

int hknpDecoratorShape::getSupportingFace(const hkVector4f &arVector4f, const hkVector4f &arVector4f2, const hkcdGsk::Cache *apCache,
                                          bool abValue, unsigned int auiValue, hkVector4f &arVector4f3, int &arValue) const {
    return m_coreShape->getSupportingFace(arVector4f, arVector4f2, apCache, abValue, auiValue, arVector4f3, arValue);
}

float hknpDecoratorShape::calcMinAngleBetweenFaces() const {
    return m_coreShape->calcMinAngleBetweenFaces();
}

void hknpDecoratorShape::getSignedDistances(const hknpShape::SdfQuery &arSdfQuery, hknpShape::SdfContactPoint *apSdfContactPoint) const {
    m_coreShape->getSignedDistances(arSdfQuery, apSdfContactPoint);
}

int hknpDecoratorShape::getSignedDistanceContacts(const hknpCdBody &arHknpCdBody, float afValue, int aiValue,
                                                  hkBlockStream<hknpShape::SdfContactPoint>::Writer &arWriter) const {
    return m_coreShape->getSignedDistanceContacts(arHknpCdBody, afValue, aiValue, arWriter);
}

hknpShapeKeyMask *hknpDecoratorShape::createShapeKeyMask() const {
    return m_coreShape->createShapeKeyMask();
}

int hknpDecoratorShape::getShapeKeys(unsigned int *apValue, int aiValue, unsigned int auiValue,
                                     const hknpShape::GetShapeKeysConfig &arGetShapeKeysConfig) const {
    return m_coreShape->getShapeKeys(apValue, aiValue, auiValue, arGetShapeKeysConfig);
}

int hknpDecoratorShape::getLeafShapes(const unsigned int *apValue, int aiValue, hknpShapeCollector *apHknpShapeCollector) const {
    return m_coreShape->getLeafShapes(apValue, aiValue, apHknpShapeCollector);
}

int hknpDecoratorShape::selectLevelOfDetail(const hknpSolverInfo &arHknpSolverInfo, const hknpCdBody &arHknpCdBody, int aiValue) const {
    return m_coreShape->selectLevelOfDetail(arHknpSolverInfo, arHknpCdBody, aiValue);
}

void hknpDecoratorShape::castRayImpl(hknpCollisionQueryContext *apHknpCollisionQueryContext, const hknpRayCastQuery &arHknpRayCastQuery,
                                     const hknpQueryFilterData &arHknpQueryFilterData, const hknpShapeQueryInfo &arHknpShapeQueryInfo,
                                     hknpCollisionQueryCollector *apHknpCollisionQueryCollector) const {
    m_coreShape->castRayImpl(apHknpCollisionQueryContext, arHknpRayCastQuery, arHknpQueryFilterData, arHknpShapeQueryInfo,
        apHknpCollisionQueryCollector);
}

void hknpDecoratorShape::queryPointImpl(hknpCollisionQueryContext *apHknpCollisionQueryContext, const hknpPointQuery &arHknpPointQuery,
                                        const hknpQueryFilterData &arHknpQueryFilterData, const hknpShapeQueryInfo &arHknpShapeQueryInfo,
                                        hknpCollisionQueryCollector *apHknpCollisionQueryCollector) const {
    m_coreShape->queryPointImpl(apHknpCollisionQueryContext, arHknpPointQuery, arHknpQueryFilterData, arHknpShapeQueryInfo,
        apHknpCollisionQueryCollector);
}

void hknpDecoratorShape::queryAabbImpl(hknpCollisionQueryContext *apHknpCollisionQueryContext, const hknpAabbQuery &arHknpAabbQuery,
                                       const hknpShapeQueryInfo &arHknpShapeQueryInfo, const hknpQueryFilterData &arHknpQueryFilterData,
                                       const hknpShapeQueryInfo &arHknpShapeQueryInfo2,
                                       hkArray<unsigned int, hkContainerHeapAllocator> *apArray, hkAabb *apAabb) const {
    m_coreShape->queryAabbImpl(apHknpCollisionQueryContext, arHknpAabbQuery, arHknpShapeQueryInfo, arHknpQueryFilterData,
        arHknpShapeQueryInfo2, apArray, apAabb);
}

void hknpDecoratorShape::queryAabbImpl(hknpCollisionQueryContext *apHknpCollisionQueryContext, const hknpAabbQuery &arHknpAabbQuery,
                                       const hknpShapeQueryInfo &arHknpShapeQueryInfo, const hknpQueryFilterData &arHknpQueryFilterData,
                                       const hknpShapeQueryInfo &arHknpShapeQueryInfo2,
                                       hknpCollisionQueryCollector *apHknpCollisionQueryCollector, hkAabb *apAabb) const {
    m_coreShape->queryAabbImpl(apHknpCollisionQueryContext, arHknpAabbQuery, arHknpShapeQueryInfo, arHknpQueryFilterData,
        arHknpShapeQueryInfo2, apHknpCollisionQueryCollector, apAabb);
}

void hknpDecoratorShape::buildMassProperties(const hknpShape::MassConfig &arMassConfig,
                                             hkDiagonalizedMassProperties &arDiagonalizedMassProperties) const {
    m_coreShape->buildMassProperties(arMassConfig, arDiagonalizedMassProperties);
}

hkResult hknpDecoratorShape::buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig &arBuildSurfaceGeometryConfig,
                                                  hkGeometry *apGeometry) const {
    return m_coreShape->buildSurfaceGeometry(arBuildSurfaceGeometryConfig, apGeometry);
}

hknpShapeSignals *hknpDecoratorShape::getMutationSignals() {
    return const_cast<hknpShape *>(m_coreShape)->getMutationSignals();
}
