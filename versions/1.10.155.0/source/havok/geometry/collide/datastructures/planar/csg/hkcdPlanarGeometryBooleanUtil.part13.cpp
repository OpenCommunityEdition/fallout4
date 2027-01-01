#include "f4_common.h"
#include <algorithm>
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141fe97a0
// hkMath::countBitsSet   hkssemathfuncs.inl:2300
namespace f4m_141fe97b0 {
extern "C" const volatile __m128i DAT_142dbc0f0;
extern "C" const volatile __m128i DAT_142dbc100;
extern "C" const volatile __m128i DAT_142dbc110;

int hkMath_countBitsSet(unsigned int value) {
    __m128i m55 = _mm_load_si128((const __m128i*)&DAT_142dbc110);
    __m128i m33 = _mm_load_si128((const __m128i*)&DAT_142dbc100);
    __m128i m0f = _mm_load_si128((const __m128i*)&DAT_142dbc0f0);
    __m128i x = _mm_cvtsi32_si128((int)value);
    __m128i y = x;
    x = _mm_and_si128(x, m55);
    y = _mm_srli_epi16(y, 1);
    y = _mm_and_si128(y, m55);
    y = _mm_add_epi8(y, x);
    x = y;
    y = _mm_and_si128(y, m33);
    x = _mm_srli_epi16(x, 2);
    x = _mm_and_si128(x, m33);
    x = _mm_add_epi8(x, y);
    __m128i z = x;
    z = _mm_srli_epi16(z, 4);
    z = _mm_add_epi8(z, x);
    z = _mm_and_si128(z, m0f);
    __m128i zero = _mm_setzero_si128();
    z = _mm_sad_epu8(z, zero);
    x = _mm_shuffle_epi32(z, 0x4e);
    x = _mm_add_epi32(x, z);
    return _mm_cvtsi128_si32(x);
}
}   // namespace f4m_141fe97b0

// @f4 0x141fe98d0
// hkcdPlanarGeometryBooleanUtil::mergeInPlace   hkcdplanargeometrybooleanutil.cpp:956
namespace f4m_141fe98e0 {
// src: PC_PDB_2019 0x141fe98e0

class hkcdConvexCellsTree3D
{
};

class hkcdPlanarCsgOperand
{
};

class hkcdPlanarGeometryBooleanUtil
{
public:
    enum Operation
    {
        OPERATION_NONE = 0
    };

    struct BooleanState;

    static void mergeInPlace(BooleanState* bState, hkcdPlanarCsgOperand const* operandToMergeWith,
                             Operation op, bool collapse);
};

// The boolean implementation: the tree-typed merge runs on the state object itself.
class hkcdBspBooleanImpl
{
protected:
    friend class hkcdPlanarGeometryBooleanUtil;

    template <class T>
    void mergeInPlace(T* pCellsTree, hkcdPlanarCsgOperand const* operand,
                      hkcdPlanarGeometryBooleanUtil::Operation op, bool collapse);
};

struct hkcdPlanarGeometryBooleanUtil::BooleanState : public hkcdBspBooleanImpl
{
    uint8_t m_reserved[8];
    hkcdConvexCellsTree3D* m_pCellsTree;
};

// src: PC_PDB_2019 0x141fe98e0
void hkcdPlanarGeometryBooleanUtil::mergeInPlace(BooleanState* bState,
                                                hkcdPlanarCsgOperand const* operandToMergeWith,
                                                Operation op, bool collapse)
{
    bState->mergeInPlace<hkcdConvexCellsTree3D>(bState->m_pCellsTree, operandToMergeWith, op, collapse);
}
}   // namespace f4m_141fe98e0

// @f4 0x141fe9900
// hkcdPlanarGeometryBooleanUtil::finalizeInPlaceMerge   hkcdplanargeometrybooleanutil.cpp:965
namespace f4m_141fe9910 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkcdBspBooleanImpl_finalizeInPlaceMerge(void);
extern void hkcdBspBooleanImpl_dtor(uint64_t);

void hkcdPlanarGeometryBooleanUtil_finalizeInPlaceMerge(int64_t argument1)
{
  int64_t value1;

  hkcdBspBooleanImpl_finalizeInPlaceMerge();
  if (argument1 == 0) {
    return;
  }
  hkcdBspBooleanImpl_dtor((uint64_t)(argument1));
  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x30));
  return;
}
}   // namespace f4m_141fe9910

