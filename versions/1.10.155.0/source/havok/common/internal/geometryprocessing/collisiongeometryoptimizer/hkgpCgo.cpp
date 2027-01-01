#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14197e0f0
// hkArrayUtil::destruct<hkgpCgoInternal::VertexInfo>   hkarrayutil.inl:66
namespace f4m_14197e100 {
// src: PC_PDB_2019 0x0x14197e100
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

struct hkStringMapOperations
{
};

template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
public:
	~hkCachedHashMap();

	char m_pad[24];
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x0x14197e100
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}
namespace hkgpCgoInternal
{
	class VertexInfo
	{
	public:
		~VertexInfo();

		char m_pad[64];
	};
}

struct Elem_14197e100
{
	hkgpCgoInternal::VertexInfo m_data;
};

template void hkArrayUtil::destruct<Elem_14197e100>(Elem_14197e100* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_14197e100

// @f4 0x14197e2b0
// hkSortedTree<hkgpCgoInternal::EdgeInfo *,hkgpCgoInternal::EdgeInfo,int,16>::hkSortedTree<hkgpCgoInternal::EdgeInfo *,hkgpCgoInternal::EdgeInfo,int,16>   hksortedtree.h:60
namespace f4m_14197e2c0 {
namespace hkgpCgoInternal {
struct EdgeInfo;
}

struct Array_14197e2c0 {
    void* m_data;            // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c

    Array_14197e2c0() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
};

template <typename T, typename NODE, typename INDEX, int N>
class hkSortedTree {
public:
    hkSortedTree(int numNodes);
    void clear(int numNodes);

    Array_14197e2c0 m_nodes;       // 00
    char unk10[0xc];
    unsigned int m_seedX;          // 1c (the pseudo-random generator)
    unsigned int m_seedY;          // 20
    unsigned int m_seedZ;          // 24
    unsigned long long m_seedW;    // 28
};

// src: PC_PDB_2019 0x14197e2c0
// An empty node array (0x80000000: the buffer is not owned), the pseudo-random seeds, then clear(numNodes).
template <>
hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkgpCgoInternal::EdgeInfo, int, 16>::hkSortedTree(int numNodes)
{
    m_seedX = 123456789;
    m_seedY = 234567891;
    m_seedZ = 345678912;
    m_seedW = 456789123;
    clear(numNodes);
}
}   // namespace f4m_14197e2c0

// @f4 0x14197e310
// hkgpCgoInternal::hkgpCgoInternal   hkgpcgointernals.h:227
namespace f4m_14197e320 {
struct Config
{
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
    uint32_t f2c;
    uint16_t f30;
    uint8_t f32;
    uint8_t pad33;
    uint8_t pad34[0x4];
    uint64_t f38;
    uint32_t f40;
    uint32_t f44;
    uint32_t f48;
    uint32_t f4c;
};

struct HkArrayS
{
    void* data;
    uint32_t size;
    uint32_t cap;
};

struct TreeS
{
    void* f0;
    uint32_t f8;
    uint32_t fc;
    uint8_t pad10[0xc];
    uint32_t f1c;
    uint32_t f20;
    uint32_t f24;
    uint64_t f28;
};

struct Obj
{
    Config config;
    void* cstMetric;
    void* geometry;
    uint8_t topology[0x90];
    HkArrayS vertices;
    HkArrayS triangles;
    HkArrayS edgesStorage;
    TreeS edgesTree;
    HkArrayS invalidEdges;
    HkArrayS sets;
    uint8_t jobQueue[0xa8];
    uint8_t lock[0x28];
};

void hkCriticalSection_ctor(void*, int);
void hkgpIndexedMesh_ctor(void*);
void hkSortedTree_clear(void*, int);
void hkgpJobQueue_ctor(void*, int);

void* hkgpCgoInternal_ctor(void* p)
{
    Config* c = (Config*)p;

    int clearArg = 0;
    c->f08 = 0x7f7fffee;
    c->f10 = 0x7f7fffee;
    c->f18 = 0x40490fdb;
    ((uint64_t*)&c->f24)[0] = 0x33d6bf95;
    Obj* o = (Obj*)p;
    (&c->f00)[0] = 0;
    c->f20 = 0;
    c->f2c = 0x1000000;
    c->f30 = 0;
    c->f32 = 0;
    c->f38 = 0;
    c->f40 = 8;
    (&c->f44)[0] = 0xb8d1b717;
    (&c->f48)[0] = 0x3727c5ac;
    c->f4c = 0x101;
    (&o->cstMetric)[0] = 0;
    hkgpIndexedMesh_ctor(o->topology);
    o->vertices.data = 0;
    o->vertices.size = 0;
    o->vertices.cap = 0x80000000;
    TreeS* t = &o->edgesTree;
    o->triangles.data = 0;
    o->triangles.size = 0;
    (&o->triangles.cap)[0] = 0x80000000;
    o->edgesStorage.data = 0;
    o->edgesStorage.size = 0;
    o->edgesStorage.cap = 0x80000000;
    t->f0 = 0;
    (&t->f8)[0] = 0;
    (&t->fc)[0] = 0x80000000;

    t->f1c = 0x75bcd15;
    t->f20 = 0xdfb38d3;
    t->f24 = 0x149aa440;

    t->f28 = 0x1b3a0c83;
    hkSortedTree_clear(t, clearArg);
    o->invalidEdges.data = 0;
    o->invalidEdges.size = 0;
    (&o->invalidEdges.cap)[0] = 0x80000000;
    o->sets.data = 0;
    o->sets.size = 0;
    o->sets.cap = 0x80000000;
    hkgpJobQueue_ctor(o->jobQueue, -1);
    hkCriticalSection_ctor(o->lock, 0);
    return o;
}
}   // namespace f4m_14197e320

// @f4 0x14197e460
// hkArray<hkgpCgoInternal::EdgeInfo *,hkContainerHeapAllocator>::~hkArray<hkgpCgoInternal::EdgeInfo *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14197e470 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_14197e470 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_14197e470 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_dtor(PointerArray_14197e470* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_14197e470* allocator = reinterpret_cast<Object_14197e470*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14197e470

// @f4 0x14197e4c0
// hkArray<hkgpCgoInternal::EdgeInfo,hkContainerHeapAllocator>::~hkArray<hkgpCgoInternal::EdgeInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14197e4d0 {
// src: PC_PDB_2019 0x14197e4d0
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkgpCgoInternal
{
	struct EdgeInfo
	{
	public:
		char m_pad[48];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x14197e4d0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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
template hkArray<hkgpCgoInternal::EdgeInfo, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_14197e4d0

// @f4 0x14197e520
// hkArray<hkgpCgoInternal::HTriangle,hkContainerHeapAllocator>::~hkArray<hkgpCgoInternal::HTriangle,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14197e530 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_14197e530 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_14197e530 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_dtor_2(PointerArray_14197e530* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_14197e530* allocator = reinterpret_cast<Object_14197e530*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14197e530

// @f4 0x14197e580
// hkArray<hkSortedTree<hkgpCgoInternal::EdgeInfo *,hkgpCgoInternal::EdgeInfo,int,16>::Node,hkContainerHeapAllocator>::~hkArray<hkSortedTree<hkgpCgoInternal::EdgeInfo *,hkgpCgoInternal::EdgeInfo,int,16>:   hkarray.inl:533
namespace f4m_14197e590 {
// src: PC_PDB_2019 0x14197e590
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct Elem_14197e590
{
	char m_pad[24];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x14197e590
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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
template hkArray<Elem_14197e590, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_14197e590

// @f4 0x14197e5e0
// hkArray<hkgpCgoInternal::Set,hkContainerHeapAllocator>::~hkArray<hkgpCgoInternal::Set,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14197e5f0 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_14197e5f0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_14197e5f0 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_dtor_3(PointerArray_14197e5f0* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_14197e5f0* allocator = reinterpret_cast<Object_14197e5f0*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14197e5f0

// @f4 0x14197e640
// hkArray<hkgpCgoInternal::TriangleInfo,hkContainerHeapAllocator>::~hkArray<hkgpCgoInternal::TriangleInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14197e650 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace hkgpCgoInternal { struct TriangleInfo { uint64_t m_a, m_b, m_c, m_d, m_e, m_f, m_g, m_h; }; }

// src: PC_PDB_2019 0x14197e650
template hkArray<hkgpCgoInternal::TriangleInfo, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_14197e650

// @f4 0x14197e6a0
// hkArray<hkgpCgoInternal::VertexInfo,hkContainerHeapAllocator>::~hkArray<hkgpCgoInternal::VertexInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14197e6b0 {
// src: PC_PDB_2019 0x14197e6b0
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

namespace hkgpCgoInternal
{
	class VertexInfo
	{
	public:
		~VertexInfo();

		char m_pad[64];
	};
}

template <typename T, typename A>
class hkArray_14197e6b0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray_14197e6b0();
};

template <typename T, typename A>
hkArray_14197e6b0<T, A>::~hkArray_14197e6b0()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray_14197e6b0<hkgpCgoInternal::VertexInfo, hkContainerHeapAllocator>::~hkArray_14197e6b0();
}   // namespace f4m_14197e6b0

// @f4 0x14197e790
// hkSortedTree<hkgpCgoInternal::EdgeInfo *,hkgpCgoInternal::EdgeInfo,int,16>::~hkSortedTree<hkgpCgoInternal::EdgeInfo *,hkgpCgoInternal::EdgeInfo,int,16>
namespace f4m_14197e7a0 {
class hkContainerAllocator
{
public:
    virtual void* blockAlloc(int bytes);
    virtual void blockFree(void* block, int bytes);
    virtual void* bufAlloc(int& bytes);
    virtual void* bufRealloc(void* block, int oldBytes, int& newBytes);
    virtual void bufFree(void* block, int bytes);
};

extern hkContainerAllocator hkContainerHeapAllocator_s_alloc;
static hkContainerAllocator& getAllocator() { return hkContainerHeapAllocator_s_alloc; }

struct EdgeInfo { char bytes[24]; };

struct hkSortedTree_EdgeInfo
{
    EdgeInfo* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkSortedTree_EdgeInfo();
};

// src: PC_PDB_2019 0x14197e7a0
hkSortedTree_EdgeInfo::~hkSortedTree_EdgeInfo()
{
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        getAllocator().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(EdgeInfo));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14197e7a0

// @f4 0x14197e7f0
// hkgpCgoInternal::VertexInfo::~VertexInfo
namespace f4m_14197e800 {
struct Allocator {
    virtual void f0() {}
    virtual void f1() {}
    virtual void f2() {}
    virtual void f3() {}
    virtual void Free(void* ptr, int size) {}
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

template <typename T>
struct hkArray {
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    ~hkArray() throw() {
        size = 0;
        if (capacityAndFlags >= 0) {
            ((Allocator*)&hkContainerHeapAllocator_s_alloc)->Free(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        data = 0;
        capacityAndFlags = (int32_t)0x80000000;
    }
};

struct Object {
    hkArray<int32_t> arr0;
    hkArray<int64_t> arr1;
    hkArray<int32_t> arr2;

    void hkgpCgoInternal_VertexInfo_dtor();
};

void Object::hkgpCgoInternal_VertexInfo_dtor()
{
    arr2.~hkArray();
    arr1.~hkArray();
    arr0.~hkArray();
}
}   // namespace f4m_14197e800

// @f4 0x14197eae0
// hkgpCgoInternal::VertexInfo::operator delete   hkgpcgointernals.h:59
namespace f4m_14197eaf0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpCgoInternal_VertexInfo_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x40));
  }
  return;
}
}   // namespace f4m_14197eaf0

// @f4 0x14197eb30
// hkgpCgoInternal::VertexInfo::`scalar deleting destructor'
namespace f4m_14197eb40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};
namespace hkgpCgoInternal {
struct VertexInfo {
    ~VertexInfo();
    void operator delete(void* p, size_t nbytes) {
        if (p)
            hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(nbytes));
    }
    void* hkgpCgoInternal_VertexInfo_scalar_deleting_destructor(unsigned flags);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};
}

