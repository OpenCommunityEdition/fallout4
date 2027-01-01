#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"
#include <Windows.h>

// @f4 0x141efb740
// hkcdPlanarCsgOperand::~hkcdPlanarCsgOperand   hkcdplanarcsgoperand.cpp:236
namespace f4m_141efb750 {
class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline void setNull() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkcdPlanarCsgOperand : public hkReferencedObject {
public:
    struct GeomSource {
        ~GeomSource();
        uint8_t unk00[0x18];
    };

    virtual ~hkcdPlanarCsgOperand();

    hkRefPtr<hkReferencedObject> m_solid;
    hkRefPtr<hkReferencedObject> m_danglingGeometry;
    hkRefPtr<hkReferencedObject> m_regions;
    hkObjArray<GeomSource> m_geomSources;
    hkRefPtr<hkReferencedObject> m_extra;
};

// src: PC_PDB_2019 0x141efb750
hkcdPlanarCsgOperand::~hkcdPlanarCsgOperand() {
    m_extra.setNull();
    m_regions.setNull();
    m_solid.setNull();
}
}   // namespace f4m_141efb750

// @f4 0x141efb9b0
// hkcdPlanarCsgOperand::getOrCreateConvexCellTree   hkcdplanarcsgoperand.cpp:254
namespace f4m_141efb9c0 {
// Getting the operand's convex cell tree, building it when there is none (or when its connectivity setting does not
// match and a rebuild was asked for): a new cell geometry on the solid's planes, a new cell tree over it, then the
// tree is built from the solid.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

// The memory router's thread-local slot (hkMemoryRouter::s_memoryRouter) is not in the symbol map; read the router
// through its TLS index placeholder, as the shared havok_base.h does.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

// hkReferencedObject's class allocator, reading the router through the TLS placeholder.
class hkcdPlanarEntityBase : public hkReferencedObject
{
public:
    void* operator new(hk_size_t nbytes)
    {
        return static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap().blockAlloc(static_cast<int>(nbytes));
    }
    void operator delete(void* p, hk_size_t nbytes)
    {
        static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap().blockFree(p, static_cast<int>(nbytes));
    }
};

class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarEntity : public hkcdPlanarEntityBase
{
public:
    hkcdPlanarEntityDebugger* m_debugger;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection* planesCollection, int initialPolyCapacity,
                       hkcdPlanarEntityDebugger* debugger);

    void* m_unk18;
    void* m_unk20;
    void* m_unk28;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    void* m_unk18;
    hkcdPlanarGeometryPlanesCollection* m_planes;

    hkcdPlanarGeometryPlanesCollection* accessPlanesCollection() { return m_planes; }
    hkcdPlanarEntityDebugger* accessDebugger() { return m_debugger; }
};

class hkcdConvexCellsTree3D : public hkcdPlanarEntityBase
{
public:
    hkcdConvexCellsTree3D(hkcdPlanarGeometry* geom, bool withConnectivity);
    void buildFromSolid(hkcdPlanarSolid* solid);

    hkUint8 m_unk10[0x30];
    bool m_buildCellConnectivity;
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

    hkcdConvexCellsTree3D* getOrCreateConvexCellTree(bool withConnectivity, bool rebuildIfConnectivityDoesntMatch);

    hkRefPtr<hkcdPlanarGeometry> m_geometry;
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
    hkRefPtr<hkcdPlanarSolid> m_solid;
    hkArray<GeomSource, ContainerHeap> m_geomSources;
    hkRefPtr<hkcdConvexCellsTree3D> m_regions;
};

// src: PC_PDB_2019 0x141efb9c0
hkcdConvexCellsTree3D* hkcdPlanarCsgOperand::getOrCreateConvexCellTree(bool withConnectivity, bool rebuildIfConnectivityDoesntMatch)
{
    if (!m_regions || (rebuildIfConnectivityDoesntMatch && m_regions->m_buildCellConnectivity != withConnectivity))
    {
        hkcdPlanarGeometry* cellsGeom = new hkcdPlanarGeometry(m_solid->accessPlanesCollection(), 0, m_solid->accessDebugger());
        m_regions.setAndDontIncrementRefCount(new hkcdConvexCellsTree3D(cellsGeom, withConnectivity));
        cellsGeom->removeReference();
        m_regions->buildFromSolid(m_solid);
    }
    return m_regions;
}
}   // namespace f4m_141efb9c0

// @f4 0x141efbc30
// hkcdPlanarCsgOperand::simplifyFromBoundaries   hkcdplanarcsgoperand.cpp:352
namespace f4m_141efbc40 {
extern "C" {
extern unsigned long hkMemoryRouter_s_memoryRouter;
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
}

// src: Havok Content Tools 2012.1.0
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarEntityDebugger;
class hkcdConvexCellsTree3D;

struct HkRefBase {
    void** vftable;
    unsigned short refCount;
    unsigned short immortalFlags;
};

inline void releaseRef(HkRefBase* obj)
{
    if (obj->immortalFlags != 0) {
        for (;;) {
            unsigned int oldRef = *(unsigned int*)&obj->refCount;
            unsigned int newRef = (oldRef & 0xffff0000u) | ((oldRef - 1u) & 0xffffu);
            if (_InterlockedCompareExchange((long*)&obj->refCount, (long)newRef, (long)oldRef) == (long)oldRef) {
                if (!(newRef & 0xffffu)) {
                    void** const vt = obj->vftable;
                    ((void(__fastcall*)(HkRefBase*))vt[3])(obj);
                }
                return;
            }
        }
    }
}

// src: Havok Content Tools 2012.1.0
class hkcdPlanarGeometryPlanesCollection {
public:
    void** vftable;
    unsigned short refCount;
    unsigned short immortalFlags;
    char reserved[0x28];

