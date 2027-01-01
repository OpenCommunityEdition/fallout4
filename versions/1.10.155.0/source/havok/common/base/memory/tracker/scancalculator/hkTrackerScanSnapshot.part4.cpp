#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141aba010
// hkTrackerScanSnapshot::addBlock   hktrackerscansnapshot.cpp:87
namespace f4m_141aba020 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(const T& e) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }
        m_data[m_size++] = e;
    }
};

template <typename K>
struct hkMapOperations {};

template <typename K, typename V, typename Ops = hkMapOperations<K>>
class hkMapBase {
public:
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);
    unsigned char pad00[0x10];
};

template <typename K, typename V>
class hkPointerMap {
public:
    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>> m_map;

    void insert(K key, V val) {
        m_map.insert(hkContainerHeapAllocator_s_alloc, reinterpret_cast<unsigned __int64>(key), reinterpret_cast<unsigned __int64>(val));
    }
};

class hkFreeList {
public:
    struct Element {
        Element* m_next;
    };

    Element* m_free;
    unsigned __int64 m_elementSize;
    unsigned char pad10[0x30];
    unsigned char* m_top;
    unsigned char* m_blockEnd;
    unsigned char pad50[0x18];
    unsigned __int64 m_numFreeElements;

    void* alloc() {
        Element* el = m_free;
        if (el) {
            m_numFreeElements--;
            m_free = el->m_next;
            return el;
        }
        unsigned char* top = m_top;
        if (top >= m_blockEnd) {
            return addSpace();
        }
        m_numFreeElements--;
        m_top = top + m_elementSize;
        return top;
    }

protected:
    void* addSpace();
};

class hkTrackerTypeTreeNode;

class hkTrackerScanSnapshot {
public:
    struct Block {
        const hkTrackerTypeTreeNode* m_type;
        const unsigned char* m_start;
        unsigned __int64 m_size;
        int m_arraySize;
        int m_startReferenceIndex;
        int m_numReferences;

        Block(const hkTrackerTypeTreeNode* type, const void* start, unsigned __int64 size)
            : m_type(type),
              m_start(static_cast<const unsigned char*>(start)),
              m_size(size),
              m_arraySize(-1),
              m_startReferenceIndex(0),
              m_numReferences(0) {}
    };

    unsigned char pad00[0x10];
    hkArray<Block*> m_blocks;
    hkPointerMap<const void*, Block*> m_blockMap;
    unsigned char pad30[0xa0 - 0x30];
    hkFreeList m_blockFreeList;

    Block* addBlock(const hkTrackerTypeTreeNode* type, const void* start, unsigned __int64 size);
};

// src: PC_PDB_2019 0x141aba020
hkTrackerScanSnapshot::Block* hkTrackerScanSnapshot::addBlock(const hkTrackerTypeTreeNode* type, const void* start, unsigned __int64 size) {
    Block* block = new (m_blockFreeList.alloc()) Block(type, start, size);
    m_blocks.pushBack(block);
    m_blockMap.insert(start, block);
    return block;
}
}   // namespace f4m_141aba020

// @f4 0x141aba110
// hkTrackerScanSnapshot::findBlock   hktrackerscansnapshot.cpp:97
namespace f4m_141aba120 {
extern uint64_t hkMapBase_getWithDefault(uint64_t, uint64_t, uint64_t);

void hkTrackerScanSnapshot_findBlock(int64_t argument1,int64_t argument2)
{
  int64_t value1;

  value1 = hkMapBase_getWithDefault((uint64_t)(argument1 + 0x20), (uint64_t)(argument2), (uint64_t)(0));
  if (value1 == 0) {
    hkMapBase_getWithDefault((uint64_t)(argument1 + 0x20), (uint64_t)(argument2 - 0x10U & 0xfffffffffffffffe), (uint64_t)(0));
  }
  return;
}
}   // namespace f4m_141aba120

// @f4 0x141aba160
// hkTrackerScanSnapshot::clear   hktrackerscansnapshot.cpp:78
namespace f4m_141aba170 {
struct Allocator
{
    virtual void f0() {}
    virtual void f1() {}
    virtual void f2() {}
    virtual void f3() {}
    virtual void Free(void* ptr, int size) {}
};

extern "C" void* hkContainerHeapAllocator_s_alloc;
extern "C" void hkMapBase_clear(void*);
extern "C" void hkFreeList_freeAll(void*);

struct hkArray
{
    void* data;
    int32_t size;
    int32_t capacityAndFlags;

