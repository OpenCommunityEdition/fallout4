#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x142514030
// BSNavmeshInfoMap::BSNavmeshInfoMap   bsnavmeshinfomap.cpp:29
namespace f4m_142514040 {
extern "C" void* DAT_143030da8;
extern "C" void* DAT_145a05f90;

struct BSNavmeshInfoMap_142514040 {
    void* vtable;
};

extern "C" BSNavmeshInfoMap_142514040* BSNavmeshInfoMap_ctor(BSNavmeshInfoMap_142514040* self)
{
    void* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        DAT_145a05f90 = reinterpret_cast<uint8_t*>(p) - 8;
    } else {
        DAT_145a05f90 = nullptr;
    }
    self->vtable = &DAT_143030da8;
    return self;
}
}   // namespace f4m_142514040

// @f4 0x142514080
// BSNavmeshInfoMap::~BSNavmeshInfoMap   bsnavmeshinfomap.cpp:35
namespace f4m_142514090 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_145a05f90;
extern void* DAT_143030da8[];

void BSNavmeshInfoMap_dtor(Object* apThis)
{
	apThis->pVtable = DAT_143030da8;
	DAT_145a05f90 = 0;
}
}   // namespace f4m_142514090

// @f4 0x142514790
// BSNavmeshInfoMap::FindPreferredConnectedNavmeshInfosFromPoint   bsnavmeshinfomap.cpp:215
namespace f4m_1425147a0 {
struct NavMeshInfo;
struct NavMeshInfoMap;
struct NavMeshInfoList;
struct SearchOrigin;

// The virtual function table of the visitor below. The visitor is a class in an unnamed namespace
// (FindPreferredConnectedNavmeshInfosWithinRadiusVisitor), so its table is referred to by address here.
extern const void* const DAT_143030de0[];

// Collects the navmesh infos connected to a starting one that lie within a radius of the origin.
struct FindWithinRadiusVisitor {
    FindWithinRadiusVisitor(NavMeshInfoList* results, const SearchOrigin* origin, float radiusSquared)
        : vtable(DAT_143030de0), results(results), origin(origin), radiusSquared(radiusSquared)
    {
    }

    const void* const* vtable;
    NavMeshInfoList* results;
    const SearchOrigin* origin;
    float radiusSquared;
};

void AddUnique_f(NavMeshInfoList* list, NavMeshInfo** info);
void BSNavmeshInfoMap_TraverseConnectedNavmeshInfos(NavMeshInfoMap* map, NavMeshInfo* start, FindWithinRadiusVisitor* visitor);

// Puts the starting navmesh info into the results and then adds every connected one within the radius.
void BSNavmeshInfoMap_FindPreferredConnectedNavmeshInfosFromPoint(NavMeshInfoMap* map, NavMeshInfo* start, const SearchOrigin* origin, float radius,
                   NavMeshInfoList* results)
{
    // The value is kept aside because the first call is given the parameter itself.
    NavMeshInfo* first = start;
    AddUnique_f(results, &start);
    FindWithinRadiusVisitor visitor(results, origin, radius * radius);
    BSNavmeshInfoMap_TraverseConnectedNavmeshInfos(map, first, &visitor);
}
}   // namespace f4m_1425147a0

// @f4 0x142514820
// AddUnique<BSNavmeshInfo const *,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_142514830 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_f(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace f4m_142514830

// @f4 0x142514960
// BSScrapList<BSNavmeshInfo const *>::~BSScrapList<BSNavmeshInfo const *>
namespace f4m_142514970 {
extern "C" void BSTList_Clear(void* self);
extern "C" void MemoryManager_UpdateInitState(void* lock, void* owner);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* heap, void* ptr);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void BSScrapList_dtor(void* self)
{
    BSTList_Clear(self);
    void* ptr = *reinterpret_cast<void**>(self);
    if (ptr != nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
        ScrapHeap_Deallocate(heap, ptr);
        *reinterpret_cast<void**>(self) = nullptr;
    }
}
}   // namespace f4m_142514970

// @f4 0x1425149c0
// BSTList<BSNavmeshInfo const *,BSTListScrapAllocator>::~BSTList<BSNavmeshInfo const *,BSTListScrapAllocator>   bstlist.inl:138
namespace f4m_1425149d0 {
extern "C" void BSTList_Clear(void* self);
extern "C" void MemoryManager_UpdateInitState(void* lock, void* owner);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* heap, void* ptr);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void BSTList_dtor(void* self)
{
    BSTList_Clear(self);
    void* ptr = *reinterpret_cast<void**>(self);
    if (ptr != nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
        ScrapHeap_Deallocate(heap, ptr);
        *reinterpret_cast<void**>(self) = nullptr;
    }
}
}   // namespace f4m_1425149d0

