#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/geometry/collide/datastructures/planar/hkcdplanarentity.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollection.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"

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
namespace hkTrait { template <int T> struct TraitBool; }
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
    struct NodeStorage : public hkReferencedObject {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        NodeStorage(hkFinishLoadedObjectFlag);
        NodeStorage(const hkcdPlanarSolid::NodeStorage &);
        NodeStorage();
        virtual ~NodeStorage();
        const hkcdPlanarSolid::Node & getNode(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>) const;
        hkcdPlanarSolid::Node & accessNode(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>);
        hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> allocate();
        void clear();
        int getCapacity() const;
        void release(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>);
        void swapStorage(hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator> &);
        void compact();
        static const hkInternalClassMember Members[0];
    protected:
        hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator> m_storage;  // 0x10
        hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> m_firstFreeNodeId;  // 0x20
    };
    struct Node {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Node(hkFinishLoadedObjectFlag);
        Node();
        bool isAllocated() const;
        void clear();
        static void setEmpty(hkcdPlanarSolid::Node &, unsigned int);
        static unsigned int getNext(const hkcdPlanarSolid::Node &);
        void setChildId(int, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>);
        static const hkInternalClassMember Members[0];
        hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> m_parent;  // 0x0
        hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> m_left;  // 0x4
        hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> m_right;  // 0x8
        hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> m_nextFreeNodeId;  // 0xc
        hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> m_planeId;  // 0x10
        unsigned int m_data;  // 0x14
        unsigned int m_typeAndFlags;  // 0x18
    };
    struct ArraySlot {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        char operator==(const hkTrait::TraitBool<1> &) const;
        ArraySlot();
        unsigned int m_offset;  // 0x0
        unsigned int m_size;  // 0x4
    };
    struct ArrayIdDiscriminant {
    };
    struct ArrayMgr : public hkcdPlanarGeometryPrimitives::Collection<28> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ArrayMgr();
        hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant> allocArraySlot();
        hkcdPlanarSolid::ArraySlot & getArraySlot(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>);
        hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> getPolygonId(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>, int);
        void allocArrayStorage(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>, const hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &);
        void allocArrayStorage(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>, const hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *, int);
        void freeArray(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>);
        void reset();
    protected:
        hkFreeListArray<hkcdPlanarSolid::ArraySlot, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>, 128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> > m_arrays;  // 0xd90
    };
    typedef hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> NodeId;
    typedef hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant> ArrayId;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkcdPlanarSolid(hkFinishLoadedObjectFlag);
    hkcdPlanarSolid(const hkcdPlanarSolid &);
    hkcdPlanarSolid(hkcdPlanarSolid::NodeStorage *, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>, const hkcdPlanarGeometryPlanesCollection *, hkcdPlanarEntityDebugger *);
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
    void classifyPolygons(hkcdPlanarGeometry &, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>, const hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkcdPlanarSolid::ArrayMgr &) const;
public:
    void classifyPolygons(hkcdPlanarGeometry &, const hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkcdPlanarSolid::ArrayMgr *) const;
    void classifyInsideOrBoundaryPolygons(hkcdPlanarGeometry &, const hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkcdPlanarSolid::ArrayMgr *);
    void collectUsedPlaneIds(hkBitField &) const;
    void computeBoundary(hkcdConvexCellsTree3D *, hkcdPlanarGeometry &, hkcdPlanarEntityDebugger *);
    int computeMaxDepth() const;
    void clear();
    void replaceAllocatedNodesByDefaultNodes();
    int computeNumNodesWithLabel(unsigned int) const;
    int computeNumLeafNodes() const;
    void dbgPrint() const;
    const hkcdPlanarSolid::Node & getNode(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>) const;
    hkcdPlanarSolid::Node & accessNode(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>);
    const hkcdPlanarSolid::NodeStorage * getNodes() const;
    hkcdPlanarSolid::NodeStorage * accessNodes();
    hkcdPlanarGeometryPlanesCollection * accessPlanesCollection();
    const hkcdPlanarGeometryPlanesCollection * getPlanesCollection() const;
    bool isValid() const;
    bool isEmpty() const;
    bool isInternal(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>) const;
    hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> createInsideNode(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>);
    hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> createOutsideNode(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>);
    hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> createUnknownNode(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>);
    const hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> getRootNodeId() const;
    hkcdPlanarSolid::NodeTypes getNodeLabel(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>) const;
    hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> createNode(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>);
    void setRootNode(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>);
    bool canCollapse(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>) const;
protected:
    int pickSplittingPlane(const hkcdPlanarGeometry &, hkPseudoRandomGenerator &, const hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *, int, const hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *, int);
public:
    static const hkInternalClassMember Members[0];
protected:
    hkRefPtr<hkcdPlanarSolid::NodeStorage> m_nodes;  // 0x18
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;  // 0x20
    hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> m_rootNodeId;  // 0x28
};