    void clearAndDeallocate()
    {
        size = 0;
        if (capacityAndFlags >= 0)
        {
            ((Allocator*)&hkContainerHeapAllocator_s_alloc)->Free(data, (capacityAndFlags & 0x3fffffff) * 8);
        }
        data = 0;
        capacityAndFlags = (int32_t)0x80000000;
    }
};

struct Object
{
    uint8_t pad0[0x10];
    hkArray m10;
    uint8_t m20;
    uint8_t pad21[0x6f];
    hkArray m90;
    uint8_t ma0;
    uint8_t pada1[0x9f];
    int32_t m140;

    void hkTrackerScanSnapshot_clear();
};

void Object::hkTrackerScanSnapshot_clear()
{
    hkFreeList_freeAll(&ma0);
    m90.clearAndDeallocate();
    m10.clearAndDeallocate();
    hkMapBase_clear(&m20);
    m140 = 0;
}
}   // namespace f4m_141aba170

// @f4 0x141aba270
// hkTrackerScanSnapshot::findBlocksByType   hktrackerscansnapshot.cpp:228
namespace f4m_141aba280 {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
class hkContainerHeapAllocator { public: static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } static hkMemoryAllocator hkContainerHeapAllocator_s_alloc; };

class hkBool
{
public:
    hkBool(bool b) : m_bool(b) {}
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

struct hkSubString
{
    hkBool operator==(const char* str) const;
    const char* m_start;
    const char* m_end;
};

class hkTrackerTypeTreeNode
{
public:
    hkBool isNamedType() const;
    char pad00[8];
    hkSubString m_name;     // 0x08
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

template <class T>
class hkArray
{
public:
    void pushBack(const T& t)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint32_t m_memSizeAndRefCount;
};

class hkTrackerScanSnapshot : public hkReferencedObject
{
public:
    struct Block
    {
        const hkTrackerTypeTreeNode* m_type;
    };
    void findBlocksByType(const char* name, hkArray<Block*>& blocksOut) const;

    hkArray<Block*> m_blocks;       // 0x10
};

// src: PC_PDB_2019 0x141aba280
void hkTrackerScanSnapshot::findBlocksByType(const char* name, hkArray<Block*>& blocksOut) const
{
    blocksOut.m_size = 0;
    for (int i = 0; i < m_blocks.m_size; ++i)
    {
        Block* block = m_blocks.m_data[i];
        if (block->m_type && block->m_type->isNamedType() && block->m_type->m_name == name)
            blocksOut.pushBack(block);
    }
}
}   // namespace f4m_141aba280

// @f4 0x141aba370
// hkTrackerScanSnapshot::getTraceText   hktrackerscansnapshot.cpp:52
namespace f4m_141aba380 {
struct LookupTable_141aba380 {
    char unk00[0x118];
    void* table;                 
    char unk120[0x8];
    uint8_t* base;               
};

int hkMapBase_getWithDefault(void* container, const char* key, uint64_t length);

uint8_t* hkTrackerScanSnapshot_getTraceText(LookupTable_141aba380* table, const char* key)
{
    int index = hkMapBase_getWithDefault(&table->table, key, (uint64_t)-1);
    if (index >= 0)
        return table->base + index;
    return 0;
}
}   // namespace f4m_141aba380

// @f4 0x141aba3b0
// hkTrackerScanSnapshot::setTraceText   hktrackerscansnapshot.cpp:62
namespace f4m_141aba3c0 {
class hkTrackerLayoutCalculator;
class hkTrackerTypeTreeNode;

// Havok 2014.1: hkStackTracer.h
class hkStackTracer
{
	public:
		class CallTree
		{
			public:
				struct Node;

			protected:
				hkArrayBase<Node> m_nodes;
				hkMemoryAllocator* m_allocator;
				int m_rootNode;
				int m_firstFreeNode;
		};
};

// Havok 2014.1: hkMemorySnapshot.h
class hkMemorySnapshot
{
	public:
		typedef int ProviderId;
		struct Allocation;
		struct Provider;

	protected:
		hkMemoryAllocator* m_mem;
		hkArrayBase<Allocation> m_allocations;
		hkArrayBase<Provider> m_providers;
		ProviderId m_routerWiring[5];
		hkStackTracer::CallTree m_callTree;
};

// Havok 2014.1: hkFreeList.h
class hkFreeList
{
	public:
		struct Element;
		struct Block;

