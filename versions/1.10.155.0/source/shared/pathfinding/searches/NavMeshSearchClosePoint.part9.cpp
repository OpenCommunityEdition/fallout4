#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <string.h>
#include <cstdint>

// @f4 0x140780b70
// NavMeshSearchClosePoint::NavMeshSearchClosePoint   navmeshsearchclosepoint.cpp:87
namespace f4m_140780b80 {
extern const void* const DAT_142d00178[];
extern uint8_t* AStarSearch_ctor(uint8_t*);

// src: REASONED invokes the base constructor, installs the class dispatch identified by RTTI, and clears the state.
uint8_t* InitializeNavMeshSearchClosePoint(uint8_t* fields) {
    AStarSearch_ctor(fields);
    *reinterpret_cast<const void* const**>(fields) = DAT_142d00178;
    *reinterpret_cast<uint64_t*>(fields + 0x168) = 0;
    *reinterpret_cast<uint64_t*>(fields + 0x1c0) = 0;
    return fields;
}
}   // namespace f4m_140780b80

// @f4 0x140780bb0
// NavMeshSearchClosePoint::~NavMeshSearchClosePoint   navmeshsearchclosepoint.cpp:92
namespace f4m_140780bc0 {
uint64_t AStarSearch_dtor(uint64_t);
class DispatchInterface140780bc0_2d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142d00178[];

uint64_t NavMeshSearchClosePoint_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d00178);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x168);
    if (value2 == 0) {
        return AStarSearch_dtor(arg1);
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        return AStarSearch_dtor(arg1);
    }
    reinterpret_cast<DispatchInterface140780bc0_2d*>(value2)->Invoke(1);
    return AStarSearch_dtor(arg1);
}
}   // namespace f4m_140780bc0

// @f4 0x140781f20
// AStarSearch<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle,3>::GetOrCreateAStarNode<CopyConstructNodeHelper<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle> >   astarsearch.h:610
namespace f4m_140781f30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    float m0;
    uint8_t pad4[0x4c];
    Object4* m50;
    Object5* m58;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    uint8_t pad0[0x50];
    void* m50;
};

struct Object6
{
    uint8_t pad0[0x40];
    void* m40;
};

extern "C" Object6* CopyConstructNodeHelper_Create(void*);
extern "C" unsigned char BSTBTreePolicy_GetAtImpl(void*, void*, void*);
extern "C" void BSTBTreePolicy_SetAtImpl(void*, void*, void*);

int AStarSearch_GetOrCreateAStarNode(Object* aiKey, void* afCost, float arHelper, void* arpRetNode, Object2* apArg5)
{
    int value7;
    if ((BSTBTreePolicy_GetAtImpl(&aiKey->m50, &afCost, apArg5)) != 0)
    {
        if (arHelper >= apArg5->m0->m0)
        {
            value7 = 2;
        }
        else
        {
            Object3* value3 = apArg5->m0;
            if (value3->m50 != 0)
            {
                value3->m50->m0 = value3->m58;
            }
            if (value3->m58 != 0)
            {
                value3->m58->m50 = value3->m50;
            }
            value3->m50 = 0;
            value3->m58 = 0;
            apArg5->m0->m0 = arHelper;
            value7 = 1;
        }
    }
    else
    {
        Object6* value = CopyConstructNodeHelper_Create(arpRetNode);
        apArg5->m0 = (Object3*)value;
        value->m40 = afCost;
        apArg5->m0->m0 = arHelper;
        BSTBTreePolicy_SetAtImpl(&aiKey->m50, &afCost, apArg5);
        value7 = 0;
    }
    return value7;
}
}   // namespace f4m_140781f30