    hkcdPlanarGeometryPlanesCollection();
};

// The global Havok allocator used by hkArray's deallocation.
struct HkAllocatorGlobal {
    void** vftable;
    char reserved[0x28];
};
extern "C" HkAllocatorGlobal hkContainerHeapAllocator_s_alloc;

namespace hkcdPlanarGeometryPolygonCollection {
struct PolygonIdDiscriminant {};
}
namespace hkcdPlanarGeometryPrimitives {
struct PlaneIdDiscriminant {};
}
struct hkContainerHeapAllocator {};

template <typename T, unsigned int N, typename D>
struct hkHandle {
    T value;
};

template <typename T, typename A>
class hkArray {
public:
    T* data;
    int size;
    int capacity;

    hkArray() : data(nullptr), size(0), capacity((int)0x80000000) {}

    ~hkArray()
    {
        const int cap = capacity;
        size = 0;
        if (cap >= 0) {
            void** const vt = hkContainerHeapAllocator_s_alloc.vftable;
            ((void(__fastcall*)(HkAllocatorGlobal*, T*, int))vt[4])(&hkContainerHeapAllocator_s_alloc, data,
                                                                   (cap & 0x3fffffff) * (int)sizeof(T));
        }
        data = nullptr;
        capacity = (int)0x80000000;
    }
};

typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
typedef hkHandle<unsigned int, 0x0fffffff, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

// src: Havok Content Tools 2012.1.0
class hkcdPlanarGeometry {
public:
    char reserved[0x28];
    hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection* planes, int, hkcdPlanarEntityDebugger* dbg);
    virtual ~hkcdPlanarGeometry();
    void getAllPolygons(hkArray<PolygonId, hkContainerHeapAllocator>& ids) const;
    void getAllPolygonsPlanes(hkArray<PolygonId, hkContainerHeapAllocator> const& polygonIds,
                              hkArray<PlaneId, hkContainerHeapAllocator>& planeIds, bool computeUnused) const;
};

class hkPseudoRandomGenerator {
public:
    int seed;
    int state;
    hkPseudoRandomGenerator(int s) : seed(s), state(s) {}
};

class hkcdPlanarSolid {
public:
    void computeBoundary(hkcdConvexCellsTree3D* tree, hkcdPlanarGeometry& geom, hkcdPlanarEntityDebugger* dbg);
    void clear();
    void buildTree(hkcdPlanarGeometry& geom,
                   hkPseudoRandomGenerator& rng,
                   hkArray<PlaneId, hkContainerHeapAllocator>& planeIds,
                   hkArray<PolygonId, hkContainerHeapAllocator> const& polygonIds,
                   bool deleteInput,
                   hkcdPlanarEntityDebugger* dbg);
};

class hkReferencedObject {
public:
    void** vftable;
    char reserved[8];
};

class hkcdConvexCellsTree3D;

// src: PC_PDB_2019 0x141efbc40
class hkcdPlanarCsgOperand {
public:
    hkReferencedObject base;
    void* m_geometry;
    void* m_danglingGeometry;
    hkcdPlanarSolid* m_solid;
    char m_geomSources[16];
    hkcdConvexCellsTree3D* m_regions;

    hkcdConvexCellsTree3D* getOrCreateConvexCellTree(bool, bool);
    void simplifyFromBoundaries();
};

void hkcdPlanarCsgOperand::simplifyFromBoundaries()
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* allocator = *(void**)((char*)tls + 0x58);
    void** allocVt = *(void***)allocator;
    void* mem = ((void*(__fastcall*)(void*, size_t))allocVt[1])(allocator, 0x40);

    hkcdPlanarGeometryPlanesCollection* planes = mem ? new (mem) hkcdPlanarGeometryPlanesCollection() : nullptr;

    hkcdPlanarGeometry boundaries(planes, 0, nullptr);
    releaseRef((HkRefBase*)planes);

    hkcdPlanarSolid* solid = m_solid;
    solid->computeBoundary(getOrCreateConvexCellTree(true, true), boundaries, nullptr);

    hkArray<PolygonId, hkContainerHeapAllocator> polygonIds;
    boundaries.getAllPolygons(polygonIds);
    if (polygonIds.size != 0) {
        hkArray<PlaneId, hkContainerHeapAllocator> planeIds;
        boundaries.getAllPolygonsPlanes(polygonIds, planeIds, false);
        hkPseudoRandomGenerator rng(13);
        m_solid->clear();
        m_solid->buildTree(boundaries, rng, planeIds, polygonIds, false, nullptr);
    }

    if (m_regions)
        releaseRef((HkRefBase*)m_regions);
    m_regions = nullptr;
}
}   // namespace f4m_141efbc40

