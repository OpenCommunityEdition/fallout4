#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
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
template <class T, class Allocator> class hkArray;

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
        hkBool m_allowLowerDimensions;
        hkBool m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices;
        hkBool m_buildIndices;
        hkBool m_buildMassProperties;
        hkBool m_sortInputs;
        hkBool m_internalInputs;
        hkBool m_checkForDegeneratedMassProperties;
        hkBool m_ensurePlaneEnclosing;
    };
    struct SimplifyConfig {
        SimplifyConfig();
        int m_maxVertices;
        hkBool m_ensureContainment;
        float m_minArea;
        float m_minEdgeLength;
        hkBool m_removeUnreferencedVertices;
        hkBool m_forceRebuild;
    };
    struct AbsoluteScaleConfig {
        enum Method {
            SKM_VERTICES,
            SKM_PLANES,
            SKM_CLAMPED_PLANES,
            NUM_METHODS,
        };
        AbsoluteScaleConfig();
        AbsoluteScaleConfig::Method m_method;
        float m_minComDistance;
        float m_featurePreservationFactor;
    };
    enum Inputs {
        SOURCE_VERTICES,
        INTERNAL_VERTICES,
    };
    struct IUserObject {
        virtual ~IUserObject();
        virtual IUserObject *clone() const;
        virtual void append(const IUserObject *);
    };
    struct IBooleanFunction {
        virtual ~IBooleanFunction();
        virtual hkBool operator()(const hkgpConvexHull *const *, int) const = 0;
    };
    struct Vertex {
    };
    struct Triangle {
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkgpConvexHull);
private:
    hkgpConvexHull(const hkgpConvexHull &);