// @f4 0x1407822c0
// BSTBTreePolicy<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle> *,AStarSearch<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>:   bstbtree.h:531
namespace f4m_1407822d0 {
typedef unsigned __int64 Key;
typedef unsigned __int64 Value;
struct TreeEntry {
  Key key;
  Value value;
  TreeEntry() {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct Promotion;
struct TreePage {
  void putEntry(unsigned index, const Promotion &p);
  TreeEntry records[84];
  TreePage *children[85];
  unsigned count;
};
struct Tree;
struct Promotion {
  TreeEntry entry;
  TreePage *right;
  Promotion() : right(0) {}
};
struct InsertResult {
  TreeEntry *record;
  unsigned added;
};
extern void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Promotion *, TreePage *, unsigned);
extern void BSTBTreePolicy_MoveToNode(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *BSTBTreePolicy_NewNode(Tree *);
inline void TreePage::putEntry(unsigned index, const Promotion &p) {
  new (records + index) TreeEntry(p.entry);
  children[index + 1] = p.right;
}
extern void BSTBTreePolicy_ShiftRight(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool BSTBTreePolicy_InsertEntry(Tree *tree, TreePage *page, unsigned &split,
                   Promotion &promoted, const Key &key, const Value &value,
                   InsertResult &result, bool unique) {
  unsigned index = 0;
  unsigned count = page->count;
  unsigned first = 0, last = count;
  if (count) {
    do {
      unsigned mid = (first + last) / 2;
      if (key <= page->records[mid].key)
        last = mid;
      else
        first = mid + 1;
    } while (first < last);
    if (last < count && page->records[last].key == key) {
      result.added = 0;
      if (!unique) {
        page->records[last].value = value;
        return true;
      }
      return false;
    }
  }
  Promotion next;
  if (page->children[last]) {
    bool success = BSTBTreePolicy_InsertEntry(tree, page->children[last], split, next, key,
                                 value, result, unique);
    if (!split)
      return success;
  } else {
    next.entry.key = key;
    next.entry.value = value;
    split = 1;
  }
  if (count < 84) {
    BSTBTreePolicy_ShiftRight(page, last, count);
    page->putEntry(last, next);
    page->count = count + 1;
    split = 0;
  } else {
    TreePage *right = BSTBTreePolicy_NewNode(tree);
    if (last < 42) {
      BSTBTreePolicy_EntryAccum_AdoptNodeEntry(&promoted, page, 41);
      BSTBTreePolicy_ShiftRight(page, last, 41);
      page->putEntry(last, next);
      memcpy_s(right->records, 42 * sizeof(TreeEntry), page->records + 42,
               42 * sizeof(TreeEntry));
      memcpy_s(right->children + 1, 42 * sizeof(TreePage *),
               page->children + 43, 42 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 42;
      if (distance) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry(&promoted, page, 42);
        BSTBTreePolicy_MoveToNode(right, 0, page, 43, distance - 1);
        right->putEntry(distance - 1, next);
        index = distance;
      } else
        promoted = next;
      if (index < 42)
        BSTBTreePolicy_MoveToNode(right, index, page, 42 + index, 42 - index);
    }
    page->count = 42;
    right->count = 42;
    right->children[0] = promoted.right;
    promoted.right = right;
  }
  return true;
}
}   // namespace f4m_1407822d0

// @f4 0x140782f20
// BSNavmeshFlagFilters::BSNavmeshFlagFilters   bsnavmeshflagfilters.h:34
namespace f4m_140782f30 {
// Constructs the array base.  src: reasoned name
extern "C" void* BSTArrayBase_ctor(void* aBase);

// The object being constructed.  src: reasoned name
struct Owner
{
    unsigned int m_uFlags;          // 0x00
    char pad004[0x44];
    BSTArrayBase m_base;            // 0x48
    void* m_p50;                    // 0x50
};

// Constructs the object.  src: reasoned name
Owner* BSNavmeshFlagFilters_ctor(Owner* self)
{
    self->m_uFlags = 0x80000000;
    BSTArrayBase_ctor(&self->m_base);
    memset(&self->m_p50, 0, sizeof(self->m_p50));
    return self;
}
}   // namespace f4m_140782f30

// @f4 0x140782fa0
// NavmeshSearchClosePointFilters::NavmeshSearchClosePointFilters   navmeshsearchclosepoint.cpp:54
namespace f4m_140782fb0 {
// src: PC_PDB_2019 0x140782fb0
class BSNavmeshInfo;
template <class T> class BSScrapArray { public: char data[0x20]; };

class BSNavmeshArrayLock
{
public:
    BSNavmeshArrayLock(const BSScrapArray<const BSNavmeshInfo*>& arNavmeshes);
    char data[0x110];
};

class NavmeshSearchTriangleFlagFilter
{
public:
    NavmeshSearchTriangleFlagFilter(float afA, float afB, bool ab0, bool ab1, bool ab2, bool ab3, float afC, float afD, bool abLarge);
    char data[0x60];
};

struct Setting_140782fb0
{
    float GetFloat() const { return fValue; }
    float fValue;
};
extern Setting_140782fb0 DAT_1438a6ab8;
extern Setting_140782fb0 DAT_1438a6ad0;

class BSPathingObject
{
public:
    virtual ~BSPathingObject();
    volatile long iRefCount;   // +0x08
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr) { if (rhs.pPtr) _InterlockedIncrement(&rhs.pPtr->iRefCount); }
    void CopyFrom(const BSTSmartPointer& rhs) { pPtr = rhs.pPtr; if (rhs.pPtr) _InterlockedIncrement(&rhs.pPtr->iRefCount); }
    T* pPtr;
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    bool GetLargeCreature() const;
    bool GetFlag0() const { return bFlag0; }
    bool GetFlag1() const { return bFlag1; }
    bool GetFlag2() const { return bFlag2; }
    bool GetFlag3() const { return bFlag3; }
    char pad08[0xc8];
    BSTSmartPointer<BSPathingObject> spObject;   // +0xd0
    unsigned int uiPad0 : 2;                     // +0xd8
    unsigned int eMode : 2;
    unsigned int uiRest : 28;
    bool bFlag0 : 1;                             // +0xdc
    bool bFlag1 : 1;
    bool bFlag2 : 1;
    bool bFlag3 : 1;
};

struct NavmeshSearchClosePointFilters
{
    NavmeshSearchClosePointFilters(const BSPathingRequest& arRequest, const BSScrapArray<const BSNavmeshInfo*>& arNavmeshes);
    const BSScrapArray<const BSNavmeshInfo*>* pNavmeshes;    // +0x00
    BSNavmeshArrayLock kLock;                                // +0x08
    NavmeshSearchTriangleFlagFilter kTriangleFilter;         // +0x118
    struct { BSPathingObject* pPtr; } spObjectRaw;            // +0x178
    bool bModeFlag;                                          // +0x180
    bool bField181;                                          // +0x181
};

NavmeshSearchClosePointFilters::NavmeshSearchClosePointFilters(const BSPathingRequest& arRequest, const BSScrapArray<const BSNavmeshInfo*>& arNavmeshes)
    : pNavmeshes(&arNavmeshes),
      kLock(arNavmeshes),
      kTriangleFilter(1.0f, 1.0f, arRequest.GetFlag0(), arRequest.GetFlag1(), arRequest.GetFlag3(), arRequest.GetFlag2(), DAT_1438a6ab8.GetFloat(), DAT_1438a6ad0.GetFloat(), arRequest.GetLargeCreature())
{
    bool bMode = arRequest.eMode != 2;
    ((BSTSmartPointer<BSPathingObject>*)&spObjectRaw)->CopyFrom(arRequest.spObject);
    bModeFlag = bMode;
    bField181 = false;
}
}   // namespace f4m_140782fb0

// @f4 0x1407830e0
// NavmeshSearchHighLevelSolutionFilter::NavmeshSearchHighLevelSolutionFilter   bsnavmeshsearchfilters.h:83
namespace f4m_1407830f0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
};

void BSNavmeshArrayLock_ctor(void*);

Object* NavmeshSearchHighLevelSolutionFilter_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u0 = auiArg1;
	BSNavmeshArrayLock_ctor(&apThis->k8);
	return apThis;
}
}   // namespace f4m_1407830f0

