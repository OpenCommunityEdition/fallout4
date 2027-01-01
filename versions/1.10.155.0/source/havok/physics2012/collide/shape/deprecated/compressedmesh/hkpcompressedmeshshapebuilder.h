#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasedefs.h"
#include "havok/physics2012/collide/shape/deprecated/compressedmesh/hkpcompressedmeshshape.h"
#include "havok/physics2012/collide/shape/deprecated/compressedmesh/hktjunctiondetector.h"

class hkMatrix4f;
class hkVector4f;
struct hkContainerHeapAllocator;

class hkpCompressedMeshShapeBuilder {
public:
    struct Statistics {
        Statistics();
        int m_numVertices;
        int m_numTriangles;
        float m_maxExtent;
        int m_maxIndex;
        float m_error;
        int m_numBigTriangles;
        int m_numBigVertices;
        int m_numExcessVertices;
        int m_numChunks;
        int m_size;
        float m_compressRatio;
        int m_numStrips;
        float m_maxOverlap;
        int m_numDegenerate;
        int m_chunksSize;
        int m_convexPiecesSize;
        int m_bigTrianglesSize;
        int m_numChunkClones;
    };
    struct TriangleMapping {
        TriangleMapping();
        int m_originalIndex;
        int m_triangleIndex;
        int m_chunkIndex;
        int m_winding;
        unsigned int m_key;
    };
    class MappingTree {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MappingTree);
        MappingTree();
        ~MappingTree() {
            if (m_left)
                delete m_left;
            if (m_right)
                delete m_right;
        }
        void getKeys(hkArray<unsigned int, hkContainerHeapAllocator> &, const int);
        int getNumKeys();
        hkArray<TriangleMapping, hkContainerHeapAllocator> m_triangles;
        MappingTree *m_left;
        MappingTree *m_right;
    };
    struct Subpart {
        int m_numInstances;
        int m_chunkOffset;
        int m_numChunks;
        int m_bigOffset;
        int m_numBigTriangles;
        int m_convexOffset;
        int m_numConvexPieces;
        int m_geomOffset;
        int m_numTriangles;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCompressedMeshShapeBuilder);
    static hkpCompressedMeshShape *createMeshFromGeometry(const hkGeometry &, float, hkpCompressedMeshShape::MaterialType);
    hkpCompressedMeshShapeBuilder();
    hkpCompressedMeshShape *createMeshShape(float, hkpCompressedMeshShape::MaterialType, int);
    void addGeometry(const hkGeometry &, const hkMatrix4f &, hkpCompressedMeshShape *);
    bool addConvexPiece(const hkGeometry &, hkpCompressedMeshShape *);
    bool addConvexPiece(const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkpCompressedMeshShape *);
    int beginSubpart(hkpCompressedMeshShape *);
    void endSubpart(hkpCompressedMeshShape *);
    void addInstance(int, const hkMatrix4f &, hkpCompressedMeshShape *, hkArray<unsigned int, hkContainerHeapAllocator> *);
    void gatherStatistics(hkpCompressedMeshShape *);
    void splitGeometry(const hkGeometry &, hkGeometry &, hkGeometry &, hkGeometry &);
    void splitGeometry(const hkGeometry &, hkGeometry &, hkGeometry &, int, float, MappingTree *);
    static void snapGeometry(hkGeometry &, float);
    void snapGeometry(MappingTree *);
    static void chunkToGeometry(hkpCompressedMeshShape *, int, hkGeometry &);
    static void convexPieceToGeometry(const hkpCompressedMeshShape *, int, hkGeometry &);
    static void bigTrianglesToGeometry(const hkpCompressedMeshShape *, hkGeometry &);
    static void snapToGrid(hkVector4f &, float);
    void appendGeometry(hkGeometry &, const hkGeometry &);
    static void quantizeVertices(float, const hkVector4f &, const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<unsigned short, hkContainerHeapAllocator> &);
protected:
    void addChunk(const hkGeometry &, hkArray<hkpCompressedMeshShape::Chunk, hkContainerHeapAllocator> &, MappingTree *);
    void createChunk(const hkGeometry &, const hkVector4f &, hkpCompressedMeshShape::Chunk &, MappingTree *);
    int splitCriterion(const hkVector4f &, const hkVector4f &, const hkVector4f &, float, int);
    int addBigTriangles(hkpCompressedMeshShape *);
    void filterGeometry(MappingTree *);
    void addLeftOverTriangle(const hkVector4f &, const hkVector4f &, const hkVector4f &, int, TriangleMapping *);
    void addMaterial(hkpCompressedMeshShape::Chunk &, const int);
public:
    float m_error;
    float m_overlapRatio;
    int m_stripperPasses;
    bool m_weldVertices;
    bool m_preserveTjunctions;
    float m_TjunctionTolerance;
    float m_weldTolerance;
    hkGeometry m_leftOver;
    hkArray<hkTjunctionDetector::ProximityInfo, hkContainerHeapAllocator> m_Tjunctions;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_weldedVertices;
    Statistics m_statistics;
    hkArray<TriangleMapping, hkContainerHeapAllocator> m_bigMapping;
    hkArray<Subpart, hkContainerHeapAllocator> subparts;
    hkArray<unsigned int, hkContainerHeapAllocator> m_shapeKeys;
    bool m_createMapping;
protected:
    hkGeometry m_geometry;
    hkDebugOnlyMember<hkGeometry> m_originalGeometry;
    hkpCompressedMeshShape *m_mesh;
    int m_TjunctionsBase;
};
