#pragma once

class hkSimdFloat32;
class hkTransformf;
class hkVector4f;
class hkcdVertex;
class hknpCollisionQueryCollector;
class hknpConvexPolytopeShape;
class hknpConvexShape;
class hknpShape;
struct hknpCollisionQueryContext;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hknpShapeQueryInfo;

class hknpConvexShapeUtil {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static int getNumberOfUniqueVertices(const hknpConvexShape *);
    static bool getClosestPoints(const hknpConvexShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hknpConvexShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, hknpCollisionQueryCollector *);
    static bool getClosestPoints(const hkcdVertex * queryVertices, int numQueryVertices, float queryRadius, const hkcdVertex * targetVertices, int numTargetVertices, float targetRadius, const hkTransformf & queryToTarget, hkSimdFloat32 * distance, hkVector4f * normal, hkVector4f * pointOnTarget);
    static bool getClosestPoints(const hknpConvexShape *, const hknpConvexShape *, const hkTransformf &, hkSimdFloat32 *, hkVector4f *, hkVector4f *);
    static bool getClosestPointsWithScale(const hkcdVertex * queryShapeVertices, int numQueryShapeVertices, const hknpQueryFilterData & queryShapeFilterData, const hknpShapeQueryInfo & queryShapeInfo, const hkcdVertex * targetShapeVertices, int numTargetShapeVertices, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, const hkTransformf & queryToTarget, hknpCollisionQueryCollector * collector);
    static bool getClosestPointsToTriangleWithScale(const hkcdVertex & queryShapeVertex, const hknpQueryFilterData & queryShapeFilterData, const hknpShapeQueryInfo & queryShapeInfo, const hkcdVertex * targetShapeVertices, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, const hkTransformf & queryToTarget, hknpCollisionQueryCollector * collector);
    static bool getClosestPointsUsingConvexHull(const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, hknpCollisionQueryCollector *);
    static void castRay(hknpCollisionQueryContext *, const hknpRayCastQuery &, const hknpConvexShape *, const hkSimdFloat32 &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *);
    static void getSupportingFace(const hkVector4f * planeA, int facesA, const hkVector4f & surfacePointA, int & faceAOut);
    static void getSupportingFaces(const hkVector4f *, int, const hkVector4f *, int, const hkVector4f &, const hkVector4f &, int &, int &);
    static void getSupportingVertices(const hknpConvexShape &, const hkVector4f &, const hknpConvexShape &, const hkTransformf &, hkcdVertex *, hkcdVertex *, hkVector4f *);
    static void getSupportingVertices2(const hkVector4f *, int, const hkVector4f *, int, const hkVector4f &, const hkVector4f &, hkVector4f *, hkVector4f *);
    static void getFaceVertices(const hknpConvexPolytopeShape &, const int, int &, hkVector4f * const);
    static void getFaceVertices(const hknpConvexPolytopeShape &, const int, hkVector4f &, int &, hkVector4f * const, const hknpConvexPolytopeShape &, const int, hkVector4f &, int &, hkVector4f * const);
};