// @f4 0x1407836a0
// NavmeshSearchClosePointFilters::~NavmeshSearchClosePointFilters
namespace f4m_1407836b0 {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArray_dtor_3(void* self);

struct Cls_1407836b0 {
    uint8_t unk00[8];
    uint8_t unk08[0x110];
    uint32_t flags118;
    uint32_t unk11c;
    void* data120;
    uint8_t unk128[0x38];
    uint32_t unk160;
    uint8_t unk164[0x14];
    void* unk178;
};

struct RefCounted_1407836b0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void NavmeshSearchClosePointFilters_dtor(Cls_1407836b0* self)
{
    void* rc = self->unk178;
    if (rc != nullptr) {
        RefCounted_1407836b0* obj = static_cast<RefCounted_1407836b0*>(rc);
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(obj, 1);
        }
    }
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x118;
    void* rax;
    if ((*reinterpret_cast<uint32_t*>(rbx) & 0x80000000U) != 0) {
        rax = rbx + 8;
    } else {
        rax = *reinterpret_cast<void**>(rbx + 8);
    }
    if (rax != nullptr) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(rbx);
        *reinterpret_cast<uint32_t*>(rbx + 0x48) = 0;
    }
    BSTArrayBase_dtor(rbx + 0x48);
    BSTArray_dtor_3(reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace f4m_1407836b0

// @f4 0x140783740
// NavmeshSearchTriangleFlagFilter::~NavmeshSearchTriangleFlagFilter
namespace f4m_140783750 {
// NavmeshSearchTriangleFlagFilter_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140783750 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140783750 {
    void NavmeshSearchTriangleFlagFilter_dtor();

    SmallArrayAllocator_140783750 allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray_140783750::NavmeshSearchTriangleFlagFilter_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140783750

// @f4 0x140783a70
// NavMeshSearchClosePoint::`scalar deleting destructor'
namespace f4m_140783a80 {
extern "C" void* DAT_142d00178;
extern "C" void AStarSearch_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct NavMeshSearchClosePoint_140783a80 {
    void* vtable;
    uint8_t unk08[0x160];
    void* unk168;
};

extern "C" NavMeshSearchClosePoint_140783a80* NavMeshSearchClosePoint_scalar_deleting_destructor(NavMeshSearchClosePoint_140783a80* self, uint32_t flags)
{
    self->vtable = &DAT_142d00178;
    uint32_t f = flags;
    void* ref = self->unk168;
    if (ref != nullptr) {
        long* count = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8);
        if (_InterlockedDecrement(count) == 0) {
            void** vt = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(ref, 1);
        }
    }
    AStarSearch_dtor(self);
    if (f & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140783a80

// @f4 0x140783cd0
// BSNavmeshFlagFilters::AddFlag   bsnavmeshflagfilters.h:57
namespace f4m_140783ce0 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    __forceinline void* Data() {
        return (capacityAndFlags & 0x80000000) ? static_cast<void*>(&storage) : storage.heap;
    }
    __forceinline uint32_t Capacity() const {
        return capacityAndFlags & 0x7fffffff;
    }

    uint32_t capacityAndFlags;
    uint32_t pad04;
    union {
        void* heap;
        uint8_t local[N];
    } storage;
};

struct Sample {
    uint32_t id;
    float a;
    float b;
    float c;
};

struct SampleArray : BSTSmallArrayHeapAllocator<0x40>, BSTArrayBase {
    void BSNavmeshFlagFilters_AddFlag(uint32_t id, float a, float b, float c);
};

// Appends a sample.
void SampleArray::BSNavmeshFlagFilters_AddFlag(uint32_t id, float a, float b, float c) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(this);
    uint32_t index = AddUninitialized(functor, Capacity(), sizeof(Sample));
    Sample& sample = static_cast<Sample*>(Data())[index];
    sample.id = id;
    sample.a = a;
    sample.b = b;
    sample.c = c;
}
}   // namespace f4m_140783ce0

// @f4 0x140783d70
// BSNavmeshFlagFilters::AddFlag   bsnavmeshflagfilters.h:101
namespace f4m_140783d80 {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct Element_140783d80
{
    uint32_t id;                // 0x00
    float x;                    // 0x04
    float y;                    // 0x08
    float z;                    // 0x0c
};

struct Owner_140783d80 : public BSTSmallArrayHeapAllocator<0x40>
{
    BSTArrayBase base;          // 0x48
    char pad4c[4];
    uint32_t maskA;             // 0x50
    uint32_t maskB;             // 0x54

    void BSNavmeshFlagFilters_AddFlag_2(uint32_t id, bool setA, bool setB, float x, float y, float z);
};

void Owner_140783d80::BSNavmeshFlagFilters_AddFlag_2(uint32_t id, bool setA, bool setB, float x, float y, float z)
{
    if (setA)
        maskA |= id;
    if (setB)
        maskB |= id;
    if (!setA && !setB)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(this);
        uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(Element_140783d80));
        Element_140783d80* element = &((Element_140783d80*)GetData())[index];
        element->id = id;
        element->x = x;
        element->y = y;
        element->z = z;
    }
}
}   // namespace f4m_140783d80