using namespace hkgpCgoInternal;

// src: PC_PDB_2019 0x14197eb40
void* VertexInfo::hkgpCgoInternal_VertexInfo_scalar_deleting_destructor(unsigned flags) {
    this->~VertexInfo();
    if (flags & 1)
        VertexInfo::operator delete(this, sizeof(VertexInfo));
    return this;
}
}   // namespace f4m_14197eb40

// @f4 0x14197eb80
// hkArrayBase<hkgpCgoInternal::EdgeInfo *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14197eb90 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14197eb90

// @f4 0x14197ebe0
// hkArrayBase<hkgpCgoInternal::EdgeInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14197ebf0 {
// src: PC_PDB_2019 0x0x14197ebf0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem_14197ebf0
{
	char m_pad[48];
};

template <typename T>
class hkArrayBase_14197ebf0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase_14197ebf0<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase_14197ebf0<Elem_14197ebf0>;
}   // namespace f4m_14197ebf0

// @f4 0x14197ec30
// hkArrayBase<hkgpCgoInternal::HTriangle>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14197ec40 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate_2(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14197ec40

// @f4 0x14197ec90
// hkArrayBase<hkSortedTree<hkgpCgoInternal::EdgeInfo *,hkgpCgoInternal::EdgeInfo,int,16>::Node>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14197eca0 {
// src: PC_PDB_2019 0x0x14197eca0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem_14197eca0
{
	char m_pad[24];
};