// @f4 0x141feb800
// hkcdBspBooleanImpl::finalizeInPlaceMerge   hkcdplanargeometrybooleanutil.cpp:699
namespace f4m_141feb810 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


void hkcdPlanarSolid_collapseIdenticalLabels(void*);
void hkcdPlanarSolid_optimizeStorage(void*);
void hkcdPlanarSolid_collapseUnknownLabels(void*, void*, unsigned char);
void hkcdConvexCellsTree3D_removeCellsOfType(void*, int);
void hkcdPlanarCsgOperand_op_assign(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkcdBspBooleanImpl_finalizeInPlaceMerge(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    void* value5 = apArg1->m20->m20;
    if (apArg3 != 0)
    {
        void* value = value5;
        hkcdPlanarSolid_collapseUnknownLabels(value5, apArg2, apArg3);
        hkcdPlanarSolid_collapseIdenticalLabels(value);
        hkcdPlanarSolid_optimizeStorage(value);
        value5 = value;
    }
    if (apArg1->m8 != 0)
    {
        hkcdConvexCellsTree3D_removeCellsOfType(apArg1->m8, 0);
        HkRemoveReference(apArg1->m8);
        apArg1->m8 = 0;
    }
    hkcdPlanarCsgOperand_op_assign(apArg2, apArg1->m20);
}
}   // namespace f4m_141feb810

// @f4 0x141feba70
// hkcdBspBooleanImpl::finalizeInPlaceMerge2d   hkcdplanargeometrybooleanutil.cpp:725
namespace f4m_141feba80 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void hkcdPlanarGeometryPrimitives_Collection_clear(uint64_t);
extern void hkcdPlanarSolid_collapseIdenticalLabels(uint64_t);
extern void hkcdPlanarSolid_optimizeStorage(uint64_t);
extern void hkcdPlanarSolid_collapseUnknownLabels(uint64_t);
extern void hkcdPlanarCsgOperand_op_assign(uint64_t, uint64_t);

void hkcdBspBooleanImpl_finalizeInPlaceMerge2d(int64_t argument1,uint64_t argument2,char argument3)
{
  uint64_t value1;
  uint64_t *value2;

  value1 = *(uint64_t *)(*(int64_t *)(argument1 + 0x20) + 0x20);
  if (argument3 != '\0') {
    hkcdPlanarSolid_collapseUnknownLabels((uint64_t)(value1));
    hkcdPlanarSolid_collapseIdenticalLabels((uint64_t)(value1));
    hkcdPlanarSolid_optimizeStorage((uint64_t)(value1));
  }
  if (*(int64_t *)(argument1 + 0x10) != 0) {
    hkcdPlanarGeometryPrimitives_Collection_clear((uint64_t)(*(uint64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x18) + 0x20)));
    value2 = *(uint64_t **)(argument1 + 0x10);
    if (value2 != (uint64_t *)0x0) {
      ((Callback2V)(*(uint64_t *)*value2))((uint64_t)(value2), (uint64_t)(1));
    }
    *(uint64_t *)(argument1 + 0x10) = 0;
  }
  hkcdPlanarCsgOperand_op_assign((uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0x20)));
  return;
}
}   // namespace f4m_141feba80

// @f4 0x141fed740
// hkcdBspBooleanImpl::operator new   hkcdplanargeometrybooleanutil.cpp:35
namespace f4m_141fed750 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkcdBspBooleanImpl_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x30));
  return;
}
}   // namespace f4m_141fed750