// @f4 0x140783e90
// AStarSearch<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle,3>::AddNode   astarsearch.h:338
namespace f4m_140783ea0 {

class BSNavmesh;
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other)
        : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& other) : BSFastNavmeshTriHandle(other), Location(other.Location) {}
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

template<class T, class E>
class AStarNode {
public:
    float fCost, fHeuristic;
    T NodeData;
    E ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;

    AStarNode(const T& data) : fCost(0), fHeuristic(0), NodeData(data),
        iKey(0), pParentAStarNode(nullptr), ppPrevNode(nullptr), pNextNode(nullptr) {}
};

struct BSTObjectArenaHeapAlloc {};
template<class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;
    void* Reserve();
public:
    template<class U> T* Allocate(const U& data) {
        return new (Reserve()) T(data);
    }
};

template<class T, class E, int N>
class AStarNodeHeap {
public:
    BSTObjectArena<AStarNode<T,E>,BSTObjectArenaHeapAlloc,N> Arena;
    AStarNode<T,E>* AllocateNode(const T& data) { return Arena.Allocate(data); }
};

template<class K, class V, class Entry, class Alloc, int PageSize, int Mode>
class BSTBTreePolicy : public Alloc {
public:
    struct Node {
        Entry Entries[84];
        Node* pNodes[85];
        unsigned uiUsedEntries;
        Node* QLeftEntryNode(unsigned index) const { return pNodes[index]; }
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
    struct ExtractValueFunctor {
        V& rValueStore;
        explicit ExtractValueFunctor(V& store) : rValueStore(store) {}
        void operator()(const V& value) { rValueStore = value; }
    };