// @f4 0x142514a60
// BSNavmeshInfoMap::`scalar deleting destructor'
namespace f4m_142514a70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern char DAT_143030da8[];
extern char* DAT_145a05f90;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSNavmeshInfoMap_scalar_deleting_destructor(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<char**>(arg0) = DAT_143030da8;
    DAT_145a05f90 = 0;
    if ((arg1 & 1) != 0) {
        int value1 = DAT_1438cce00;
        if (value1 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(arg0, false);
    }
    return arg0;
}
}   // namespace f4m_142514a70

// @f4 0x142514ac0
// `anonymous namespace'::FindPreferredConnectedNavmeshInfosWithinRadiusVisitor::`scalar deleting destructor'
namespace f4m_142514ad0 {
// The event sink's virtual table.
extern const void* const DAT_143030d88[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* FindPreferredConnectedNavmeshInfosWithinRadiusVisitor_scalar_deleting_destructor(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_143030d88;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, sink, 0);
    }
    return sink;
}
}   // namespace f4m_142514ad0

// @f4 0x142514b10
// BSNavmeshInfoMap::IRecursiveVisitor::`scalar deleting destructor'
namespace f4m_142514b20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143030d88[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSNavmeshInfoMap_IRecursiveVisitor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143030d88;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142514b20

// @f4 0x142514b90
// BSTList<BSNavmeshInfo const *,BSTListScrapAllocator>::AddBack   bstlist.inl:311
namespace f4m_142514ba0 {
// A list node is carved out of one scrap-heap block: the two link fields come
// first, the value the caller hands in goes at +0x10.
struct ListNode
{
    ListNode* next;
    ListNode* prev;
    void*     value;
};

class ScrapHeap;

struct MemoryManager
{
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern unsigned int  DAT_1438cce00;

extern void  MemoryManager_UpdateInitState(MemoryManager* manager, unsigned int* state);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, unsigned __int64 size, unsigned __int64 alignment);
extern bool  BSTList_CreateList(ListNode** slot);

// src: unnamed in the executable's symbol table, it reads no string, and its only
// cross-reference is the game's own function table, so it keeps its address name.
bool BSTList_AddBack(ListNode** slot, void* const* value)
{
    if (*slot == 0 && !BSTList_CreateList(slot))
        return false;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* block = ScrapHeap_Allocate(DAT_1438cc980.GetThreadScrapHeap(), sizeof(ListNode), __alignof(ListNode));
    if (block != 0)
    {
        unsigned char* bytes = static_cast<unsigned char*>(block);
        bytes += 0x10;
        if (bytes != 0)
            *reinterpret_cast<void**>(bytes) = *value;

        ListNode* node = static_cast<ListNode*>(block);
        node->next = *slot;
        node->prev = (*slot)->prev;
        (*slot)->prev->next = node;
        (*slot)->prev = node;

        return true;
    }

    return false;
}
}   // namespace f4m_142514ba0

// @f4 0x142514c40
// BSTListScrapAllocator<BSNavmeshInfo const *>::Allocate   bsscraplist.h:51
namespace f4m_142514c50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTListScrapAllocator_Allocate()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, 24, 8);
}
}   // namespace f4m_142514c50

// @f4 0x142514c90
// BSTList<BSNavmeshInfo const *,BSTListScrapAllocator>::Clear   bstlist.inl:970
namespace f4m_142514ca0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* heap, void* node);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct List_142514ca0 {
    void* head;
};

struct Node_142514ca0 {
    Node_142514ca0* next;
    Node_142514ca0* prev;
};

extern "C" void BSTList_Clear(List_142514ca0* self)
{
    Node_142514ca0* node = static_cast<Node_142514ca0*>(self->head);
    if (node == nullptr) {
        return;
    }
    Node_142514ca0* cur = node->next;
    if (cur != node) {
        do {
            Node_142514ca0* next = cur->next;
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
            ScrapHeap_Deallocate(heap, cur);
            cur = next;
        } while (cur != self->head);
    }
    Node_142514ca0* head = static_cast<Node_142514ca0*>(self->head);
    head->prev = head;
    Node_142514ca0* head2 = static_cast<Node_142514ca0*>(self->head);
    head2->next = head2;
}
}   // namespace f4m_142514ca0

// @f4 0x142514d20
// BSTList<BSNavmeshInfo const *,BSTListScrapAllocator>::CreateList   bstlist.inl:1057
namespace f4m_142514d30 {
extern "C" void MemoryManager_UpdateInitState(void* self, void* name);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, uint32_t size, uint32_t align);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct List_1403d9ca0 {
    void* head;
};

extern "C" bool BSTList_CreateList(List_1403d9ca0* self)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    void* node = ScrapHeap_Allocate(heap, 0x18, 8);
    self->head = node;
    if (node != nullptr) {
        *(void**)node = node;
        void* head = self->head;
        *(void**)((uint8_t*)head + 8) = head;
    }
    return self->head != nullptr;
}
}   // namespace f4m_142514d30

