#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <new>
#include <emmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x14251a580
// BSNavmeshSearch::BSNavmeshSearch   bsnavmeshsearch.cpp:58
namespace f4m_14251a590 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x1a0];
	unsigned __int64 u1a8;
	float f1b0;
};

extern float DAT_1438a6a40;
extern void* DAT_143031150[];
void AStarSearch_ctor();

Object* BSNavmeshSearch_ctor(Object* apThis)
{
	AStarSearch_ctor();
	apThis->pVtable = DAT_143031150;
	apThis->u1a8 = 0;
	float v0 = DAT_1438a6a40;
	apThis->f1b0 = v0;
	return apThis;
}
}   // namespace f4m_14251a590

// @f4 0x14251a5d0
// BSNavmeshSearch::~BSNavmeshSearch   bsnavmeshsearch.cpp:64
namespace f4m_14251a5e0 {
struct DispatchObject14251a5e0 { const void* dispatch; };
extern const char DAT_143031150[];
void AStarSearch_dtor(DispatchObject14251a5e0* self);

void BSNavmeshSearch_dtor(DispatchObject14251a5e0* self)
{
    self->dispatch = DAT_143031150;
    AStarSearch_dtor(self);
}
}   // namespace f4m_14251a5e0

// @f4 0x14251ada0
// BSNavmeshSearch::IsGoalNode   bsnavmeshsearch.cpp:231
namespace f4m_14251adb0 {
class BSNavmeshSearch;

// src: RTTI (slot 2 of BSNavmeshSearch's vtable); the function's name is not known. Accepts an entry whose navmesh
// (+0x8) and 16-bit triangle (+0x10) are the ones the search holds at +0x188 and +0x190.
bool BSNavmeshSearch_IsGoalNode(BSNavmeshSearch* object, const char* entry)
{
    const char* bytes = reinterpret_cast<const char*>(object);
    if (*reinterpret_cast<void* const*>(entry + 8) == *reinterpret_cast<void* const*>(bytes + 0x188) &&
        *reinterpret_cast<const uint16_t*>(entry + 0x10) == *reinterpret_cast<const uint16_t*>(bytes + 0x190)) {
        return true;
    }
    return false;
}
}   // namespace f4m_14251adb0

// @f4 0x14251add0
// BSNavmeshSearch::GetSearchedTriangles   bsnavmeshsearch.cpp:244
namespace f4m_14251ade0 {
class BSNavmesh;
class ScrapHeap;
struct BSFastNavmeshTriHandle {
    BSNavmesh* mesh;
    unsigned short triangle;
};
// BSTArrayBase::SetAllocSize is not yet declared by the shared header.
extern "C" bool BSTArrayBase_SetAllocSize(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, unsigned, unsigned, unsigned);
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetAllocSize(unsigned requested) {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase_SetAllocSize(this, allocator, capacity, requested, sizeof(T));
    }
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

struct SearchedTriangleVisitor {
    BSScrapArray<BSFastNavmeshTriHandle>& triangles;
};
struct NavmeshSearchTreeNode;
extern "C" int BSTBTreePolicy_IterateNode(const NavmeshSearchTreeNode*, SearchedTriangleVisitor&);
struct NavmeshSearchTree {
    unsigned count, nodeCapacity;
    NavmeshSearchTreeNode* root;
    void ForEach(SearchedTriangleVisitor& visitor) const {
        if (root)
            BSTBTreePolicy_IterateNode(root, visitor);
    }
};
class BSNavmeshSearch {
    const NavmeshSearchTree& GetNodeMap() const {
        // The B-tree policy inside the A* search base.
        return *reinterpret_cast<const NavmeshSearchTree*>(reinterpret_cast<const char*>(this) + 0x50);
    }
public:
    bool GetSearchedTriangles(BSScrapArray<BSFastNavmeshTriHandle>& triangles);
};

// src: PC_PDB_2019 0x14251ade0
bool BSNavmeshSearch::GetSearchedTriangles(BSScrapArray<BSFastNavmeshTriHandle>& triangles) {
    const unsigned extra = GetNodeMap().count;
    const unsigned previous = triangles.size;
    if (previous + extra > triangles.capacity) triangles.SetAllocSize(previous + extra);
    SearchedTriangleVisitor visitor = { triangles };
    GetNodeMap().ForEach(visitor);
    return true;
}
}   // namespace f4m_14251ade0

