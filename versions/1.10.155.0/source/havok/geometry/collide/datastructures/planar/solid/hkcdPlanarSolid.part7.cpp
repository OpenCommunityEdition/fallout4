#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <cstdint>
#include <new>
#include <xmmintrin.h>
#include <algorithm>

// @f4 0x141f2b4d0
// hkcdPlanarSolid::hkcdPlanarSolid   hkcdplanarsolid.cpp:37
namespace f4m_141f2b4e0 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    hkReferencedObject() throw() : m_memSizeAndRefCount(0xffff0001) {}

    void addReference() const
    {
        if ((uint16_t)(m_memSizeAndRefCount >> 16) != 0)
        {
            long expected;
            long updated;
            do
            {
                expected = (long)m_memSizeAndRefCount;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, updated, expected) != expected);
        }
    }

    mutable uint32_t m_memSizeAndRefCount;      // 0x08
};

template <class T>
struct hkRefPtr
{
    hkRefPtr(T* p) throw()
    {
        if (p)
            p->addReference();
        m_pntr = p;
    }
    T* m_pntr;
};

template <class T, T invalid, class D>
struct hkHandle
{
    hkHandle() throw() : m_value(invalid) {}
    T m_value;
};

class hkcdPlanarEntityDebugger : public hkReferencedObject
{
public:
    char pad10[0x10 - 0x10 + 8];
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    char pad10[0x40 - 0x10];
};

class hkcdPlanarEntity : public hkReferencedObject
{
public:
    hkcdPlanarEntity(hkcdPlanarEntityDebugger* debugger) throw() : m_debugger(debugger) {}
    virtual ~hkcdPlanarEntity();

    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;      // 0x10
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    struct NodeIdDiscriminant;
    struct NodeStorage : public hkReferencedObject
    {
        char pad10[0x28 - 0x10];
    };

    hkcdPlanarSolid(NodeStorage* nodeStorage, hkHandle<unsigned int, 4294967295u, NodeIdDiscriminant> rootNodeId,
        const hkcdPlanarGeometryPlanesCollection* planesCollection, hkcdPlanarEntityDebugger* debugger) throw();
    virtual ~hkcdPlanarSolid();

    hkRefPtr<NodeStorage> m_nodes;                                          // 0x18
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;            // 0x20
    hkHandle<unsigned int, 4294967295u, NodeIdDiscriminant> m_rootNodeId;   // 0x28
};

// src: PC_PDB_2019 0x141f2b4e0
hkcdPlanarSolid::hkcdPlanarSolid(NodeStorage* nodeStorage, hkHandle<unsigned int, 4294967295u, NodeIdDiscriminant> rootNodeId,
    const hkcdPlanarGeometryPlanesCollection* planesCollection, hkcdPlanarEntityDebugger* debugger) throw()
    : hkcdPlanarEntity(debugger), m_nodes(nodeStorage), m_planes(planesCollection), m_rootNodeId(rootNodeId)
{
}
}   // namespace f4m_141f2b4e0

// @f4 0x141f2b740
// hkcdPlanarSolid::hkcdPlanarSolid   hkcdplanarsolid.cpp:57
namespace f4m_141f2b750 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern unsigned char DAT_142ea1f78[];

Object* hkcdPlanarSolid_ctor(Object* apArg1)
{
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142ea1f78;
    return apArg1;
}
}   // namespace f4m_141f2b750

// @f4 0x141f2b880
// hkcdPlanarSolid::buildConvex   hkcdplanarsolid.cpp:80
namespace f4m_141f2b890 {
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarEntity : public hkReferencedObject
{
protected:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
    struct NodeIdDiscriminant {};
    typedef hkHandle<hkUint32, 0xffffffffu, NodeIdDiscriminant> NodeId;

    enum NodeTypes
    {
        NODE_TYPE_INTERNAL = 0,
        NODE_TYPE_IN = 1,
        NODE_TYPE_OUT = 2,
        NODE_TYPE_FREE = 15
    };

    struct Node
    {
        Node() : m_parent(NodeId::invalid()), m_typeAndFlags(NODE_TYPE_FREE) {}

        NodeId m_parent;
        NodeId m_left;
        NodeId m_right;
        NodeId m_nextFreeNodeId;
        PlaneId m_planeId;
        hkUint32 m_data;
        hkUint32 m_typeAndFlags;
    };

    struct NodeStorage : hkReferencedObject
    {
        __forceinline NodeId allocate()
        {
            if (m_firstFreeNodeId.isValid()) {
                const NodeId freeNode = m_firstFreeNodeId;
                m_firstFreeNodeId = m_storage[m_firstFreeNodeId.value()].m_nextFreeNodeId;
                m_storage[freeNode.value()].m_nextFreeNodeId = NodeId::invalid();
                return freeNode;
            }
            m_storage.expandOne().m_nextFreeNodeId = NodeId::invalid();
            return NodeId(m_storage.getSize() - 1);
        }

        hkArray<Node> m_storage;
        NodeId m_firstFreeNodeId;
    };

    void buildConvex(const PlaneId* __restrict planes, int numPlanes);

    Node& accessNode(NodeId nodeId)
    {
        return m_nodes->m_storage[nodeId.value()];
    }

    __forceinline NodeId createInsideNode(NodeId parent)
    {
        NodeId child = m_nodes->allocate();
        Node& node = accessNode(child);
        node.m_left = NodeId::invalid();
        node.m_right = NodeId::invalid();
        node.m_typeAndFlags = NODE_TYPE_IN;
        node.m_planeId = PlaneId::invalid();
        node.m_parent = parent;
        node.m_data = 0;
        return child;
    }

    __forceinline NodeId createOutsideNode(NodeId parent)
    {
        NodeId child = m_nodes->allocate();
        Node& node = accessNode(child);
        node.m_left = NodeId::invalid();
        node.m_right = NodeId::invalid();
        node.m_typeAndFlags = NODE_TYPE_OUT;
        node.m_planeId = PlaneId::invalid();
        node.m_parent = parent;
        node.m_data = 0;
        return child;
    }

protected:
    hkRefPtr<NodeStorage> m_nodes;
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
    NodeId m_rootNodeId;
};

// src: shared symbol map, 0x141f2b890
void hkcdPlanarSolid::buildConvex(const PlaneId* __restrict planes, int numPlanes)
{
    if (!numPlanes) {
        return;
    }

    NodeId current = m_nodes->allocate();
    accessNode(current).m_parent = NodeId::invalid();
    m_rootNodeId = current;

    for (int i = 0; i < numPlanes; ++i) {
        Node& split = accessNode(current);
        split.m_typeAndFlags = NODE_TYPE_INTERNAL;
        split.m_data = 0;
        split.m_planeId = planes[i];

        NodeId inside = createInsideNode(current);
        NodeId outside = createOutsideNode(current);
        accessNode(current).m_left = inside;
        accessNode(current).m_right = outside;
        current = accessNode(current).m_left;
    }
}
}   // namespace f4m_141f2b890

// @f4 0x141f2d8b0
// hkcdPlanarSolid::setPlanesCollection   hkcdplanarsolid.cpp:110
namespace f4m_141f2d8c0 {
// src: PC_PDB_2019 0x141f2d8c0
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkVector4dComparison_maskToComparison_2 DAT_142ea1e30   // this unit's copy of the double mask table (SDK: static HK_ALIGN16 hkVector4dComparison_maskToComparison, hkSseVector4Comparison_D.inl:9), rebound as in verified 0x141ff5280
extern "C" __declspec(align(16)) const long long DAT_142ea1e30[4*2];

class hkCriticalSection;

// src: Havok 2013.2 hkcdPlanarGeometryPlanesCollection.h, hkcdPlanarGeometryPlanesCollection.inl (getPlane, addPlane)
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
	public:
		typedef hkcdPlanarGeometryPrimitives::Plane			Plane;
		typedef hkcdPlanarGeometryPrimitives::PlaneId		PlaneId;