template <typename T>
class hkArrayBase_14197eca0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase_14197eca0<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase_14197eca0<Elem_14197eca0>;
}   // namespace f4m_14197eca0

// @f4 0x14197ece0
// hkArrayBase<hkgpCgoInternal::Set>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14197ecf0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate_3(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14197ecf0

// @f4 0x14197ed40
// hkArrayBase<hkgpCgoInternal::TriangleInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14197ed50 {
// src: PC_PDB_2019 0x0x14197ed50
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem_14197ed50
{
	char m_pad[64];
};

template <typename T>
class hkArrayBase_14197ed50
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase_14197ed50<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase_14197ed50<Elem_14197ed50>;
}   // namespace f4m_14197ed50

// @f4 0x14197eda0
// hkArrayBase<hkgpCgoInternal::VertexInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14197edb0 {
// src: PC_PDB_2019 0x14197edb0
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

namespace hkgpCgoInternal
{
	class VertexInfo
	{
	public:
		~VertexInfo();

		char m_pad[64];
	};
}

template <typename T>
class hkArrayBase_14197edb0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase_14197edb0<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase_14197edb0<hkgpCgoInternal::VertexInfo>;
}   // namespace f4m_14197edb0

// @f4 0x14197ee30
// hkArrayBase<hkSortedTree<hkgpCgoInternal::EdgeInfo *,hkgpCgoInternal::EdgeInfo,int,16>::Node>::_expandBy   hkarray.inl:351
namespace f4m_14197ee40 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x14197ee40
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


