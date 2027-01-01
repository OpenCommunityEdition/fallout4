#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkAabb;
class hkMatrix3f;
class hkPseudoRandomGenerator;
class hkSimdFloat32;
class hkSphere;
class hkTransformf;
class hkVector4f;
class hkgpConvexHull;
class hkgpConvexHullImpl;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkResult;
struct hkStridedVertices;
template <class T, class U> class hkArray;

class hkgpConvexHull : public hkReferencedObject {
public:
    enum Side {
        ZERO,
        POSITIVE,
        NEGATIVE,
        CROSSING,
        INVALID,
    };
    struct BuildConfig {
        BuildConfig();
        hkBool m_allowLowerDimensions;  // 0x0
        hkBool m_alwaysComputeProjectionPlane;  // 0x1
        float m_minCosAngle;  // 0x4
        hkBool m_setSourceIndices;  // 0x8
        hkBool m_buildIndices;  // 0x9
        hkBool m_buildMassProperties;  // 0xa
        hkBool m_sortInputs;  // 0xb
        hkBool m_internalInputs;  // 0xc
        hkBool m_checkForDegeneratedMassProperties;  // 0xd
        hkBool m_ensurePlaneEnclosing;  // 0xe
    };
    struct SimplifyConfig {
        SimplifyConfig();
        int m_maxVertices;  // 0x0
        hkBool m_ensureContainment;  // 0x4
        float m_minArea;  // 0x8
        float m_minEdgeLength;  // 0xc
        hkBool m_removeUnreferencedVertices;  // 0x10
        hkBool m_forceRebuild;  // 0x11
    };
    struct AbsoluteScaleConfig {
        enum Method {
            SKM_VERTICES,
            SKM_PLANES,
            SKM_CLAMPED_PLANES,
            NUM_METHODS,
        };
        AbsoluteScaleConfig();
        hkgpConvexHull::AbsoluteScaleConfig::Method m_method;  // 0x0
        float m_minComDistance;  // 0x4
        float m_featurePreservationFactor;  // 0x8
    };
    enum Inputs {
        SOURCE_VERTICES,
        INTERNAL_VERTICES,
    };
    struct IUserObject {
        virtual ~IUserObject();
        virtual hkgpConvexHull::IUserObject * clone() const;
        virtual void append(const hkgpConvexHull::IUserObject *);
    };
    struct IBooleanFunction {
        virtual ~IBooleanFunction();
        virtual hkBool operator()(const hkgpConvexHull * const *, int) const = 0;
    };
    struct Vertex {
    };
    struct Triangle {
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
private:
    hkgpConvexHull(const hkgpConvexHull &);
public:
    hkgpConvexHull();
    virtual ~hkgpConvexHull();
    unsigned int uid() const;
    void changeUid(unsigned int);
    void reset();
    hkgpConvexHull * clone() const;
    void *& userData() const;
    hkgpConvexHull::IUserObject *& userObject() const;
    void deleteUserObject();
    int build(const hkStridedVertices &, const hkgpConvexHull::BuildConfig &);
    int build(const hkVector4f *, int, const hkgpConvexHull::BuildConfig &);
    int buildPlanar(const hkStridedVertices &, const hkVector4f &, const hkgpConvexHull::BuildConfig &);
    int buildPlanar(const hkVector4f *, int, const hkVector4f &, const hkgpConvexHull::BuildConfig &);
    int buildFromPlanes(const hkVector4f *, int, const hkVector4f &, const hkgpConvexHull::BuildConfig &);
    int buildFromPlanes(const hkVector4f *, int, const hkgpConvexHull::BuildConfig &);
    int buildFromDiscs(const hkVector4f *, hkSphere *, int, const hkgpConvexHull::BuildConfig &);
    hkResult simplify(const hkgpConvexHull::SimplifyConfig &);
    hkBool ensureContainment(const hkArray<hkVector4f, hkContainerHeapAllocator> &);
    hkBool decimateVertices(int, hkBool, hkBool);
    float collapseEdges(const float, int);
    float mergePlanes(const float);
    hkBool expandByPlanarMargin(const float);
    float absoluteScale(const float, const hkgpConvexHull::AbsoluteScaleConfig &);
    void buildIndices(float, hkBool);
    hkBool hasIndices() const;
    hkResult buildMassProperties();
    hkBool hasMassProperties() const;
    hkBool hasValidMassProperties() const;
    hkBool isVertexUsed(const hkVector4f &) const;
    hkBool isPointInside(const hkVector4f &, hkBool, float) const;
    hkBool clipLine(const hkVector4f &, const hkVector4f &, float &, float &, float) const;
    hkSimdFloat32 maximumDistanceToPlanes(const hkVector4f &, int *) const;
    hkgpConvexHull::BuildConfig & getConfiguration();
    const hkgpConvexHull::BuildConfig & getConfiguration() const;
    int getDimensions() const;
    hkAabb getBoundingBox(hkgpConvexHull::Inputs, float, float) const;
    void getOrientedBoundingBox(hkVector4f &, hkTransformf &) const;
    void getOrientedRectangle(const hkVector4f &, hkVector4f &, hkTransformf &) const;
    hkVector4f getProjectionAxis() const;
    const hkVector4f & getProjectionPlane() const;
    int getNumPlanes() const;
    const hkVector4f & getPlane(int) const;
    int getNumVertices() const;
    hkgpConvexHull::Vertex * getFirstVertex() const;
    int getIndex(const hkgpConvexHull::Triangle *) const;
    int getIndex(const hkgpConvexHull::Vertex *) const;
    hkgpConvexHull::Triangle * getNext(const hkgpConvexHull::Triangle *) const;
    hkgpConvexHull::Vertex * getNext(const hkgpConvexHull::Vertex *) const;
    hkVector4f getPosition(const hkgpConvexHull::Vertex *) const;
    const hkVector4f & getSourcePosition(const hkgpConvexHull::Vertex *) const;
    int getNumTriangles() const;
    hkgpConvexHull::Triangle * getFirstTriangle() const;
    int getPlaneIndex(const hkgpConvexHull::Triangle *) const;
    hkVector4f getPlaneEquation(const hkgpConvexHull::Triangle *) const;
    hkgpConvexHull::Vertex * getVertex(const hkgpConvexHull::Triangle *, int) const;
    hkgpConvexHull::Triangle * getNeighbour(hkgpConvexHull::Triangle *, int) const;
    hkSimdFloat32 getWidth(const hkVector4f &) const;
    hkSimdFloat32 getMinWidth() const;
    hkSimdFloat32 getMaxWidth() const;
    void getWidthBounds(hkSimdFloat32 &, hkSimdFloat32 &) const;
    hkSimdFloat32 getMinimumDistanceFromPlane(const hkVector4f &) const;
    hkSimdFloat32 getMaximumDistanceFromPlane(const hkVector4f &) const;
    void getSupportingVertex(const hkVector4f &, hkVector4f &) const;
    void getNearestVertex(hkgpConvexHull::Inputs, const hkVector4f &, hkVector4f &) const;
    void getFarthestVertex(hkgpConvexHull::Inputs, const hkVector4f &, hkVector4f &) const;
    const hkVector4f & getCentroid() const;
    hkSimdFloat32 getEdgeLengths() const;
    hkSimdFloat32 getSphericity() const;
    hkSimdFloat32 getVolume() const;
    hkSimdFloat32 getSurfaceArea() const;
    void getLocalInertia(hkTransformf &, hkVector4f &) const;
    const hkMatrix3f & getWorldInertia() const;
    const hkVector4f & getCenterOfMass() const;
    hkVector4f getMajorPlane() const;
    void getMajorPlanes(hkVector4f *) const;
    hkVector4f getBestProjectionPlane() const;
    void computeLocalTransform(hkTransformf &) const;
    hkBool rayCast(const hkVector4f &, const hkVector4f &, float &, int *) const;
    hkgpConvexHull::Side classify(const hkVector4f &, float, float *) const;
    hkgpConvexHull::Side splitByPlane(const hkVector4f &, hkgpConvexHull **, hkgpConvexHull **, float) const;
    void subdivide(int, hkArray<hkgpConvexHull *, hkContainerHeapAllocator> &, float) const;
    void fetchPositions(hkgpConvexHull::Inputs, hkArray<hkVector4f, hkContainerHeapAllocator> &) const;
    void fetchPlanes(hkArray<hkVector4f, hkContainerHeapAllocator> &) const;
    void fetchBevelPlanes(float, hkArray<hkVector4f, hkContainerHeapAllocator> &) const;
    int generateIndexedFaces(hkgpConvexHull::Inputs, hkArray<int, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &, hkBool) const;
    int generateIndexedFaces(hkgpConvexHull::Inputs, hkArray<unsigned char, hkContainerHeapAllocator> &, hkArray<unsigned short, hkContainerHeapAllocator> &, hkBool) const;
    void generateVertexAdjacencyGraph(hkArray<int, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &) const;
    void generatePlanesPerVertex(hkArray<int, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &) const;
    void generateGeometry(hkgpConvexHull::Inputs, hkGeometry &, int, bool) const;
    static void booleanSplit(const hkgpConvexHull *, const hkgpConvexHull *, hkgpConvexHull **, hkArray<hkgpConvexHull *, hkContainerHeapAllocator> *, float);
    static hkBool booleanIntersection(const hkgpConvexHull *, const hkgpConvexHull *, hkgpConvexHull *&, float);
    static hkBool booleanSubtraction(const hkgpConvexHull *, const hkArray<hkgpConvexHull *, hkContainerHeapAllocator> &, hkArray<hkgpConvexHull *, hkContainerHeapAllocator> &, float);
    static hkBool booleanSubtraction(const hkgpConvexHull *, const hkgpConvexHull *, hkArray<hkgpConvexHull *, hkContainerHeapAllocator> &, float);
    static hkSimdFloat32 computeConcavityFromPoints(const hkgpConvexHull *, const hkArray<hkVector4f, hkContainerHeapAllocator> &);
    static hkSimdFloat32 computeConcavityFromGeometry(const hkgpConvexHull *, const hkGeometry &);
    static hkgpConvexHull * volumeSimplify(const hkgpConvexHull *, float, hkBool);
    static hkgpConvexHull * computeMinkowski(const hkStridedVertices &, const hkStridedVertices &, const hkSimdFloat32 &);
    static hkSimdFloat32 findBestUnion(const hkgpConvexHull *, const hkgpConvexHull *, const hkgpConvexHull::IBooleanFunction &, hkgpConvexHull *&, hkgpConvexHull *&);
    static void merge(hkArray<hkgpConvexHull *, hkContainerHeapAllocator> &, float);
    static hkgpConvexHull * createCompound(hkgpConvexHull::Inputs, const hkgpConvexHull *, const hkgpConvexHull *, hkBool);
    static hkgpConvexHull * createCompound(hkgpConvexHull::Inputs, const hkgpConvexHull * const *, int, hkBool);
    static void createRandomSamples(const hkgpConvexHull *, hkPseudoRandomGenerator &, int, hkArray<hkVector4f, hkContainerHeapAllocator> &);
    static hkgpConvexHull * createVoronoiCell(const hkgpConvexHull *, const hkArray<hkVector4f, hkContainerHeapAllocator> &, int, float);
    static void createVoronoiCells(const hkgpConvexHull *, const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkgpConvexHull *, hkContainerHeapAllocator> &, float);
    static void createVoronoiEdges(const hkgpConvexHull *, const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkgpConvexHull *, hkContainerHeapAllocator> &, float);
    static void createVoronoiFeatures(const hkgpConvexHull *, const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkgpConvexHull *, hkContainerHeapAllocator> &, hkArray<hkgpConvexHull *, hkContainerHeapAllocator> &, float);
    static hkBool createPlanarSlice(const hkgpConvexHull *, const hkVector4f &, hkgpConvexHull *&);
    static void resetUidGenerator();
private:
    void operator=(const hkgpConvexHull &);
    hkgpConvexHullImpl * m_data;  // 0x10
    void * m_userData;  // 0x18
    hkgpConvexHull::IUserObject * m_userObject;  // 0x20
};