		__forceinline void getPlane(PlaneId planeId, Plane& planeOut) const;
		__forceinline PlaneId addPlane(const Plane& plane);

	protected:
		hkVector4 m_offsetAndScale;
		hkArray<Plane> m_planes;
		mutable hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;
		mutable hkCriticalSection* m_criticalAccess;
};

__forceinline void hkcdPlanarGeometryPlanesCollection::getPlane(PlaneId planeId, Plane& planeOut) const
{
	const int idx = planeId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
	const Plane& p = m_planes[idx];

	if ( planeId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG )
	{
		planeOut.setOpposite(p);
	}
	else
	{
		planeOut = p;
	}
}

__forceinline hkcdPlanarGeometryPlanesCollection::PlaneId hkcdPlanarGeometryPlanesCollection::addPlane(const Plane& plane)
{
	const PlaneId planeId(m_planes.getSize());
	m_planes.pushBack(plane);
	return planeId;
}

class hkcdPlanarEntityDebugger;

// src: Havok 2014.1.0 hkcdPlanarEntity.h
class hkcdPlanarEntity : public hkReferencedObject
{
	public:
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

	protected:
		hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

// src: Havok 2014.1.0 hkcdPlanarSolid.h, hkcdPlanarSolid.inl
class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:
		typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
		typedef hkcdPlanarGeometryPrimitives::Plane Plane;
		struct Node;
		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;

		struct NodeStorage : public hkReferencedObject
		{
			__forceinline Node& accessNode(NodeId nodeId);
			__forceinline int getCapacity() const;

		protected:
			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		enum NodeTypes
		{
			NODE_TYPE_INTERNAL	= 0x0,
			NODE_TYPE_IN		= 0x1,
			NODE_TYPE_OUT		= 0x2,
			NODE_TYPE_UNKNOWN	= 0x3,
			NODE_TYPE_INVALID	= 0x4,
			NODE_TYPE_FREE		= 0xF,
		};

		struct Node
		{
			__forceinline bool isAllocated() const;

			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};

		void setPlanesCollection(const PlanesCollection* newPlanes, int* __restrict planeRemapTable, bool addMissingPlanes);

		__forceinline Node& accessNode(NodeId nodeId);

	protected:
		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

__forceinline hkcdPlanarSolid::Node& hkcdPlanarSolid::NodeStorage::accessNode(NodeId nodeId)
{
	return m_storage[nodeId.value()];
}

__forceinline int hkcdPlanarSolid::NodeStorage::getCapacity() const
{
	return m_storage.getSize();
}

__forceinline bool hkcdPlanarSolid::Node::isAllocated() const
{
	return m_typeAndFlags != NODE_TYPE_FREE;
}

__forceinline hkcdPlanarSolid::Node& hkcdPlanarSolid::accessNode(NodeId nodeId)	{	return m_nodes->accessNode(nodeId);	}

// src: Havok 2013.2 hkcdPlanarSolid.cpp:101 (setPlanesCollection)
//	Sets a new planes collection. If the plane remapping table is non-null, the plane Ids on all nodes will be re-set as well (i.e. to match the plane Ids in the new collection)
void hkcdPlanarSolid::setPlanesCollection(const PlanesCollection* newPlanes, int* __restrict planeRemapTable, bool addMissingPlanes)
{
	// Remap all plane Ids if necessary
	if ( planeRemapTable && m_planes && newPlanes && (m_planes != newPlanes) )
	{
		for (int ni = m_nodes->getCapacity() - 1; ni >= 0; ni--)
		{
			const NodeId nodeId		(ni);
			Node& node				= accessNode(nodeId);
			const PlaneId oldPlaneId = node.m_planeId;

			if ( node.isAllocated() && oldPlaneId.isValid() )
			{
				const int oldPlaneIdx		= oldPlaneId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
				int newPlaneIdx				= planeRemapTable[oldPlaneIdx] & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
				Plane oldPlane;				m_planes->getPlane(oldPlaneId, oldPlane);
				// We may want to add the plane now
				if ( addMissingPlanes && !PlaneId(newPlaneIdx).isValid() )
				{
					newPlaneIdx						= ((PlanesCollection*)newPlanes)->addPlane(oldPlane).value();
					planeRemapTable[oldPlaneIdx]	= newPlaneIdx;
				}
				Plane newPlane;				newPlanes->getPlane(PlaneId(newPlaneIdx), newPlane);
				const PlaneId newPlaneId	(newPlaneIdx | (hkcdPlanarGeometryPredicates::sameOrientation(oldPlane, newPlane) ? 0 : hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG));

				node.m_planeId = newPlaneId;
			}
		}
	}

	m_planes = newPlanes;
}
}   // namespace f4m_141f2d8c0

// @f4 0x141f2e2b0
// hkcdPlanarSolid::shiftPlaneIds   hkcdplanarsolid.cpp:146
namespace f4m_141f2e2c0 {
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    T* operator->() const { return m_pntr; }