public:
    hkgpConvexHull();
    virtual ~hkgpConvexHull();
    unsigned int uid() const;
    void changeUid(unsigned int);
    void reset();
    hkgpConvexHull *clone() const;
    void *&userData() const;
    IUserObject *&userObject() const;
    void deleteUserObject();
    int build(const hkStridedVertices &, const BuildConfig &);
    int build(const hkVector4f *, int, const BuildConfig &);
    int buildPlanar(const hkStridedVertices &, const hkVector4f &, const BuildConfig &);
    int buildPlanar(const hkVector4f *, int, const hkVector4f &, const BuildConfig &);
    int buildFromPlanes(const hkVector4f *, int, const hkVector4f &, const BuildConfig &);
    int buildFromPlanes(const hkVector4f *, int, const BuildConfig &);
    int buildFromDiscs(const hkVector4f *, hkSphere *, int, const BuildConfig &);
    hkResult simplify(const SimplifyConfig &);
    hkBool ensureContainment(const hkArray<hkVector4f, hkContainerHeapAllocator> &);
    hkBool decimateVertices(int, hkBool, hkBool);
    float collapseEdges(const float, int);
    float mergePlanes(const float);
    hkBool expandByPlanarMargin(const float);
    float absoluteScale(const float, const AbsoluteScaleConfig &);
    void buildIndices(float, hkBool);
    hkBool hasIndices() const;
    hkResult buildMassProperties();
    hkBool hasMassProperties() const;
    hkBool hasValidMassProperties() const;
    hkBool isVertexUsed(const hkVector4f &) const;
    hkBool isPointInside(const hkVector4f &, hkBool, float) const;
    hkBool clipLine(const hkVector4f &, const hkVector4f &, float &, float &, float) const;
    hkSimdFloat32 maximumDistanceToPlanes(const hkVector4f &, int *) const;
    BuildConfig &getConfiguration();
    const BuildConfig &getConfiguration() const;
    int getDimensions() const;
    hkAabb getBoundingBox(Inputs, float, float) const;
    void getOrientedBoundingBox(hkVector4f &, hkTransformf &) const;
    void getOrientedRectangle(const hkVector4f &, hkVector4f &, hkTransformf &) const;
    hkVector4f getProjectionAxis() const;
    const hkVector4f &getProjectionPlane() const;
    int getNumPlanes() const;
    const hkVector4f &getPlane(int) const;
    int getNumVertices() const;
    Vertex *getFirstVertex() const;
    int getIndex(const Triangle *) const;
    int getIndex(const Vertex *) const;
    Triangle *getNext(const Triangle *) const;
    Vertex *getNext(const Vertex *) const;
    hkVector4f getPosition(const Vertex *) const;
    const hkVector4f &getSourcePosition(const Vertex *) const;
    int getNumTriangles() const;
    Triangle *getFirstTriangle() const;
    int getPlaneIndex(const Triangle *) const;
    hkVector4f getPlaneEquation(const Triangle *) const;
    Vertex *getVertex(const Triangle *, int) const;
    Triangle *getNeighbour(Triangle *, int) const;
    hkSimdFloat32 getWidth(const hkVector4f &) const;
    hkSimdFloat32 getMinWidth() const;
    hkSimdFloat32 getMaxWidth() const;
    void getWidthBounds(hkSimdFloat32 &, hkSimdFloat32 &) const;
    hkSimdFloat32 getMinimumDistanceFromPlane(const hkVector4f &) const;
    hkSimdFloat32 getMaximumDistanceFromPlane(const hkVector4f &) const;
    void getSupportingVertex(const hkVector4f &, hkVector4f &) const;
    void getNearestVertex(Inputs, const hkVector4f &, hkVector4f &) const;
    void getFarthestVertex(Inputs, const hkVector4f &, hkVector4f &) const;
    const hkVector4f &getCentroid() const;
    hkSimdFloat32 getEdgeLengths() const;
    hkSimdFloat32 getSphericity() const;
    hkSimdFloat32 getVolume() const;
    hkSimdFloat32 getSurfaceArea() const;
    void getLocalInertia(hkTransformf &, hkVector4f &) const;
    const hkMatrix3f &getWorldInertia() const;
    const hkVector4f &getCenterOfMass() const;
    hkVector4f getMajorPlane() const;
    void getMajorPlanes(hkVector4f *) const;
    hkVector4f getBestProjectionPlane() const;
    void computeLocalTransform(hkTransformf &) const;
    hkBool rayCast(const hkVector4f &, const hkVector4f &, float &, int *) const;
    Side classify(const hkVector4f &, float, float *) const;
    Side splitByPlane(const hkVector4f &, hkgpConvexHull **, hkgpConvexHull **, float) const;
    void subdivide(int, hkArray<hkgpConvexHull *, hkContainerHeapAllocator> &, float) const;
    void fetchPositions(Inputs, hkArray<hkVector4f, hkContainerHeapAllocator> &) const;
    void fetchPlanes(hkArray<hkVector4f, hkContainerHeapAllocator> &) const;
    void fetchBevelPlanes(float, hkArray<hkVector4f, hkContainerHeapAllocator> &) const;
    int generateIndexedFaces(Inputs, hkArray<int, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &, hkBool) const;
    int generateIndexedFaces(Inputs, hkArray<unsigned char, hkContainerHeapAllocator> &, hkArray<unsigned short, hkContainerHeapAllocator> &, hkBool) const;
    void generateVertexAdjacencyGraph(hkArray<int, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &) const;
    void generatePlanesPerVertex(hkArray<int, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &) const;
    void generateGeometry(Inputs, hkGeometry &, int, bool) const;
    static void booleanSplit(const hkgpConvexHull *, const hkgpConvexHull *, hkgpConvexHull **, hkArray<hkgpConvexHull *, hkContainerHeapAllocator> *, float);
    static hkBool booleanIntersection(const hkgpConvexHull *, const hkgpConvexHull *, hkgpConvexHull *&, float);
    static hkBool booleanSubtraction(const hkgpConvexHull *, const hkArray<hkgpConvexHull *, hkContainerHeapAllocator> &, hkArray<hkgpConvexHull *, hkContainerHeapAllocator> &, float);
    static hkBool booleanSubtraction(const hkgpConvexHull *, const hkgpConvexHull *, hkArray<hkgpConvexHull *, hkContainerHeapAllocator> &, float);
    static hkSimdFloat32 computeConcavityFromPoints(const hkgpConvexHull *, const hkArray<hkVector4f, hkContainerHeapAllocator> &);
    static hkSimdFloat32 computeConcavityFromGeometry(const hkgpConvexHull *, const hkGeometry &);
    static hkgpConvexHull *volumeSimplify(const hkgpConvexHull *, float, hkBool);
    static hkgpConvexHull *computeMinkowski(const hkStridedVertices &, const hkStridedVertices &, const hkSimdFloat32 &);
    static hkSimdFloat32 findBestUnion(const hkgpConvexHull *, const hkgpConvexHull *, const IBooleanFunction &, hkgpConvexHull *&, hkgpConvexHull *&);
    static void merge(hkArray<hkgpConvexHull *, hkContainerHeapAllocator> &, float);
    static hkgpConvexHull *createCompound(Inputs, const hkgpConvexHull *, const hkgpConvexHull *, hkBool);
    static hkgpConvexHull *createCompound(Inputs, const hkgpConvexHull *const *, int, hkBool);
    static void createRandomSamples(const hkgpConvexHull *, hkPseudoRandomGenerator &, int, hkArray<hkVector4f, hkContainerHeapAllocator> &);
    static hkgpConvexHull *createVoronoiCell(const hkgpConvexHull *, const hkArray<hkVector4f, hkContainerHeapAllocator> &, int, float);
    static void createVoronoiCells(const hkgpConvexHull *, const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkgpConvexHull *, hkContainerHeapAllocator> &, float);
    static void createVoronoiEdges(const hkgpConvexHull *, const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkgpConvexHull *, hkContainerHeapAllocator> &, float);
    static void createVoronoiFeatures(const hkgpConvexHull *, const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkgpConvexHull *, hkContainerHeapAllocator> &, hkArray<hkgpConvexHull *, hkContainerHeapAllocator> &, float);
    static hkBool createPlanarSlice(const hkgpConvexHull *, const hkVector4f &, hkgpConvexHull *&);
    static void resetUidGenerator();
private:
    void operator=(const hkgpConvexHull &);
    hkgpConvexHullImpl *m_data;
    void *m_userData;
    IUserObject *m_userObject;
};