// @f4 0x141efd950
// hkcdPlanarCsgOperand::buildDanglingGeometry   hkcdplanarcsgoperand.cpp:661
namespace f4m_141efd960 {
namespace hkcdPlanarGeometryPrimitives {
template <int BlockSize> class Collection : public hkReferencedObject {
public:
  hkArray<int> m_storage;
  unsigned m_primaryBitmap, m_secondaryBitmaps[26], m_freeBlocks[26][32];
  void clear();
};
}

class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;
class hkcdConvexCellsCollection {
public:
    struct CellIdDiscriminant;
};
class hkcdPlanarGeometryPolygonCollection {
public:
    struct PolygonIdDiscriminant;
};
typedef hkHandle<unsigned,0,hkcdConvexCellsCollection::CellIdDiscriminant> CellId;
typedef hkHandle<unsigned,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
typedef hkArray<PolygonId> Polygons;
class hkcdPlanarEntity : public hkReferencedObject {
    hkcdPlanarEntityDebugger *m_debugger;
};
class hkcdPlanarGeometry : public hkcdPlanarEntity {
public:
    void getAllPolygons(Polygons&) const;
    void setPlanesCollection(hkcdPlanarGeometryPlanesCollection *,const int *__restrict);
    void appendGeometryPolygons(const hkcdPlanarGeometry &,const Polygons &,bool,Polygons &,int);
    void keepPolygons(const Polygons &);
};
class hkcdConvexCellsTree3D : public hkcdPlanarEntity {
public:
    hkcdConvexCellsCollection *m_cells;
    hkcdPlanarGeometry *m_mesh;
    PolygonId m_boundingPolys[6];
    bool m_buildCellConnectivity;
    void collectSolidCells(hkArray<CellId> &) const;
    void extractBoundaryPolygonsFromCellIds(const hkArray<CellId> &,hkcdPlanarGeometry &,Polygons &);
    void getUniquePolygonIdsFromCellIds(const hkArray<CellId> &,Polygons &);
};
namespace hkAlgorithm {
template <class T> class less {
public:
  bool operator()(const T&, const T&) const;
};
template <class T, class Less> void quickSortRecursive(T *, int, int, Less);
template <class T, class Less>
inline void quickSort(T *data, int size, Less less) {
  if (size > 1)
    quickSortRecursive(data, 0, size - 1, less);
}
template <class T> inline void quickSort(T *data, int size) {
  quickSort(data, size, less<T>());
}
}
extern void hkArray_swap(Polygons *, Polygons &);

class hkcdPlanarSolid : public hkcdPlanarEntity {
public:
  struct ArraySlot {
    unsigned m_offset, m_size;
  };
  struct SlotFreeList {
    hkArray<ArraySlot> m_elements;
    int m_firstFree;
    SlotFreeList() : m_firstFree(-1) {}
  };
  struct ArrayMgr : hkcdPlanarGeometryPrimitives::Collection<28> {
    SlotFreeList m_arrays;
    virtual ~ArrayMgr();
  };
  struct NodeIdDiscriminant;
  typedef hkHandle<unsigned,0xffffffff,NodeIdDiscriminant> NodeId;
  void *m_nodes;
  hkcdPlanarGeometryPlanesCollection *m_planes;
  NodeId m_rootNodeId;
friend class hkcdPlanarCsgOperand;
protected:
  void classifyPolygons(hkcdPlanarGeometry &,NodeId,const Polygons &,Polygons &,Polygons &,Polygons &,ArrayMgr &) const;
public:
  void computeBoundary(hkcdConvexCellsTree3D *,hkcdPlanarGeometry &,hkcdPlanarEntityDebugger *);
};

class hkcdPlanarCsgOperand : public hkcdPlanarEntity {
    hkcdPlanarGeometry* m_geometry;
public:
    void buildDanglingGeometry(bool, bool, hkcdPlanarSolid*);
};
// src: PC_PDB_2019 0x141efd960
void hkcdPlanarCsgOperand::buildDanglingGeometry(bool split, bool negPart, hkcdPlanarSolid* cutoutSolid) {
    if (m_geometry && split) {
        Polygons inside, boundary, outside, all;
        m_geometry->getAllPolygons(all);
        {
            hkcdPlanarGeometry& geometry = *m_geometry;
            hkcdPlanarSolid::ArrayMgr manager;
            manager.clear();
            cutoutSolid->classifyPolygons(geometry, cutoutSolid->m_rootNodeId, all, inside, boundary, outside, manager);
        }
        if (negPart) {
            hkAlgorithm::quickSort(reinterpret_cast<unsigned*>(outside.begin()), outside.getSize());
            m_geometry->keepPolygons(outside);
        } else {
            hkAlgorithm::quickSort(reinterpret_cast<unsigned*>(inside.begin()), inside.getSize());
            m_geometry->keepPolygons(inside);
        }
    }
}
}   // namespace f4m_141efd960

// @f4 0x141efdbe0
// hkcdPlanarCsgOperand::buildFinalGeometry   hkcdplanarcsgoperand.cpp:691
namespace f4m_141efdbf0 {
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPolygonCollection {
public:
  struct PolygonIdDiscriminant;
  typedef hkHandle<unsigned, 0, PolygonIdDiscriminant> PolygonId;
};
typedef hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId> PolygonIds;
class hkcdPlanarGeometry : public hkReferencedObject {
public:
  char m_geometryStorage[32];
  hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection *, int,
                     hkcdPlanarEntityDebugger *);
  void getAllPolygons(PolygonIds &) const;
  void appendGeometryPolygons(const hkcdPlanarGeometry &, const PolygonIds &,
                              bool, PolygonIds &, int);
};
class hkcdPlanarCsgOperand : public hkReferencedObject {
public:
  hkRefPtr<hkcdPlanarGeometry> m_geometry, m_extraGeometry;
  const hkcdPlanarGeometryPlanesCollection *getPlanesCollection() const;
};
void hkcdPlanarCsgOperand_buildFinalGeometry(const hkcdPlanarCsgOperand *operand,
                   hkRefPtr<hkcdPlanarGeometry> &result) {
  if (!operand->m_extraGeometry) {
    result = operand->m_geometry;
    return;
  }
  result.setAndDontIncrementRefCount(
      new hkcdPlanarGeometry(const_cast<hkcdPlanarGeometryPlanesCollection *>(
                                 operand->getPlanesCollection()),
                             0, 0));
  PolygonIds polygons, added;
  operand->m_geometry->getAllPolygons(polygons);
  result->appendGeometryPolygons(*operand->m_geometry, polygons, false, added,
                                 0);
  polygons.setSize(0);
  operand->m_extraGeometry->getAllPolygons(polygons);
  result->appendGeometryPolygons(*operand->m_extraGeometry, polygons, false,
                                 added, 0);
}
}   // namespace f4m_141efdbf0