    T* m_pntr;
};

template<typename T>
class hkArray
{
public:
    int getSize() const { return m_size; }

    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarSolid
{
public:
    enum
    {
        NODE_TYPE_FREE      = 15,
        INVALID_PLANE_ID    = 0x0FFFFFFF,
        FLIPPED_PLANE_BIT   = 0x10000000,
        NUM_BOUNDING_PLANES = 6
    };

    struct PlaneId
    {
        PlaneId() {}

        explicit PlaneId(hkUint32 value) : m_value(value) {}

        hkUint32 value() const { return m_value; }

        hkUint32 valueUnflipped() const { return m_value & ~FLIPPED_PLANE_BIT; }

        bool isValid() const { return m_value != INVALID_PLANE_ID; }

        hkUint32 m_value;
    };

    struct Node
    {
        hkUint32 m_parent;
        hkUint32 m_left;
        hkUint32 m_right;
        hkUint32 m_nextFreeNodeId;
        PlaneId  m_planeId;
        hkUint32 m_data;
        hkUint32 m_typeAndFlags;
    };

    class NodeStorage : public hkReferencedObject
    {
    public:
        hkArray<Node> m_storage;
    };

    void shiftPlaneIds(int offsetValue);

    unsigned char                                    m_base[24];
    hkRefPtr<NodeStorage>                            m_nodes;
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
    hkUint32                                         m_rootNodeId;
};

// Adds offsetValue to the plane id of every allocated node that uses a non-boundary plane.
// src: PC_PDB_2019 0x141f2e2c0
void hkcdPlanarSolid::shiftPlaneIds(int offsetValue)
{
    for (int k = m_nodes->m_storage.getSize() - 1; k >= 0; k--)
    {
        Node& node = m_nodes->m_storage[k];
        const PlaneId planeId = node.m_planeId;
        if (node.m_typeAndFlags != NODE_TYPE_FREE && planeId.isValid() && (int)planeId.valueUnflipped() >= NUM_BOUNDING_PLANES)
        {
            node.m_planeId = PlaneId(planeId.value() + offsetValue);
        }
    }
}
}   // namespace f4m_141f2e2c0

// @f4 0x141f2e320
// hkcdPlanarSolid::collapseIdenticalLabels   hkcdplanarsolid.cpp:193
namespace f4m_141f2e330 {
// Havok 2014.1 hkcdPlanarEntity.h, hkcdPlanarSolid.h, hkcdPlanarSolid.inl, only what this function uses.
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarEntity : public hkReferencedObject
{
	protected:

		hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

		enum NodeTypes
		{
			NODE_TYPE_INTERNAL	= 0x0,
			NODE_TYPE_IN		= 0x1,
			NODE_TYPE_OUT		= 0x2,
			NODE_TYPE_UNKNOWN	= 0x3,
			NODE_TYPE_INVALID	= 0x4,
			NODE_TYPE_FREE		= 0xF,
		};

		struct Node
		{
			__forceinline void clear() { m_typeAndFlags = NODE_TYPE_FREE; }

			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};

		struct NodeStorage : public hkReferencedObject
		{
			__forceinline const Node& getNode(NodeId nodeId) const	{ return m_storage[nodeId.value()]; }
			__forceinline Node& accessNode(NodeId nodeId)			{ return m_storage[nodeId.value()]; }
			__forceinline int getCapacity() const					{ return m_storage.getSize(); }
			__forceinline void release(NodeId nodeId)
			{
				accessNode(nodeId).m_nextFreeNodeId = m_firstFreeNodeId;
				accessNode(nodeId).clear();
				m_firstFreeNodeId = nodeId;
			}

			protected:

			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		__forceinline const Node& getNode(NodeId nodeId) const	{ return m_nodes->getNode(nodeId); }
		__forceinline Node& accessNode(NodeId nodeId)			{ return m_nodes->accessNode(nodeId); }

		__forceinline bool canCollapse(NodeId nodeId) const
		{
			if ( !nodeId.isValid() ) return false;
			const Node& node		= getNode(nodeId);
			const Node& nodeLeft	= getNode(node.m_left);
			const Node& nodeRight	= getNode(node.m_right);
			return	(nodeLeft.m_typeAndFlags == nodeRight.m_typeAndFlags) &&
					((nodeLeft.m_typeAndFlags == hkcdPlanarSolid::NODE_TYPE_IN) || (nodeLeft.m_typeAndFlags == hkcdPlanarSolid::NODE_TYPE_OUT));
		}

		hkBool32 collapseIdenticalLabels();

	protected:

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

// Collapses internal nodes whose two children are the same leaf label, walking up to the root.
// src: PC_PDB_2019 0x141f2e330
hkBool32 hkcdPlanarSolid::collapseIdenticalLabels()
{
	int numIterations = -1;
	bool found;
	do
	{
		found = false;
		numIterations++;
		for (int ni = m_nodes->getCapacity() - 1; ni >= 0; ni--)
		{
			if ( getNode(NodeId(ni)).m_typeAndFlags == NODE_TYPE_INTERNAL )
			{
				for (NodeId nodeId(ni); canCollapse(nodeId); nodeId = getNode(nodeId).m_parent)
				{
					accessNode(nodeId).m_typeAndFlags = getNode(getNode(nodeId).m_left).m_typeAndFlags;
					m_nodes->release(accessNode(nodeId).m_left);
					m_nodes->release(accessNode(nodeId).m_right);
					accessNode(nodeId).m_left	= NodeId::invalid();
					accessNode(nodeId).m_right	= NodeId::invalid();
					found = true;
				}
			}
		}
	} while ( found );

	return numIterations;
}
}   // namespace f4m_141f2e330

// @f4 0x141f2e740
// hkcdPlanarSolid::collapseUnknownLabels   hkcdplanarsolid.cpp:720
namespace f4m_141f2e750 {
class hkcdPlanarGeometryPlanesCollection;
class hkGeometry;

// Havok 2014.1 hkcdPlanarEntity.h, only what this function uses.
class hkcdPlanarEntityDebugger : public hkReferencedObject
{
};

class hkcdPlanarEntity : public hkReferencedObject
{
	public:

		typedef hkcdPlanarGeometryPrimitives::PlaneId					PlaneId;
		typedef hkcdPlanarGeometryPlanesCollection						PlanesCollection;

		virtual void extractGeometry(hkGeometry& geomOut) const {}

	protected:

		hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

// Havok 2014.1 hkcdPlanarSolid.h, hkcdPlanarSolid.inl, only what this function uses.
class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct Node;
		struct NodeIdDiscriminant {}; typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		struct NodeStorage : public hkReferencedObject
		{
			public:

				__forceinline const Node& getNode(NodeId nodeId) const;
				__forceinline Node& accessNode(NodeId nodeId);
				__forceinline int getCapacity() const;
				__forceinline void release(NodeId nodeId);

			protected:

				hkArray<Node> m_storage;
				NodeId m_firstFreeNodeId;
		};

	public:

		enum NodeTypes
		{
			NODE_TYPE_INTERNAL	= 0x0,
			NODE_TYPE_IN		= 0x1,
			NODE_TYPE_OUT		= 0x2,
			NODE_TYPE_UNKNOWN	= 0x3,
			NODE_TYPE_INVALID	= 0x4,
			NODE_TYPE_FREE		= 0xF,
		};

		struct Node
		{
			__forceinline bool isAllocated() const;
			__forceinline void clear();

			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};

	public:

		hkBool32 collapseUnknownLabels();

		__forceinline const Node& getNode(NodeId nodeId) const;
		__forceinline Node& accessNode(NodeId nodeId);

	protected:

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const PlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

__forceinline const hkcdPlanarSolid::Node& hkcdPlanarSolid::NodeStorage::getNode(NodeId nodeId) const
{
	return m_storage[nodeId.value()];
}

__forceinline hkcdPlanarSolid::Node& hkcdPlanarSolid::NodeStorage::accessNode(NodeId nodeId)
{
	return m_storage[nodeId.value()];
}

__forceinline int hkcdPlanarSolid::NodeStorage::getCapacity() const
{
	return m_storage.getSize();
}

__forceinline void hkcdPlanarSolid::NodeStorage::release(NodeId nodeId)
{
	accessNode(nodeId).m_nextFreeNodeId = m_firstFreeNodeId;
	accessNode(nodeId).clear();
	m_firstFreeNodeId = nodeId;
}

__forceinline const hkcdPlanarSolid::Node& hkcdPlanarSolid::getNode(NodeId nodeId) const	{	return m_nodes->getNode(nodeId);	}
__forceinline hkcdPlanarSolid::Node& hkcdPlanarSolid::accessNode(NodeId nodeId)			{	return m_nodes->accessNode(nodeId);	}

__forceinline bool hkcdPlanarSolid::Node::isAllocated() const
{
	return m_typeAndFlags != NODE_TYPE_FREE;
}

__forceinline void hkcdPlanarSolid::Node::clear()
{
	m_typeAndFlags = NODE_TYPE_FREE;
}

// Collapses internal nodes that still have an unknown child into their other child.
// src: PC_PDB_2019 0x141f2e750
hkBool32 hkcdPlanarSolid::collapseUnknownLabels()
{
	hkBool32 numCollapsed = 0;
	bool found = true;
	while ( found )
	{
		found = false;
		for (int ni = m_nodes->getCapacity() - 1; ni >= 0; ni--)
		{
			const NodeId nodeId(ni);
			Node& node = accessNode(nodeId);
			if ( node.m_typeAndFlags == NODE_TYPE_INTERNAL )
			{
				const Node& nodeLeft	= getNode(node.m_left);
				const Node& nodeRight	= getNode(node.m_right);
				if ( (nodeLeft.m_typeAndFlags == NODE_TYPE_UNKNOWN) || (nodeRight.m_typeAndFlags == NODE_TYPE_UNKNOWN) )
				{
					const NodeId childId	= (nodeLeft.m_typeAndFlags == NODE_TYPE_UNKNOWN) ? node.m_right : node.m_left;
					Node& child				= accessNode(childId);
					if ( node.m_parent.isValid() )
					{
						Node& parent = accessNode(node.m_parent);
						if ( parent.m_left == nodeId )
						{
							parent.m_left = childId;
						}
						else
						{
							parent.m_right = childId;
						}
					}
					else
					{
						m_rootNodeId = childId;
					}

					if ( child.isAllocated() )
					{
						child.m_parent = node.m_parent;
					}

					const NodeId unknownId = (nodeLeft.m_typeAndFlags == NODE_TYPE_UNKNOWN) ? node.m_left : node.m_right;
					m_nodes->release(unknownId);
					m_nodes->release(nodeId);
					numCollapsed++;
					found = true;
				}
			}
		}
	}

	return numCollapsed;
}
}   // namespace f4m_141f2e750

// @f4 0x141f2f150
// hkcdPlanarSolid::collectUsedPlaneIds   hkcdplanarsolid.cpp:168
namespace f4m_141f2f160 {
// src: PC_PDB_2019 0x141f2f160
template <class T> class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBitField
{
public:
    void set(int i) { m_words[i >> 5] |= (1 << (i & 0x1f)); }
    hkArray<unsigned int> m_words;
    int m_numBits;
};

struct hkcdPlanarSolidNode
{
    char pad00[0x10];
    unsigned int m_planeId;      // +0x10
    char pad14[0x4];
    unsigned int m_typeAndFlags; // +0x18
};

class hkcdPlanarSolidNodeStorage
{
public:
    char pad00[0x10];
    hkArray<hkcdPlanarSolidNode> m_nodes; // +0x10
};

class hkcdPlanarSolid
{
public:
    void collectUsedPlaneIds(hkBitField& usedPlaneIdsOut) const;
    char pad00[0x18];
    hkcdPlanarSolidNodeStorage* m_nodes; // +0x18
};

void hkcdPlanarSolid::collectUsedPlaneIds(hkBitField& usedPlaneIdsOut) const
{
    for (int i = m_nodes->m_nodes.getSize() - 1; i >= 0; i--)
    {
        const hkcdPlanarSolidNode& node = m_nodes->m_nodes[i];
        const unsigned int planeId = node.m_planeId;
        if (node.m_typeAndFlags != 0xf && planeId != 0xfffffff)
            usedPlaneIdsOut.set(planeId & ~0x10000000);
    }
    for (int k = 5; k >= 0; k--)
        usedPlaneIdsOut.set(k);
}
}   // namespace f4m_141f2f160

// @f4 0x141f2f5a0
// hkcdPlanarSolid::computeMaxDepth   hkcdplanarsolid.cpp:1386
namespace f4m_141f2f5b0 {
// Havok 2014.1 hkcdPlanarEntity, hkcdPlanarSolid, only what this function uses.
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarEntity : public hkReferencedObject
{
	public:

		hkcdPlanarEntityDebugger* m_debugger;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

		enum NodeTypes
		{
			NODE_TYPE_INTERNAL	= 0x0,
			NODE_TYPE_IN		= 0x1,
			NODE_TYPE_OUT		= 0x2,
			NODE_TYPE_UNKNOWN	= 0x3,
			NODE_TYPE_INVALID	= 0x4,
			NODE_TYPE_FREE		= 0xF,
		};

		struct Node
		{
			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};

		struct NodeStorage : public hkReferencedObject
		{
			__forceinline const Node& getNode(NodeId nodeId) const	{ return m_storage[nodeId.value()]; }
			__forceinline int getCapacity() const					{ return m_storage.getSize(); }

			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		__forceinline const Node& getNode(NodeId nodeId) const { return m_nodes->getNode(nodeId); }

		int computeMaxDepth() const;

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

// src: PC_PDB_2019 0x141f2f5b0
int hkcdPlanarSolid::computeMaxDepth() const
{
	int maxDepth = 0;
	for (int ni = m_nodes->getCapacity() - 1; ni >= 0; ni--)
	{
		const NodeId nodeId(ni);
		const Node& node = getNode(nodeId);
		NodeId parentId = nodeId;
		if ( (node.m_typeAndFlags == NODE_TYPE_INTERNAL) &&
			 node.m_left.isValid() && (getNode(node.m_left).m_typeAndFlags != NODE_TYPE_INTERNAL) &&
			 node.m_right.isValid() && (getNode(node.m_right).m_typeAndFlags != NODE_TYPE_INTERNAL) )
		{
			int depth = 0;
			for ( ; parentId.isValid(); parentId = getNode(parentId).m_parent)
			{
				depth++;
			}
			maxDepth = hkMath::max2(depth, maxDepth);
		}
	}
	return maxDepth;
}
}   // namespace f4m_141f2f5b0

// @f4 0x141f2f630
// hkcdPlanarSolid::clear   hkcdplanarsolid.cpp:71
namespace f4m_141f2f640 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
    uint8_t pad20[0x8];
    unsigned int m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    unsigned int m20; // +0x20
};


void* hkcdPlanarSolid_clear(Object* apArg1)
{
    Object2* value = apArg1->m18;
    apArg1->m18->m18 = 0;
    value->m20 = 0xffffffff;
    apArg1->m28 = 0xffffffff;
    return value;
}
}   // namespace f4m_141f2f640

// @f4 0x141f2f650
// hkcdPlanarSolid::computeNumNodesWithLabel   hkcdplanarsolid.cpp:1439
namespace f4m_141f2f660 {
struct hkcdPlanarSolidNode { char unk00[0x18]; unsigned int m_label; };
struct NodeStorage { char unk00[0x10]; hkcdPlanarSolidNode* m_data; int m_size; };
class hkcdPlanarSolid
{
public:
    virtual void v0();
    char unk08[0x10];
    NodeStorage* m_nodes;
    void* m_planes;
    unsigned int m_rootNodeId;
    int hkcdPlanarSolid_computeNumNodesWithLabel(unsigned int label) const;
};
// src: PC_PDB_2019 0x141f2f660
int hkcdPlanarSolid::hkcdPlanarSolid_computeNumNodesWithLabel(unsigned int label) const
{
    int n = 0;
    for (int i = m_nodes->m_size - 1; i >= 0; --i)
    {
        unsigned int l = m_nodes->m_data[i].m_label;
        if (l != 15 && l == label)
            ++n;
    }
    return n;
}
}   // namespace f4m_141f2f660

// @f4 0x141f2f6a0
// hkcdPlanarSolid::computeNumLeafNodes   hkcdplanarsolid.cpp:1420
namespace f4m_141f2f6b0 {
struct hkcdPlanarSolidNode
{
    char pad00[0x18];
    uint32_t m_typeAndFlags;     // 0x18
};

struct hkcdPlanarSolidNodeStorage
{
    char pad00[0x10];
    hkcdPlanarSolidNode* m_data;     // 0x10
    int m_size;                      // 0x18
};

class hkcdPlanarEntity
{
public:
    char pad00[0x18];
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    int computeNumLeafNodes() const;

    hkcdPlanarSolidNodeStorage* m_nodes;     // 0x18
};

// src: PC_PDB_2019 0x141f2f6b0
int hkcdPlanarSolid::computeNumLeafNodes() const
{
    int numLeaves = 0;
    for (int i = m_nodes->m_size - 1; i >= 0; i--)
    {
        const hkcdPlanarSolidNode& node = m_nodes->m_data[i];
        if (node.m_typeAndFlags != 0xf && node.m_typeAndFlags != 0)
            numLeaves++;
    }
    return numLeaves;
}
}   // namespace f4m_141f2f6b0

// @f4 0x141f2f890
// hkcdPlanarSolid::pickSplittingPlane   hkcdplanarsolid.cpp:353
namespace f4m_141f2f8a0 {
// src: PC_PDB_2019 0x141f2f8a0

struct hkPseudoRandomGenerator
{
	unsigned int m_seed;
	unsigned int m_current;

	unsigned int getRand32()
	{
		m_current = m_current * 1664525 + 1013904223;
		return m_current;
	}
};

struct hkcdPlanarGeometryPolygonCollection
{
	struct PolygonIdDiscriminant {};
	typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

struct hkcdPlanarGeometry
{
	hkcdPlanarGeometryPredicates::Orientation approxClassify(PolygonId polygonId, PlaneId planeId) const;
};

struct hkcdPlanarSolid
{
	int pickSplittingPlane(const hkcdPlanarGeometry& geom, hkPseudoRandomGenerator& rng, const PlaneId* planeIds, int numPlanes, const PolygonId* polygonIds, int numPolygons);
};

int hkcdPlanarSolid::pickSplittingPlane(const hkcdPlanarGeometry& geom, hkPseudoRandomGenerator& rng, const PlaneId* planeIds, int numPlanes, const PolygonId* polygonIds, int numPolygons)
{
	int bestPlane = -1;
	int bestScore = -0x7FFFFFFF;

	for (int trial = 0; trial < 5; ++trial)
	{
		unsigned int candidate = rng.getRand32() % (unsigned int)numPlanes;
		PlaneId planeId = planeIds[(int)candidate];
		int numFront = 0;
		int numSplit = 0;
		int numBehind = 0;

		for (int i = 0; i < numPolygons; ++i)
		{
			if (i == (int)candidate)
				continue;

			switch (geom.approxClassify(polygonIds[i], planeId))
			{
			case hkcdPlanarGeometryPredicates::IN_FRONT_OF:
				++numFront;
				break;
			case hkcdPlanarGeometryPredicates::BEHIND:
				++numBehind;
				break;
			case hkcdPlanarGeometryPredicates::INTERSECT:
				++numSplit;
				break;
			default:
				break;
			}
		}

		int score = numFront - 8 * numSplit;
		if (score > bestScore)
		{
			bestScore = score;
			bestPlane = (int)candidate;
		}
	}
	return bestPlane;
}
}   // namespace f4m_141f2f8a0

// @f4 0x141f31960
// hkAlgorithm::intersectionOfSortedLists<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> >   hksort.h:366
namespace f4m_141f31970 {
template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    bool operator<(const hkHandle& other) const { return m_value < other.m_value; }
    bool operator==(const hkHandle& other) const { return m_value == other.m_value; }
    void operator=(const hkHandle& other) { m_value = other.m_value; }

    TYPE m_value;
};

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
}

typedef hkHandle<unsigned int, 0x0FFFFFFF, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

namespace hkAlgorithm
{
    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    template<typename T>
    class eq
    {
    public:
        bool operator()(const T& a, const T& b) { return a == b; }
    };

    // Writes the elements present in both sorted lists to elementsAB; returns their number.
    // (The overload with hkAlgorithm::less / eq comparators, inlined.)
    // src: PC_PDB_2019 0x141f31970
    template<typename T>
    int intersectionOfSortedLists(const T* __restrict elementsA, int numElementsA, const T* __restrict elementsB, int numElementsB,
                                  T* __restrict elementsAB)
    {
        less<T> cmpLess;
        eq<T> cmpEq;
        int numAB = 0;
        int a = 0;
        int b = 0;
        while (a < numElementsA && b < numElementsB)
        {
            const T& eA = elementsA[a];
            const T& eB = elementsB[b];
            if (cmpLess(eA, eB))
            {
                a++;
            }
            else if (cmpEq(eA, eB))
            {
                elementsAB[numAB++] = eA;
                a++;
                b++;
            }
            else
            {
                b++;
            }
        }
        return numAB;
    }

    template int intersectionOfSortedLists<PlaneId>(const PlaneId* __restrict elementsA, int numElementsA, const PlaneId* __restrict elementsB,
                                                    int numElementsB, PlaneId* __restrict elementsAB);
}
}   // namespace f4m_141f31970

// @f4 0x141f319e0
// hkAlgorithm::intersectionOfSortedLists<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>,hkAlgorithm::less<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives   hksort.h:281
namespace f4m_141f319f0 {
template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    bool operator<(const hkHandle& other) const { return m_value < other.m_value; }
    bool operator==(const hkHandle& other) const { return m_value == other.m_value; }
    void operator=(const hkHandle& other) { m_value = other.m_value; }

    TYPE m_value;
};

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
}

typedef hkHandle<unsigned int, 0x0FFFFFFF, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

namespace hkAlgorithm
{
    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    template<typename T>
    class eq
    {
    public:
        bool operator()(const T& a, const T& b) { return a == b; }
    };