// @f4 0x14251ae70
// <lambda_e835a7fe588b4379897ac3689c5e6257>::operator()   bsnavmeshsearch.cpp:247
namespace f4m_14251ae80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object3* m0;
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
    unsigned short m10;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object4
{
    void* m0;
    unsigned short m8;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c49db8[];
uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

uint32_t lambda_e835a7fe_op_call(Object* apArg1, void* apArg2, Object2* apArg3)
{
    StackObj20 tmp;
    Object3* value = apArg1->m0;
    void* value2 = apArg3->m8;
    unsigned short value3 = apArg3->m10;
    uint32_t value4 = value->m10;
    tmp.m0 = DAT_142c49db8;
    tmp.m8 = value;
    uint32_t result = BSTArrayBase_AddUninitialized((uint8_t*)value + 0x18, &tmp, value4, 0x10);
    if (result != 0xFFFFFFFF)
    {
        uint64_t offset = ((uint64_t)result) << 4;
        void* dst = (uint8_t*)value->m8 + offset;
        if (dst != 0)
        {
            Object4* sub = (Object4*)dst;
            sub->m0 = value2;
            sub->m8 = value3;
        }
    }
    return 1;
}
}   // namespace f4m_14251ae80

// @f4 0x14251aef0
// BSTArray<BSFastNavmeshTriHandle,BSScrapArrayAllocator>::Add<BSFastNavmeshTriLocation>   bstarray.inl:629
namespace f4m_14251af00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object2
{
    void* m0;
    unsigned short m8;
};

struct Object3
{
    void* m0;
    unsigned short m8;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c49db8[];
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

int BSTArray_Add(Object* apArg1, Object2* apArg2)
{
    StackObj20 tmp;
    tmp.m0 = DAT_142c49db8;
    tmp.m8 = apArg1;
    unsigned int result = BSTArrayBase_AddUninitialized(&apArg1->m18, &tmp, apArg1->m10, 0x10);
    if (result != -1)
    {
        void* __restrict value = apArg2->m0;
        unsigned short value2 = apArg2->m8;
        Object3* dst = (Object3*)((uint8_t*)apArg1->m8 + (((uint64_t)result) << 4));
        if (dst != 0)
        {
            dst->m0 = value;
            dst->m8 = value2;
        }
    }
    return result;
}
}   // namespace f4m_14251af00

// @f4 0x14251af60
// AllocateSufficient<BSFastNavmeshTriHandle,BSScrapArrayAllocator>   bstarrayalg.h:162
namespace f4m_14251af70 {
struct Array_14251af70 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Makes room for `extra` more 16-byte items in a scrap-heap array (BSTArrayBase_SetAllocSize) when its capacity is too small.
void AllocateSufficient_f(Array_14251af70* array, uint32_t extra)
{
    uint32_t needed = array->size + extra;
    uint32_t capacity = array->capacity;
    if (needed > capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
        BSTArrayBase_SetAllocSize(array, functor, capacity, needed, 0x10);
    }
}
}   // namespace f4m_14251af70

// @f4 0x14251b000
// BSTBTreePolicy<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle> *,AStarSearch<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>:   bstbtree.h:1018
namespace f4m_14251b010 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class BSNavmesh;
class ScrapHeap;

// A triangle of a navmesh.  src: PC_PDB_2019 (BSFastNavmeshTriHandle layout)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}

    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// A point on a navmesh triangle.  src: PC_PDB_2019 (BSFastNavmeshTriLocation layout)
struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriHandle TriHandle;
    NiPoint3 Location;
};

// A node of an A* search; only the fields used here.  src: PC_PDB_2019 (AStarNode layout)
struct Unknown14251b010SearchNode {
    float fCost;
    float fHeuristic;
    BSFastNavmeshTriLocation NodeData;
};

// A key and its search node.  src: PC_PDB_2019 (AStarSearch<...>::MapEntry, a BSTTuple)
struct Unknown14251b010MapEntry {
    uint64_t first;
    Unknown14251b010SearchNode* second;
};

// The scrap-heap block of a BSTArray.  src: PC_PDB_2019 (BSScrapArrayAllocator layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

class Unknown14251b010Array;

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14251b010Functor {
    const void* const* vtable;
    Unknown14251b010Array* allocator;
};