// @f4 0x141efdf90
// hkcdPlanarCsgOperand::removeUnusedPlanes   hkcdplanarcsgoperand.cpp:948
namespace f4m_141efdfa0 {
// Havok 2014.1 hkBitField.h
template <class Storage>
struct hkBitFieldStorage
{
	public:
		__forceinline hkBitFieldStorage()
		:	m_words(0)
		,	m_numBits(0)
		{}

		__forceinline int getOffset() const	{	return 0;	}

	public:
		Storage m_words;
		int m_numBits;
};

typedef hkBitFieldStorage< hkArray<hkUint32> >	hkBitFieldArrayStorage;

// Havok 2014.1 hkBitField.h
template <class Storage>
class hkBitFieldBase
{
	public:
		__forceinline hkBitFieldBase() : m_storage() {}
		inline ~hkBitFieldBase() {}

		__forceinline int getNumWords() const { return m_storage.getOffset() + m_storage.m_words.getSize(); }
		__forceinline int getOffset() const { return m_storage.getOffset(); }
		__forceinline hkUint32* accessWords() { return m_storage.m_words.begin(); }
		__forceinline const hkUint32* getWords() const { return m_storage.m_words.begin(); }

		template <class S>
		__forceinline void setNot(const hkBitFieldBase<S>& a);

		void setSizeAndFill(int startBit, int numBits, int fillValue);

	public:
		Storage m_storage;
};

// Havok 2014.1 hkBitField.inl
namespace hkBitFieldImpl
{
	static __forceinline hkUint32 __cdecl op_not_b(hkUint32 a, hkUint32 b) { return ~b; }

	template <class T, class U, class Op>
	static __forceinline void __cdecl inplaceBitwiseOp(hkBitFieldBase<U>& ret, const hkBitFieldBase<T>& a, Op op)
	{
		const int deltaOffset = a.getOffset() - ret.getOffset();

		hkUint32* __restrict		wThis	= &ret.accessWords()[deltaOffset];
		const hkUint32* __restrict	wOther	= a.getWords();

		int len = a.getNumWords() - a.getOffset();
		while ( len-- )
		{
			wThis[len] = op(wThis[len], wOther[len]);
		}
	}
}

// Havok 2014.1 hkBitField.inl
template <class Storage>
template <class S>
__forceinline void hkBitFieldBase<Storage>::setNot(const hkBitFieldBase<S>& a)
{
	hkBitFieldImpl::inplaceBitwiseOp(*this, a, hkBitFieldImpl::op_not_b);
}

// Havok 2014.1 hkBitField.h
class hkBitField : public hkBitFieldBase< hkBitFieldArrayStorage >
{
	public:
		typedef hkBitFieldBase< hkBitFieldArrayStorage > Base;

		__forceinline hkBitField() : Base() {}
};

// Havok 2014.1 hkcdPlanarGeometryPlanesCollection.h
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
	public:
		typedef hkcdPlanarGeometryPrimitives::Plane			Plane;
		typedef hkcdPlanarGeometryPredicates::OrientationCacheBase<12>		OrientationCache;

		hkcdPlanarGeometryPlanesCollection(const hkcdPlanarGeometryPlanesCollection& other);
		virtual ~hkcdPlanarGeometryPlanesCollection();

		void removePlanes(const hkBitField& planesToRemove, hkArray<int>* planeRemapOut);

		__forceinline int getNumPlanes() const { return m_planes.getSize(); }

	protected:
		hkVector4 m_offsetAndScale;
		hkArray<Plane> m_planes;
		mutable OrientationCache* m_cache;
		mutable hkCriticalSection* m_criticalAccess;
};

// Havok 2014.1 hkcdPlanarCsgOperand.h
class hkcdPlanarCsgOperand : public hkReferencedObject
{
	public:
		typedef hkcdPlanarGeometryPlanesCollection	PlanesCollection;

		const PlanesCollection* getPlanesCollection() const;
		void setPlanesCollection(const PlanesCollection* newPlanes, const int* __restrict planeRemapTable);
		void removeUnusedPlanes();

	protected:
		void collectUsedPlaneIds(hkBitField& usedPlaneIdsOut) const;
};

// src: PC_PDB_2019 0x141efdfa0
void hkcdPlanarCsgOperand::removeUnusedPlanes()
{
	// Collect the planes used by the operand
	PlanesCollection* planes = const_cast<PlanesCollection*>(getPlanesCollection());
	const int numPlanes = planes->getNumPlanes();
	hkBitField usedPlaneIds;
	usedPlaneIds.setSizeAndFill(0, numPlanes, 0);
	collectUsedPlaneIds(usedPlaneIds);

	// Use a temporary copy while the planes are removed
	PlanesCollection tempPlanes(*planes);
	planes->addReference();
	setPlanesCollection(&tempPlanes, 0);

	// Remove the unused planes and remap
	hkArray<int> remapTable;
	usedPlaneIds.setNot(usedPlaneIds);
	planes->removePlanes(usedPlaneIds, &remapTable);
	setPlanesCollection(planes, remapTable.begin());
	planes->removeReference();
}
}   // namespace f4m_141efdfa0