    template<class F>
    static bool Search(const Node* root, const K& aiKey, F& functor) {
        do {
            const unsigned count = root->uiUsedEntries;
            unsigned first = 0;
            unsigned last = count;
            while (first < last) {
                unsigned middle = (last + first) >> 1;
                if (aiKey <= root->Entries[middle].QKey())
                    last = middle;
                else
                    first = middle + 1;
            }
            if (last < count && root->Entries[last].QKey() == aiKey) {
                functor(root->Entries[last].QValue());
                return true;
            }
            root = root->QLeftEntryNode(last);
        } while (root);
        return false;
    }
    template<class F>
    bool SearchAtRoot(const K& key, F& functor) const {
        return pRoot && Search(pRoot, key, functor);
    }
    bool GetAtImpl(const K& key, V& value) const {
        ExtractValueFunctor extract(value);
        return SearchAtRoot(key, extract);
    }
    bool SetAtImpl(const K& key, const V& value);
};

template<class K, class V, class P> class BSTHashMapTraits {
public:
    typedef K Key;
    typedef V Value;
    typedef P Policy;
};
template<class Traits> class BSTHashMapBase : public Traits, public Traits::Policy {
public:
    bool GetAt(const typename Traits::Key& key, typename Traits::Value& value) const {
        return this->GetAtImpl(key, value);
    }
    bool SetAt(const typename Traits::Key& key, const typename Traits::Value& value) {
        return this->SetAtImpl(key, value);
    }
};
template<class K, class V, class Entry, class Alloc, int PageSize, int Mode>
class BSTBTree : public BSTHashMapBase<BSTHashMapTraits<K,V,BSTBTreePolicy<K,V,Entry,Alloc,PageSize,Mode> > > {};

template<class T, class E> class AStarQueue {
public:
    void RemoveNode(AStarNode<T,E>* apNode) {
        if (apNode->ppPrevNode)
            *apNode->ppPrevNode = apNode->pNextNode;
        if (apNode->pNextNode)
            apNode->pNextNode->ppPrevNode = apNode->ppPrevNode;
        apNode->ppPrevNode = nullptr;
        apNode->pNextNode = nullptr;
    }
    void AddNode(AStarNode<T,E>* node);
};

enum CREATE_ASTARNODE_RESULT {
    ASTAR_CREATED_NEW_NODE, ASTAR_MUST_SET_LINKDATA, ASTAR_OLD_COST_IS_BETTER
};

template<class T, class E> struct CopyConstructNodeHelper {
    AStarNodeHeap<T,E,512>& rHeap;
    const T& rNodeData;
    CopyConstructNodeHelper(AStarNodeHeap<T,E,512>& heap, const T& data) : rHeap(heap), rNodeData(data) {}
    AStarNode<T,E>* Create() const { return rHeap.AllocateNode(rNodeData); }
};

class BSIntrusiveRefCounted {
    unsigned uiRefCount;
};
class AStarSearchBase : public BSIntrusiveRefCounted {};
template<class FirstType, class SecondType> struct BSTTuple {
    FirstType First;
    SecondType Second;
};

template<class T, class E, int N> class AStarSearch : public AStarSearchBase {
public:
    typedef AStarNode<T,E> SearchNode;
    struct MapEntry : BSTTuple<unsigned __int64, SearchNode*> {
        unsigned __int64 QKey() const { return First; }
        SearchNode* QValue() const { return Second; }
    };
    typedef BSTBTree<unsigned __int64, SearchNode*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> NodeMap;
    virtual ~AStarSearch();
    AStarNodeHeap<T,E,512> NodeHeap;
    NodeMap AStarNodeMap;
    AStarQueue<T,E> SearchQueue;
    template<class Helper>
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost,
        const Helper& arHelper, SearchNode*& pastarNode) {
        if (AStarNodeMap.GetAt(aiKey, pastarNode)) {
            if (afCost >= pastarNode->fCost)
                return ASTAR_OLD_COST_IS_BETTER;
            SearchQueue.RemoveNode(pastarNode);
            pastarNode->fCost = afCost;
            return ASTAR_MUST_SET_LINKDATA;
        }
        pastarNode = arHelper.Create();
        pastarNode->iKey = aiKey;
        pastarNode->fCost = afCost;
        AStarNodeMap.SetAt(aiKey, pastarNode);
        return ASTAR_CREATED_NEW_NODE;
    }
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost,
        const T& arNodeData, SearchNode*& arpRetNode) {
        CopyConstructNodeHelper<T,E> helper(NodeHeap, arNodeData);
        return GetOrCreateAStarNode(aiKey, afCost, helper, arpRetNode);
    }
    SearchNode* AddNode(unsigned __int64 aiKey, const T& aNodeData, float afCost, float afHeuristic);
};

// src: PC_PDB_2019 0x140783ea0
template<> AStarNode<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle>*
AStarSearch<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle,3>::AddNode(
    unsigned __int64 aiKey, const BSFastNavmeshTriLocation& aNodeData, float afCost, float afHeuristic)
{
    SearchNode* pastarNode = nullptr;
    switch (GetOrCreateAStarNode(aiKey, afCost, aNodeData, pastarNode)) {
    case ASTAR_CREATED_NEW_NODE:
        pastarNode->fHeuristic = afHeuristic;
        SearchQueue.AddNode(pastarNode);
        break;
    case ASTAR_MUST_SET_LINKDATA:
        break;
    default:
        pastarNode = nullptr;
        break;
    }
    return pastarNode;
}
}   // namespace f4m_140783ea0

// @f4 0x140784380
// AStarSearch<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle,3>::BuildPathStart   astarsearch.h:502
namespace f4m_140784390 {
// addr: 0x1407881e0
// src: public PC_PDB_2019 0x1407881e0
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::BuildPathStart

struct AStarNode_1407881e0 {
    char pad00[0x50];
    void* prev;
    AStarNode_1407881e0* next;
};

struct AStarSearch_1407881e0 {
    char pad00[0x70];
    AStarNode_1407881e0* buckets[20];
    AStarNode_1407881e0* current;
    AStarNode_1407881e0* start;
};

void AStarSearch_BuildPathStart(AStarSearch_1407881e0* self) {
    if (self->start) return;
    AStarNode_1407881e0* e = 0;
    AStarNode_1407881e0** p = self->buckets;
    for (unsigned int i = 0; i < 20; ++i, ++p) {
        if (*p) {
            e = *p;
            if ((*p)->next) {
                (*p)->next->prev = p;
                *p = (*p)->next;
            } else {
                *p = 0;
            }
            e->prev = 0;
            e->next = 0;
            break;
        }
    }
    self->start = e;
    self->current = e;
}
}   // namespace f4m_140784390

