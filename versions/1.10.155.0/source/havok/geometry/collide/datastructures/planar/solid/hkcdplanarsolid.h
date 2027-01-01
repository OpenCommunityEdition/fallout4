#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/geometry/collide/datastructures/planar/hkcdplanarentity.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollection.h"

class hkBitField;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkPseudoRandomGenerator;
class hkcdConvexCellsTree3D;
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometry;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarSolid;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T> struct hkDefaultFreeListArrayOperations;
namespace hkTrait { template <bool B> struct TraitBool; }
namespace hkcdPlanarGeometryPrimitives { class PlaneIdDiscriminant; }

class hkcdPlanarSolid : public hkcdPlanarEntity {
public:
    enum NodeTypes {
        NODE_TYPE_INTERNAL,
        NODE_TYPE_IN,
        NODE_TYPE_OUT,
        NODE_TYPE_UNKNOWN,
        NODE_TYPE_INVALID,
        NODE_TYPE_FREE = 15,
    };
    struct NodeIdDiscriminant {
    };
    struct Node {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Node);
        static const hkClass &staticClass();
        Node(hkFinishLoadedObjectFlag);
        Node();
        bool isAllocated() const { return m_typeAndFlags != 15; }
        void clear() { m_typeAndFlags = 15; }
        static void setEmpty(Node &, unsigned int);
        static unsigned int getNext(const Node &);
        void setChildId(int, hkHandle<unsigned int, 4294967295, NodeIdDiscriminant>);
        static const hkInternalClassMember Members[];
        hkHandle<unsigned int, 4294967295, NodeIdDiscriminant> m_parent;
        hkHandle<unsigned int, 4294967295, NodeIdDiscriminant> m_left;
        hkHandle<unsigned int, 4294967295, NodeIdDiscriminant> m_right;
        hkHandle<unsigned int, 4294967295, NodeIdDiscriminant> m_nextFreeNodeId;
        hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> m_planeId;
        unsigned int m_data;
        unsigned int m_typeAndFlags;
    };
    struct NodeStorage : public hkReferencedObject {
        HK_DECLARE_CLASS_ALLOCATOR(NodeStorage);
        static const hkClass &staticClass();
        NodeStorage(hkFinishLoadedObjectFlag);
        NodeStorage(const NodeStorage &);
        NodeStorage();
        virtual ~NodeStorage() {}
        const Node &getNode(hkHandle<unsigned int, 4294967295, NodeIdDiscriminant>) const;
        Node &accessNode(hkHandle<unsigned int, 4294967295, NodeIdDiscriminant>);
        hkHandle<unsigned int, 4294967295, NodeIdDiscriminant> allocate();
        void clear();
        int getCapacity() const;
        void release(hkHandle<unsigned int, 4294967295, NodeIdDiscriminant>);
        void swapStorage(hkArray<Node, hkContainerHeapAllocator> &);
        void compact();
        static const hkInternalClassMember Members[];
    protected:
        hkArray<Node, hkContainerHeapAllocator> m_storage;
        hkHandle<unsigned int, 4294967295, NodeIdDiscriminant> m_firstFreeNodeId;
    };
    struct ArraySlot {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ArraySlot);
        char operator==(const hkTrait::TraitBool<1> &) const;
        ArraySlot();
        unsigned int m_offset;
        unsigned int m_size;
    };
    struct ArrayIdDiscriminant {
    };
    struct ArrayMgr : public hkcdPlanarGeometryPrimitives::Collection<28> {
        HK_DECLARE_CLASS_ALLOCATOR(ArrayMgr);
        ArrayMgr();
        hkHandle<unsigned int, 4294967295, ArrayIdDiscriminant> allocArraySlot();
        ArraySlot &getArraySlot(hkHandle<unsigned int, 4294967295, ArrayIdDiscriminant>);
        hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> getPolygonId(hkHandle<unsigned int, 4294967295, ArrayIdDiscriminant>, int);
        void allocArrayStorage(hkHandle<unsigned int, 4294967295, ArrayIdDiscriminant>, const hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &);
        void allocArrayStorage(hkHandle<unsigned int, 4294967295, ArrayIdDiscriminant>, const hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *, int);
        void freeArray(hkHandle<unsigned int, 4294967295, ArrayIdDiscriminant>);
        void reset();
    protected:
        hkFreeListArray<ArraySlot, hkHandle<unsigned int, 4294967295, ArrayIdDiscriminant>, 128, hkDefaultFreeListArrayOperations<ArraySlot> > m_arrays;
    };
    typedef hkHandle<unsigned int, 4294967295, NodeIdDiscriminant> NodeId;
    typedef hkHandle<unsigned int, 4294967295, ArrayIdDiscriminant> ArrayId;
    HK_DECLARE_CLASS_ALLOCATOR(hkcdPlanarSolid);
    static const hkClass &staticClass();
    hkcdPlanarSolid(hkFinishLoadedObjectFlag);
    hkcdPlanarSolid(const hkcdPlanarSolid &);
    hkcdPlanarSolid(NodeStorage *, hkHandle<unsigned int, 4294967295, NodeIdDiscriminant>, const hkcdPlanarGeometryPlanesCollection *, hkcdPlanarEntityDebugger *);
    hkcdPlanarSolid(const hkcdPlanarGeometryPlanesCollection *, int, hkcdPlanarEntityDebugger *);
    virtual ~hkcdPlanarSolid();
    void buildConvex(const hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *, int);
    void buildTree(hkcdPlanarGeometry &, hkPseudoRandomGenerator &, hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> &, const hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, bool, hkcdPlanarEntityDebugger *);
    void buildTree2D(hkcdPlanarGeometry &, hkPseudoRandomGenerator &, hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> &, const hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkcdPlanarEntityDebugger *);
    void setPlanesCollection(const hkcdPlanarGeometryPlanesCollection *, int *, bool);
    void shiftPlaneIds(int);
    unsigned int collapseIdenticalLabels();
    void optimizeStorage();
    unsigned int collapseUnknownLabels();