// @f4 0x141efef60
// hkcdPlanarCsgOperand::createOperandWithSharedDataAndClonedPlanes   hkcdplanarcsgoperand.cpp:837
namespace f4m_141efef70 {

// Havok 2014.1 hkcdPlanarEntity.h, hkcdPlanarGeometryPlanesCollection.h, hkcdPlanarGeometry.h, hkcdPlanarSolid.h,
// hkcdConvexCellsTree.h, hkcdConvexCellsTree3D.h, hkcdPlanarCsgOperand.h, only what this function uses.
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPolygonCollection
{
	public:

		struct PolygonIdDiscriminant;
		typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

class hkcdConvexCellsCollection
{
	public:

		struct CellIdDiscriminant;
		typedef hkHandle<hkUint32, 0, CellIdDiscriminant> CellId;
		struct Cell;
};
class hkcdVertexGeometry;

class hkcdPlanarEntity : public hkReferencedObject
{
	public:

		__forceinline const hkcdPlanarEntityDebugger* getDebugger() const	{ return m_debugger; }

	protected:

		hkcdPlanarEntityDebugger* m_debugger;
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
	public:

		typedef hkcdPlanarGeometryPrimitives::Plane Plane;
		typedef hkcdPlanarGeometryPredicates::OrientationCacheBase<12> OrientationCache;

		enum Bounds
		{
			BOUND_POS_X	= 0,
			BOUND_NEG_X	= 1,
			BOUND_POS_Y	= 2,
			BOUND_NEG_Y	= 3,
			BOUND_POS_Z	= 4,
			BOUND_NEG_Z	= 5,
			NUM_BOUNDS	= 6,
		};

		hkcdPlanarGeometryPlanesCollection(const hkcdPlanarGeometryPlanesCollection& other);

	protected:

		hkVector4 m_offsetAndScale;
		hkArray<Plane> m_planes;
		mutable OrientationCache* m_cache;
		mutable hkCriticalSection* m_criticalAccess;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
	public:

		typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
		typedef hkcdVertexGeometry VertexStorage;

		hkcdPlanarGeometry(PlanesCollection* planesCollection, hkcdPlanarGeometryPolygonCollection* polygonCollection, hkcdPlanarEntityDebugger* debugger = 0);
		virtual ~hkcdPlanarGeometry();

		__forceinline const hkcdPlanarGeometryPolygonCollection& getPolygons() const	{ return *m_polys; }

	protected:

		hkRefPtr<PlanesCollection> m_planes;
		hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
		hkRefPtr<VertexStorage> m_vertices;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
		struct NodeIdDiscriminant;
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		struct NodeStorage;

		hkcdPlanarSolid(NodeStorage* nodeStorage, NodeId rootNodeId, const PlanesCollection* planesCollection, hkcdPlanarEntityDebugger* debugger = 0);
		virtual ~hkcdPlanarSolid();

		void setPlanesCollection(const PlanesCollection* newPlanes, int* __restrict planeRemapTable, bool addMissingPlanes);

		__forceinline const NodeStorage* getNodes() const		{ return m_nodes; }
		__forceinline const NodeId getRootNodeId() const		{ return m_rootNodeId; }

	protected:

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const PlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

template <class CellType, class CellIdType, class CellStorage>
class hkcdConvexCellsTree : public hkcdPlanarEntity
{
	public:

		__forceinline const CellStorage* getCells() const			{ return m_cells; }
		__forceinline const hkcdPlanarGeometry* getGeometry() const	{ return m_mesh; }

	protected:

		hkRefPtr<CellStorage> m_cells;
		hkRefPtr<hkcdPlanarGeometry> m_mesh;
};

class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkcdConvexCellsCollection::CellId, hkcdConvexCellsCollection>
{
	public:

		typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

		hkcdConvexCellsTree3D(hkcdConvexCellsCollection* cells, hkcdPlanarGeometry* geom, const hkcdConvexCellsTree3D& other);
		virtual ~hkcdConvexCellsTree3D();

	protected:

		PolygonId m_boundingPolys[PlanesCollection::NUM_BOUNDS];
		bool m_buildCellConnectivity;
};

class hkcdPlanarCsgOperand : public hkReferencedObject
{
	public:

		typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;

		struct GeomSource
		{
			public:

				__forceinline void* __cdecl operator new(hk_size_t, void* p)	{ return p; }
				__forceinline void __cdecl operator delete(void*, void*)	{ }

				~GeomSource();

			public:

				hkRefPtr<hkcdPlanarGeometry> m_geometry;
				hkInt32 m_materialOffset;
				hkInt32 m_numMaterialIds;
				hkBool32 m_flipPolygons;
		};

		hkcdPlanarCsgOperand();
		virtual ~hkcdPlanarCsgOperand();

		const PlanesCollection* getPlanesCollection() const;
		void setPlanesCollection(const PlanesCollection* newPlanes, const int* __restrict planeRemapTable);

		__forceinline void setGeometry(hkcdPlanarGeometry* geom)		{ m_geometry = geom; }
		__forceinline void setSolid(hkcdPlanarSolid* solid)			{ m_solid = solid; }
		__forceinline void setRegions(hkcdConvexCellsTree3D* regions)	{ m_regions = regions; }

		static void __cdecl createOperandWithSharedDataAndClonedPlanes(const hkcdPlanarCsgOperand* operandSrc, hkRefPtr<hkcdPlanarCsgOperand>& operandDst);

	protected:

		hkRefPtr<hkcdPlanarGeometry> m_geometry;
		hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
		hkRefPtr<hkcdPlanarSolid> m_solid;
		hkArray<GeomSource> m_geomSources;
		hkRefPtr<hkcdConvexCellsTree3D> m_regions;
};

// Copies the operand: new planes collection, new geometry / solid / regions sharing the source data.
// src: PC_PDB_2019 0x141efef70
void __cdecl hkcdPlanarCsgOperand::createOperandWithSharedDataAndClonedPlanes(const hkcdPlanarCsgOperand* operandSrc, hkRefPtr<hkcdPlanarCsgOperand>& operandDst)
{
	const PlanesCollection* srcPlanes = operandSrc->getPlanesCollection();
	PlanesCollection* dstPlanes = new PlanesCollection(*srcPlanes);

	hkcdPlanarCsgOperand* dst = new hkcdPlanarCsgOperand();
	dst->setPlanesCollection(dstPlanes, 0);

	// Geometry
	const hkcdPlanarGeometry* srcGeom = operandSrc->m_geometry;
	hkRefPtr<hkcdPlanarGeometry> dstGeom;
	if ( srcGeom )
	{
		dstGeom.setAndDontIncrementRefCount(new hkcdPlanarGeometry(dstPlanes, const_cast<hkcdPlanarGeometryPolygonCollection*>(&srcGeom->getPolygons()), const_cast<hkcdPlanarEntityDebugger*>(srcGeom->getDebugger())));
		dst->setGeometry(dstGeom);
	}

	// Regions
	if ( const hkcdConvexCellsTree3D* srcRegions = operandSrc->m_regions )
	{
		hkRefPtr<hkcdPlanarGeometry> regionsGeom;
		regionsGeom.setAndDontIncrementRefCount(new hkcdPlanarGeometry(dstPlanes, const_cast<hkcdPlanarGeometryPolygonCollection*>(&srcRegions->getGeometry()->getPolygons())));

		hkRefPtr<hkcdConvexCellsTree3D> dstRegions;
		dstRegions.setAndDontIncrementRefCount(new hkcdConvexCellsTree3D(const_cast<hkcdConvexCellsCollection*>(srcRegions->getCells()), regionsGeom, *srcRegions));
		dst->setRegions(dstRegions);
	}

	// Solid
	if ( const hkcdPlanarSolid* srcSolid = operandSrc->m_solid )
	{
		hkRefPtr<hkcdPlanarSolid> dstSolid;
		dstSolid.setAndDontIncrementRefCount(new hkcdPlanarSolid(const_cast<hkcdPlanarSolid::NodeStorage*>(srcSolid->getNodes()), srcSolid->getRootNodeId(), dstPlanes, const_cast<hkcdPlanarEntityDebugger*>(srcSolid->getDebugger())));
		dstSolid->setPlanesCollection(dstPlanes, 0, false);
		dst->setSolid(dstSolid);
	}

	// Geometry sources
	const int numSources = operandSrc->m_geomSources.getSize();
	for (int k = 0; k < numSources; k++)
	{
		dst->m_geomSources.pushBack(operandSrc->m_geomSources[k]);
		if ( operandSrc->m_geomSources[k].m_geometry == srcGeom )
		{
			dst->m_geomSources[dst->m_geomSources.getSize() - 1].m_geometry = dstGeom;
		}
	}

	operandDst.setAndDontIncrementRefCount(dst);
	dstPlanes->removeReference();
}
}   // namespace f4m_141efef70

// @f4 0x141eff760
// hkcdOperandImpl::buildBSPsFromGeometryPlanes   hkcdplanarcsgoperand.cpp:89
namespace f4m_141eff770 {
class hkcdPlanarEntityDebugger;

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
}

typedef hkHandle<hkUint32, 0x0FFFFFFF, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    int getNumPlanes() const { return m_planes.getSize(); }

    hkUint8 m_unk10[0x10];
    hkArray<hkUint64> m_planes;
};

class hkcdPlanarGeometryPolygonCollection : public hkReferencedObject
{
public:
    struct PolygonIdDiscriminant;

