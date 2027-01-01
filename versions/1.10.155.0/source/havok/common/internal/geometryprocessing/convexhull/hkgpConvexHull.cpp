#include <intrin.h>
#include <xmmintrin.h>
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/system/error/hkerror.h"
#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h"
#include "havok/common/internal/geometryprocessing/convexhull/hkgpconvexhull.local.h"
#include "havok/common/internal/geometryprocessing/convexhull/hkgpconvexhullinternals.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/internal/geometryprocessing/convexhull/hkgpconvexhull.h"

hkgpConvexHull::SimplifyConfig::SimplifyConfig() : m_maxVertices(-1), m_ensureContainment(1), m_minArea(0.0f), m_minEdgeLength(0.0f),
    m_removeUnreferencedVertices('\0'), m_forceRebuild('\0') {
}

hkgpConvexHull::AbsoluteScaleConfig::AbsoluteScaleConfig() : m_method(SKM_PLANES), m_minComDistance(1e-05f),
                                                         m_featurePreservationFactor(0.0f) {}

hkgpConvexHull::hkgpConvexHull() {
    hkgpConvexHullImpl *pHkgpConvexHullImpl = new hkgpConvexHullImpl;
    m_data = pHkgpConvexHullImpl;
    pHkgpConvexHullImpl->m_hull = this;
    m_userData = 0;
    m_userObject = 0;
}

hkgpConvexHull::~hkgpConvexHull() {
    hkgpConvexHullImpl *pData = m_data;
    delete pData;
    deleteUserObject();
}

void hkgpConvexHull::reset() {
    m_data->reset(false);
    deleteUserObject();
}

hkgpConvexHull *hkgpConvexHull::clone() const {
    hkgpConvexHull *pHkgpConvexHull = new hkgpConvexHull;
    hkgpConvexHullImpl *pData = pHkgpConvexHull->m_data;
    delete pData;
    pHkgpConvexHull->m_data = 0;
    hkgpConvexHullImpl *pClone = m_data->clone();
    pHkgpConvexHull->m_data = pClone;
    pClone->m_hull = pHkgpConvexHull;
    pHkgpConvexHull->m_userData = m_userData;
    if (m_userObject)
        pHkgpConvexHull->m_userObject = m_userObject->clone();
    else
        pHkgpConvexHull->m_userObject = 0;
    return pHkgpConvexHull;
}

void hkgpConvexHull::deleteUserObject() {
    delete m_userObject;
    m_userObject = 0;
}

unsigned int hkgpConvexHull::uid() const {
    return m_data->m_uid;
}

void hkgpConvexHull::changeUid(unsigned int auiValue) {
    m_data->m_uid = auiValue;
}

void hkgpConvexHull::resetUidGenerator() {
    hkgpConvexHullImpl::g_uidGenerator = 0;
}

int hkgpConvexHull::build(const hkVector4f *apVector4f, int aiValue, const hkgpConvexHull::BuildConfig &arBuildConfig) {
    hkgpConvexHullImpl *pData = m_data;
    pData->m_config = arBuildConfig;
    return m_data->build(apVector4f, aiValue, false, 0);
}

int hkgpConvexHull::buildPlanar(const hkVector4f *apVector4f, int aiValue, const hkVector4f &arVector4f,
                                const hkgpConvexHull::BuildConfig &arBuildConfig) {
    hkgpConvexHullImpl *pData = m_data;
    pData->m_config = arBuildConfig;
    m_data->m_projectionPlane = arVector4f;
    return m_data->build(apVector4f, aiValue, true, 0);
}

hkResult hkgpConvexHull::simplify(const hkgpConvexHull::SimplifyConfig &arSimplifyConfig) {
    return m_data->simplify(arSimplifyConfig);
}

hkBool hkgpConvexHull::ensureContainment(const hkArray<hkVector4f, hkContainerHeapAllocator> &arArray) {
    return m_data->ensureContainment(arArray);
}

namespace {

EdgeCollapseData::EdgeCollapseData() {}

}  // namespace

hkBool hkgpConvexHull::hasIndices() const {
    return hkBool(m_data->m_hasIndexing);
}

hkResult hkgpConvexHull::buildMassProperties() {
    return m_data->buildMassProperties();
}

hkBool hkgpConvexHull::hasMassProperties() const {
    return hkBool(m_data->m_hasMassProperties);
}