// @f4 0x1407845c0
// NavmeshSearchClosePointFilters::CanCrossEdge   navmeshsearchclosepoint.cpp:63
namespace f4m_1407845d0 {
class BSNavmesh;
class BSNavmeshInfo;

// src: PC_PDB_2019 (BSFastNavmeshEdgeHandle, 24 bytes: the navmesh first)
struct BSFastNavmeshEdgeHandle
{
    BSNavmesh* pNavmesh;
    char cEdgeData[0x10];
};

// src: PC_PDB_2019 (BSFastNavmeshTriHandle, 16 bytes: the navmesh first)
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;
    char cTriData[0x08];
};

// src: reasoned (a navmesh triangle: its traversal flag index at 0x14)
struct BSNavmeshTriangle
{
    char cTriangleData[0x14];
    uint8_t ucTraversalFlags;   // 0x14
};

// src: PC_PDB_2019 (NavmeshSearchTraversalData, 88 bytes)
struct NavmeshSearchTraversalData
{
    NiPoint3 FromNodeCenter;                   // 0x00
    NiPoint3 ToNodeCenter;                     // 0x0c
    BSFastNavmeshEdgeHandle hFromTriAndEdge;   // 0x18
    BSFastNavmeshTriHandle hToTri;             // 0x30
    BSNavmeshTriangle* pFromTriangle;          // 0x40
    BSNavmeshTriangle* pToTriangle;            // 0x48
    float fCostUpToFromNode;                   // 0x50
};

BSNavmeshInfo* BSNavmesh_QNavmeshInfo(BSNavmesh* apNavmesh);   // the navmesh's info

enum EDGE_EXTRA_INFO_TYPE
{
    EDGE_EXTRA_INFO_TYPE_NONE = -1,
    EDGE_EXTRA_INFO_TYPE_PORTAL = 0,
    EDGE_EXTRA_INFO_TYPE_LEDGE_UP = 1,
    EDGE_EXTRA_INFO_TYPE_LEDGE_DOWN = 2,
};

class BSNavmesh
{
public:
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(const BSFastNavmeshEdgeHandle& arEdge);
};

class BSNavmeshFlagFilters
{
public:
    bool CanTraverse(unsigned int auiFromFlags, unsigned int auiToFlags, float& arfInOutCost) const;
};

// The navmesh infos of a high-level path.
class BSNavmeshInfoList
{
public:
    void* pVTable;
    BSNavmeshInfo** pInfos;     // 0x08
    uint64_t uiCapacity;        // 0x10
    uint32_t uiSize;            // 0x18

    bool Contains(const BSNavmeshInfo* apInfo) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        const uint32_t uiCount = uiSize;
        for (uint32_t i = 0; i < uiCount && uiIndex == (uint32_t)-1; ++i)
        {
            if (pInfos[i] == apInfo)
                uiIndex = i;
        }
        return uiIndex != (uint32_t)-1;
    }
};

// src: PC_PDB_2019 (NavmeshSearchHighLevelSolutionFilter, 280 bytes)
class NavmeshSearchHighLevelSolutionFilter
{
public:
    // Leaving a navmesh is allowed only into one on the high-level path.
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost)
    {
        bool bAllowed = true;
        if (arTraversalData.hFromTriAndEdge.pNavmesh != arTraversalData.hToTri.pNavmesh)
            bAllowed = pSolution->Contains(BSNavmesh_QNavmeshInfo(arTraversalData.hToTri.pNavmesh));
        return bAllowed;
    }

    const BSNavmeshInfoList* pSolution;   // 0x00
    char cFilterData[0x110];
};

// src: PC_PDB_2019 (NavmeshSearchTriangleFlagFilter)
class NavmeshSearchTriangleFlagFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) const
    {
        return FlagFilters.CanTraverse(arTraversalData.pFromTriangle->ucTraversalFlags, arTraversalData.pToTriangle->ucTraversalFlags, arfInOutCost);
    }

    BSNavmeshFlagFilters FlagFilters;
    char cFilterData[0x58 - sizeof(BSNavmeshFlagFilters)];
};

// src: PC_PDB_2019 (NavmeshSearchLedgeFilter)
class NavmeshSearchLedgeFilter
{
public:
    // Ledges can only be dropped down, never climbed.
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) const
    {
        switch (BSNavmesh::GetEdgeType(arTraversalData.hFromTriAndEdge))
        {
        case EDGE_EXTRA_INFO_TYPE_NONE:
        case EDGE_EXTRA_INFO_TYPE_PORTAL:
        case EDGE_EXTRA_INFO_TYPE_LEDGE_DOWN:
            return true;
        default:
            return false;
        }
    }

    char cFilterData[0x08];
};

class NavmeshSearchDoorFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) const;
};