    hkArray<hkUint32> m_storage;
};

typedef hkHandle<hkUint32, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;

class hkcdPlanarGeometry : public hkReferencedObject
{
public:
    hkUint8 m_unk10[0x10];
    hkcdPlanarGeometryPolygonCollection* m_polys;
};

class hkcdVertexGeometry : public hkReferencedObject
{
public:
    struct VPolygonCollectionBase
    {
        struct VPolygonIdDiscriminant;
    };
    typedef hkHandle<hkUint32, 0, VPolygonCollectionBase::VPolygonIdDiscriminant> VPolygonId;

    static hkcdVertexGeometry* __cdecl createFromPlanarGeometry(const hkcdPlanarGeometry* geom,
                                                                const hkArray<PolygonId>& polygonIds);
    void getAllPolygonIds(hkArray<VPolygonId>& polygonIdsOut);
};

class hkcdPlanarSolid : public hkReferencedObject
{
public:
    hkcdPlanarSolid(const hkcdPlanarGeometryPlanesCollection* planes, int initialCapacity,
                    hkcdPlanarEntityDebugger* debugger);
    void buildConvex(const PlaneId* __restrict planeIds, int numPlanes);

    hkUint8 m_unk10[0x20];
};

class hkcdPlanarGeometrySimplifier
{
public:
    static void __cdecl buildSimplifyingSolidForPolygonGroup(hkcdPlanarGeometry* geom,
        const hkcdVertexGeometry* vertexGeom, const hkArray<hkcdVertexGeometry::VPolygonId>& polygonIds,
        hkcdPlanarSolid* solid);
};

namespace hkcdOperandImpl
{
    void buildBSPsFromGeometryPlanes(hkcdPlanarGeometry* geomIn, const hkArray<PolygonId>& boundaryPolyIds,
        const hkcdPlanarGeometryPlanesCollection* planesCollection, void* cells,
        hkArray<hkRefPtr<hkcdPlanarSolid> >& BSPsOut);
}

// src: PC_PDB_2019 0x141eff770
void hkcdOperandImpl::buildBSPsFromGeometryPlanes(hkcdPlanarGeometry* geomIn,
    const hkArray<PolygonId>& boundaryPolyIds, const hkcdPlanarGeometryPlanesCollection* planesCollection,
    void*, hkArray<hkRefPtr<hkcdPlanarSolid> >& BSPsOut)
{
    const int numPlaneIds = planesCollection->getNumPlanes() * 2;

    hkArray<hkArray<PolygonId> > planeIdToPolyIds;
    planeIdToPolyIds.setSize(numPlaneIds);

    for (int i = boundaryPolyIds.getSize() - 1; i >= 0; i--)
    {
        const hkUint32* polygon = &geomIn->m_polys->m_storage[boundaryPolyIds[i].value()];
        const PlaneId planeId(polygon[3] & 0x1FFFFFFF);
        const hkUint32 unflipped = planeId.value() & ~0x10000000;
        const int index = unflipped * 2 + (planeId.value() != unflipped ? 1 : 0);
        planeIdToPolyIds[index].pushBack(boundaryPolyIds[i]);
    }

    BSPsOut.setSize(numPlaneIds);

    for (int i = 0; i < numPlaneIds; i++)
    {
        hkArray<PolygonId>& polyIds = planeIdToPolyIds[i];
        if (polyIds.getSize())
        {
            BSPsOut[i].setAndDontIncrementRefCount(new hkcdPlanarSolid(planesCollection, 0, 0));

            if (polyIds.getSize() > 1)
            {
                hkcdVertexGeometry* vertexGeom =
                    hkcdVertexGeometry::createFromPlanarGeometry(geomIn, polyIds);
                hkArray<hkcdVertexGeometry::VPolygonId> vRepPolyIds;
                vertexGeom->getAllPolygonIds(vRepPolyIds);
                hkcdPlanarGeometrySimplifier::buildSimplifyingSolidForPolygonGroup(geomIn, vertexGeom,
                    vRepPolyIds, BSPsOut[i].val());
                vertexGeom->removeReference();
            }
            else
            {
                hkArray<PlaneId> edgePlaneIds; // Q14: declared before polyIds[0]/m_polys reads to match load order
                const PolygonId polyId = polyIds[0];
                const hkcdPlanarGeometryPolygonCollection* polys = geomIn->m_polys;
                const hkUint32* polygon = &polys->m_storage[polyId.value()];

                int numEdges = 0;
                for (const hkUint32* word = &polys->m_storage[polyId.value() + 3]; !(*word & 0x20000000); word += 2)
                {
                    numEdges += 2;
                }
                numEdges >>= 1;

                edgePlaneIds.setSize(numEdges);
                for (int e = 0; e < numEdges; e++)
                {
                    edgePlaneIds[e] = PlaneId(polygon[4 + 2 * e] & 0x1FFFFFFF);
                }
                BSPsOut[i].val()->buildConvex(edgePlaneIds.begin(), edgePlaneIds.getSize());
            }
        }
    }
}
}   // namespace f4m_141eff770

