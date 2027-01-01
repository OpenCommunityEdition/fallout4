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

// @f4 0x141abaaf0
// hkPointerMap<void const *,hkTrackerScanSnapshot::Block *,hkContainerHeapAllocator>::LoadCast<hkTrackerScanSnapshot::Block *>   hkpointermap.h:97
namespace f4m_141abab00 {
// src: PC_PDB_2019 0x141abab00  static unsigned __int64 hkPointerMap<void const*,hkTrackerScanSnapshot::Block*,hkContainerHeapAllocator>::StoreCast<void const*>(void const* t)
struct hkPointerMap_LoadCast
{
    hkPointerMap_LoadCast();
};

hkPointerMap_LoadCast::hkPointerMap_LoadCast()
{
}
}   // namespace f4m_141abab00

// @f4 0x141abab00
// hkPointerMap<void const *,hkTrackerScanSnapshot::Block *,hkContainerHeapAllocator>::StoreCast<hkTrackerScanSnapshot::Block *>   hkpointermap.h:91
namespace f4m_141abab10 {
// src: PC_PDB_2019 0x141abab10  static unsigned __int64 hkPointerMap<void const*,hkTrackerScanSnapshot::Block*,hkContainerHeapAllocator>::StoreCast<hkTrackerScanSnapshot::Block*>(hkTrackerScanSnapshot::Block* t)
struct hkPointerMap_StoreCast
{
    hkPointerMap_StoreCast();
};

hkPointerMap_StoreCast::hkPointerMap_StoreCast()
{
}
}   // namespace f4m_141abab10

// @f4 0x141abab10
// hkPointerMap<void const *,hkTrackerScanSnapshot::Block *,hkContainerHeapAllocator>::StoreCast<void const *>   hkpointermap.h:91
namespace f4m_141abab20 {
// src: PC_PDB_2019 0x141abab20  static unsigned __int64 hkPointerMap<void const*,hkTrackerScanSnapshot::Block*,hkContainerHeapAllocator>::StoreCast<void const*>(void const* t)
struct hkPointerMap_StoreCast_2
{
    hkPointerMap_StoreCast_2();
};

hkPointerMap_StoreCast_2::hkPointerMap_StoreCast_2()
{
}
}   // namespace f4m_141abab20

// @f4 0x141abab20
// hkArrayUtil::construct<hkTrackerScanSnapshot::Block const *>   hkarrayutil.inl:10
namespace f4m_141abab30 {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_construct() {
}
}   // namespace f4m_141abab30

// @f4 0x141abab30
// hkArrayUtil::constructWithCopy<hkTrackerScanSnapshot::Block *>   hkarrayutil.inl:24
namespace f4m_141abab40 {
// src: PC_PDB_2019 0x141abab40
// hkArrayUtil::constructWithCopy<hkTrackerScanSnapshot::Block*>
// Copies one element value into each of the n slots.

namespace hkTrait
{

template <int N>
struct TraitBool
{
};

}   // namespace hkTrait

class hkTrackerScanSnapshot
{
public:
	struct Block
	{
	};
};

struct hkArrayUtil
{
	template <class T>
	static void constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>);
};

template <class T>
void hkArrayUtil::constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>)
{
	for (int i = 0; i < n; ++i)
	{
		t[i] = tcopy;
	}
}

template void hkArrayUtil::constructWithCopy<hkTrackerScanSnapshot::Block*>(hkTrackerScanSnapshot::Block** t, int n, hkTrackerScanSnapshot::Block* const& tcopy, hkTrait::TraitBool<1>);
}   // namespace f4m_141abab40

// @f4 0x141abab60
// hkArrayUtil::destruct<hkTrackerScanSnapshot::Block *>   hkarrayutil.inl:61
namespace f4m_141abab70 {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct() {
}
}   // namespace f4m_141abab70

// @f4 0x141abab70
// hkArrayUtil::destruct<hkTrackerScanSnapshot::Block const *>   hkarrayutil.inl:61
namespace f4m_141abab80 {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_2() {
}
}   // namespace f4m_141abab80

// @f4 0x141abab80
// hkAlgorithm::quickSort<hkTrackerScanSnapshot::Block *,hkBool (__cdecl*)(hkTrackerScanSnapshot::Block const *,hkTrackerScanSnapshot::Block const *)>   hksort.inl:143
namespace f4m_141abab90 {
class hkBool {
public:
    bool m_bool;
};

class hkTrackerScanSnapshot {
public:
    struct Block;
};

namespace hkAlgorithm {

template <class T, class Compare>
void quickSort(T* array, int n, Compare compare);

template <class T, class Compare>
void quickSortRecursive(T* array, int lb, int ub, Compare compare);

// The comparator that orders a snapshot's blocks.
typedef hkBool (*BlockCompare)(const hkTrackerScanSnapshot::Block*, const hkTrackerScanSnapshot::Block*);

} // namespace hkAlgorithm

// src: PC_PDB_2019 0x141abab90
template <>
void hkAlgorithm::quickSort<const hkTrackerScanSnapshot::Block*, hkAlgorithm::BlockCompare>(
    const hkTrackerScanSnapshot::Block** array, int n, hkAlgorithm::BlockCompare compare)
{
    if (n > 1)
        hkAlgorithm::quickSortRecursive((hkTrackerScanSnapshot::Block**)array, 0, n - 1, compare);
}
}   // namespace f4m_141abab90