    // Writes the elements present in both sorted lists to elementsAB; returns their number.
    // src: PC_PDB_2019 0x141f319f0
    template<typename T, typename L, typename E>
    int intersectionOfSortedLists(const T* __restrict elementsA, int numElementsA, const T* __restrict elementsB, int numElementsB,
                                  T* __restrict elementsAB, L cmpLess, E cmpEq)
    {
        int numAB = 0;
        int a = 0;
        int b = 0;
        while (a < numElementsA && b < numElementsB)
        {
            const T& eA = elementsA[a];
            const T& eB = elementsB[b];
            if (cmpLess(eA, eB))
            {
                a++;
            }
            else if (cmpEq(eA, eB))
            {
                elementsAB[numAB++] = eA;
                a++;
                b++;
            }
            else
            {
                b++;
            }
        }
        return numAB;
    }

    template int intersectionOfSortedLists<PlaneId, less<PlaneId>, eq<PlaneId> >(const PlaneId* __restrict elementsA, int numElementsA,
        const PlaneId* __restrict elementsB, int numElementsB, PlaneId* __restrict elementsAB, less<PlaneId> cmpLess, eq<PlaneId> cmpEq);
}
}   // namespace f4m_141f319f0

// @f4 0x141f32130
// hkcdPlanarSolid::NodeStorage::NodeStorage   hkcdplanarsolid.h:48
namespace f4m_141f32140 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    int m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x4];
    int m20; // +0x20
};