// @f4 0x142514d90
// BSTList<BSNavmeshInfo const *,BSTListScrapAllocator>::CreateNode   bstlist.inl:1095
namespace f4m_142514da0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);
void* ScrapHeap_Allocate(void*, int, int);

void* BSTList_CreateNode(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    void* result = ScrapHeap_Allocate(heap, 0x18, 0x8);
    if (result != 0)
    {
        void* ptr = (char*)result + 0x10;
        if (ptr != 0)
        {
            void* value = *reinterpret_cast<void**>(apArg2);
            *reinterpret_cast<void**>(ptr) = value;
        }
    }
    return result;
}
}   // namespace f4m_142514da0

// @f4 0x142514df0
// BSTListScrapAllocator<BSNavmeshInfo const *>::Deallocate   bsscraplist.h:58
namespace f4m_142514e00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTListScrapAllocator_Deallocate(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_142514e00

// @f4 0x142514e40
// BSTList<BSNavmeshInfo const *,BSTListScrapAllocator>::DestroyList   bstlist.inl:1077
namespace f4m_142514e50 {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* name);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* memoryManager);
extern "C" void ScrapHeap_Deallocate(void* scrapHeap, void* ptr);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

extern "C" void BSTList_DestroyList(void** self)
{
    void* ptr = *self;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* scrapHeap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(scrapHeap, ptr);
    *self = nullptr;
}
}   // namespace f4m_142514e50

// @f4 0x142514f00
// BSTList<BSNavmeshInfo const *,BSTListScrapAllocator>::RemoveFirst   bstlist.inl:921
namespace f4m_142514f10 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* heap, void* ptr);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Node_142514f10 {
    Node_142514f10* next;
    Node_142514f10* prev;
};

struct List_142514f10 {
    Node_142514f10* head;
};

extern "C" void BSTList_RemoveFirst(List_142514f10* self)
{
    Node_142514f10* node = self->head->next;
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = nullptr;
    node->next = nullptr;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, node);
}
}   // namespace f4m_142514f10

// @f4 0x142514f70
// `anonymous namespace'::FindPreferredConnectedNavmeshInfosWithinRadiusVisitor::TraverseDoor   bsnavmeshinfomap.cpp:193
namespace f4m_142514f80 {
// Returns a null value for this interface slot.
int FindPreferredConnectedNavmeshInfosWithinRadiusVisitor_TraverseDoor()
{
    return 0;
}
}   // namespace f4m_142514f80

// @f4 0x142514f80
// `anonymous namespace'::FindPreferredConnectedNavmeshInfosWithinRadiusVisitor::TraversePortal   bsnavmeshinfomap.cpp:173
namespace f4m_142514f90 {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class BSNavmeshInfo {
public:
    uint32_t NavMeshID;
    NiPoint3 ApproxLocation;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t Find(const T& arValue) const {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiFound == 0xFFFFFFFF; ++i) {
            if (static_cast<const T*>(data)[i] == arValue) {
                uiFound = i;
            }
        }
        return uiFound;
    }

    void Add(const T& arValue) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        T* pSlot = static_cast<T*>(data) + uiIndex;
        if (pSlot) {
            new (pSlot) T(arValue);
        }
    }
};

static inline float SqrDistance(const NiPoint3& a, const NiPoint3& b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float fDist2D = dy * dy + dx * dx;
    float dz = a.z - b.z;
    return fDist2D + dz * dz;
}

namespace {

class FindPreferredConnectedNavmeshInfosWithinRadiusVisitor {
public:
    virtual ~FindPreferredConnectedNavmeshInfosWithinRadiusVisitor();
    virtual BSContainer::ForEachResult TraversePortal(const BSNavmeshInfo& arSourceInfo, const BSNavmeshInfo& arDestInfo, bool abIsPreferred);

    BSScrapArray<const BSNavmeshInfo*>* pResults;
    const NiPoint3* pCenter;
    float fRadiusSquared;
};

// src: PC_PDB_2019 0x142514f90
BSContainer::ForEachResult FindPreferredConnectedNavmeshInfosWithinRadiusVisitor::TraversePortal(const BSNavmeshInfo& arSourceInfo, const BSNavmeshInfo& arDestInfo, bool abIsPreferred)
{
    BSContainer::ForEachResult eResult = BSContainer::kStop;
    if (abIsPreferred) {
        if (pResults->Find(&arDestInfo) == 0xFFFFFFFF) {
            if (!(SqrDistance(arDestInfo.ApproxLocation, *pCenter) > fRadiusSquared)) {
                pResults->Add(&arDestInfo);
                eResult = BSContainer::kContinue;
            }
        }
    }
    return eResult;
}

} // namespace
}   // namespace f4m_142514f90