// A BSTArray<BSFastNavmeshTriHandle, BSScrapArrayAllocator>.
class Unknown14251b010Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const BSFastNavmeshTriHandle& item)
    {
        Unknown14251b010Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiBufferSize, sizeof(BSFastNavmeshTriHandle));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BSFastNavmeshTriHandle*>(pBuffer) + index) BSFastNavmeshTriHandle(item);
        }
    }
};

// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
enum Unknown14251b010Result {
    kUnknown14251b010Stop = 0,
    kUnknown14251b010Continue = 1
};

// The lambda visited on every entry: collects the triangle of each search node.
struct Unknown14251b010Lambda {
    Unknown14251b010Result operator()(const Unknown14251b010MapEntry& entry) const
    {
        BSFastNavmeshTriHandle handle = entry.second->NodeData.TriHandle;
        triangles->Add(handle);
        return kUnknown14251b010Continue;
    }

    Unknown14251b010Array* triangles;
};

// A B-tree node of order 2048 bytes: 84 entries, 85 children and the entry count.
// src: PC_PDB_2019 (BSTBTreePolicy<...>::Node)
struct Unknown14251b010Node {
    Unknown14251b010MapEntry entries[84];
    Unknown14251b010Node* children[85];
    uint32_t count;
};

// BSTBTreePolicy<unsigned __int64, AStarNode<...>*, AStarSearch<...>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>.
// src: PC_PDB_2019 0x14251b010
struct Unknown14251b010Policy {
    // Visits the entries of apNode and its children in order; stops when the functor does not continue.
    static Unknown14251b010Result BSTBTreePolicy_IterateNode(const Unknown14251b010Node* apNode, const Unknown14251b010Lambda& arFunctor);
};

Unknown14251b010Result Unknown14251b010Policy::BSTBTreePolicy_IterateNode(const Unknown14251b010Node* apNode, const Unknown14251b010Lambda& arFunctor)
{
    uint32_t count = apNode->count;
    if (count != 0) {
        const Unknown14251b010MapEntry* pEntry = apNode->entries;
        Unknown14251b010Node* const* ppChild = apNode->children;
        do {
            if (*ppChild) {
                Unknown14251b010Result result = BSTBTreePolicy_IterateNode(*ppChild, arFunctor);
                if (result != kUnknown14251b010Continue) {
                    return result;
                }
            }
            Unknown14251b010Result result = arFunctor(*pEntry);
            if (result != kUnknown14251b010Continue) {
                return result;
            }
            ++pEntry;
            ++ppChild;
        } while (--count);
        Unknown14251b010Result result;
        if (*ppChild) {
            result = BSTBTreePolicy_IterateNode(*ppChild, arFunctor);
        } else {
            result = kUnknown14251b010Continue;
        }
        return result;
    }
    return kUnknown14251b010Continue;
}
}   // namespace f4m_14251b010

// @f4 0x14251b120
// BSNavmeshSearch::`scalar deleting destructor'
namespace f4m_14251b130 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void AStarSearch_dtor(void* object);

// src: RTTI (BSNavmeshSearch, vtable slot 0 is its scalar deleting destructor)
class BSNavmeshSearch
{
public:
	virtual ~BSNavmeshSearch() { AStarSearch_dtor(this); }

	void* BSNavmeshSearch_scalar_deleting_destructor(unsigned int flags);
};

void* BSNavmeshSearch::BSNavmeshSearch_scalar_deleting_destructor(unsigned int flags)
{
	this->BSNavmeshSearch::~BSNavmeshSearch();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14251b130

// @f4 0x14251b180
// BSTArray<BSFastNavmeshTriHandle,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14251b190 {
class ScrapArray_14251b190 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;
};

uint32_t BSTArray_AddUninitialized(ScrapArray_14251b190* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->base.AddUninitialized(functor, capacity, 16);
}
}   // namespace f4m_14251b190

// @f4 0x14251b200
// BSTArray<BSFastNavmeshTriHandle,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14251b210 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_14251b210

// @f4 0x142b3b7c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3b7d0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3b7d0

// @f4 0x142b3b7e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3b7f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3b7f0

// @f4 0x142b3b800
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3b810 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3b810

// @f4 0x142b3b890
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3b8a0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3b8a0

// @f4 0x142b3b8b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3b8c0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3b8c0