extern unsigned char DAT_142e641c8[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayBase_append(Object2*, void*, void*, int);

Object* hkcdPlanarSolid_NodeStorage_ctor(Object* apArg1, Object3* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e641c8;
    Object2* sub = (Object2*)&apArg1->m10;
    sub->mc = 0x80000000;
    sub->m0 = 0;
    sub->m8 = 0;
    apArg1->m20 = apArg2->m20;
    hkArrayBase_append(sub, hkContainerHeapAllocator_s_alloc, apArg2->m10, apArg2->m18);
    return apArg1;
}
}   // namespace f4m_141f32140

// @f4 0x141f32310
// hkArray<hkArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>,hkContainerHeapAllocator>,hkContainerHeapAllocator>::~hkArray<hkArray<hkHandle<unsigned int,268435455   hkarray.inl:533
namespace f4m_141f32320 {
// src: PC_PDB_2019 0x141572400 (twin 0x141f32320)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_141f32320 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_141f32320 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    

    ~InnerArr_141f32320() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f32320*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_141f32320 {
    InnerArr_141f32320* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141f32320();
};

hkArray_141f32320::~hkArray_141f32320() {
    InnerArr_141f32320* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_141f32320();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_141f32320*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_141f32320)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141f32320

// @f4 0x141f324d0
// hkcdBspImpl::Stack::~Stack
namespace f4m_141f324e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f324e0)

struct hkMemoryAllocator_141f324e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f324e0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f324e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f324e0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f324e0<Elem_141f324e0>;
}   // namespace f4m_141f324e0

// @f4 0x141f32530
// hkcdPlanarSolid::NodeStorage::operator new   hkcdplanarsolid.h:35
namespace f4m_141f32540 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkcdPlanarSolid_NodeStorage_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f32540

// @f4 0x141f32840
// hkcdPlanarSolid::`scalar deleting destructor'
namespace f4m_141f32850 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdPlanarSolid_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141f32850(hkObj* self, uint32_t flags) {
    hkcdPlanarSolid_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f32850

// @f4 0x141f32b20
// hkArrayBase<hkArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>,hkContainerHeapAllocator> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f32b30 {
// src: PC_PDB_2019 0x141571400 (twin 0x141f32b30)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_141f32b30 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f32b30 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~Elem_141f32b30() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f32b30*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayBase_141f32b30 {
    Elem_141f32b30* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_clearAndDeallocate_2(hkMemoryAllocator_141f32b30& alloc) {
        Elem_141f32b30* p = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            p[i].~Elem_141f32b30();
        }
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(Elem_141f32b30)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

void call_141f32b30(hkArrayBase_141f32b30* a, hkMemoryAllocator_141f32b30& alloc) {
    a->hkArrayBase_clearAndDeallocate_2(alloc);
}
}   // namespace f4m_141f32b30

