#pragma once
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/geometry/collide/datastructures/planar/hkcdplanarentity.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollection.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometry;
class hkcdPlanarGeometryPlanesCollection;
class hkcdVertexGeometry;
struct hkContainerHeapAllocator;
template <class T, int U, class V> struct hkHandle;
namespace hkcdPlanarGeometryPrimitives { class PlaneIdDiscriminant; }

class hkcdVertexGeometry : public hkcdPlanarEntity {
public:
    struct Vertex {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void setPlanesAndId(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, int);
        hkIntVector & accessPlanes();
        const hkIntVector & getPlanes() const;
        hkIntVector & accessPosition();
        const hkIntVector & getPosition() const;
    protected:
        hkIntVector m_planes;  // 0x0
        hkIntVector m_pos;  // 0x10
    };
    struct LineIdDiscriminant {
    };
    struct Line {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void set(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant>);
        const hkIntVector & getPlanes() const;
        void setId(hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant>);
    protected:
        hkIntVector m_data;  // 0x0
    };
    enum EdgeIdConstants {
        NUM_BITS_EDGE_ID = 28,
        FLIPPED_EDGE_BIT = 28,
        FLIPPED_EDGE_FLAG = 0x10000000,
        INVALID_EDGE_ID = 0xfffffff,
        EDGE_ID_MASK = 0x1fffffff,
    };
    struct EdgeIdDiscriminant {
    };
    struct Edge {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void set(int, int, hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant>, hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>);
        int getStartVertex() const;
        int getEndVertex() const;
        int getVertex(int) const;
        bool hasVertex(int) const;
        void setLineId(hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant>);
        hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant> getLineId() const;
        const hkIntVector & getVertices() const;
        hkIntVector & accessVertices();
    protected:
        hkIntVector m_data;  // 0x0
    };
    class VPolygonCollectionBase : public hkcdPlanarGeometryPrimitives::Collection<28> {
    public:
        struct VPolygonIdDiscriminant {
        };
        typedef hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> VPolygonId;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        VPolygonCollectionBase(const hkcdVertexGeometry::VPolygonCollectionBase &);
        VPolygonCollectionBase();
        hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> alloc(unsigned int, unsigned int, int);
        void free(hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>);
    };
    struct VPolygon {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        unsigned int getMaterialId() const;
        void setMaterialId(int);
        unsigned int getUserData() const;
        void setUserData(unsigned int);
        hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant> getBoundaryEdgeId(int) const;
        void setBoundaryEdgeId(int, hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>);
    protected:
        unsigned int m_materialId;  // 0x0
        unsigned int m_userData;  // 0x4
    };
    struct VPolygonCollection : public hkcdVertexGeometry::VPolygonCollectionBase {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const hkcdVertexGeometry::VPolygon & getPolygon(hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>) const;
        hkcdVertexGeometry::VPolygon & accessPolygon(hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>);
        hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> getFirstPolygonId() const;
        hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> getLastPolygonId() const;
        hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> getNextPolygonId(hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>) const;
        hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> getPrevPolygonId(hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>) const;
        int getNumPolygons() const;
        int getNumBoundaryEdges(hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>) const;
    };
    typedef hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant> LineId;
    typedef hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant> EdgeId;
    typedef hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> VPolygonId;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkcdVertexGeometry(hkcdPlanarGeometryPlanesCollection *, hkcdPlanarEntityDebugger *);
    virtual ~hkcdVertexGeometry();
    static hkcdVertexGeometry * createFromPlanarGeometry(const hkcdPlanarGeometry *);
    static hkcdVertexGeometry * createFromPlanarGeometry(const hkcdPlanarGeometry *, const hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &);
    void weldIdenticalVertices();
    void weldVertices();
    void weldIdenticalLines();
    void weldLines();
    void weldIdenticalEdges();
    void repairTJunctions();
    void remapVertices(const hkArray<int, hkContainerHeapAllocator> &);
    void remapLines(const hkArray<int, hkContainerHeapAllocator> &);
    void remapEdges(const hkArray<int, hkContainerHeapAllocator> &);
    void getAllPolygonIds(hkArray<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>, hkContainerHeapAllocator> &);
    const hkcdPlanarGeometryPlanesCollection * getPlanesCollection() const;
    hkcdPlanarGeometryPlanesCollection * accessPlanesCollection();
    const hkArray<hkcdVertexGeometry::Vertex, hkContainerHeapAllocator> & getVertices() const;
    hkArray<hkcdVertexGeometry::Vertex, hkContainerHeapAllocator> & accessVertices();
    const hkcdVertexGeometry::Edge & getEdge(hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>) const;
    hkcdVertexGeometry::Edge & accessEdge(hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>);
    const hkcdVertexGeometry::Line & getLine(hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant>) const;
    hkcdVertexGeometry::Line & accessLine(hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant>);
    const hkcdVertexGeometry::VPolygonCollection & getPolygons() const;
    hkcdVertexGeometry::VPolygonCollection & accessPolygons();
protected:
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;  // 0x18
    hkArray<hkcdVertexGeometry::Vertex, hkContainerHeapAllocator> m_vertices;  // 0x20
    hkArray<hkcdVertexGeometry::Line, hkContainerHeapAllocator> m_lines;  // 0x30
    hkArray<hkcdVertexGeometry::Edge, hkContainerHeapAllocator> m_edges;  // 0x40
    hkcdVertexGeometry::VPolygonCollection m_polys;  // 0x50
};