	protected:
		Element* m_free;
		hk_size_t m_elementSize;
		Block* m_lastIncrementalBlock;
		Block* m_activeBlocks;
		Block* m_freeBlocks;
		hk_size_t m_blockSize;
		hk_size_t m_align;
		hk_size_t m_numBlockElements;
		hkUint8* m_top;
		hkUint8* m_blockEnd;
		hkMemoryAllocator* m_elementAllocator;
		hkMemoryAllocator* m_blockAllocator;
		hk_size_t m_totalNumElements;

	public:
		hk_size_t m_numFreeElements;
};

// Havok 2014.1: hkTrackerScanSnapshot.h
class hkTrackerScanSnapshot : public hkReferencedObject
{
	public:
		typedef hkTrackerTypeTreeNode Node;
		struct Block;

		void setTraceText( hkUlong addr, const char* text );

	protected:
		hkArray<Block*> m_blocks;
		hkPointerMap<const void*, Block*> m_blockMap;
		hkMemorySnapshot m_rawSnapshot;
		hkArray<Block*> m_references;
		hkFreeList m_blockFreeList;
		hkRefPtr<hkTrackerLayoutCalculator> m_layoutCalc;
		hkPointerMap<hkUlong, int> m_traceMap;
		hkArray<char> m_traceText;
		hkArray<char> m_typeText;
		hkArray<char> m_memSysStatistics;
};

// src: PC_PDB_2019 0x141aba3c0
void hkTrackerScanSnapshot::setTraceText( hkUlong addr, const char* text )
{
	const int index = m_traceMap.getWithDefault( addr, -1 );
	if ( index >= 0 )
	{
		return;
	}
	const int start = m_traceText.getSize();
	hkString::strCpy( m_traceText.expandBy( hkString::strLen( text ) + 1 ), text );
	m_traceMap.insert( addr, start );
}
}   // namespace f4m_141aba3c0

// @f4 0x141aba490
// hkTrackerScanSnapshot::getMemorySystemStatistics   hktrackerscansnapshot.cpp:117
namespace f4m_141aba4a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x148];
    void* m148; // +0x148
    int m150; // +0x150
};


void* hkTrackerScanSnapshot_getMemorySystemStatistics(Object* apArg1)
{
    if (apArg1->m150 == 0)
    {
        return 0;
    }
    return apArg1->m148;
}
}   // namespace f4m_141aba4a0

// @f4 0x141aba4b0
// hkTrackerScanSnapshot::hkTrackerScanSnapshot   hktrackerscansnapshot.cpp:30
namespace f4m_141aba4c0 {
extern unsigned char DAT_142e07828[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
int hkString_strLen(const char*);
void hkArrayBase_append(void*, void*, const char*, int);
uint64_t hkFreeList_ctor(void*, uint64_t, uint64_t, uint64_t, void*, void*);
void* hkMemorySnapshot_ctor(void*, void*);
void hkMemorySnapshot_swap(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1() throw();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if ((((&o->m8)[0] >> 16) & 0xffff) != 0)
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

struct MemorySnapshot
{
    uint64_t data[12];
};

struct FreeList
{
    uint64_t data[14];
};

struct PointerMap
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

struct TrackerSnapshot
{
    uint64_t m0[3];
    MemorySnapshot m_rawSnapshot;
    const char* m_memSysStatistics;
    int m_numPasses;
};

struct TrackerLayoutCalculator : public hkReferencedObject
{
};

struct TrackerScanSnapshot : public hkReferencedObject
{
    hkArray<void*, hkContainerHeapAllocator> m_blocks;
    PointerMap m_blockMap;
    MemorySnapshot m_rawSnapshot;
    hkArray<void*, hkContainerHeapAllocator> m_references;
    FreeList m_blockFreeList;
    void* m_layoutCalc;
    PointerMap m_traceMap;
    hkArray<char, hkContainerHeapAllocator> m_traceText;
    hkArray<char, hkContainerHeapAllocator> m_typeText;
    hkArray<char, hkContainerHeapAllocator> m_memSysStatistics;
};

TrackerScanSnapshot* hkTrackerScanSnapshot_ctor(TrackerScanSnapshot* self, const TrackerSnapshot* snapshot, TrackerLayoutCalculator* layoutCalc)
{
    *(uint32_t*)((uint8_t*)self + 8) = 0xffff0001;
    ((void**)self)[0] = DAT_142e07828;
    self->m_blocks._setDataUnchecked(0, 0, 0x80000000);
    self->m_blockMap.m_elem = 0;
    self->m_blockMap.m_numElems = 0;
    self->m_blockMap.m_hashMod = -1;
    hkMemorySnapshot_ctor(&self->m_rawSnapshot, 0);
    self->m_references._setDataUnchecked(0, 0, 0x80000000);
    hkFreeList_ctor(&self->m_blockFreeList, 0x28, 8, 0x1000, 0, 0);
    if (layoutCalc)
    {
        HkAddReference(layoutCalc);
    }
    self->m_layoutCalc = layoutCalc;
    self->m_traceMap.m_elem = 0;
    self->m_traceMap.m_numElems = 0;
    self->m_traceMap.m_hashMod = -1;
    self->m_traceText._setDataUnchecked(0, 0, 0x80000000);
    self->m_typeText._setDataUnchecked(0, 0, 0x80000000);
    self->m_memSysStatistics._setDataUnchecked(0, 0, 0x80000000);
    hkMemorySnapshot_swap(&self->m_rawSnapshot, (void*)&snapshot->m_rawSnapshot);
    if (snapshot->m_numPasses != 0)
    {
        const char* p = snapshot->m_memSysStatistics;
        if (p != 0)
        {
            int len = hkString_strLen(p);
            hkArrayBase_append(&self->m_memSysStatistics, hkContainerHeapAllocator_s_alloc, p, len + 1);
        }
    }
    return self;
}
}   // namespace f4m_141aba4c0

// @f4 0x141aba740
// hkTrackerScanSnapshot::~hkTrackerScanSnapshot   hktrackerscansnapshot.cpp:47
namespace f4m_141aba750 {
struct Ref { virtual void Delete(unsigned);virtual void slot1();virtual void slot2();virtual void Release();
 union {long refs;struct {unsigned short count,flags;};};unsigned unk0c;
 void Add(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old+1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);}}
 void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}
};

struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;struct Array{void* data;int count,capacity;void Clear(int stride){count=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*stride);data=0;capacity=0x80000000u;}};
struct Map{void* data;unsigned size,cap;void hkMapBase_clearAndDeallocate(Heap*);void hkMapBase_dtor();void Clear(){hkMapBase_clearAndDeallocate(&hkContainerHeapAllocator_s_alloc);hkMapBase_dtor();}};
struct Snapshot{unsigned long long unk00,unk08,unk10,unk18,unk20,unk28,unk30,unk38,unk40,unk48,unk50,unk58;void hkMemorySnapshot_dtor();};struct FreeList{unsigned long long unk00,unk08,unk10,unk18,unk20,unk28,unk30,unk38,unk40,unk48,unk50,unk58,unk60,unk68;void hkFreeList_freeAllMemory();};
extern void* DAT_142e07828;extern void* DAT_142c4a7c0;
class hkTrackerScanSnapshot{public:void* vt;unsigned refs,unk0c;Array blocks;Map blockMap;Snapshot snapshot;Array references;FreeList freeList;Ref* calculator;Map traceMap;Array trace,type,statistics;~hkTrackerScanSnapshot();void hkTrackerScanSnapshot_clear();};
// src: PC_PDB_2019 0x141aba750
hkTrackerScanSnapshot::~hkTrackerScanSnapshot(){vt=&DAT_142e07828;hkTrackerScanSnapshot_clear();statistics.Clear(1);type.Clear(1);trace.Clear(1);traceMap.Clear();if(calculator)calculator->Drop();calculator=0;freeList.hkFreeList_freeAllMemory();references.Clear(8);snapshot.hkMemorySnapshot_dtor();blockMap.Clear();blocks.Clear(8);vt=&DAT_142c4a7c0;}
}   // namespace f4m_141aba750

// @f4 0x141abaa30
// hkTrackerScanSnapshot::calcOrderedTotalUsed   hktrackerscansnapshot.cpp:184
namespace f4m_141abaa40 {
struct Node_141abaa40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

uint64_t hkTrackerScanSnapshot_calcOrderedTotalUsed(Node_141abaa40** nodes, int count)
{
    if (count == 0)
        return 0;

    Node_141abaa40* current = nodes[0];
    uint64_t total = current->unk10;
    int i = 1;
    int n = count;

    while (i < n)
    {
        Node_141abaa40* node = nodes[i];
        uint64_t nodeStart = node->unk08;
        uint64_t currentStart = current->unk08;
        if (nodeStart >= currentStart && nodeStart < currentStart + current->unk10)
        {
        }
        else
        {
            total += node->unk10;
            current = node;
        }
        ++i;
    }

    return total;
}
}   // namespace f4m_141abaa40