namespace hkgpCgoInternal
{
    struct EdgeInfo;
}

template<typename T, typename COMP, typename INDEX, int GROWTH>
struct hkSortedTree
{
    struct Node
    {
        T     m_value;
        INDEX m_children[2];
        INDEX m_parent;
    };
};

typedef hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkgpCgoInternal::EdgeInfo, int, 16>::Node EdgeTreeNode;

template EdgeTreeNode* hkArrayBase<EdgeTreeNode>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_14197ee40

// @f4 0x14197eea0
// hkArrayBase<hkSortedTree<hkgpCgoInternal::EdgeInfo *,hkgpCgoInternal::EdgeInfo,int,16>::Node>::_expandOne   hkarray.inl:361
namespace f4m_14197eeb0 {
// src: PC_PDB_2019 0x14197eeb0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed_14197eeb0
{
	char m_pad[24];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x14197eeb0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed_14197eeb0>;
}   // namespace f4m_14197eeb0

// @f4 0x14197eef0
// hkArrayBase<hkSortedTree<hkgpCgoInternal::EdgeInfo *,hkgpCgoInternal::EdgeInfo,int,16>::Node>::_reserve   hkarray.inl:76
namespace f4m_14197ef00 {
struct HashSlot_14197bf10;
struct HashTable_14197bf10;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_14197bf10*,void*,HashTable_14197bf10*,int,int);

HashSlot* hkArrayBase_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_14197bf10*)slot, key, (HashTable_14197bf10*)table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14197ef00

