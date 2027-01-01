#pragma once
#include "sdk/umbra/interface/umbradefs.hpp"

namespace Umbra { class CameraTransform; class DebugRenderer; class FloatList; class GateStateVector; class IndexList; class Matrix4x4; class ObjectDistanceParams; class OcclusionBuffer; class Path; class PortalInfo; class Query; class ReceiverMaskBuffer; class ShadowCullerExt; class Tome; class TomeCollection; class Vector2; class Vector3; class Vector4; class Visibility; struct Frustum; struct LineSegmentQuery; struct SphereLight; }

namespace Umbra {

struct Frustum {
    enum Type {
        PERSPECTIVE,
        ORTHOGRAPHIC,
    };
    Frustum(float, float, float, float);
    Frustum() : left(0.f), right(0.f), top(0.f), bottom(0.f), zNear(0.f), zFar(0.f), type(PERSPECTIVE) {}
    float left;  // 0x0
    float right;  // 0x4
    float top;  // 0x8
    float bottom;  // 0xc
    float zNear;  // 0x10
    float zFar;  // 0x14
    Umbra::Frustum::Type type;  // 0x18
};

class CameraTransform {
public:
    enum DepthRange {
        DEPTHRANGE_ZERO_TO_ONE,
        DEPTHRANGE_MINUS_ONE_TO_ONE,
    };
    CameraTransform(const Umbra::CameraTransform &);
    CameraTransform(const Umbra::Matrix4x4 &, const Umbra::Frustum &, Umbra::MatrixFormat);
    CameraTransform(const Umbra::Matrix4x4 &, const Umbra::Vector3 &, Umbra::CameraTransform::DepthRange, Umbra::MatrixFormat);
    CameraTransform();
    Umbra::CameraTransform & operator=(const Umbra::CameraTransform &);
    void set(const Umbra::Matrix4x4 &, const Umbra::Vector3 &, Umbra::CameraTransform::DepthRange, Umbra::MatrixFormat);
    void get(Umbra::Matrix4x4 &, Umbra::CameraTransform::DepthRange, Umbra::MatrixFormat) const;
    void setUserClipPlanes(const Umbra::Vector4 *, int);
    void getUserClipPlanes(Umbra::Vector4 *, int &);
    void setMatrixFormat(Umbra::MatrixFormat);
    Umbra::MatrixFormat getMatrixFormat() const;
    void setCameraToWorld(const Umbra::Matrix4x4 &);
    void getCameraToWorld(Umbra::Matrix4x4 &) const;
    void setWorldToCamera(const Umbra::Matrix4x4 &);
    void getWorldToCamera(Umbra::Matrix4x4 &) const;
    void setFrustum(float, float, float, float);
    void setFrustum(const Umbra::Frustum &);
    void getFrustum(Umbra::Frustum &) const;
    unsigned char m_mem[512];  // 0x0
};

class IndexList {
public:
    IndexList(const Umbra::IndexList &);
    IndexList();
    IndexList(int *, int, int);
    Umbra::IndexList & operator=(const Umbra::IndexList &);
    int * getPtr() const;
    void setPtr(int *);
    int getCapacity() const;
    void setCapacity(int);
    int getSize() const;
    void setSize(int);
    unsigned char m_mem[32];  // 0x0
};

class GateStateVector {
public:
    GateStateVector();
    GateStateVector(void *, unsigned __int64, bool);
    void setState(int, bool);
    bool getState(int) const;
    void * getPtr() const;
private:
    void * m_data;  // 0x0
};

class DebugRenderer {
public:
    virtual ~DebugRenderer() {}
    virtual void addLine(const Umbra::Vector3 & start, const Umbra::Vector3 & end, const Umbra::Vector4 & color) {}
    virtual void addPoint(const Umbra::Vector3 & pt, const Umbra::Vector4 & color) { addLine(pt, pt, color); }
    virtual void addAABB(const Umbra::Vector3 & mn, const Umbra::Vector3 & mx, const Umbra::Vector4 & color) {
        addAABBLines(this, mn, mx, color);
    }
    virtual void addQuad(const Umbra::Vector3 & x0y0, const Umbra::Vector3 & x0y1, const Umbra::Vector3 & x1y1, const Umbra::Vector3 & x1y0, const Umbra::Vector4 & color) {
        addLine(x0y0, x0y1, color);
        addLine(x0y1, x1y1, color);
        addLine(x1y1, x1y0, color);
        addLine(x1y0, x0y0, color);
    }
    virtual void addStat(const char * stat, int val) {}
    static void addAABBLines(Umbra::DebugRenderer *, const Umbra::Vector3 &, const Umbra::Vector3 &, const Umbra::Vector4 &);
};

class OcclusionBuffer {
public:
    enum ErrorCode {
        ERROR_OK,
        ERROR_INVALID_DIMENSIONS,
        ERROR_INVALID_STRIDE,
        ERROR_INVALID_FORMAT,
        ERROR_INVALID_POINTER,
        ERROR_EMPTY_BUFFER,
    };
    enum VisibilityTestFlags {
        TEST_FULL_VISIBILITY = 1,
    };
    enum Format {
        FORMAT_HISTOGRAM_8BPP = 8,
        FORMAT_NDC_FLOAT = 288,
        FORMAT_FORCE_32BIT = 0x7fffffff,
    };
    struct BufferDesc {
        int width;  // 0x0
        int height;  // 0x4
        int stride;  // 0x8
        Umbra::OcclusionBuffer::Format format;  // 0xc
    };
    enum VisibilityTestResult {
        OCCLUDED,
        VISIBLE,
        FULLY_VISIBLE = 3,
    };
    OcclusionBuffer(const Umbra::OcclusionBuffer &);
    OcclusionBuffer();
    Umbra::OcclusionBuffer & operator=(const Umbra::OcclusionBuffer &);
    bool isAABBVisible(const Vector3 &mn, const Vector3 &mx) const {
        return testAABBVisibility(mn, mx, 0, 0) != OCCLUDED;
    }
    Umbra::OcclusionBuffer::VisibilityTestResult testAABBVisibility(const Umbra::Vector3 &, const Umbra::Vector3 &, unsigned int, float *) const;
    bool isAARectVisible(const Umbra::Vector2 &, const Umbra::Vector2 &, float) const;
    Umbra::OcclusionBuffer::VisibilityTestResult testAARectVisibility(const Umbra::Vector2 &, const Umbra::Vector2 &, float, unsigned int) const;
    int getWidth() const;
    int getHeight() const;
    Umbra::OcclusionBuffer::ErrorCode getBuffer(void *, const Umbra::OcclusionBuffer::BufferDesc *) const;
    void getBufferDesc(Umbra::OcclusionBuffer::BufferDesc &) const;
    void combine(const Umbra::OcclusionBuffer &);
    void clear();
    void setCameraTransform(const Umbra::CameraTransform &);
    unsigned char m_mem[67584];  // 0x0
};

class Visibility {
public:
    Visibility(const Umbra::Visibility &);
    Visibility(Umbra::IndexList *, Umbra::OcclusionBuffer *);
    Visibility();
    Umbra::Visibility & operator=(const Umbra::Visibility &);
    void setOutputObjects(Umbra::IndexList *);
    Umbra::IndexList * getOutputObjects() const;
    void setOutputBuffer(Umbra::OcclusionBuffer *);
    Umbra::OcclusionBuffer * getOutputBuffer() const;
    void setOutputClusters(Umbra::IndexList *);
    Umbra::IndexList * getOutputClusters() const;
    void setInputObjects(const Umbra::IndexList *);
    const Umbra::IndexList * getInputObjects() const;
    void setInputBuffer(const Umbra::OcclusionBuffer *);
    const Umbra::OcclusionBuffer * getInputBuffer() const;
    void setOutputObjectDistances(float *);
    float * getOutputObjectDistances() const;
    void setOutputContributions(float *);
    float * getOutputContributions() const;
    void setOutputObjectMask(unsigned int *);
    unsigned int * getOutputObjectMask() const;
    unsigned char m_mem[128];  // 0x0
};

class ObjectDistanceParams {
public:
    ObjectDistanceParams(const Umbra::Vector3 *, float);
    ObjectDistanceParams(const Umbra::ObjectDistanceParams &);
    ObjectDistanceParams();
    Umbra::ObjectDistanceParams & operator=(const Umbra::ObjectDistanceParams &);
    void setReferencePoint(const Umbra::Vector3 *);
    bool getReferencePoint(Umbra::Vector3 &) const;
    void setDistanceScale(float);
    float getDistanceScale() const;
    void setMinRelativeContribution(float);
    float getMinRelativeContribution() const;
    unsigned char m_mem[64];  // 0x0
};

class Query {
public:
    enum ErrorCode {
        ERROR_OK,
        ERROR_GENERIC_ERROR,
        ERROR_OUT_OF_MEMORY,
        ERROR_INVALID_ARGUMENT,
        ERROR_SLOTDATA_UNAVAILABLE,
        ERROR_OUTSIDE_SCENE,
        ERROR_NO_TOME,
        ERROR_UNSUPPORTED_OPERATION,
        ERROR_NO_PATH,
    };
    enum SpuUsage {
        SPU_USAGE_NONE,
        SPU_USAGE_SPURS_THREAD0,
        SPU_USAGE_SPURS_THREAD1,
    };
    enum VisibilityQueryFlags {
        QUERYFLAG_IGNORE_CAMERA_POSITION = 2,
        QUERYFLAG_REFERENCE = 4,
        QUERYFLAG_IGNORE_OBJECT_OPTIMIZATIONS = 8,
        DEBUGFLAG_VIEWCELL = 16,
        DEBUGFLAG_PORTALS = 32,
        DEBUGFLAG_VISIBILITY_LINES = 64,
        DEBUGFLAG_OBJECT_BOUNDS = 128,
        DEBUGFLAG_VISIBLE_VOLUME = 256,
        DEBUGFLAG_VIEW_FRUSTUM = 512,
        DEBUGFLAG_STATISTICS = 0x400,
    };
    void init(const Umbra::TomeCollection *);
    void init(const Umbra::Tome *);
    void deinit();
    static void deinitSpu();
    Query(const Umbra::Query &);
    Query(const Umbra::TomeCollection *);
    Query(const Umbra::Tome *);
    Query();
    ~Query();
    Umbra::Query & operator=(const Umbra::Query &);
    void setThreadId(unsigned int);
    void setSpuUsage(Umbra::Query::SpuUsage);
    void setDebugRenderer(Umbra::DebugRenderer *);
    void setGateStates(const Umbra::GateStateVector *);
    void setGatePathCosts(const float *, bool);
    Umbra::Query::ErrorCode queryPortalVisibility(unsigned int, const Umbra::Visibility &, const Umbra::CameraTransform &, float, float, const Umbra::ObjectDistanceParams *, int, int, int);
    Umbra::Query::ErrorCode queryFrustumVisibility(unsigned int, const Umbra::Visibility &, const Umbra::CameraTransform &, float, const Umbra::ObjectDistanceParams *, int, int);
    unsigned char m_mem[102400];  // 0x0
};

class PortalInfo {
public:
    PortalInfo(const Umbra::PortalInfo &);
    PortalInfo();
    Umbra::PortalInfo & operator=(const Umbra::PortalInfo &);
    void getCenter(Umbra::Vector3 &) const;
    int getNumGateIndices() const;
    int getGateIndex(int) const;
    int getTargetCluster() const;
    void getAABB(Umbra::Vector3 &, Umbra::Vector3 &) const;
    int getNumTriangles() const;
    void getTriangle(int, Umbra::Vector3 &, Umbra::Vector3 &, Umbra::Vector3 &) const;
    int getNumHullVertices() const;
    void getHullVertex(int, Umbra::Vector3 &) const;
    void getBoundingCircles(Umbra::Vector3 &, float &, float &, Umbra::Vector4 &) const;
    unsigned char m_mem[160];  // 0x0
};

class Path {
public:
    struct Node {
        Node();
        Umbra::Vector3 coord;  // 0x0
        int portalIndex;  // 0xc
        float distanceFromStart;  // 0x10
        int reserved1;  // 0x14
        int reserved2;  // 0x18
        int reserved3;  // 0x1c
    };
    Path(const Umbra::Path &);
    Path(Umbra::Path::Node *, int);
    Path();
    Umbra::Path & operator=(const Umbra::Path &);
    float getLength() const;
    int getNumNodes() const;
    int getCapacity() const;
    Umbra::Path::Node * getNodes() const;
    unsigned char m_mem[32];  // 0x0
};

struct LineSegmentQuery {
    enum ResultCode {
        RESULT_INTERSECTION,
        RESULT_NO_INTERSECTION,
        RESULT_OUTSIDE_SCENE,
    };
    LineSegmentQuery(const Umbra::LineSegmentQuery &);
    LineSegmentQuery(const Umbra::Vector3 &, const Umbra::Vector3 &, Umbra::IndexList *);
    LineSegmentQuery();
    Umbra::LineSegmentQuery & operator=(const Umbra::LineSegmentQuery &);
    void setStart(const Umbra::Vector3 &);
    const Umbra::Vector3 & getStart() const;
    void setEnd(const Umbra::Vector3 &);
    const Umbra::Vector3 & getEnd() const;
    Umbra::LineSegmentQuery::ResultCode getResult() const;
    void setObjectSet(Umbra::IndexList *);
    Umbra::IndexList * getObjectSet() const;
    unsigned char m_mem[64];  // 0x0
};

class ReceiverMaskBuffer {
public:
    ReceiverMaskBuffer(const Umbra::ReceiverMaskBuffer &);
    ReceiverMaskBuffer();
    Umbra::ReceiverMaskBuffer & operator=(const Umbra::ReceiverMaskBuffer &);
    const Umbra::CameraTransform & getCameraTransform() const;
    float getDepth(int, int) const;
    int getWidth() const;
    int getHeight() const;
    unsigned char m_mem[34816];  // 0x0
};

class ShadowCullerExt {
public:
    ShadowCullerExt(const Umbra::ShadowCullerExt &);
    ShadowCullerExt();
    Umbra::ShadowCullerExt & operator=(const Umbra::ShadowCullerExt &);
    bool isAABBActive(const Umbra::Vector3 &, const Umbra::Vector3 &, unsigned int &) const;
    bool isAABBActive(const Umbra::Vector3 &, const Umbra::Vector3 &) const;
    Umbra::Query::ErrorCode getReceiverMaskBuffer(Umbra::ReceiverMaskBuffer &) const;
    unsigned char m_mem[53248];  // 0x0
};

class FloatList {
public:
    FloatList(const Umbra::FloatList &);
    FloatList();
    FloatList(float *, int, int);
    Umbra::FloatList & operator=(const Umbra::FloatList &);
    float * getPtr() const;
    void setPtr(float *);
    int getCapacity() const;
    void setCapacity(int);
    int getSize() const;
    void setSize(int);
    unsigned char m_mem[32];  // 0x0
};

struct SphereLight {
    Umbra::Vector3 center;  // 0x0
    float radius;  // 0xc
};

class QueryExt : public Umbra::Query {
public:
    enum QueryType {
        QUERYTYPE_SHORTEST_PATH,
    };
    enum QueryFlagsExt {
        QUERYFLAG_PATH_DISTANCE = 1,
        QUERYFLAG_DISTANCE_FROM_CLUSTER,
        QUERYFLAG_CONFIDENCE_INTERSECTING = 4,
        QUERYFLAG_CONFIDENCE_NONINTERSECTING = 8,
        QUERYFLAG_EXCLUSIVE_CASCADES = 16,
        DEBUGFLAG_SHADOW_PROJECTIONS = 32,
    };
    QueryExt(const Umbra::TomeCollection *);
    QueryExt(const Umbra::Tome *);
    QueryExt();
    Umbra::Query::ErrorCode queryShortestPath(unsigned int, Umbra::Path &, const Umbra::Vector3 &, const Umbra::Vector3 &, float);
    Umbra::Query::ErrorCode queryClusterForPoint(const Umbra::Vector3 &, int &);
    Umbra::Query::ErrorCode queryConnectedRegion(unsigned int, Umbra::IndexList &, int, const Umbra::Vector3 &, float, float *, Umbra::FloatList *, Umbra::FloatList *, Umbra::IndexList *);
    Umbra::Query::ErrorCode clusterPortals(Umbra::IndexList &, int);
    Umbra::Query::ErrorCode getPortalInfo(Umbra::PortalInfo &, int);
    Umbra::Query::ErrorCode queryLineSegment(Umbra::LineSegmentQuery *, int);
    Umbra::Query::ErrorCode setWorkMem(unsigned char *, unsigned __int64);
    static unsigned __int64 getMemoryRequirement(Umbra::QueryExt::QueryType, const Umbra::Tome *);
    Umbra::Query::ErrorCode buildMaskShadowCuller(Umbra::ShadowCullerExt &, const Umbra::Visibility &, const Umbra::Vector3 &, const Umbra::Vector3 *, int, float *, unsigned int, const Umbra::CameraTransform **, int);
    Umbra::Query::ErrorCode buildPlaneShadowCuller(Umbra::ShadowCullerExt &, const Umbra::CameraTransform &, const Umbra::Vector3 &, float *, unsigned int, const Umbra::CameraTransform **, int);
    Umbra::Query::ErrorCode queryStaticShadowCasters(const Umbra::ShadowCullerExt &, Umbra::IndexList &, const Umbra::ObjectDistanceParams *, int, int, Umbra::IndexList *);
    Umbra::Query::ErrorCode queryLocalLights(Umbra::IndexList &, unsigned int, const Umbra::SphereLight *, int, const Umbra::IndexList &, const Umbra::IndexList *);
};

}  // namespace Umbra