hkBool hkgpConvexHull::clipLine(const hkVector4f &arVector4f, const hkVector4f &arVector4f2, float &arValue, float &arValue2,
                                float afValue) const {
    return hkBool(m_data->clipLine(arVector4f, arVector4f2, arValue, arValue2, afValue));
}

const hkgpConvexHull::BuildConfig &hkgpConvexHull::getConfiguration() const {
    return *reinterpret_cast<const hkgpConvexHull::BuildConfig *>(m_data);
}

hkgpConvexHull::BuildConfig &hkgpConvexHull::getConfiguration() {
    return *reinterpret_cast<hkgpConvexHull::BuildConfig *>(m_data);
}

int hkgpConvexHull::getDimensions() const {
    return m_data->m_dimensions;
}

void hkgpConvexHull::getOrientedBoundingBox(hkVector4f &arVector4f, hkTransformf &arTransformf) const {
    m_data->getOrientedBoundingBox(arVector4f, arTransformf);
}

void hkgpConvexHull::getOrientedRectangle(const hkVector4f &arVector4f, hkVector4f &arVector4f2, hkTransformf &arTransformf) const {
    m_data->getOrientedRectangle(arVector4f, arVector4f2, arTransformf);
}

hkVector4f hkgpConvexHull::getProjectionAxis() const {
    return m_data->m_projectionAxis;
}

const hkVector4f &hkgpConvexHull::getProjectionPlane() const {
    return m_data->m_projectionPlane;
}

int hkgpConvexHull::getNumVertices() const {
    return m_data->m_mesh.m_vertices.getSize();
}

hkgpConvexHull::Vertex *hkgpConvexHull::getFirstVertex() const {
    return m_data->m_mesh.m_vertices.getFirst();
}

const hkVector4f &hkgpConvexHull::getSourcePosition(const hkgpConvexHull::Vertex *v) const {
    return *reinterpret_cast<const hkVector4f *>(&v[16]);
}

int hkgpConvexHull::getNumTriangles() const {
    return m_data->m_mesh.m_triangles.getSize();
}

hkgpConvexHull::Triangle *hkgpConvexHull::getFirstTriangle() const {
    return m_data->m_mesh.m_triangles.getFirst();
}

hkSimdFloat32 hkgpConvexHull::getMinWidth() const {
    hkSimdFloat32 widths[2];
    getWidthBounds(widths[0], widths[1]);
    return widths[0];
}

void hkgpConvexHull::getSupportingVertex(const hkVector4f &dir, hkVector4f &out) const {
    hkgpConvexHullImpl *inner = m_data;
    if (inner->m_supportCache.isEmpty()) {
        hkArray<hkVector4f, hkContainerHeapAllocator> verts;
        hkVector4f *dst = verts.expandBy(inner->m_mesh.m_vertices.getSize());
        for (hkgpConvexHullImpl::Vertex *n = inner->m_mesh.m_vertices.getFirst(); n; n = n->next())
            *dst++ = n->m_source;
        hkGeometryProcessing::buildTransposedArray(verts, inner->m_supportCache);
    }
    hkGeometryProcessing::getSupportingVertex(inner->m_supportCache, dir, out);
}

hkSimdFloat32 hkgpConvexHull::getEdgeLengths() const {
    return m_data->getEdgeLengths();
}

void hkgpConvexHull::getLocalInertia(hkTransformf &inertiaSpace, hkVector4f &inertiaDiagonal) const {
    hkgpConvexHullImpl *impl = m_data;
    if (!impl->m_hasMassProperties) {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, 512);
        ostr << "No mass properties available (" << impl->m_uid << ") hkgpConvexHull::buildMassProperties need to be called before this operation.";
        if (hkError::messageError(2046417031, assertBuf,
            "Y:\\NightlyJobs\\06-23-Mon-05\\Source\\Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHullInternals.h", 366))
            __debugbreak();
    }
    inertiaSpace = m_data->m_localTransform;
    inertiaDiagonal.m_quad = m_data->m_inertia.m_quad;
}

void hkgpConvexHull::generateVertexAdjacencyGraph(hkArray<int, hkContainerHeapAllocator> &arArray,
                                                  hkArray<int, hkContainerHeapAllocator> &arArray2) const {
    m_data->generateVertexAdjacencyGraph(arArray, arArray2);
}

void hkgpConvexHull::generatePlanesPerVertex(hkArray<int, hkContainerHeapAllocator> &arArray,
                                             hkArray<int, hkContainerHeapAllocator> &arArray2) const {
    m_data->generatePlanesPerVertex(arArray, arArray2);
}