// @f4 0x141fed7a0
// hkcdBspBooleanImpl::operator delete   hkcdplanargeometrybooleanutil.cpp:35
namespace f4m_141fed7b0 {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData_1400656d0
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator_1400656d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void hkcdBspBooleanImpl_op_delete(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData_1400656d0* threadData = (ThreadData_1400656d0*)tls;
        Allocator_1400656d0* allocator = (Allocator_1400656d0*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace f4m_141fed7b0

// @f4 0x141fedc50
// hkcdPlanarCsgOperand::GeomSource::operator=
namespace f4m_141fedc60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkcdPlanarCsgOperand_GeomSource_op_assign(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        HkAddReference(apArg2->m0);
    }
    if (apArg1->m0 != 0)
    {
        HkRemoveReference(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace f4m_141fedc60

// @f4 0x141fedd00
// hkcdPlanarCsgOperand::operator=
namespace f4m_141fedd10 {
// Assigning a planar CSG operand: the geometry, dangling geometry and solid references, the geometry sources and the
// convex cell regions are copied member by member.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkcdPlanarGeometry : public hkReferencedObject
{
};

class hkcdPlanarSolid : public hkReferencedObject
{
};

class hkcdConvexCellsTree3D : public hkReferencedObject
{
};

class hkcdPlanarCsgOperand : public hkReferencedObject
{
public:
    struct GeomSource
    {
        ~GeomSource();
        GeomSource& operator=(const GeomSource& other);

        hkRefPtr<hkcdPlanarGeometry> m_geometry;
        int m_unk08;   // the three remaining fields' names are not known
        int m_unk0C;
        int m_unk10;
    };

    hkcdPlanarCsgOperand& operator=(const hkcdPlanarCsgOperand& other);

    hkRefPtr<hkcdPlanarGeometry> m_geometry;
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
    hkRefPtr<hkcdPlanarSolid> m_solid;
    hkArray<GeomSource, ContainerHeap> m_geomSources;
    hkRefPtr<hkcdConvexCellsTree3D> m_regions;
};

// src: PC_PDB_2019 0x141fedd10
hkcdPlanarCsgOperand& hkcdPlanarCsgOperand::operator=(const hkcdPlanarCsgOperand& other)
{
    hkReferencedObject::operator=(other);
    m_geometry = other.m_geometry;
    m_danglingGeometry = other.m_danglingGeometry;
    m_solid = other.m_solid;
    m_geomSources = other.m_geomSources;
    m_regions = other.m_regions;
    return *this;
}
}   // namespace f4m_141fedd10

// @f4 0x141fee0c0
// hkcdBspBooleanImpl::`scalar deleting destructor'
namespace f4m_141fee0d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdBspBooleanImpl_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141fee0d0(void* self, uint32_t flags) {
    hkcdBspBooleanImpl_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace f4m_141fee0d0

// @f4 0x141fee530
// hkcdPlanarSolid::createNode   hkcdplanarsolid.inl:153
namespace f4m_141fee540 {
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

		NodeId createNode(PlaneId splitPlaneId, NodeId leftChild, NodeId rightChild);

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

// src: PC_PDB_2019 0x141fee540
hkcdPlanarSolid::NodeId hkcdPlanarSolid::createNode(PlaneId splitPlaneId, NodeId leftChild, NodeId rightChild)
{
	const NodeId nodeId = m_nodes->allocate();
	Node& node = accessNode(nodeId);

	node.m_planeId		= splitPlaneId;
	node.m_left			= leftChild;
	node.m_right		= rightChild;
	node.m_typeAndFlags	= NODE_TYPE_INTERNAL;
	node.m_data			= 0;
	return nodeId;
}
}   // namespace f4m_141fee540

// @f4 0x141fee760
// hkcdBspBooleanImpl::mergeInPlace2d   hkcdplanargeometrybooleanutil.cpp:481
namespace f4m_141fee770 {
class hkcdPlanarCsgOperand;

namespace hkcdPlanarGeometryBooleanUtil {
enum Operation { OP_UNION, OP_INTERSECTION, OP_DIFFERENCE };
}

class hkcdConvexCellsTree2D;

class hkcdBspBooleanImpl {
public:
    void hkcdBspBooleanImpl_mergeInPlace2d(const hkcdPlanarCsgOperand* operand, hkcdPlanarGeometryBooleanUtil::Operation op, bool flag);

protected:
    template <class T>
    void mergeInPlace(T* other, const hkcdPlanarCsgOperand* operand, hkcdPlanarGeometryBooleanUtil::Operation op,
                      bool flag);

private:
    unsigned char m_head[0x10];
    hkcdConvexCellsTree2D* m_pTree;   // +0x10
};

// src: PC_PDB_2019 0x141fee770
void hkcdBspBooleanImpl::hkcdBspBooleanImpl_mergeInPlace2d(const hkcdPlanarCsgOperand* operand, hkcdPlanarGeometryBooleanUtil::Operation op,
                                       bool flag)
{
    mergeInPlace<hkcdConvexCellsTree2D>(m_pTree, operand, op, flag);
}
}   // namespace f4m_141fee770

// @f4 0x141fee780
// hkcdBspBooleanImpl::mergeInPlace   hkcdplanargeometrybooleanutil.cpp:473
namespace f4m_141fee790 {
// src: PC_PDB_2019 0x141fee790

class hkcdPlanarCsgOperand;
class hkcdConvexCellsTree3D;

// The boolean operation to apply.
enum Operation
{
    OPERATION_UNION,
    OPERATION_INTERSECTION,
    OPERATION_DIFFERENCE
};

class hkcdBspBooleanImpl
{
public:
    void mergeInPlace(hkcdPlanarCsgOperand const* operandToMergeWith, Operation op, bool collapse);

private:
    unsigned char unknown_00[8];    // 0x00
    hkcdConvexCellsTree3D* m_pTree; // 0x08
};

// The typed merge, called by its original address.
extern void hkcdBspBooleanImpl_mergeInPlace(hkcdBspBooleanImpl* pThis, hkcdConvexCellsTree3D* pTree,
                          hkcdPlanarCsgOperand const* operandToMergeWith, int op, bool collapse);

// Merges the operand into this tree through the typed helper.
void hkcdBspBooleanImpl::mergeInPlace(hkcdPlanarCsgOperand const* operandToMergeWith, Operation op,
                                      bool collapse)
{
    hkcdBspBooleanImpl_mergeInPlace(this, m_pTree, operandToMergeWith, op, collapse);
}
}   // namespace f4m_141fee790

// @f4 0x141fee8b0
// hkcdConvexCellsTree2D::splitCell   hkcdconvexcellstree2d.inl:13
namespace f4m_141fee8c0 {
// src: PC_PDB_2019 0x141fee8c0

namespace hkcdPlanarGeometryPolygonCollection
{
    struct PolygonIdDiscriminant
    {
    };
}

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant
    {
    };
}

namespace hkcdPlanarGeometryPredicates
{
    // Which side of a plane a cell lies on.
    enum Orientation
    {
        ORIENTATION_INVALID,
        ORIENTATION_INSIDE,
        ORIENTATION_OUTSIDE,
        ORIENTATION_SPLIT
    };
}

// An index into one of the geometry's collections.
template <typename T, unsigned int MaxValue, typename Discriminant>
struct hkHandle
{
public:
    T m_value;
};

typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

class hkcdPlanarSolid;

class hkcdPlanarGeometry
{
public:
    hkcdPlanarGeometryPredicates::Orientation classify(PolygonId polygonId, PlaneId planeId) const;
    void split(PolygonId polygonId, PlaneId planeId, PolygonId& insidePolygonIdOut, PolygonId& outsidePolygonIdOut);
};

class hkcdConvexCellsTree2D
{
public:
    void splitCell(hkcdPlanarSolid* solid, PolygonId cellId, PlaneId splitPlaneId,
                   PolygonId& insideCellIdOut, PolygonId& outsideCellIdOut);

private:
    unsigned char m_pad0[0x18];
    hkcdPlanarGeometry* m_geometry;          // +0x18
    unsigned char m_pad1[0x08];
    PlaneId m_supportPlaneId;                // +0x28
    unsigned char m_pad2[0x04];
};

void hkcdConvexCellsTree2D::splitCell(hkcdPlanarSolid* solid, PolygonId cellId, PlaneId splitPlaneId,
                                      PolygonId& insideCellIdOut, PolygonId& outsideCellIdOut)
{
    hkcdPlanarGeometryPredicates::Orientation orientation = m_geometry->classify(cellId, splitPlaneId);

    switch (orientation)
    {
    case hkcdPlanarGeometryPredicates::ORIENTATION_INVALID:
        insideCellIdOut.m_value = 0;
        outsideCellIdOut.m_value = 0;
        break;
    case hkcdPlanarGeometryPredicates::ORIENTATION_INSIDE:
        insideCellIdOut.m_value = 0;
        outsideCellIdOut.m_value = cellId.m_value;
        break;
    case hkcdPlanarGeometryPredicates::ORIENTATION_OUTSIDE:
        insideCellIdOut.m_value = cellId.m_value;
        outsideCellIdOut.m_value = 0;
        break;
    default:
        m_geometry->split(cellId, splitPlaneId, insideCellIdOut, outsideCellIdOut);
        break;
    }
}
}   // namespace f4m_141fee8c0