// src: PC_PDB_2019 (NavmeshSearchClosePointFilters, 392 bytes)
class NavmeshSearchClosePointFilters
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost);

    NavmeshSearchHighLevelSolutionFilter HighLevelSolutionFilter;   // 0x000
    NavmeshSearchTriangleFlagFilter TriangleFlagsFilter;            // 0x118
    NavmeshSearchLedgeFilter LedgeFilter;                           // 0x170
    NavmeshSearchDoorFilter DoorFilter;                             // 0x178
};

// src: PC_PDB_2019 0x1407845d0
bool NavmeshSearchClosePointFilters::CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost)
{
    return HighLevelSolutionFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && TriangleFlagsFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && LedgeFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && DoorFilter.CanCrossEdge(arTraversalData, arfInOutCost);
}
}   // namespace f4m_1407845d0

// @f4 0x1407846a0
// NavmeshSearchDoorFilter::CanCrossEdge   bsnavmeshsearchfilters.h:189
namespace f4m_1407846b0 {
bool BSPathingLockDataUtils_CanActorOpenClosedDoorsOnNavmeshTriangle(void* owner, uint16_t id, void* self, void* arg);

struct FlagsHolder {
    char unk00[0x14];
    uint8_t flags14;
};

struct RecordData {
    char unk00[0x30];
    void* owner;
};

struct Record {
    char unk00[0x38];
    uint16_t id;
    char unk3A[0xE];
    FlagsHolder* holder;
};

struct Context {
    char unk00[0x8];
    uint8_t active;
    uint8_t unk09;
};

bool NavmeshSearchDoorFilter_CanCrossEdge(Context* context, Record* record, void* arg)
{
    if (record->holder->flags14 & 8) {
        if (context->active) {
            if (BSPathingLockDataUtils_CanActorOpenClosedDoorsOnNavmeshTriangle(((RecordData*)record)->owner, record->id, context, arg)) {
                return true;
            }
        }
        if (!context->unk09) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1407846b0

// @f4 0x1407846f0
// NavmeshSearchHighLevelSolutionFilter::CanCrossEdge   bsnavmeshsearchfilters.h:91
namespace f4m_140784700 {
class BSNavmesh;
class BSNavmeshInfo;
class ScrapHeap;
struct BSFastNavmeshTriHandle {
    BSNavmesh* mesh;
    unsigned short triangle;
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};
struct NavmeshSearchTraversalData {
    NiPoint3 fromPoint, toPoint;
    BSFastNavmeshEdgeHandle fromEdge;
    BSFastNavmeshTriHandle toTriangle;
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(data)[index]; }
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

template <class T, class Key> struct ArrayEqualFunctor {
    bool operator()(const T& item, const Key& key) const { return item == key; }
};
template <class T, class Predicate, class Allocator, class Key>
unsigned Find(const BSTArray<T, Allocator>& array, const Key& key, unsigned start, const Predicate& equals) {
    unsigned found = UINT32_MAX;
    for (unsigned index = start; index < array.size && found == UINT32_MAX; ++index) {
        if (equals(array[index], key))
            found = index;
    }
    return found;
}
class NavmeshSearchHighLevelSolutionFilter {
    const BSScrapArray<const BSNavmeshInfo*>& path;
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& traversal, float& cost);
};
extern "C" const BSNavmeshInfo* BSNavmesh_QNavmeshInfo(const BSNavmesh* mesh);

// src: PC_PDB_2019 0x140784700
bool NavmeshSearchHighLevelSolutionFilter::CanCrossEdge(const NavmeshSearchTraversalData& traversal, float&) {
    bool canCross = true;
    if (traversal.fromEdge.mesh != traversal.toTriangle.mesh) {
        const BSNavmeshInfo* destination = BSNavmesh_QNavmeshInfo(traversal.toTriangle.mesh);
        canCross = Find(path, destination, 0,
            ArrayEqualFunctor<const BSNavmeshInfo*, const BSNavmeshInfo*>()) != UINT32_MAX;
    }
    return canCross;
}
}   // namespace f4m_140784700

// @f4 0x140784750
// NavmeshSearchLedgeFilter::CanCrossEdge   bsnavmeshsearchfilters.h:122
namespace f4m_140784760 {
// Asks which state one of an object's entries is in, and answers whether it is in one of the three
// states this caller takes to mean the same thing: the entry does not apply here at all, or it is
// in the lowest state, or in the third.  Any other state is refused.  Everything the answer turns on
// comes out of the entry the object carries 0x18 into itself, and the entry is only addressed here -
// what decides the answer is the value the lookup answers with, not anything read back from a cell.
// src: no name is recoverable for this function.  The only structure in the executable that names
// this range is its own unwind entry, a run of packed four-byte relative addresses bracketing just
// these 40 bytes, so it belongs to no table of routines and is no class's member in a table; nothing
// calls it directly either, it reads no string, and it holds no table of its own.  The two types it
// names for are therefore described only as far as this function can see them.

// The entry whose state is asked for, and the object that carries it 0x18 into itself.  Neither is
// looked inside here.
struct EntryLookup;
struct EntryHolder;

// Answers with the state the entry is in, or with the negative value that stands for "this entry
// does not apply to what is being asked about".
int BSNavmesh_GetEdgeType(EntryLookup* entry);

bool NavmeshSearchLedgeFilter_CanCrossEdge(void* notConsulted, EntryHolder* holder)
{
    int state = BSNavmesh_GetEdgeType((EntryLookup*)((char*)holder + 0x18));

    return state == -1 || state == 0 || state == 2;
}
}   // namespace f4m_140784760

// @f4 0x1407847a0
// BSNavmeshFlagFilters::CanTraverse   bsnavmeshflagfilters.h:139
namespace f4m_1407847b0 {
template<class T, unsigned N> class BSTSmallArrayHeapAllocator
{
public:
    unsigned capacityAndLocalFlag;
    union {
        T local[N];
        T* heap;
    } storage;

    const T* data() const
    {
        return (capacityAndLocalFlag & 0x80000000u) ? storage.local : storage.heap;
    }
};

template<class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T,N>, public BSTArrayBase
{
public:
    const T& operator[](unsigned index) const { return this->data()[index]; }
};

struct BSNavmeshFlagFilters
{
    struct FlagCosts
    {
        unsigned mask;
        float withFlag, withoutFlag, transition;
    };

    BSTSmallArray<FlagCosts,4> FlagCostsA;
    unsigned uiMustHaveFlags;
    unsigned uiCantHaveFlags;
    bool CanTraverse(unsigned auiFromTriFlags, unsigned auiToTriFlags, float& arfInOutCost) const;
};

// src: PC_PDB_2019 0x1407847b0
bool BSNavmeshFlagFilters::CanTraverse(unsigned auiFromTriFlags, unsigned auiToTriFlags, float& arfInOutCost) const
{
    bool allowed = false;
    if (!(auiToTriFlags & uiCantHaveFlags) && (auiToTriFlags & uiMustHaveFlags) == uiMustHaveFlags)
    {
        const unsigned changed = auiFromTriFlags ^ auiToTriFlags;
        for (unsigned i = 0; i < FlagCostsA.size; ++i)
        {
            const FlagCosts& entry = FlagCostsA[i];
            const unsigned mask = entry.mask;
            if (changed & mask)
                arfInOutCost *= entry.transition;
            if (auiToTriFlags & mask)
                arfInOutCost *= entry.withFlag;
            else
                arfInOutCost *= entry.withoutFlag;
        }
        allowed = true;
    }
    return allowed;
}
}   // namespace f4m_1407847b0

// @f4 0x140784e80
// BSNavmesh::GetKey   bsnavmesh.inl:209
namespace f4m_140784e90 {
class DispatchInterface140784e90_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t BSNavmesh_GetKey(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140784e90_f*>(value1)->Invoke();
    const uint16_t value4 = *reinterpret_cast<const uint16_t*>(arg1 + 0x8);
    return ((static_cast<uint32_t>(callResult1) << 16) | static_cast<uint32_t>(value4));
}
}   // namespace f4m_140784e90

// @f4 0x1407854c0
// BSTBTreePolicy<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle> *,AStarSearch<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>:   bstbtree.h:259
namespace f4m_1407854d0 {
struct TreeKey_1407854d0 {
    uint64_t low;
    uint64_t high;
};

struct TreeNode_1407854d0 {
    TreeKey_1407854d0 keys[84];
    TreeNode_1407854d0* children[85];
    uint32_t keyCount;
};

struct TreeSplit_1407854d0 {
    TreeKey_1407854d0 key;
    TreeNode_1407854d0* right;
    TreeSplit_1407854d0() : right(0) {}
};

struct TreePosition_1407854d0 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_1407854d0(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_1407854d0;
void* BSTObjectArenaHeapAlloc_Allocate(Tree_1407854d0* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry(Tree_1407854d0* tree, TreeNode_1407854d0* node, uint32_t& splitNeeded,
                   TreeSplit_1407854d0& split, const TreeKey_1407854d0& key, const uint64_t& value,
                   TreePosition_1407854d0& position, bool replace);

struct Tree_1407854d0 {
    uint32_t count;
    uint32_t capacity;
    TreeNode_1407854d0* root;
    TreeNode_1407854d0* freeList;

    TreeNode_1407854d0* AllocNode() {
        TreeNode_1407854d0* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_1407854d0*)BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
            capacity += 0x54;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtImpl(Tree_1407854d0* tree, const TreeKey_1407854d0& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_1407854d0* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_1407854d0* oldRoot = tree->root;
    TreeSplit_1407854d0 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_1407854d0 position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry(tree, oldRoot, splitNeeded, split, key, value, position, false);
    if (splitNeeded) {
        TreeNode_1407854d0* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_1407854d0

// @f4 0x142a65c00
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a65c10 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a65c10

// @f4 0x142a65c20
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a65c30 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a65c30

// @f4 0x142a65c40
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a65c50 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a65c50