// @f4 0x141f32d10
// hkArrayBase<hkArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>,hkContainerHeapAllocator> >::_expandOne   hkarray.inl:361
namespace f4m_141f32d20 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h
// src: PC_PDB_2019 0x14197bd50 (the real name: struct hkgpIndexedMesh::SetInfos & hkArrayBase<struct hkgpIndexedMesh::SetInfos>::hkArrayBase_expandOne_3(class hkMemoryAllocator &)); 0x1414d7200 (hkArrayUtil::_reserveMore)



class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void construct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T;
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF), DONT_DEALLOCATE_FLAG = int(0x80000000) };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& hkArrayBase_expandOne_3(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_expandOne (src: PC_PDB_2019 0x14197bd50); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
T& hkArrayBase<T>::hkArrayBase_expandOne_3(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::construct(m_data + m_size, 1, hkTrait::TypeIsClass());
    return m_data[m_size++];
}

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

// src: PDB 1.10.155 (the member of hkgpIndexedMesh::SetInfos)
class hkgpIndexedMesh
{
public:
    struct SetInfos
    {
        hkArray<int, hkContainerHeapAllocator> m_links;
    };
};

template hkgpIndexedMesh::SetInfos& hkArrayBase<hkgpIndexedMesh::SetInfos>::hkArrayBase_expandOne_3(hkMemoryAllocator& alloc);
}   // namespace f4m_141f32d20

// @f4 0x141f32eb0
// hkArrayBase<hkArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>,hkContainerHeapAllocator> >::_pushBack   hkarray.inl:274
namespace f4m_141f32ec0 {
// src: PC_PDB_2019 0x141f32ec0
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int);
    virtual void blockFree(void*,int);
    virtual void* bufAlloc(int&);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
class hkArrayUtil { public: static void _reserveMore(hkMemoryAllocator&,void*,int); };
class hkcdPlanarGeometryPrimitives { public: struct PlaneIdDiscriminant {}; };
template<class T,T invalid,class Tag> struct hkHandle { T value; };
template<class T> class hkArrayBase {
public:
    T* data;
    int size,capacity;
    void _pushBack(hkMemoryAllocator& alloc,const T& value);
};
template<class T,class Allocator> class hkArray : public hkArrayBase<T> {
public:
    static T* allocate(int& count) {
        if (!count) return 0;
        int bytes=count * sizeof(T);
        T* data=static_cast<T*>(Allocator::get().bufAlloc(bytes));
        count=bytes/int(sizeof(T));
        return data;
    }
    static void copy(T* dest,const T* source,int count) {
        for(int i=0;i<count;++i) dest[i]=source[i];
    }
    hkArray() { data=0; size=0; capacity=0x80000000; }
};
typedef hkHandle<unsigned,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneHandle;
typedef hkArray<PlaneHandle,hkContainerHeapAllocator> PlaneArray;
template<> void hkArrayBase<PlaneArray>::_pushBack(hkMemoryAllocator& alloc,const PlaneArray& value) {
    if (size == (capacity & 0x3fffffff)) hkArrayUtil::_reserveMore(alloc,this,sizeof(PlaneArray));
    PlaneArray* element = data + size;
    if (element) {
        new (element) PlaneArray;
        int allocated = value.size;
        const int count = allocated;
        PlaneHandle* buffer = PlaneArray::allocate(allocated);
        element->size = count;
        element->data = buffer;
        element->capacity = allocated ? allocated : 0x80000000;
        PlaneArray::copy(buffer,value.data,count);
    }
    ++size;
}
}   // namespace f4m_141f32ec0

// @f4 0x141f33280
// hkcdPlanarSolid::ArrayMgr::allocArrayStorage   hkcdplanarsolid.inl:343
namespace f4m_141f33290 {
// Allocates storage for one polygon array of a planar solid and copies the polygon ids into it,
// keeping the flag bits of each storage word and marking the last entry as the end of the array.

typedef unsigned int hkUint32;

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkcdPlanarGeometryPolygonCollection
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

namespace hkcdPlanarGeometryPrimitives
{
    // src: RTTI (hkcdPlanarGeometryPrimitives::Collection<28>)
    template <int NBITS>
    class Collection : public hkReferencedObject
    {
    public:
        // src: PC_PDB_2019 0x141f18920
        hkUint32 blockAlloc(hkUint32& blockSize);

        hkArray<hkUint32, hkContainerHeapAllocator> m_storage;  // src: reasoned name
        hkUint32 m_primaryBitmap;                               // src: reasoned name
        hkUint32 m_secondaryBitmaps[NBITS - 2];                 // src: reasoned name
        hkUint32 m_freeBlocks[NBITS - 2][32];                   // src: reasoned name
    };
}

namespace hkcdPlanarSolid
{
    struct ArrayIdDiscriminant;
    typedef hkHandle<hkUint32, 0xFFFFFFFF, ArrayIdDiscriminant> ArrayId;

    // src: reasoned name
    struct ArraySlot
    {
        hkUint32 m_offset;  // src: reasoned name
        int m_size;         // src: reasoned name
    };

    // src: RTTI (hkcdPlanarSolid::ArrayMgr)
    struct ArrayMgr : public hkcdPlanarGeometryPrimitives::Collection<28>
    {
        void allocArrayStorage(ArrayId arrayId, const hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId, hkContainerHeapAllocator>& polygonIds);

        hkArray<ArraySlot, hkContainerHeapAllocator> m_arrays;  // src: reasoned name
        int m_firstFreeArray;                                  // src: reasoned name
    };

    // src: PC_PDB_2019 0x141f33290
    void ArrayMgr::allocArrayStorage(ArrayId arrayId, const hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId, hkContainerHeapAllocator>& polygonIds)
    {
        const int numPolygons = polygonIds.m_size;
        const hkcdPlanarGeometryPolygonCollection::PolygonId* srcIds = polygonIds.m_data;
        ArraySlot& slot = m_arrays.m_data[(int)arrayId.m_value];

        hkUint32 blockSize = (hkUint32)numPolygons < 4 ? 4 : (hkUint32)numPolygons;
        slot.m_offset = blockAlloc(blockSize);
        slot.m_size = numPolygons;

        hkUint32* dstIds = &m_storage.m_data[(int)slot.m_offset];
        for (int k = numPolygons - 1; k >= 0; k--)
        {
            dstIds[k] = (dstIds[k] & 0xE0000000) | (srcIds[k].m_value & 0x1FFFFFFF);
        }
        dstIds[numPolygons - 1] |= 0x20000000;
    }
}
}   // namespace f4m_141f33290

// @f4 0x141f33330
// hkcdPlanarSolid::ArrayMgr::allocArrayStorage   hkcdplanarsolid.inl:326
namespace f4m_141f33340 {
// Allocates storage for one polygon array of a planar solid and copies the given polygon ids into it,
// keeping the flag bits of each storage word and marking the last entry as the end of the array.

typedef unsigned int hkUint32;

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkcdPlanarGeometryPolygonCollection
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

namespace hkcdPlanarGeometryPrimitives
{
    // src: RTTI (hkcdPlanarGeometryPrimitives::Collection<28>)
    template <int NBITS>
    class Collection : public hkReferencedObject
    {
    public:
        // src: PC_PDB_2019 0x141f18920
        hkUint32 blockAlloc(hkUint32& blockSize);

        hkArray<hkUint32, hkContainerHeapAllocator> m_storage;  // src: reasoned name
        hkUint32 m_primaryBitmap;                               // src: reasoned name
        hkUint32 m_secondaryBitmaps[NBITS - 2];                 // src: reasoned name
        hkUint32 m_freeBlocks[NBITS - 2][32];                   // src: reasoned name
    };
}

namespace hkcdPlanarSolid
{
    struct ArrayIdDiscriminant;
    typedef hkHandle<hkUint32, 0xFFFFFFFF, ArrayIdDiscriminant> ArrayId;