// @f4 0x141abaaa0
// hkTrackerScanSnapshot::orderBlocks   hktrackerscansnapshot.cpp:167
namespace f4m_141abaab0 {
void hkAlgorithm_quickSortRecursive(void* object, int start, int count, void (*fn)(void*, int));

void orderBlocks_f(void* object, int index);

void hkTrackerScanSnapshot_orderBlocks(void* object, int count)
{
    if (count > 1)
        hkAlgorithm_quickSortRecursive(object, 0, count - 1, orderBlocks_f);
}
}   // namespace f4m_141abaab0

// @f4 0x141abaac0
// _orderBlocks   hktrackerscansnapshot.cpp:129
namespace f4m_141abaad0 {
struct Block_141abaad0 {
    unsigned long long unk00;
    unsigned long long m_key;
    unsigned long long m_size;
};

struct CompareKey_141abaad0 {
    bool m_result;
};

// src: PC_PDB_2019 0x141abaad0
CompareKey_141abaad0* orderBlocks_f(CompareKey_141abaad0* a,
                                   const Block_141abaad0* b,
                                   const Block_141abaad0* c)
{
    if (b->m_key == c->m_key) {
        a->m_result = b->m_size > c->m_size;
        return a;
    }
    a->m_result = b->m_key < c->m_key;
    return a;
}
}   // namespace f4m_141abaad0

// @f4 0x141ababc0
// hkAlgorithm::quickSortRecursive<hkTrackerScanSnapshot::Block *,hkBool (__cdecl*)(hkTrackerScanSnapshot::Block const *,hkTrackerScanSnapshot::Block const *)>   hksort.inl:92
namespace f4m_141ababd0 {
// src: PC_PDB_2019 0x141ababd0

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
};

class hkTrackerScanSnapshot { public: struct Block; };
typedef hkBool (*CmpFn)(const hkTrackerScanSnapshot::Block*, const hkTrackerScanSnapshot::Block*);

namespace hkAlgorithm {

template <typename T>
class less {
public:
    __forceinline int operator()(const T& a, const T& b) const {
        return (a < b);
    }
};

template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

template <>
void quickSortRecursive<hkTrackerScanSnapshot::Block*, CmpFn>(hkTrackerScanSnapshot::Block** pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) hkTrackerScanSnapshot::Block* str;

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) {
            j++;
        }
        while (cmpLess(str, pArr[i])) {
            i--;
        }
        if (i >= j) {
            if (i != j) {
                hkTrackerScanSnapshot::Block* zal;
                zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}

} // namespace hkAlgorithm
}   // namespace f4m_141ababd0

// @f4 0x141abad80
// hkAlgorithm::quickSortRecursive<hkTrackerScanSnapshot::Block const *,hkBool (__cdecl*)(hkTrackerScanSnapshot::Block const *,hkTrackerScanSnapshot::Block const *)>   hksort.inl:92
namespace f4m_141abad90 {
// src: PC_PDB_2019 0x141abad90

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
};

class hkTrackerScanSnapshot { public: struct Block; };
typedef hkBool (*CmpFn)(const hkTrackerScanSnapshot::Block*, const hkTrackerScanSnapshot::Block*);

namespace hkAlgorithm {

template <typename T>
class less {
public:
    __forceinline int operator()(const T& a, const T& b) const {
        return (a < b);
    }
};

template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

template <>
void quickSortRecursive<const hkTrackerScanSnapshot::Block*, CmpFn>(const hkTrackerScanSnapshot::Block** pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) const hkTrackerScanSnapshot::Block* str;

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) {
            j++;
        }
        while (cmpLess(str, pArr[i])) {
            i--;
        }
        if (i >= j) {
            if (i != j) {
                const hkTrackerScanSnapshot::Block* zal;
                zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}

} // namespace hkAlgorithm
}   // namespace f4m_141abad90

// @f4 0x141abb230
// hkTrackerScanSnapshot::`scalar deleting destructor'
namespace f4m_141abb240 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkTrackerScanSnapshot_dtor(void* self);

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

hkObj* target_141abb240(hkObj* self, uint32_t flags) {
    hkTrackerScanSnapshot_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x158 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141abb240