// @f4 0x141f035b0
// hkcdPlanarSolid::classifyPolygons   hkcdplanarsolid.inl:273
namespace f4m_141f035c0 {
namespace hkcdPlanarGeometryPrimitives
{
    template <unsigned int N>
    class Collection
    {
    public:
        Collection()
        {
            m_flags = 0xffff0001u;
            m_capacity = 0x80000000u;
            m_data = 0;
            m_size = 0;
        }

        virtual ~Collection();
        void clear();

    private:
        uint32_t m_flags;
        void* m_data;
        uint32_t m_size;
        uint32_t m_capacity;
    };
}

class hkcdPlanarGeometry
{
};

struct hkContainerHeapAllocator
{
};

struct hkcdPlanarGeometryPolygonCollection
{
    struct PolygonIdDiscriminant
    {
    };
};

template <typename T, unsigned int INVALID, typename DISC>
struct hkHandle
{
    T m_value;
};

template <typename T, typename ALLOC>
class hkArray
{
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacity;
};

struct hkcdPlanarSolid
{
    struct NodeIdDiscriminant
    {
    };

    typedef hkHandle<unsigned int, 0xFFFFFFFFu, NodeIdDiscriminant> NodeHandle;
    typedef hkArray<hkHandle<unsigned int, 0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> PolygonArray;

    struct Pool
    {
        void* m_data;
        uint32_t m_size;
        uint32_t m_capacity;
        uint32_t m_flags;

        Pool()
        {
            m_data = 0;
            m_size = 0;
            m_capacity = 0x80000000u;
            m_flags = 0xffffffffu;
        }
    };

    struct ArrayMgr : public hkcdPlanarGeometryPrimitives::Collection<28>
    {
        ArrayMgr()
        {
            clear();
        }

        virtual ~ArrayMgr();

    private:
        uint64_t m_workspace[430];
        Pool m_pool;
    };

