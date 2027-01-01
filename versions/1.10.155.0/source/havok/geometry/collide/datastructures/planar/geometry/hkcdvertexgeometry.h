#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/geometry/collide/datastructures/planar/hkcdplanarentity.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollection.h"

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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Vertex);
        void setPlanesAndId(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, int);
        hkIntVector &accessPlanes() { return m_planes; }
        const hkIntVector &getPlanes() const { return m_planes; }
        hkIntVector &accessPosition() { return m_pos; }
        const hkIntVector &getPosition() const { return m_pos; }
    protected:
        hkIntVector m_planes;
        hkIntVector m_pos;
    };
    struct LineIdDiscriminant {
    };
    struct Line {
        template <int N>
        hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> getPlaneId() const;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Line);
        void set(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkHandle<unsigned int, 4294967295, LineIdDiscriminant>);
        const hkIntVector &getPlanes() const { return m_data; }
        void setId(hkHandle<unsigned int, 4294967295, LineIdDiscriminant>);
    protected:
        hkIntVector m_data;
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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Edge);
        void set(int, int, hkHandle<unsigned int, 4294967295, LineIdDiscriminant>, hkHandle<unsigned int, 4294967295, EdgeIdDiscriminant>);
        int getStartVertex() const;
        int getEndVertex() const;
        int getVertex(int) const;
        bool hasVertex(int) const;
        void setLineId(hkHandle<unsigned int, 4294967295, LineIdDiscriminant>);
        hkHandle<unsigned int, 4294967295, LineIdDiscriminant> getLineId() const;
        const hkIntVector &getVertices() const { return m_data; }
        hkIntVector &accessVertices() { return m_data; }
    protected:
        hkIntVector m_data;
    };
    class VPolygonCollectionBase : public hkcdPlanarGeometryPrimitives::Collection<28> {
    public:
        struct VPolygonIdDiscriminant {
        };
        typedef hkHandle<unsigned int, 0, VPolygonCollectionBase::VPolygonIdDiscriminant> VPolygonId;
        HK_DECLARE_CLASS_ALLOCATOR(VPolygonCollectionBase);
        VPolygonCollectionBase(const VPolygonCollectionBase &);
        VPolygonCollectionBase();
        hkHandle<unsigned int, 0, VPolygonCollectionBase::VPolygonIdDiscriminant> alloc(unsigned int, unsigned int, int);
        void free(hkHandle<unsigned int, 0, VPolygonCollectionBase::VPolygonIdDiscriminant>);
    };
    struct VPolygon {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(VPolygon);
        unsigned int getMaterialId() const { return m_materialId & 0x1FFFFFFF; }
        void setMaterialId(int value) {
            m_materialId &= ~0x1FFFFFFF;
            m_materialId |= value & 0x1FFFFFFF;
        }
        unsigned int getUserData() const { return m_userData & 0x1FFFFFFF; }
        void setUserData(unsigned int value) {
            m_userData &= ~0x1FFFFFFF;
            m_userData |= value & 0x1FFFFFFF;
        }
        hkHandle<unsigned int, 4294967295, EdgeIdDiscriminant> getBoundaryEdgeId(int) const;
        void setBoundaryEdgeId(int, hkHandle<unsigned int, 4294967295, EdgeIdDiscriminant>);
    protected:
        unsigned int m_materialId;
        unsigned int m_userData;
    };
    struct VPolygonCollection : public VPolygonCollectionBase {
        HK_DECLARE_CLASS_ALLOCATOR(VPolygonCollection);
        const VPolygon &getPolygon(hkHandle<unsigned int, 0, VPolygonCollectionBase::VPolygonIdDiscriminant>) const;
        VPolygon &accessPolygon(hkHandle<unsigned int, 0, VPolygonCollectionBase::VPolygonIdDiscriminant>);
        hkHandle<unsigned int, 0, VPolygonCollectionBase::VPolygonIdDiscriminant> getFirstPolygonId() const;
        hkHandle<unsigned int, 0, VPolygonCollectionBase::VPolygonIdDiscriminant> getLastPolygonId() const;
        hkHandle<unsigned int, 0, VPolygonCollectionBase::VPolygonIdDiscriminant> getNextPolygonId(hkHandle<unsigned int, 0, VPolygonCollectionBase::VPolygonIdDiscriminant>) const;
        hkHandle<unsigned int, 0, VPolygonCollectionBase::VPolygonIdDiscriminant> getPrevPolygonId(hkHandle<unsigned int, 0, VPolygonCollectionBase::VPolygonIdDiscriminant>) const;
        int getNumPolygons() const;
        int getNumBoundaryEdges(hkHandle<unsigned int, 0, VPolygonCollectionBase::VPolygonIdDiscriminant>) const;
    };
    typedef hkHandle<unsigned int, 4294967295, LineIdDiscriminant> LineId;
    typedef hkHandle<unsigned int, 4294967295, EdgeIdDiscriminant> EdgeId;
    typedef hkHandle<unsigned int, 0, VPolygonCollectionBase::VPolygonIdDiscriminant> VPolygonId;
    HK_DECLARE_CLASS_ALLOCATOR(hkcdVertexGeometry);
    template <int N>
    int getEdgeVertex(hkHandle<unsigned int, 4294967295, EdgeIdDiscriminant>) const;
    hkcdVertexGeometry(hkcdPlanarGeometryPlanesCollection *, hkcdPlanarEntityDebugger *);
    virtual ~hkcdVertexGeometry();
    static hkcdVertexGeometry *createFromPlanarGeometry(const hkcdPlanarGeometry *);
    static hkcdVertexGeometry *createFromPlanarGeometry(const hkcdPlanarGeometry *, const hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &);
    void weldIdenticalVertices();
    void weldVertices();
    void weldIdenticalLines();
    void weldLines();
    void weldIdenticalEdges();
    void repairTJunctions();
    void remapVertices(const hkArray<int, hkContainerHeapAllocator> &);
    void remapLines(const hkArray<int, hkContainerHeapAllocator> &);
    void remapEdges(const hkArray<int, hkContainerHeapAllocator> &);
    void getAllPolygonIds(hkArray<hkHandle<unsigned int, 0, VPolygonCollectionBase::VPolygonIdDiscriminant>, hkContainerHeapAllocator> &);
    const hkcdPlanarGeometryPlanesCollection *getPlanesCollection() const;
    hkcdPlanarGeometryPlanesCollection *accessPlanesCollection();
    const hkArray<hkcdVertexGeometry::Vertex, hkContainerHeapAllocator> &getVertices() const { return m_vertices; }
    hkArray<Vertex, hkContainerHeapAllocator> &accessVertices();
    const Edge &getEdge(hkHandle<unsigned int, 4294967295, EdgeIdDiscriminant>) const;
    Edge &accessEdge(hkHandle<unsigned int, 4294967295, EdgeIdDiscriminant>);
    const Line &getLine(hkHandle<unsigned int, 4294967295, LineIdDiscriminant>) const;
    Line &accessLine(hkHandle<unsigned int, 4294967295, LineIdDiscriminant>);
    const VPolygonCollection &getPolygons() const;
    VPolygonCollection &accessPolygons();
protected:
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkArray<Vertex, hkContainerHeapAllocator> m_vertices;
    hkArray<Line, hkContainerHeapAllocator> m_lines;
    hkArray<Edge, hkContainerHeapAllocator> m_edges;
    VPolygonCollection m_polys;
};
