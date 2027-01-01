#pragma once
#include "havok/geometry/internal/algorithms/gsk/hkcdgskimpl.h"

class hkRotationf;
class hkTransformf;
class hkVector4f;
class hkcdVertex;
class hknpConvexPolytopeShape;
template <class T> class hkPadSpu;
namespace hkcdGsk { struct Cache; }

class hknpCvxCollisionProcessHelper {
public:
    static int calcAngTimPair(const int minAngleA, const hkVector4f & planeAinA, const hkVector4f & normalAinA, const int minAngleB, const hkVector4f & planeBinB, const hkVector4f & normalBinB);
    static int calcAngTim(const int minAngleA, const hkVector4f & planeAinA, const hkVector4f & normalAinA);
    static int calcAngTim_2(const hknpConvexPolytopeShape *, const hknpConvexPolytopeShape *, int, int, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkRotationf &);
};

struct hknpConvexConvexShapeBaseInterface : public hkcdGskBase::ShapeInterface {
    virtual void getSupportingVertices(const void * shapeA, const hkVector4f & directionA, const void * shapeB, const hkTransformf & aTb, hkcdVertex * vertexAinAOut, hkcdVertex * vertexBinBOut, hkVector4f * vertexBinAout) const;
    void _unpackCacheInlinedImpl(const hkcdGsk::Cache * cache, const void * shapeA, const void * shapeB, hkPadSpu<int> & dimA, hkcdVertex * verticesOfAinA, hkPadSpu<int> & dimB, hkcdVertex * verticesOfBinB) const;
    void _unpackCacheImpl(const hkcdGsk::Cache * cache, const void * shapeA, const void * shapeB, hkPadSpu<int> & dimA, hkcdVertex * verticesOfAinA, hkPadSpu<int> & dimB, hkcdVertex * verticesOfBinB) const;
    void _unpackCache(const hkcdGsk::Cache * cache, const void * shapeA, const void * shapeB, hkPadSpu<int> & dimA, hkcdVertex * verticesOfAinA, hkPadSpu<int> & dimB, hkcdVertex * verticesOfBinB) const;
};