    void hkcdPlanarSolid_classifyPolygons(hkcdPlanarGeometry& geometry,
                       const PolygonArray& polygonsA,
                       PolygonArray& polygonsB,
                       PolygonArray& polygonsC,
                       PolygonArray& polygonsD,
                       ArrayMgr* mgr) const;

protected:
    void classifyPolygons(hkcdPlanarGeometry& geometry,
                          NodeHandle node,
                          const PolygonArray& polygonsA,
                          PolygonArray& polygonsB,
                          PolygonArray& polygonsC,
                          PolygonArray& polygonsD,
                          ArrayMgr& mgr) const;

private:
    void* m_field00;
    void* m_field08;
    void* m_field10;
    void* m_field18;
    void* m_field20;
    NodeHandle m_nodeId;
};

void hkcdPlanarSolid::hkcdPlanarSolid_classifyPolygons(hkcdPlanarGeometry& geometry,
                                    const PolygonArray& polygonsA,
                                    PolygonArray& polygonsB,
                                    PolygonArray& polygonsC,
                                    PolygonArray& polygonsD,
                                    ArrayMgr* mgr) const
{
    if (!mgr)
    {
        ArrayMgr localMgr;
        classifyPolygons(geometry, m_nodeId, polygonsA, polygonsB, polygonsC, polygonsD, localMgr);
    }
    else
    {
        classifyPolygons(geometry, m_nodeId, polygonsA, polygonsB, polygonsC, polygonsD, *mgr);
    }
}
}   // namespace f4m_141f035c0

// @f4 0x141f04810
// hkcdPlanarGeometryPrimitives::CollectionManager<hkcdConvexCellsCollection>::getUnusedCollection   hkcdplanargeometryprimitivescollectionmanager.inl:23
namespace f4m_141f04820 {
namespace hkcdPlanarGeometryPrimitives
{
template <int NumBits>
class Collection : public hkReferencedObject
{
public:
    __forceinline Collection() {}
    virtual ~Collection();
    void clear();

private:
    hkArray<hkUint32, hkContainerHeapAllocator> m_storage;
    hkUint32 m_freeBlockMask;
    int m_numFreeBlocks[NumBits - 2];
    hkUint32 m_freeBlocks[NumBits - 2][32];
};

template <class CollectionType>
class CollectionManager : public hkReferencedObject
{
public:
    void getUnusedCollection(hkRefPtr<CollectionType>& collectionOut);

private:
    int m_maxCollections;
    int m_currentCollection;
    hkArray<hkRefPtr<CollectionType>, hkContainerHeapAllocator> m_collections;
    CRITICAL_SECTION m_criticalSection;
};
}

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    __forceinline hkcdConvexCellsCollection()
    {
        clear();
    }
    virtual ~hkcdConvexCellsCollection();
};

static_assert(sizeof(hkcdConvexCellsCollection) == 0xd90, "Convex cells collection size");

// src: shared symbol map
namespace hkcdPlanarGeometryPrimitives
{
template <>
void CollectionManager<hkcdConvexCellsCollection>::getUnusedCollection(
    hkRefPtr<hkcdConvexCellsCollection>& collectionOut)
{
    EnterCriticalSection(&m_criticalSection);

    hkLong index = m_currentCollection;
    if (static_cast<int>(index) >= 0) {
        const int numCollections = m_collections.getSize();
        int visited = 0;
        while (m_collections[static_cast<int>(index)]->getReferenceCount() > 1 && visited < numCollections) {
            const int next = static_cast<int>(index) + 1;
            ++visited;
            m_currentCollection = (next >= numCollections - 1) ? 0 : next;
            index = m_currentCollection;
        }
    }

    if (m_currentCollection < 0 || m_collections[m_currentCollection]->getReferenceCount() > 1) {
        if (m_collections.getSize() > m_maxCollections) {
            collectionOut.setAndDontIncrementRefCount(new hkcdConvexCellsCollection);
            LeaveCriticalSection(&m_criticalSection);
            return;
        }

        m_collections.expandOne();
        m_currentCollection = m_collections.getSize() - 1;
        m_collections[m_currentCollection].setAndDontIncrementRefCount(new hkcdConvexCellsCollection);
    }

    collectionOut = m_collections[m_currentCollection];
    LeaveCriticalSection(&m_criticalSection);
    collectionOut->clear();
}
}
}   // namespace f4m_141f04820

// @f4 0x141f04f70
// hkcdPlanarSolid::ArrayMgr::reset   hkcdplanarsolid.inl:362
namespace f4m_141f04f80 {
template <typename T> class hkLocalArray : public hkArray<T> {
public:
    T* m_localMemory;
    int m_localCapacity;
    __forceinline hkLocalArray(int capacity) : m_localCapacity(capacity) {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
template <class Storage> class hkBitFieldStorage {
public:
    Storage m_words;
    int m_numBits;
    __forceinline hkBitFieldStorage(int count) : m_words((count + 31) >> 5), m_numBits(count) {
        int words = (count + 31) >> 5;
        m_words.reserve(words);
        m_words.setSizeUnchecked(words);
        hkUint32* data = m_words.begin();
        for (int i = words - 1; i >= 0; --i) *data++ = 0;
    }
    ~hkBitFieldStorage();
    void set(int bit) { m_words.begin()[hkLong(bit) >> 5] |= 1u << (bit & 31); }
};
namespace hkcdPlanarGeometryPrimitives {
    template <int Bits> class Collection;
    template <> class Collection<28> : public hkReferencedObject {
    public:
        unsigned char m_collectionStorage[3456];
        void clear();
    };
}
class hkcdPlanarSolid {
public:
    struct ArraySlot { int m_next; hkUint32 m_state; };
    struct ArrayMgr : hkcdPlanarGeometryPrimitives::Collection<28> {
        hkArray<ArraySlot> m_arrays;
        int m_firstFree;
        void reset();
    };
};
// src: PC_PDB_2019 0x141f04f80
void hkcdPlanarSolid::ArrayMgr::reset() {
    clear();
    hkBitFieldStorage<hkLocalArray<hkUint32> > freeSlots(m_arrays.getSize());
    while (m_firstFree != -1) {
        freeSlots.set(m_firstFree);
        m_firstFree = m_arrays[m_firstFree].m_next;
    }
    m_arrays.clear();
}





}   // namespace f4m_141f04f80