protected:
    void classifyPolygons(hkcdPlanarGeometry &, hkHandle<unsigned int, 4294967295, NodeIdDiscriminant>, const hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, ArrayMgr &) const;
public:
    void classifyPolygons(hkcdPlanarGeometry &, const hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, ArrayMgr *) const;
    void classifyInsideOrBoundaryPolygons(hkcdPlanarGeometry &, const hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, ArrayMgr *);
    void collectUsedPlaneIds(hkBitField &) const;
    void computeBoundary(hkcdConvexCellsTree3D *, hkcdPlanarGeometry &, hkcdPlanarEntityDebugger *);
    int computeMaxDepth() const;
    void clear();
    void replaceAllocatedNodesByDefaultNodes();
    int computeNumNodesWithLabel(unsigned int) const;
    int computeNumLeafNodes() const;
    void dbgPrint() const;
    const Node &getNode(hkHandle<unsigned int, 4294967295, NodeIdDiscriminant>) const;
    Node &accessNode(hkHandle<unsigned int, 4294967295, NodeIdDiscriminant>);
    const NodeStorage *getNodes() const;
    NodeStorage *accessNodes();
    hkcdPlanarGeometryPlanesCollection *accessPlanesCollection();
    const hkcdPlanarGeometryPlanesCollection *getPlanesCollection() const;
    bool isValid() const;
    bool isEmpty() const;
    bool isInternal(hkHandle<unsigned int, 4294967295, NodeIdDiscriminant>) const;
    hkHandle<unsigned int, 4294967295, NodeIdDiscriminant> createInsideNode(hkHandle<unsigned int, 4294967295, NodeIdDiscriminant>);
    hkHandle<unsigned int, 4294967295, NodeIdDiscriminant> createOutsideNode(hkHandle<unsigned int, 4294967295, NodeIdDiscriminant>);
    hkHandle<unsigned int, 4294967295, NodeIdDiscriminant> createUnknownNode(hkHandle<unsigned int, 4294967295, NodeIdDiscriminant>);
    const hkHandle<unsigned int, 4294967295, NodeIdDiscriminant> getRootNodeId() const;
    NodeTypes getNodeLabel(hkHandle<unsigned int, 4294967295, NodeIdDiscriminant>) const;
    hkHandle<unsigned int, 4294967295, NodeIdDiscriminant> createNode(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkHandle<unsigned int, 4294967295, NodeIdDiscriminant>, hkHandle<unsigned int, 4294967295, NodeIdDiscriminant>);
    void setRootNode(hkHandle<unsigned int, 4294967295, NodeIdDiscriminant>);
    bool canCollapse(hkHandle<unsigned int, 4294967295, NodeIdDiscriminant>) const;
protected:
    int pickSplittingPlane(const hkcdPlanarGeometry &, hkPseudoRandomGenerator &, const hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *, int, const hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *, int);
public:
    static const hkInternalClassMember Members[];
protected:
    hkRefPtr<NodeStorage> m_nodes;
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
    hkHandle<unsigned int, 4294967295, NodeIdDiscriminant> m_rootNodeId;
};