// @f4 0x141ababa0
// hkAlgorithm::quickSort<hkTrackerScanSnapshot::Block const *,hkBool (__cdecl*)(hkTrackerScanSnapshot::Block const *,hkTrackerScanSnapshot::Block const *)>   hksort.inl:143
namespace f4m_141ababb0 {
struct Block;

typedef bool (*BlockCompareFn)(const Block*, const Block*);

void hkAlgorithm_quickSortRecursive(const Block** pArr, int iLow, int iHigh, BlockCompareFn comparator);

void hkAlgorithm_quickSort(const Block** pArr, int iSize, BlockCompareFn comparator)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive(pArr, 0, iSize - 1, comparator);
}
}   // namespace f4m_141ababb0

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

// @f4 0x141abb060
// hkArray<hkTrackerScanSnapshot::Block *,hkContainerHeapAllocator>::~hkArray<hkTrackerScanSnapshot::Block *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141abb070 {
// src: PC_PDB_2019 0x140060630 (twin 0x141abb070)

struct hkMemoryAllocator_141abb070 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141abb070 {
    uint64_t f;
};

template <typename T>
struct hkArray_141abb070 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141abb070*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141abb070<Elem_141abb070>;
}   // namespace f4m_141abb070

// @f4 0x141abb0c0
// hkArray<hkTrackerScanSnapshot::Block const *,hkContainerHeapAllocator>::~hkArray<hkTrackerScanSnapshot::Block const *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141abb0d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141abb0d0)

struct hkMemoryAllocator_141abb0d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141abb0d0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141abb0d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141abb0d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141abb0d0<Elem_141abb0d0>;
}   // namespace f4m_141abb0d0

// @f4 0x141abb140
// hkPointerMap<void const *,hkTrackerScanSnapshot::Block *,hkContainerHeapAllocator>::~hkPointerMap<void const *,hkTrackerScanSnapshot::Block *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141abb150 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141abb150

// @f4 0x141abb170
// hkRefPtr<hkTrackerLayoutCalculator>::~hkRefPtr<hkTrackerLayoutCalculator>   hkrefptr.inl:61
namespace f4m_141abb180 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141abb180 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141abb180();
};

hkRefPtr_141abb180::~hkRefPtr_141abb180() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141abb180

// @f4 0x141abb1e0
// hkTrackerScanSnapshot::operator delete   hktrackerscansnapshot.h:66
namespace f4m_141abb1f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkTrackerScanSnapshot_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141abb1f0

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

// @f4 0x141abb2b0
// hkArrayBase<hkTrackerScanSnapshot::Block *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141abb2c0 {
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
}   // namespace f4m_141abb2c0

// @f4 0x141abb310
// hkArrayBase<hkTrackerScanSnapshot::Block const *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141abb320 {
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
}   // namespace f4m_141abb320

// @f4 0x141abb370
// hkArrayBase<hkTrackerScanSnapshot::Block *>::_pushBack   hkarray.inl:274
namespace f4m_141abb380 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hkTrackerScanSnapshot { struct Block; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141abb380
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkTrackerScanSnapshot::Block*>::_pushBack(hkMemoryAllocator& alloc, hkTrackerScanSnapshot::Block* const& t);
}   // namespace f4m_141abb380

// @f4 0x141abb3c0
// hkArrayBase<hkTrackerScanSnapshot::Block const *>::_reserve   hkarray.inl:76
namespace f4m_141abb3d0 {
struct HashSlot_141ab6830;
struct HashTable_141ab6830;

struct HashSlot_141abb3d0
{
    uint32_t value;
};

struct HashTable_141abb3d0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141ab6830*,void*,HashTable_141ab6830*,int,int);

HashSlot_141abb3d0* hkArrayBase_reserve(HashTable_141abb3d0* table, HashSlot_141abb3d0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141ab6830*)slot, key, (HashTable_141ab6830*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141abb3d0

// @f4 0x141abb410
// hkArrayBase<hkTrackerScanSnapshot::Block const *>::_setSize   hkarray.inl:310
namespace f4m_141abb420 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141abb420 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141abb420
template <>
void hkArrayBase<Elem_141abb420>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141abb420)));
    }
    m_size = n;
}
}   // namespace f4m_141abb420

// @f4 0x141abb4c0
// hkArray<hkTrackerScanSnapshot::Block *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141abb4d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141abb4d0)

struct hkMemoryAllocator_141abb4d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141abb4d0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141abb4d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141abb4d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141abb4d0<Elem_141abb4d0>;
}   // namespace f4m_141abb4d0

// @f4 0x141abb520
// hkArray<hkTrackerScanSnapshot::Block const *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141abb530 {
// src: PC_PDB_2019 0x140060630 (twin 0x141abb530)

struct hkMemoryAllocator_141abb530 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141abb530 {
    uint64_t f;
};

template <typename T>
struct hkArray_141abb530 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141abb530*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141abb530<Elem_141abb530>;
}   // namespace f4m_141abb530

// @f4 0x141abb620
// hkArray<hkTrackerScanSnapshot::Block *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141abb630 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_141abb630

// @f4 0x141abb680
// hkArray<hkTrackerScanSnapshot::Block const *,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141abb690 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141abb690 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141abb690 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141abb690
template <>
void hkArray<Elem_141abb690, Alloc_141abb690>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141abb690::get(), this, newCap, static_cast<int>(sizeof(Elem_141abb690)));
    }
    m_size = n;
}
}   // namespace f4m_141abb690