    // src: reasoned name
    struct ArraySlot
    {
        hkUint32 m_offset;  // src: reasoned name
        int m_size;         // src: reasoned name
    };

    // src: RTTI (hkcdPlanarSolid::ArrayMgr)
    struct ArrayMgr : public hkcdPlanarGeometryPrimitives::Collection<28>
    {
        void allocArrayStorage(ArrayId arrayId, const hkcdPlanarGeometryPolygonCollection::PolygonId* __restrict polygonIds, int numPolygons);

        hkArray<ArraySlot, hkContainerHeapAllocator> m_arrays;  // src: reasoned name
        int m_firstFreeArray;                                  // src: reasoned name
    };

    // src: PC_PDB_2019 0x141f33340
    void ArrayMgr::allocArrayStorage(ArrayId arrayId, const hkcdPlanarGeometryPolygonCollection::PolygonId* __restrict polygonIds, int numPolygons)
    {
        ArraySlot& slot = m_arrays.m_data[(int)arrayId.m_value];

        hkUint32 blockSize = (hkUint32)numPolygons < 4 ? 4 : (hkUint32)numPolygons;
        slot.m_offset = blockAlloc(blockSize);
        slot.m_size = numPolygons;

        hkUint32* dstIds = &m_storage.m_data[(int)slot.m_offset];
        for (int k = numPolygons - 1; k >= 0; k--)
        {
            dstIds[k] = (dstIds[k] & 0xE0000000) | (polygonIds[k].m_value & 0x1FFFFFFF);
        }
        dstIds[numPolygons - 1] |= 0x20000000;
    }
}
}   // namespace f4m_141f33340

// @f4 0x141f33420
// hkcdPlanarSolid::NodeStorage::allocate   hkcdplanarsolid.inl:29
namespace f4m_141f33430 {
class hkcdPlanarSolid {
public:
    struct NodeIdDiscriminant;
    typedef hkHandle<unsigned int, 4294967295u, NodeIdDiscriminant> NodeId;

    struct Node {
        Node() : m_planeId(0xffffffffu), m_typeAndFlags(15) {}

        unsigned int m_planeId;
        unsigned int m_left;
        unsigned int m_right;
        NodeId m_nextFreeNodeId;
        unsigned int m_parent;
        unsigned int m_material;
        unsigned int m_typeAndFlags;
    };

    struct NodeStorage : public hkReferencedObject {
        NodeId allocate();

        hkArray<Node> m_storage;
        NodeId m_firstFreeNodeId;
    };
};

// src: PC_PDB_2019 0x141f33430
hkcdPlanarSolid::NodeId hkcdPlanarSolid::NodeStorage::allocate() {
    if (m_firstFreeNodeId.isValid()) {
        const NodeId freeId = m_firstFreeNodeId;
        m_firstFreeNodeId = m_storage[m_firstFreeNodeId.value()].m_nextFreeNodeId;
        m_storage[freeId.value()].m_nextFreeNodeId = NodeId(0xffffffffu);
        return freeId;
    }
    Node& node = m_storage.expandOne();
    node.m_nextFreeNodeId = NodeId(0xffffffffu);
    return NodeId(m_storage.getSize() - 1);
}
}   // namespace f4m_141f33430

// @f4 0x141f335e0
// hkArrayBase<hkArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>,hkContainerHeapAllocator> >::clear   hkarray.inl:90
namespace f4m_141f335f0 {
// src: PC_PDB_2019 0x141f335f0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct CellLike_141f335f0
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x141f335f0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<CellLike_141f335f0>;
}   // namespace f4m_141f335f0

// @f4 0x141f337c0
// hkArray<hkArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>,hkContainerHeapAllocator>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f337d0 {
// src: PC_PDB_2019 0x141572400 (twin 0x141f337d0)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_141f337d0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_141f337d0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    

    ~InnerArr_141f337d0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f337d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_141f337d0 {
    InnerArr_141f337d0* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141f337d0();
};

hkArray_141f337d0::~hkArray_141f337d0() {
    InnerArr_141f337d0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_141f337d0();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_141f337d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_141f337d0)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141f337d0

// @f4 0x141f338c0
// hkcdPlanarSolid::createInsideNode   hkcdplanarsolid.inl:169
namespace f4m_141f338d0 {
// Havok 2014.1 hkcdPlanarEntity, hkcdPlanarSolid, only what this function uses.
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarEntity : public hkReferencedObject
{
	public:

		hkcdPlanarEntityDebugger* m_debugger;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

		enum NodeTypes
		{
			NODE_TYPE_INTERNAL	= 0x0,
			NODE_TYPE_IN		= 0x1,
			NODE_TYPE_OUT		= 0x2,
			NODE_TYPE_UNKNOWN	= 0x3,
			NODE_TYPE_INVALID	= 0x4,
			NODE_TYPE_FREE		= 0xF,
		};

		struct Node
		{
			__forceinline Node()
			:	m_parent(NodeId::invalid())
			,	m_typeAndFlags(NODE_TYPE_FREE)
			{}

			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};

		struct NodeStorage : public hkReferencedObject
		{
			__forceinline const Node& getNode(NodeId nodeId) const	{ return m_storage[nodeId.value()]; }
			__forceinline Node& accessNode(NodeId nodeId)			{ return m_storage[nodeId.value()]; }

			__forceinline NodeId allocate()
			{
				// Check if space
				if ( m_firstFreeNodeId.isValid() )
				{
					const NodeId ret	= m_firstFreeNodeId;
					m_firstFreeNodeId	= getNode(m_firstFreeNodeId).m_nextFreeNodeId;
					accessNode(ret).m_nextFreeNodeId = NodeId::invalid();
					return ret;
				}
				else
				{
					m_storage.expandOne().m_nextFreeNodeId = NodeId::invalid();
					return NodeId(m_storage.getSize() - 1);
				}
			}

			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		__forceinline Node& accessNode(NodeId nodeId) { return m_nodes->accessNode(nodeId); }

		NodeId createInsideNode(NodeId parentId);

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

// src: PC_PDB_2019 0x141f338d0
hkcdPlanarSolid::NodeId hkcdPlanarSolid::createInsideNode(NodeId parentId)
{
	NodeId inNodeId			= m_nodes->allocate();
	Node& nodeIn				= accessNode(inNodeId);
	nodeIn.m_left				= NodeId::invalid();
	nodeIn.m_right				= NodeId::invalid();
	nodeIn.m_typeAndFlags		= NODE_TYPE_IN;
	nodeIn.m_planeId			= PlaneId::invalid();
	nodeIn.m_parent			= parentId;
	nodeIn.m_data				= 0;
	return inNodeId;
}
}   // namespace f4m_141f338d0

// @f4 0x141f339c0
// hkcdPlanarSolid::createOutsideNode   hkcdplanarsolid.inl:182
namespace f4m_141f339d0 {
// Havok 2014.1 hkcdPlanarEntity, hkcdPlanarSolid, only what this function uses.
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarEntity : public hkReferencedObject
{
	public:

		hkcdPlanarEntityDebugger* m_debugger;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

		enum NodeTypes
		{
			NODE_TYPE_INTERNAL	= 0x0,
			NODE_TYPE_IN		= 0x1,
			NODE_TYPE_OUT		= 0x2,
			NODE_TYPE_UNKNOWN	= 0x3,
			NODE_TYPE_INVALID	= 0x4,
			NODE_TYPE_FREE		= 0xF,
		};

		struct Node
		{
			__forceinline Node()
			:	m_parent(NodeId::invalid())
			,	m_typeAndFlags(NODE_TYPE_FREE)
			{}

			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};

		struct NodeStorage : public hkReferencedObject
		{
			__forceinline const Node& getNode(NodeId nodeId) const	{ return m_storage[nodeId.value()]; }
			__forceinline Node& accessNode(NodeId nodeId)			{ return m_storage[nodeId.value()]; }

			__forceinline NodeId allocate()
			{
				// Check if space
				if ( m_firstFreeNodeId.isValid() )
				{
					const NodeId ret	= m_firstFreeNodeId;
					m_firstFreeNodeId	= getNode(m_firstFreeNodeId).m_nextFreeNodeId;
					accessNode(ret).m_nextFreeNodeId = NodeId::invalid();
					return ret;
				}
				else
				{
					m_storage.expandOne().m_nextFreeNodeId = NodeId::invalid();
					return NodeId(m_storage.getSize() - 1);
				}
			}

			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		__forceinline Node& accessNode(NodeId nodeId) { return m_nodes->accessNode(nodeId); }

		NodeId createOutsideNode(NodeId parentId);

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

// src: PC_PDB_2019 0x141f339d0
hkcdPlanarSolid::NodeId hkcdPlanarSolid::createOutsideNode(NodeId parentId)
{
	NodeId outNodeId			= m_nodes->allocate();
	Node& nodeOut				= accessNode(outNodeId);
	nodeOut.m_left				= NodeId::invalid();
	nodeOut.m_right				= NodeId::invalid();
	nodeOut.m_typeAndFlags		= NODE_TYPE_OUT;
	nodeOut.m_planeId			= PlaneId::invalid();
	nodeOut.m_parent			= parentId;
	nodeOut.m_data				= 0;
	return outNodeId;
}
}   // namespace f4m_141f339d0

// @f4 0x141f33c00
// hkArray<hkArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>,hkContainerHeapAllocator>,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141f33c10 {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141f33c10
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }

    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
}

typedef hkArray<hkHandle<unsigned int, 0x0FFFFFFF, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> PlaneIdArray;
template PlaneIdArray& hkArray<PlaneIdArray, hkContainerHeapAllocator>::expandOne();
}   // namespace f4m_141f33c10

// @f4 0x141f33d90
// hkFreeListArray<hkcdPlanarSolid::ArraySlot,hkHandle<unsigned int,4294967295,hkcdPlanarSolid::ArrayIdDiscriminant>,128,hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> >::grow   hkfreelistarray.inl:87
namespace f4m_141f33da0 {
// Havok: free-list array of planar-solid array slots; grow() enlarges the storage and threads the new slots onto the free list.

// src: Havok (class name)
struct hkResult {
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;  // src: Havok
};

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 0x1414d7140
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elementSize);
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void reserveExactly(int n)
    {
        if (getCapacity() < n) {
            hkArrayUtil::_reserve(Allocator::get(), this, n, int(sizeof(T)));
        }
    }