// @f4 0x14197efa0
// hkArrayBase<hkgpCgoInternal::VertexInfo>::clear   hkarray.inl:90
namespace f4m_14197efb0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace hkgpCgoInternal { struct VertexInfo { ~VertexInfo(); uint64_t data[8]; }; }

// src: PC_PDB_2019 0x14197efb0
template <>
void hkArrayBase<hkgpCgoInternal::VertexInfo>::clear() {
    hkgpCgoInternal::VertexInfo* p = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        p[i].~VertexInfo();
    m_size = 0;
}
}   // namespace f4m_14197efb0

// @f4 0x14197eff0
// hkSortedTree<hkgpCgoInternal::EdgeInfo *,hkgpCgoInternal::EdgeInfo,int,16>::clear   hksortedtree.inl:27
namespace f4m_14197f000 {
// src: PC_PDB_2019 0x14197f000

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// src: Havok (hkArray layout and flags)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000,
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void clearAndDeallocate()
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            Allocator::get().bufFree(m_data, getCapacity() * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T& expandOne()
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        }
        return m_data[m_size++];
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkgpCgoInternal
{
    struct EdgeInfo;
}

// src: Havok (hkSortedTree, a randomised binary search tree)
template <typename T, typename COMP, typename INDEX = int, int GROWTH = 16>
struct hkSortedTree
{
    // src: Havok (KISS pseudo random generator)
    struct Prng
    {
        void reset()
        {
            m_x = 123456789;
            m_y = 234567891;
            m_z = 345678912;
            m_w = 456789123;
            m_c = 0;
        }

        unsigned int m_x;  // 00
        unsigned int m_y;  // 04
        unsigned int m_z;  // 08
        unsigned int m_w;  // 0c
        int m_c;           // 10
    };

    struct Node
    {
        T m_value;
        INDEX m_children[2];
        INDEX m_parent;
    };

    void clear(int numNodes);
    void preAllocateNodes(int numNodes);

    hkArray<Node> m_nodes;  // 00
    INDEX m_size;           // 10
    INDEX m_root;           // 14
    INDEX m_free;           // 18
    Prng m_prng;            // 1c
};

template <typename T, typename COMP, typename INDEX, int GROWTH>
void hkSortedTree<T, COMP, INDEX, GROWTH>::clear(int numNodes)
{
    m_root = 0;
    m_free = 0;
    m_size = 0;
    m_prng.reset();
    m_nodes.clearAndDeallocate();
    m_nodes.expandOne();
    preAllocateNodes(numNodes);
}

template void hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkgpCgoInternal::EdgeInfo, int, 16>::clear(int numNodes);
}   // namespace f4m_14197f000

// @f4 0x14197f0a0
// hkArray<hkgpCgoInternal::EdgeInfo *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14197f0b0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace hkgpCgoInternal { struct EdgeInfo; }

// src: PC_PDB_2019 0x14197f0b0
template <>
void hkArray<hkgpCgoInternal::EdgeInfo*, hkContainerHeapAllocator>::clearAndDeallocate() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace f4m_14197f0b0

