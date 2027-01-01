#pragma once
#include "havok/geometry/internal/algorithms/gsk/hkcdgskimpl.h"

class hkTransformf;
class hkVector4f;
class hkcdVertex;
template <class T> class hkPadSpu;

struct hkcdGsk_Vector4Shape {
    typedef unsigned char VertexId;
    void getSupportingVertex(const hkVector4f & direction, hkcdVertex & vertexOut) const;
    void convertVertexIdsToVertices(const unsigned char * ids, int numVerts, hkcdVertex * verticesOut) const;
    const hkcdVertex * m_vertices;  // 0x0
    int m_numVertices;  // 0x8
};

struct hkcdGsk_Vector4ShapeInterface : public hkcdGskBase::ShapeInterface {
    virtual void getSupportingVertices(const void * shapeA, const hkVector4f & directionA, const void * shapeB, const hkTransformf & aTb, hkcdVertex * vertexAinAOut, hkcdVertex * vertexBinBOut, hkVector4f * vertexBinAout) const;
    void _unpackCache(const void * gskCache, const void * shapeA, const void * shapeB, hkPadSpu<int> & dimA, hkcdVertex * verticesOfAinA, hkPadSpu<int> & dimB, hkcdVertex * verticesOfBinB) const;
};