    void expandByUnchecked(int n) { m_size += n; }

    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    explicit hkHandle(int value) : m_value(static_cast<TYPE>(value)) {}
    TYPE value() const { return m_value; }

    TYPE m_value;  // src: Havok
};

// src: Havok (class name)
template <typename T>
struct hkDefaultFreeListArrayOperations {
    // An empty element keeps the index of the next free slot in its first 32 bits.
    static void setEmpty(T& element, uint32_t next) { reinterpret_cast<uint32_t&>(element) = next; }
};

// src: Havok (class name)
class hkcdPlanarSolid {
public:
    // src: Havok (nested type name)
    struct ArrayIdDiscriminant {
    };

    // src: Havok (nested type name)
    struct ArraySlot {
        ArraySlot() {}

        uint32_t unk00;
        uint32_t unk04;
    };
};

// src: Havok (class name)
template <typename ELEMENT, typename INDEX, int GROWTH, typename OPERATIONS>
class hkFreeListArray {
public:
    void grow(int growth);

    hkArray<ELEMENT> m_elements;  // src: Havok
    int m_firstFree;              // src: Havok
};

// src: PC_PDB_2019 0x141f33da0
template <typename ELEMENT, typename INDEX, int GROWTH, typename OPERATIONS>
void hkFreeListArray<ELEMENT, INDEX, GROWTH, OPERATIONS>::grow(int growth)
{
    const int oldCapacity = m_elements.getSize();
    int newCapacity = oldCapacity ? oldCapacity * 2 : 1;
    if (oldCapacity + growth > newCapacity) {
        newCapacity = oldCapacity + growth;
    }
    const int numAdded = newCapacity - oldCapacity;
    m_elements.reserveExactly(newCapacity);
    m_elements.expandByUnchecked(numAdded);

    // Link the new slots into the free list, the last one onto the old head.
    const int lastIndex = newCapacity - 1;
    for (int i = oldCapacity; i <= lastIndex; ++i) {
        ELEMENT* element = &m_elements[INDEX(i).value()];
        const int next = (i < lastIndex) ? i + 1 : m_firstFree;
        new (element) ELEMENT();
        OPERATIONS::setEmpty(*element, next);
    }
    m_firstFree = oldCapacity;
}

template void hkFreeListArray<hkcdPlanarSolid::ArraySlot, hkHandle<uint32_t, 0xFFFFFFFF, hkcdPlanarSolid::ArrayIdDiscriminant>,
                              128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> >::grow(int);
}   // namespace f4m_141f33da0

// @f4 0x141f33f10
// hkcdBspImpl::Stack::pop   hkcdplanarsolid.cpp:314
namespace f4m_141f33f20 {
struct Out_141f33f20 {
    hkUint32* m_0;
    hkUint32* m_8;
    int m_10;
    int m_14;
    hkUint32 m_18;
    hkUint32 m_1c;
};

void hkcdBspImpl_Stack_pop(hkArray<hkUint32>* arr, Out_141f33f20* out) {
    int sz = arr->getSize();
    out->m_18 = (*arr)[sz - 2] & 0x80000000u;
    out->m_1c = (*arr)[sz - 1];
    out->m_14 = (*arr)[sz - 2] & 0x7fffffffu;
    out->m_10 = (*arr)[sz - 3];
    out->m_8 = &(*arr)[sz - out->m_14 - 3];
    out->m_0 = &(*arr)[sz - out->m_14 - out->m_10 - 3];
    arr->setSize(sz - out->m_14 - out->m_10 - 3);
}
}   // namespace f4m_141f33f20

// @f4 0x141f33fd0
// hkcdBspImpl::Stack::push   hkcdplanarsolid.cpp:326
namespace f4m_141f33fe0 {
// src: PC_PDB_2019 0x141f33fe0

struct hkResult {
    int m_enum;
    hkResult() {}
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int reqCapacity, int elementSize);
};

template <typename T>
class hkArray {
public:
    void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, (n < cap2) ? cap2 : n, sizeof(T));
        }
        m_size = n;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdBspImpl {

struct StackEntry {
    const int* m_p00;   // +0x00
    const int* m_p08;   // +0x08
    int m_num0;         // +0x10
    int m_num1;         // +0x14
    int m_flag;         // +0x18
    int m_nodeId;       // +0x1c
};

class Stack {
public:
    hkArray<int> m_storage;

    void push(const StackEntry& entryIn);
};

// src: PC_PDB_2019 0x141f33fe0
void Stack::push(const StackEntry& entryIn)
{
    int total = m_storage.m_size + entryIn.m_num0 + entryIn.m_num1 + 3;
    m_storage.setSize(total);

    int n0 = entryIn.m_num0;
    const int* src0 = entryIn.m_p00;
    int* dst0 = &m_storage.m_data[total - n0 - entryIn.m_num1 - 3];
    for (int i = 0; i < n0; ++i) {
        *dst0++ = *src0++;
    }

    int n1 = entryIn.m_num1;
    const int* src1 = entryIn.m_p08;
    int* dst1 = &m_storage.m_data[total - n1 - 3];
    for (int i = 0; i < n1; ++i) {
        *dst1++ = *src1++;
    }

    m_storage.m_data[total - 3] = entryIn.m_num0;
    m_storage.m_data[total - 2] = (entryIn.m_flag ? 0x80000000 : 0) | entryIn.m_num1;
    m_storage.m_data[total - 1] = entryIn.m_nodeId;
}

} // namespace hkcdBspImpl
}   // namespace f4m_141f33fe0