// @f4 0x14197f100
// hkArray<hkgpCgoInternal::EdgeInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14197f110 {
// src: PC_PDB_2019 0x14197f110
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct Elem_14197f110
{
	char m_pad[48];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x14197f110
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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
template hkArray<Elem_14197f110, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_14197f110

// @f4 0x14197f160
// hkArray<hkgpCgoInternal::HTriangle,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14197f170 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_14197f170 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_14197f170 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_clearAndDeallocate(PointerArray_14197f170* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_14197f170* allocator = reinterpret_cast<Object_14197f170*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14197f170

// @f4 0x14197f1c0
// hkArray<hkSortedTree<hkgpCgoInternal::EdgeInfo *,hkgpCgoInternal::EdgeInfo,int,16>::Node,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14197f1d0 {
// src: PC_PDB_2019 0x14197f1d0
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct Elem_14197f1d0
{
	char m_pad[24];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x14197f1d0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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
template hkArray<Elem_14197f1d0, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_14197f1d0

// @f4 0x14197f220
// hkArray<hkgpCgoInternal::Set,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14197f230 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_14197f230 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_14197f230 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_clearAndDeallocate_2(PointerArray_14197f230* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_14197f230* allocator = reinterpret_cast<Object_14197f230*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14197f230

// @f4 0x14197f280
// hkArray<hkgpCgoInternal::TriangleInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14197f290 {
// src: PC_PDB_2019 0x14197f290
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

struct Elem_14197f290
{
	char m_pad[64];
};

template <typename T, typename A>
class hkArray_14197f290
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray_14197f290<T, A>::clearAndDeallocate()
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
template void hkArray_14197f290<Elem_14197f290, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_14197f290

// @f4 0x14197f2e0
// hkArray<hkgpCgoInternal::VertexInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14197f2f0 {
// src: PC_PDB_2019 0x14197f2f0
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <typename T>
    void _bufFree(T* p, int numElem) { bufFree(p, numElem * int(sizeof(T))); }
};

// The heap allocator behind hkContainerHeapAllocator (unnamed in the symbol map).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

namespace hkgpCgoInternal {
struct VertexInfo {
    ~VertexInfo();
    char m_data[0x40];
};
}

namespace hkArrayUtil {
template <typename T>
inline void destruct(T* t, int n)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~T();
}
}

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<T>(m_data, getCapacity());
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate() { this->_clearAndDeallocate(Allocator::get()); }
};

template void hkArray<hkgpCgoInternal::VertexInfo, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_14197f2f0

// @f4 0x14197f360
// hkArray<hkSortedTree<hkgpCgoInternal::EdgeInfo *,hkgpCgoInternal::EdgeInfo,int,16>::Node,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_14197f370 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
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
    // src: PC_PDB_2019 0x14197f370
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

namespace hkgpCgoInternal
{
    struct EdgeInfo;
}

template<typename T, typename COMP, typename INDEX, int GROWTH>
struct hkSortedTree
{
    struct Node
    {
        T     m_value;
        INDEX m_children[2];
        INDEX m_parent;
    };
};

typedef hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkgpCgoInternal::EdgeInfo, int, 16>::Node EdgeTreeNode;

template EdgeTreeNode* hkArray<EdgeTreeNode, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace f4m_14197f370

// @f4 0x14197f3d0
// hkArray<hkSortedTree<hkgpCgoInternal::EdgeInfo *,hkgpCgoInternal::EdgeInfo,int,16>::Node,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_14197f3e0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one uninitialized element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkgpCgoInternal
{
    struct EdgeInfo;
}

template<typename T, typename COMP, typename INDEX, int GROWTH>
struct hkSortedTree
{
    struct Node
    {
        T     m_value;
        INDEX m_children[2];
        INDEX m_parent;
    };
};

typedef hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkgpCgoInternal::EdgeInfo, int, 16>::Node EdgeTreeNode;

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
    // src: PC_PDB_2019 0x14197f3e0
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template EdgeTreeNode& hkArray<EdgeTreeNode, hkContainerHeapAllocator>::expandOne();
}   // namespace f4m_14197f3e0

// @f4 0x14197f4b0
// hkSortedTree<hkgpCgoInternal::EdgeInfo *,hkgpCgoInternal::EdgeInfo,int,16>::preAllocateNodes   hksortedtree.inl:40
namespace f4m_14197f4c0 {
namespace hkgpCgoInternal { struct EdgeInfo; }
template<class T, class Compare, class Index, int Capacity>
class hkSortedTree
{
public:
    struct Node
    {
        T m_value;
        Index m_index;
        Index m_parent;
        Index m_next;
        Index m_right;
    };
    hkArray<Node> m_nodes;
    Index m_root;
    Index m_count;
    Index m_free;
    void preAllocateNodes(int count);
};
// src: PC_PDB_2019 0x14197f4c0
template<>
void hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkgpCgoInternal::EdgeInfo, int, 16>::preAllocateNodes(int count)
{
    if (count)
    {
        const int first = m_nodes.getSize();
        const int last = first + count - 1;
        m_nodes.expandBy(count);
        for (int i = first; i < last; ++i)
        {
            m_nodes[i].m_next = i + 1;
            m_nodes[i].m_index = i;
        }
        m_nodes[last].m_next = m_free;
        m_nodes[last].m_index = last;
        m_free = first;
    }
}
}   // namespace f4m_14197f4c0
