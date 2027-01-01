#include <intrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/system/error/hkerror.h"
#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/geometry/internal/algorithms/gsk/hkcdgskdata.h"
#include "havok/source/geometry/internal/types/hkcdvertex.h"
#include "havok/source/physics/physics/collide/hknpcdbody.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapecollector.h"
#include "havok/source/physics/physics/collide/shape/hknpshapekeymask.h"
#include "havok/source/physics/physics/collide/shape/hknpshapesignals.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"
#include "havok/source/physics/physics/collide/shape/hknpshapeutil.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolverinfo.h"
#include "havok/source/physics/physics/hknptypes.h"

hknpShapeType::Enum hknpShape::getType() const {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, 512);
    ostr << "Not implemented";
    if (hkError::messageError(1287743994, assertBuf, "Collide\\Shape\\hknpShape.cpp", 32))
        __debugbreak();
    return hknpShapeType::INVALID;
}

int hknpShape::calcSize() const {
    char ostr[512];
    hkErrStream assertBuf(ostr, 512);
    assertBuf << "Not implemented";
    if (hkError::messageError(644284957, ostr, "Collide\\Shape\\hknpShape.cpp", 43))
        __debugbreak();
    return 0;
}

int hknpShape::getNumberOfSupportVertices() const {
    char message[512];
    hkErrStream buffer(message, 512);
    buffer << "Not implemented";
    if (hkError::messageError(746731786, message, "Collide\\Shape\\hknpShape.cpp", 49))
        __debugbreak();
    return 0;
}

void hknpShape::convertVertexIdsToVertices(const unsigned char *ids, int numIds, hkcdVertex *verticesOut) const {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, 512);
    ostr << "Not implemented";
    if (hkError::messageError(1127492183, assertBuf, "Collide\\Shape\\hknpShape.cpp", 66))
        __debugbreak();
}

int hknpShape::getSupportingFace(const hkVector4f &direction, const hkVector4f &surfacePoint, const hkcdGsk::Cache *gskCache, bool useB,
    unsigned int prevFaceId, hkVector4f &planeOut, int &minAngleOut) const {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, 512);
    ostr << "Not implemented";
    if (hkError::messageError(168002570, assertBuf, "Collide\\Shape\\hknpShape.cpp", 90))
        __debugbreak();
    return 0;
}

float hknpShape::calcMinAngleBetweenFaces() const {
    char buffer[512];
    hkErrStream message(buffer, 512);
    message << "Not implemented";
    if (hkError::messageError(1560556032, buffer, "Collide\\Shape\\hknpShape.cpp", 96))
        __debugbreak();
    return 0.0f;
}

int hknpShape::getLeafShapes(const unsigned int *keys, int numKeys, hknpShapeCollector *collector) const {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, 512);
    ostr << "Not implemented";
    if (hkError::messageError(494049841, assertBuf, "Collide\\Shape\\hknpShape.cpp", 128))
        __debugbreak();
    return 0;
}

int hknpShape::selectLevelOfDetail(const hknpSolverInfo &arHknpSolverInfo, const hknpCdBody &arHknpCdBody, int aiValue) const {
    return 0;
}

void hknpShape::queryPointImpl(hknpCollisionQueryContext *apHknpCollisionQueryContext, const hknpPointQuery &arHknpPointQuery,
                               const hknpQueryFilterData &arHknpQueryFilterData, const hknpShapeQueryInfo &arHknpShapeQueryInfo,
                               hknpCollisionQueryCollector *apHknpCollisionQueryCollector) const {
    hknpShapeUtil::queryPointUsingSphereShape(apHknpCollisionQueryContext, arHknpPointQuery, this, arHknpQueryFilterData,
        arHknpShapeQueryInfo, apHknpCollisionQueryCollector);
}

hknpShapeMassProperties::hknpShapeMassProperties(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                 hkReferencedObject(aFinishLoadedObjectFlag) {}

hknpShape::hknpShape(hkFinishLoadedObjectFlag dispatchType) : hkReferencedObject(dispatchType) {}

hknpShapeSignals *hknpShape::getMutationSignals() {
    return 0;
}

hknpShapeKeyMask *hknpShape::createShapeKeyMask() const {
    char ostr[512];
    hkErrStream assertBuf(ostr, 512);
    assertBuf << "Not implemented";
    if (hkError::messageError(-1033210095, ostr, "Collide\\Shape\\hknpShape.cpp", 203))
        __debugbreak();
    return 0;
}

hkResult hknpShape::buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig &arBuildSurfaceGeometryConfig,
                                         hkGeometry *apGeometry) const {
    return hkResult(HK_FAILURE);
}

void hknpShape::checkConsistency() const {}
