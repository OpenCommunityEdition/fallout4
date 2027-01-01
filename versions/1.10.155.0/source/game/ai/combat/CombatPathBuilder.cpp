#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include <atomic>
#include "NiPoint3.h"
#include <type_traits>
#include "Setting.h"
#include "BSPathingLocation.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include <string.h>
#include <float.h>
#include <stddef.h>
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"

// @f4 0x1411e2860
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1411e2870 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1411e2870

// @f4 0x1411e2880
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1411e2890 {
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool lambda_3763db3e_op_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_1411e2890

// @f4 0x1411e28c0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1411e28d0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1411e28d0

// @f4 0x1411e28d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1411e28e0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1411e28e0

// @f4 0x1411e2920
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1411e2930 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1411e2930 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1411e2930 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1411e2930* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1411e2930* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1411e2930** item)
{
    EntryManager1411e2930* manager = DAT_1458cd0a0;
    Entry1411e2930* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1411e2930

// @f4 0x1411e29b0
// <lambda_c31cb6856e9f2fadcae310b827658102>::operator()   combatpathingrequest.h:70
namespace f4m_1411e29c0 {
// Whether a visit should go on to the next item.
enum VisitControl
{
    kVisitStop = 0,
    kVisitContinue = 1
};

// Shape header: the type selects the pair test, the flags say how its result is read.
struct TestShape
{
    uint8_t pad00[2];
    uint8_t type;   // 0x02
    uint8_t flags;  // 0x03: bit 0 inverts the result, bit 7 disables the shape
};

typedef bool (*ShapePairTest)(TestShape* shape, TestShape* other);

// Pair tests indexed by the two shape types.
extern ShapePairTest** CombatMathUtilities_pCheckIntersectionFunctionArray;

// Visitor that stops at the first enabled shape whose pair test with the probe gives its expected result.
struct ShapeProbeVisitor
{
    TestShape* probe;

    VisitControl lambda_c31cb685_op_call(TestShape* shape);
};

// Tests one shape against the probe.
VisitControl ShapeProbeVisitor::lambda_c31cb685_op_call(TestShape* shape)
{
    if (!(shape->flags & 0x80) && CombatMathUtilities_pCheckIntersectionFunctionArray[shape->type][probe->type](shape, probe) == (bool)(shape->flags & 1))
        return kVisitStop;
    return kVisitContinue;
}
}   // namespace f4m_1411e29c0

// @f4 0x1411e2a20
// <lambda_132c96cd47b956d4cf1e72a6d351f4eb>::operator()   combatpathingrequest.h:71
namespace f4m_1411e2a30 {
struct Node_1411e2a30
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1411e2a30* a_node, Node_1411e2a30* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_1411e2a30
{
    Node_1411e2a30* node;
};

uint32_t lambda_132c96cd_op_call(NodeRef_1411e2a30* a_this, Node_1411e2a30* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1411e2a30

// @f4 0x1411e2a90
// <lambda_1d2006d3e4fea93921697ac88e95cb47>::operator()   combatpathingrequest.h:72
namespace f4m_1411e2aa0 {
typedef bool (*FUN_1411e2aa0_Test)(unsigned char* item, unsigned char* other);

extern FUN_1411e2aa0_Test** CombatMathUtilities_pCheckIntersectionFunctionArray;

int lambda_1d2006d3_op_call(unsigned char** owner, unsigned char* item)
{
    if (item[3] & 0x80)
    {
        unsigned char* other = *owner;
        bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[item[2]][other[2]](item, other);
        if (result != (unsigned char)(item[3] & 1))
            return 0;
    }
    return 1;
}
}   // namespace f4m_1411e2aa0

// @f4 0x1411e2af0
// CombatRayCastPath::BuildPath   combatpathbuilder.cpp:53
namespace f4m_1411e2b00 {
struct RefObject {
    virtual void Destroy(int) = 0;
    long refCount; // +0x8
};

static inline void Release(RefObject* p)
{
    if (p != 0)
    {
        long n = _InterlockedDecrement(&p->refCount);
        if (n == 0)
        {
            p->Destroy(1);
        }
    }
}

struct BSPathingLocation { uint8_t data[0x30]; };
struct BSPathingNode { uint8_t data[0x48]; };

struct ScrapArray {
    void* heap;
    void* data;
    uint32_t capacity;
    uint8_t pad14[0x4];
    uint32_t size;
};

struct HeapArray {
    void* data;
    uint32_t capacity;
    uint8_t padc[0x4];
    uint32_t size;
};

struct CombatRayCastPath {
    void* spRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation EndLocation;
    int eResult;
    HeapArray PathNodeArray;
};

struct BSRayCastPathRequest {
    int eType;
    void* spRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation EndLocation;
    HeapArray PathNodeArray;
};

extern "C" int DAT_1458cd0c8;
extern "C" unsigned char DAT_1458cd0a8[];
extern "C" unsigned char QInstance_2_destroy_instance[];

extern "C" {
void BSPathingLocation_op_assign(void*, void*);
bool BSPathManagerUtils_QIsTaskletThread();
void BSPathingLocation_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSPathingLocation_dtor(void*);
void BSScrapArrayAllocator_Deallocate(void*);
void* BSPathManager_ctor(uint64_t);
int BSPathManager_GetRayCastPath(void*, void*, void*, void*, void*);
void BSTArray_CopyTo(void*, void*);
void CombatRayCastPath_BuildPath(void*, void*);
void BSPathingNode_dtor(void*);
}
extern "C" int __cdecl atexit(void (__cdecl*)(void));

bool CombatRayCastPath_BuildPath_2(CombatRayCastPath* this_, const BSPathingLocation& arStart, const BSPathingLocation& arEnd)
{
    BSPathingLocation_op_assign(&this_->StartLocation, (void*)&arStart);
    BSPathingLocation_op_assign(&this_->EndLocation, (void*)&arEnd);

    if (BSPathManagerUtils_QIsTaskletThread())
    {
        ScrapArray nodeArray;
        nodeArray.heap = 0;
        nodeArray.data = 0;
        nodeArray.capacity = 0;
        BSTArrayBase_ctor(&nodeArray.size);
        void* spRequest = this_->spRequest;
        if (spRequest != 0)
        {
            _InterlockedIncrement((long*)((uint8_t*)spRequest + 8));
        }
        if ((DAT_1458cd0c8 & 1) == 0)
        {
            DAT_1458cd0c8 |= 1;
            BSPathManager_ctor((uint64_t)(uintptr_t)&DAT_1458cd0a8);
            atexit((void(__cdecl*)(void))&QInstance_2_destroy_instance);
        }
        this_->eResult = BSPathManager_GetRayCastPath(&DAT_1458cd0a8, &spRequest, &this_->StartLocation, &this_->EndLocation, &nodeArray);
        RefObject* oldRequest = (RefObject*)spRequest;
        if (oldRequest != 0)
        {
            if (_InterlockedDecrement(&oldRequest->refCount) == 0)
            {
                oldRequest->Destroy(1);
            }
        }
        BSTArray_CopyTo(&nodeArray, &this_->PathNodeArray);
        if (nodeArray.data != 0)
        {
            uint32_t count = nodeArray.size;
            if (count != 0)
            {
                uint64_t i = count;
                uint8_t* p = (uint8_t*)nodeArray.data;
                do {
                    BSPathingNode_dtor(p);
                    p += 0x48;
                } while (--i != 0);
            }
            BSScrapArrayAllocator_Deallocate(&nodeArray);
            nodeArray.size = 0;
        }
        BSTArrayBase_dtor(&nodeArray.size);
    }
    else
    {
        BSRayCastPathRequest rayCastRequest;
        rayCastRequest.spRequest = 0;
        BSPathingLocation_ctor(&rayCastRequest.StartLocation);
        BSPathingLocation_ctor(&rayCastRequest.EndLocation);
        BSTArrayHeapAllocator_ctor(&rayCastRequest.PathNodeArray);
        BSTArrayBase_ctor(&rayCastRequest.PathNodeArray.size);
        BSPathingLocation_op_assign(&rayCastRequest.StartLocation, (void*)&arStart);
        BSPathingLocation_op_assign(&rayCastRequest.EndLocation, (void*)&arEnd);
        void* req = this_->spRequest;
        void* old = rayCastRequest.spRequest;
        rayCastRequest.eType = 2;
        if (req != 0)
        {
            _InterlockedIncrement((long*)((uint8_t*)req + 8));
        }
        rayCastRequest.spRequest = req;
        RefObject* oldPtr = (RefObject*)old;
        if (oldPtr != 0)
        {
            if (_InterlockedDecrement(&oldPtr->refCount) == 0)
            {
                oldPtr->Destroy(1);
            }
        }
        CombatRayCastPath_BuildPath(this_, &rayCastRequest);
        if (rayCastRequest.PathNodeArray.data != 0)
        {
            BSTArrayHeapAllocator_Deallocate(&rayCastRequest.PathNodeArray);
            rayCastRequest.PathNodeArray.size = 0;
        }
        BSTArrayBase_dtor(&rayCastRequest.PathNodeArray.size);
        BSTArrayHeapAllocator_dtor(&rayCastRequest.PathNodeArray);
        BSPathingLocation_dtor(&rayCastRequest.EndLocation);
        BSPathingLocation_dtor(&rayCastRequest.StartLocation);
        RefObject* lastPtr = (RefObject*)rayCastRequest.spRequest;
        if (lastPtr != 0)
        {
            if (_InterlockedDecrement(&lastPtr->refCount) == 0)
            {
                lastPtr->Destroy(1);
            }
        }
    }

    return this_->eResult != 0;
}
}   // namespace f4m_1411e2b00

// @f4 0x1411e2d10
// CombatRayCastPath::BuildPath   combatpathbuilder.cpp:84
namespace f4m_1411e2d20 {
// src: PC_PDB_2019 0x1411e2d20
// CombatRayCastPath::BuildPath(BSPathingLocation const& arStart, BSScrapArray<BSNavmeshEdgeLocation> const& arEdgeArray)

extern "C" int atexit(void (*)());
extern "C" unsigned int DAT_1458cd0c8;
extern "C" unsigned char DAT_1458cd0a8[];
extern "C" void QInstance_2_destroy_instance();

class BSPathingLocation;

struct RefCounted {
    void** vtbl;
    volatile long refCount;
};
struct CombatPathingRequest {};
struct BSNavmeshEdgeLocation {};
struct BSPathingNode { char pad[0x48]; };
enum RAYCASTPATH_RESULT { RR_OK = 0 };

extern "C" {
    void BSTArrayBase_ctor(BSTArrayBase*) throw();
    void BSTArrayBase_dtor(BSTArrayBase*) throw();
    void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*) throw();
    void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();
    void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator*) throw();
    void BSScrapArrayAllocator_Deallocate(BSTArrayHeapAllocator*) throw();
    void BSPathingLocation_ctor(BSPathingLocation*) throw();
    void BSPathingLocation_dtor(BSPathingLocation*) throw();
    void BSPathingLocation_op_assign(BSPathingLocation*, BSPathingLocation const*) throw();
    void BSPathingNode_dtor(BSPathingNode*) throw();
    bool BSPathManagerUtils_QIsTaskletThread() throw();
    void BSPathManager_ctor(void*) throw();
    RAYCASTPATH_RESULT BSPathManager_GetRayCastPathToNavMesh(void*, void const*, void const*, BSPathingLocation const*, void*, bool) throw();
    bool BSTArray_CopyTo_2(void const*, void*) throw();
    bool BSTArray_CopyTo(void const*, void*) throw();
    void CombatRayCastPath_BuildPath(void*, void*) throw();
}

class BSPathingLocation {
public:
    BSPathingLocation() throw() { BSPathingLocation_ctor(this); }
    ~BSPathingLocation() throw() { BSPathingLocation_dtor(this); }
    BSPathingLocation& operator=(BSPathingLocation const& o) throw() { BSPathingLocation_op_assign(this, &o); return *this; }
    float x, y, z;
    void const* pNavMesh;
    void const* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

static inline void releaseRef(RefCounted* rc) throw() {
    if (_InterlockedDecrement(&rc->refCount) == 0)
        ((void(*)(RefCounted*, int))rc->vtbl[0])(rc, 1);
}
template <class T>
class SmallSmartPtr {
public:
    SmallSmartPtr() throw() : ptr(0) {}
    SmallSmartPtr(SmallSmartPtr const& o) throw() : ptr(o.ptr) { if (ptr) _InterlockedIncrement(&((RefCounted*)ptr)->refCount); }
    ~SmallSmartPtr() throw() { if (ptr) releaseRef((RefCounted*)ptr); }
    SmallSmartPtr& operator=(SmallSmartPtr const& o) throw() {
        T* old = ptr;
        if (o.ptr) _InterlockedIncrement(&((RefCounted*)o.ptr)->refCount);
        ptr = o.ptr;
        if (old) releaseRef((RefCounted*)old);
        return *this;
    }
    T* ptr;
};

struct ScrapNodeArray {
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t refCount;
    BSTArrayBase base;
};

struct RequestPath {
    uint32_t unk0;
    SmallSmartPtr<CombatPathingRequest> sp;
    BSPathingLocation start;
    BSPathingLocation end;
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    RequestPath() throw() : sp(), start(), end() { BSTArrayHeapAllocator_ctor(&alloc); BSTArrayBase_ctor(&base); }
    ~RequestPath() throw() {
        if (data()) { BSTArrayHeapAllocator_Deallocate(&alloc); base.size = 0; }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&alloc);
    }
    void* data() const { return alloc.data; }
};

class CombatRayCastPath {
public:
    bool BuildPath(BSPathingLocation const& arStart, void const* arEdgeArray);
    void BuildPath(RequestPath&);
    SmallSmartPtr<CombatPathingRequest> spRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation EndLocation;
    RAYCASTPATH_RESULT eResult;
    uint32_t padResult;
    BSTArrayBase PathNodeArray;
};

bool CombatRayCastPath::BuildPath(BSPathingLocation const& arStart, void const* arEdgeArray)
{
    StartLocation = arStart;
    EndLocation.uiFlags |= 2;
    if (BSPathManagerUtils_QIsTaskletThread())
    {
        ScrapNodeArray nodeArray;
        nodeArray.scrapHeap = 0;
        nodeArray.data = 0;
        nodeArray.capacity = 0;
        BSTArrayBase_ctor(&nodeArray.base);
        {
            SmallSmartPtr<CombatPathingRequest> rayCastRequest(spRequest);
            if (!(DAT_1458cd0c8 & 1))
            {
                DAT_1458cd0c8 |= 1;
                BSPathManager_ctor(&DAT_1458cd0a8);
                atexit(&QInstance_2_destroy_instance);
            }
            eResult = BSPathManager_GetRayCastPathToNavMesh(&DAT_1458cd0a8, &rayCastRequest, arEdgeArray, &StartLocation, &nodeArray, true);
        }
        BSTArray_CopyTo(&nodeArray, &PathNodeArray);
        if (nodeArray.data)
        {
            if (nodeArray.base.size)
            {
                size_t n = nodeArray.base.size;
                BSPathingNode* node = (BSPathingNode*)nodeArray.data;
                do { BSPathingNode_dtor(node); node = (BSPathingNode*)((char*)node + 0x48); } while (--n);
            }
            BSScrapArrayAllocator_Deallocate((BSTArrayHeapAllocator*)&nodeArray);
            nodeArray.base.size = 0;
        }
        BSTArrayBase_dtor(&nodeArray.base);
    }
    else
    {
        RequestPath request;
        request.end = arStart;
        {
            CombatPathingRequest* pOld = request.sp.ptr;
            CombatPathingRequest* pNew = spRequest.ptr;
            request.unk0 = 0;
            if (pNew) _InterlockedIncrement(&((RefCounted*)pNew)->refCount);
            request.sp.ptr = pNew;
            if (pOld) releaseRef((RefCounted*)pOld);
        }
        BSTArray_CopyTo_2(arEdgeArray, &request.alloc);
        CombatRayCastPath_BuildPath(this, &request);
    }
    return eResult != 0;
}
}   // namespace f4m_1411e2d20

// @f4 0x1411e3300
// CombatRayCastPath::GetResult   combatpathbuilder.cpp:180
namespace f4m_1411e3310 {
// src: PC_PDB_2019 0x1411e3310
// CombatRayCastPath::GetResult(BSPathingLocation const& arStart, BSPathingLocation const& arEnd)

extern "C" int atexit(void (*)());
extern "C" void QInstance_2_destroy_instance();
extern "C" unsigned int DAT_1458cd0c8;
extern "C" unsigned char DAT_1458cd0a8[];

// The array base's constructor and destructor are not declared by the shared header.
extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayHeapAllocator_dtor(void*);
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
extern "C" bool BSTArray_CopyTo(void const*, void*);
extern "C" void BSPathingNode_dtor(void*);

struct RefCounted { void** vtbl; volatile long refCount; };

class BSPathingRequest;

template <class T, class Policy>
class BSTSmartPointer {
public:
    BSTSmartPointer() throw() : ptr(0) {}
    BSTSmartPointer(BSTSmartPointer const& o) throw() : ptr(o.ptr) { if (ptr) _InterlockedIncrement(&((RefCounted*)ptr)->refCount); }
    template <class U> BSTSmartPointer(BSTSmartPointer<U, Policy> const& o) throw() : ptr((T*)o.ptr) { if (ptr) _InterlockedIncrement(&((RefCounted*)ptr)->refCount); }
    ~BSTSmartPointer() throw() { T* p = ptr; if (p) { if (_InterlockedDecrement(&((RefCounted*)p)->refCount) == 0) ((void(*)(void*, int))((RefCounted*)p)->vtbl[0])(p, 1); } }
    template <class U> BSTSmartPointer& operator=(BSTSmartPointer<U, Policy> const& o) throw() {
        T* n = (T*)o.ptr;
        T* old = ptr;
        if (n) _InterlockedIncrement(&((RefCounted*)n)->refCount);
        ptr = n;
        if (old) { if (_InterlockedDecrement(&((RefCounted*)old)->refCount) == 0) ((void(*)(void*, int))((RefCounted*)old)->vtbl[0])(old, 1); }
        return *this;
    }
    T* ptr;
};
struct BSTSmartPointerIntrusiveRefCount {};

class CombatPathingRequest {};

class BSPathingNode { public: char pad[0x48]; };

class BSPathingLocation {
public:
    BSPathingLocation() throw();
    ~BSPathingLocation() throw();
    BSPathingLocation& operator=(BSPathingLocation const& arOther) throw();
    float x, y, z;
    void const* pNavMesh;
    void const* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() throw() : block(0) {}
    void* block;
};

template <class T>
class BSScrapArray {
public:
    BSScrapArray() throw() : block(0), data(0), size(0) {}
    void* block;
    T* data;
    uint32_t size;
    uint32_t pad;
    BSTArrayBase base;
};

class BSTHeapNodeArray : public BSTArrayHeapAllocator {
public:
    BSTHeapNodeArray() throw() {}
    BSTArrayBase base;
};

enum RAYCASTPATH_RESULT { RAYCASTPATH_NONE = 0, RAYCASTPATH_SUCCESS = 1 };

class BSPathManager {
public:
    RAYCASTPATH_RESULT GetRayCastPath(
        BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arRequest,
        BSPathingLocation const& arStart,
        BSPathingLocation const& arEnd,
        BSScrapArray<BSPathingNode>& arNodeArray) throw();
};

namespace BSPathManagerUtils {
    bool QIsTaskletThread() throw();
}

unsigned char* InitializeFields8And10And19And0(unsigned char* apFields) throw();

struct BSRayCastPathRequest {
    int eType;
    int iPad;
};

class CombatRayCastPath {
public:
    bool GetResult() throw();
protected:
    void BuildPath(BSRayCastPathRequest& arRequest) throw();
public:
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation EndLocation;
    RAYCASTPATH_RESULT eResult;
    BSTHeapNodeArray PathNodeArray;
};


bool CombatRayCastPath::GetResult() throw()
{
    if (eResult == RAYCASTPATH_NONE)
    {
        BSScrapArray<BSPathingNode> nodeArray;
        BSTArrayBase_ctor(&nodeArray.base);

        {
            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequestCopy(spRequest);

            if (!(DAT_1458cd0c8 & 1))
            {
                DAT_1458cd0c8 |= 1;
                InitializeFields8And10And19And0(DAT_1458cd0a8);
                atexit(&QInstance_2_destroy_instance);
            }

            eResult = ((BSPathManager*)DAT_1458cd0a8)->GetRayCastPath(
                spRequestCopy, StartLocation, EndLocation, nodeArray);
        }

        BSTArray_CopyTo(&nodeArray, &PathNodeArray);

        if (nodeArray.data)
        {
            if (nodeArray.base.size)
            {
                BSPathingNode* node = nodeArray.data;
                uint32_t cc = nodeArray.base.size;
                uint64_t count = cc;
                do { BSPathingNode_dtor(node); ++node; } while (--count);
            }
            BSScrapArrayAllocator_Deallocate(&nodeArray);
            nodeArray.base.size = 0;
        }

        BSTArrayBase_dtor(&nodeArray.base);
    }

    return eResult == RAYCASTPATH_SUCCESS;
}
}   // namespace f4m_1411e3310

// @f4 0x1411e3430
// CombatRayCastPath::CopyToPath   combatpathbuilder.cpp:195
namespace f4m_1411e3440 {
class BSPathingNode  // src: RTTI
{
public:
	uint8_t raw[0x48];
};

template <class T, class Allocator>
class BSTArray :  // src: symbol registry
	public Allocator,
	public BSTArrayBase
{
public:
	uint32_t Add(const T& a_item);

	T& operator[](uint32_t a_index) { return static_cast<T*>(this->data)[a_index]; }
};

struct PathLocation
{
	uint8_t  unk00[0x30];
	uint32_t flags;  // 30
	uint8_t  unk34[0x2C];
};

class PathNodeTarget
{
public:
	uint8_t                                         unk00[0x90];
	BSTArray<BSPathingNode, BSTArrayHeapAllocator>  nodes;  // 90
};

class PathNodeSource
{
public:
	void CombatRayCastPath_CopyToPath(PathNodeTarget*& a_target);

	uint8_t                                         unk00[0x32];
	uint8_t                                         startFlags;  // 32
	uint8_t                                         unk33[0x2F];
	uint8_t                                         endFlags;    // 62
	uint8_t                                         unk63[0xD];
	BSTArray<BSPathingNode, BSTArrayHeapAllocator>  nodes;       // 70
};

void PathNodeSource::CombatRayCastPath_CopyToPath(PathNodeTarget*& a_target)
{
	int32_t count = nodes.size;
	if (count) {
		if (!((startFlags & 2) > 0)) {
			if ((endFlags & 2) > 0)
				--count;
			for (int32_t i = 0; i < count; ++i)
				a_target->nodes.Add(nodes[i]);
		} else {
			for (int32_t i = count - 2; i >= 0; --i)
				a_target->nodes.Add(nodes[i]);
		}
	}
}
}   // namespace f4m_1411e3440

// @f4 0x1411e34e0
// CombatRayCastPath::BuildPath   combatpathbuilder.cpp:144
namespace f4m_1411e34f0 {
struct BSPathingNode
{
    ~BSPathingNode();

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
};

struct BSPathingLocation
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
};

struct BSRayCastPathRequest
{
    uint32_t eType;
    void* spInitialPathRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation GoalLocation;
    uint64_t Edges0, Edges8, Edges10;
};

enum RAYCASTPATH_RESULT
{
    RAYCASTPATH_NONE = 0,
    RAYCASTPATH_SUCCESS = 1
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* a_base) throw();
void BSTArrayBase_dtor(BSTArrayBase* a_base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* a_allocator);

struct BSRayCastPath
{
    BSRayCastPath()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    ~BSRayCastPath()
    {
        BSPathingNode* nodes = static_cast<BSPathingNode*>(allocator.data);
        if (nodes)
        {
            uint32_t count = base.size;
            if (count != 0)
            {
                uint64_t remaining = count;
                do
                {
                    nodes->~BSPathingNode();
                    ++nodes;
                    --remaining;
                } while (remaining != 0);
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    void* unk00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSPathingSearchRayCast
{
public:
    BSPathingSearchRayCast(float afRadius) throw();
    virtual ~BSPathingSearchRayCast() throw();
    RAYCASTPATH_RESULT BuildPath(BSRayCastPathRequest& arRequest, BSRayCastPath& arPath) throw();

    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    uint64_t unk88, unk90, unk98, unka0, unka8, unkb0, unkb8, unkc0, unkc8;
};

extern float DAT_142c48d68;
bool BSTArray_CopyTo_3(const BSTArrayHeapAllocator* a_source, void* a_dest) throw();

struct CombatRayCastPath
{
    void* spRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation EndLocation;
    RAYCASTPATH_RESULT eResult;
    BSTArrayHeapAllocator PathNodeAllocator;
    BSTArrayBase PathNodeBase;

    void BuildPath(BSRayCastPathRequest& arRequest);
};

// src: PC_PDB_2019 0x1411e34f0
void CombatRayCastPath::BuildPath(BSRayCastPathRequest& arRequest)
{
    BSRayCastPath kPath;
    BSPathingSearchRayCast kSearch(DAT_142c48d68);
    eResult = RAYCASTPATH_NONE;
    while (eResult == RAYCASTPATH_NONE)
        eResult = kSearch.BuildPath(arRequest, kPath);
    if (eResult == RAYCASTPATH_SUCCESS)
        BSTArray_CopyTo_3(&kPath.allocator, &PathNodeAllocator);
}
}   // namespace f4m_1411e34f0

// @f4 0x1411e35c0
// CombatPathBuilder::CombatPathBuilder   combatpathbuilder.cpp:417
namespace f4m_1411e35d0 {
struct BSTSmartPointerIntrusiveRefCount {};
class CombatPathingRequest;
class BSPathingSolution;
class BSPathingLocation;

struct FindTriangleForLocationFilter {};

extern "C" {
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSPathingLocation_ctor(BSPathingLocation* location);
}

class BSPathingLocation {
public:
    BSPathingLocation() { BSPathingLocation_ctor(this); }
    BSPathingLocation& operator=(BSPathingLocation const& other);
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& filter);
    bool ResolveNavMeshLocation();
    void ClearTriangleData();
    unsigned char data[0x30];
};

class CombatPathingRequest {
public:
    void* refWord;
    volatile long refCount;
    unsigned char align0[4];
    BSPathingLocation start;
    unsigned char gap[0x18];
    BSPathingLocation goal;
    unsigned char gap2[0x54];
    unsigned char waterFlag;
};

class BSPathingSolution { public: volatile long refCount; };

static inline void AddRef(CombatPathingRequest* p) {
    if (p) _InterlockedIncrement(&p->refCount);
}
static inline void AddRef(BSPathingSolution* p) {
    if (p) _InterlockedIncrement(&p->refCount);
}

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* pPtr;
    BSTSmartPointer(BSTSmartPointer const& other) {
        pPtr = other.pPtr;
        if (other.pPtr) AddRef(other.pPtr);
    }
};

struct NavmeshQuery {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual float GetWaterHeight(BSPathingLocation& loc);
};

struct Pathing {
    unsigned char gap[0x38];
    NavmeshQuery query;
};
extern Pathing* DAT_1458cd038;
extern char DAT_142d79de8[];
extern float DAT_142c4b1c4;

struct BadLinkArrayType {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    unsigned char tail[4];
    BadLinkArrayType() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct FindTriangleForLocationWaterFilter : FindTriangleForLocationFilter {
    FindTriangleForLocationWaterFilter(float a, unsigned char b, float c, float d);
    unsigned char data[0x20];
};

class CombatPathBuilder {
public:
    CombatPathBuilder(BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest,
                      BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> const& arspSolution);
    void* vptr;
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;
    BSPathingLocation StartLocation;
    uint32_t eState;
    uint32_t uiStage;
    void* spSearch;
    unsigned char NavmeshLock;
    unsigned char pad[7];
    BadLinkArrayType BadLinkArray;
    uint32_t uiRetryCount;
};

// src: PC_PDB_2019 0x1411e35d0
CombatPathBuilder::CombatPathBuilder(
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest,
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> const& arspSolution)
    : vptr(DAT_142d79de8),
      spRequest(arspRequest),
      spSolution(arspSolution),
      StartLocation(),
      eState(0),
      uiStage(0),
      spSearch(nullptr),
      NavmeshLock(0),
      BadLinkArray(),
      uiRetryCount(0)
{
    spRequest.pPtr->start.ClearTriangleData();
    spRequest.pPtr->goal.ClearTriangleData();
    CombatPathingRequest* pRequest = spRequest.pPtr;
    unsigned char waterFlag = pRequest->waterFlag;
    FindTriangleForLocationWaterFilter filter(DAT_1458cd038->query.GetWaterHeight(pRequest->start), waterFlag, 0.0f, DAT_142c4b1c4);
    BSPathingLocation* start = &pRequest->start;
    start->ResolveNavMeshInfo(filter);
    StartLocation = spRequest.pPtr->start;
    StartLocation.ResolveNavMeshLocation();
}
}   // namespace f4m_1411e35d0

// @f4 0x1411e36e0
// CombatPathBuilder::~CombatPathBuilder   combatpathbuilder.cpp:430
namespace f4m_1411e36f0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct BSPathingSolution {
    volatile long refCount;
};
void BSPathingSolution_dtor(BSPathingSolution*) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

struct BSPathingLocation_FUN_1424891c0 { char data[0x30]; ~BSPathingLocation_FUN_1424891c0() throw(); };

struct ExpiredNavmeshesReadLock { void* p; void Unlock() throw(); ~ExpiredNavmeshesReadLock() throw() { Unlock(); } };

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest() throw();
    volatile long refCount;     // 0x08
};

class CombatNavmeshSearch
{
public:
    virtual ~CombatNavmeshSearch() throw();
    volatile long refCount;     // 0x08
};

class IPathBuilder_FUN_142520440
{
public:
    virtual ~IPathBuilder_FUN_142520440() throw();
};

struct PathArray_1411e36f0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~PathArray_1411e36f0() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct PathSolutionPtr_1411e36f0 {
    BSPathingSolution* ptr;
    ~PathSolutionPtr_1411e36f0() throw()
    {
        BSPathingSolution* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(p, false);
        }
    }
};

template <class T>
struct IntrusivePtr_1411e36f0 {
    T* ptr;
    ~IntrusivePtr_1411e36f0() throw()
    {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            delete p;
    }
};

class CombatPathBuilder : public IPathBuilder_FUN_142520440
{
public:
    virtual ~CombatPathBuilder() throw();

    IntrusivePtr_1411e36f0<CombatPathingRequest> spRequest;    // 0x08
    PathSolutionPtr_1411e36f0 spSolution;                      // 0x10
    BSPathingLocation_FUN_1424891c0 StartLocation;             // 0x18
    char pad48[0x50 - 0x48];
    IntrusivePtr_1411e36f0<CombatNavmeshSearch> spSearch;      // 0x50
    ExpiredNavmeshesReadLock NavmeshLock;                      // 0x58
    PathArray_1411e36f0 BadLinkArray;                          // 0x60
};

// src: PC_PDB_2019 0x1411e36f0
CombatPathBuilder::~CombatPathBuilder() throw()
{
}
}   // namespace f4m_1411e36f0

// @f4 0x1411e37d0
// CombatPathBuilder::BuildPath   combatpathbuilder.cpp:444
namespace f4m_1411e37e0 {
// src: PC_PDB_2019 0x1411e37e0

class CombatPathBuilder;

class CombatPathingRequest
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Abandon(CombatPathBuilder* builder);
};

struct BSPathingLocation
{
    char          abUnknown[0x2A];
    unsigned char ucFlags;
    char          abTail[5];
};

enum STATE
{
    kStateNone = 0,
    kStateRetry = 1,
    kStateSearching = 2,
    kStateFailed = 3,
    kStateDone = 4
};

class IPathBuilder
{
public:
    virtual void Unknown();
};

class CombatPathBuilder : public IPathBuilder
{
public:
    virtual bool BuildPath();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Advance();
    virtual void Finish();

    CombatPathingRequest* spRequest;    // 0x08
    void*                 spSolution;   // 0x10
    BSPathingLocation     StartLocation;// 0x18
    int                   eState;       // 0x48
    unsigned int          uiStage;      // 0x4C
};

bool CombatPathBuilder::BuildPath()
{
    if (spRequest && spSolution && !((StartLocation.ucFlags & 2) > 0u))
    {
        if (eState == kStateFailed)
            eState = kStateRetry;

        while (eState < kStateFailed)
        {
            Advance();
            if (eState == kStateNone || eState == kStateRetry)
            {
                ++uiStage;
                eState = kStateNone;
            }
            else if (eState == kStateSearching)
            {
                eState = kStateNone;
            }
        }

        if (eState == kStateDone)
            Finish();

        if (eState != kStateFailed)
            spRequest->Abandon(this);
    }

    return eState == kStateDone;
}
}   // namespace f4m_1411e37e0

// @f4 0x1411e3e80
// CombatPathBuilder::CheckPathingDistance   combatpathbuilder.cpp:662
namespace f4m_1411e3e90 {
extern "C" float CombatUtilities_CalculatePathingDistanceSquared(void* a, void* b, float c, float d);
extern "C" float DAT_142c52e94;

struct Cls_1411e3e90_08 {
    uint8_t unk00[0xc4];
    float fieldC4;
    uint8_t unkC8[0x80];
    float field148;
};

struct Cls_1411e3e90_10 {
    uint8_t unk00[0xad];
    uint8_t fieldAD;
};

struct Cls_1411e3e90 {
    uint8_t unk00[8];
    Cls_1411e3e90_08* field08;
    Cls_1411e3e90_10* field10;
};

extern "C" bool CombatPathBuilder_CheckPathingDistance(Cls_1411e3e90* self, void* a, void* b, float dist)
{
    Cls_1411e3e90_10* p = self->field10;
    float radius;
    if (p->fieldAD != 0) {
        radius = DAT_142c52e94;
    } else {
        radius = self->field08->field148;
    }
    float scale = self->field08->fieldC4;
    float d = CombatUtilities_CalculatePathingDistanceSquared(a, b, scale, radius);
    float sq = dist * dist;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    return sq > d;
}
}   // namespace f4m_1411e3e90

// @f4 0x1411e3ef0
// CombatPathBuilder::CheckStraightPath   combatpathbuilder.cpp:889
namespace f4m_1411e3f00 {
// src: PC_PDB_2019 0x1411e3f00
// Game/AI/Combat/CombatPathBuilder.cpp: can the actor walk straight from the start to the end location? The end must
// lie in the search area, the segment must not pass through an avoid node the start is outside of, and the navmesh
// must connect the two.

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() { }
    NiPoint3(const NiPoint3& arPt) : x(arPt.x), y(arPt.y), z(arPt.z) { }
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) { }
    NiPoint3 operator-(const NiPoint3& arPt) const { return NiPoint3(x - arPt.x, y - arPt.y, z - arPt.z); }
    float SqrLength() const { return x * x + y * y + z * z; }

    float x;   // 00
    float y;   // 04
    float z;   // 08
};

// ShapeT<Sphere>'s debug-draw default.
extern bool CombatMathUtilities_ShapeT_uiShapeType;

namespace CombatMathUtilities
{
    // src: PC_PDB_2019 (CombatMathUtilities::ShapeT<T>)
    template <class T>
    class ShapeT
    {
    public:
        ShapeT() : usFlags(0), bDebugDraw(CombatMathUtilities_ShapeT_uiShapeType), bDrawn(false) { }

        unsigned short usFlags;   // 00
        bool bDebugDraw;          // 02
        bool bDrawn;              // 03
    };

    // src: PC_PDB_2019 (CombatMathUtilities::LineSegment)
    class LineSegment
    {
    public:
        LineSegment(const NiPoint3& arStart, const NiPoint3& arEnd) :
            Start(arStart), Direction(arEnd - arStart)
        {
            fLengthSquared = Direction.SqrLength();
        }

        NiPoint3 Start;          // 00
        NiPoint3 Direction;      // 0c
        float fLengthSquared;    // 18
    };

    // src: PC_PDB_2019 (CombatMathUtilities::Sphere)
    class Sphere : public ShapeT<Sphere>
    {
    public:
        Sphere(const NiPoint3& arCenter, float afRadius) : Center(arCenter), fRadius(afRadius) { }

        NiPoint3 Center;   // 04
        float fRadius;     // 10
    };

    bool CheckIntersection(const LineSegment& arSegment, const Sphere& arSphere);
}

// An avoid node of a combat pathing request (36 bytes). Only Location and fRadius are read here; the names of the
// other fields are reasoned guesses.
struct CombatPathingAvoidNode
{
    NiPoint3 Location;     // 00
    NiPoint3 Velocity;     // 0c
    float fRadius;         // 18
    float fStartTime;      // 1c
    float fDuration;       // 20
};

class CombatPathingSearchArea
{
public:
    bool CheckLocation(const NiPoint3& arLocation, float afRadius) const;
};

// src: PC_PDB_2019 (CombatPathingRequest, reduced)
class CombatPathingRequest
{
public:
    char pad000[0x98];
    const BSTArray<CombatPathingAvoidNode>* pAvoidNodes;   // 098
    char pad0a0[0xc0 - 0xa0];
    float fActorRadius;                                    // 0c0
    char pad0c4[0x158 - 0xc4];
    CombatPathingSearchArea* pSearchArea;                  // 158
};

// src: PC_PDB_2019 (BSPathingLocation, reduced)
class BSPathingLocation
{
public:
    NiPoint3 Location;   // 00
};

// src: PC_PDB_2019 (CombatPathBuilder, reduced)
class CombatPathBuilder
{
public:
    virtual ~CombatPathBuilder();

    bool CheckStraightPath(BSPathingLocation& arStartLocation, BSPathingLocation& arEndLocation, bool abIgnoreAvoidNodes);
    bool CheckNavmeshPath(BSPathingLocation& arStartLocation, BSPathingLocation& arEndLocation);

    CombatPathingRequest* spRequest;   // 08
};

bool CombatPathBuilder::CheckStraightPath(BSPathingLocation& arStartLocation, BSPathingLocation& arEndLocation, bool abIgnoreAvoidNodes)
{
    CombatPathingSearchArea* pSearchArea = spRequest->pSearchArea;
    if (pSearchArea && !pSearchArea->CheckLocation(arEndLocation.Location, spRequest->fActorRadius))
        return false;

    const BSTArray<CombatPathingAvoidNode>* pAvoidNodes = spRequest->pAvoidNodes;
    if (!abIgnoreAvoidNodes && pAvoidNodes)
    {
        CombatMathUtilities::LineSegment movementSegment(arStartLocation.Location, arEndLocation.Location);
        for (uint32_t i = 0; i < pAvoidNodes->GetSize(); ++i)
        {
            const CombatPathingAvoidNode& node = (*pAvoidNodes)[i];
            CombatMathUtilities::Sphere avoidNodeSphere(node.Location, node.fRadius);
            if (CombatMathUtilities::CheckIntersection(movementSegment, avoidNodeSphere) &&
                (avoidNodeSphere.Center - arStartLocation.Location).SqrLength() > avoidNodeSphere.fRadius * avoidNodeSphere.fRadius)
                return false;
        }
    }

    return CheckNavmeshPath(arStartLocation, arEndLocation);
}
}   // namespace f4m_1411e3f00

// @f4 0x1411e4260
// CombatPathBuilder::ResolvePathingLocation   combatpathbuilder.cpp:964
namespace f4m_1411e4270 {
struct FindTriangleForLocationFilter
{
    char pad[0x20];
};

struct FindTriangleForLocationWaterFilter : FindTriangleForLocationFilter
{
    FindTriangleForLocationWaterFilter(float afA, unsigned char acB, float afC, float afD);
};

struct BSPathingLocation
{
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);
    bool ResolveNavMeshLocation(FindTriangleForLocationFilter& arFilter);
};

class PathingSub
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual float GetValue();   // 0x48
};

struct Pathing
{
    char pad00[0x38];
    PathingSub sub;             // 0x38
};

extern Pathing* DAT_1458cd038;  // Pathing::pinstanceS
extern const float DAT_142c4b1c4;

struct CombatPathingRequest
{
    char pad00[0xdc];
    unsigned char ucFlag;       // 0xdc
};

class CombatPathBuilder
{
public:
    bool ResolvePathingLocation(BSPathingLocation& arLocation, bool abResolveHeight) const;

    void* vptr;
    CombatPathingRequest* spRequest;    // 0x08
};

// src: PC_PDB_2019 0x1411e4270
bool CombatPathBuilder::ResolvePathingLocation(BSPathingLocation& arLocation, bool abResolveHeight) const
{
    Pathing* pPathing = DAT_1458cd038;
    unsigned char flag = spRequest->ucFlag;
    FindTriangleForLocationWaterFilter filter(pPathing->sub.GetValue(), flag, 0.0f, DAT_142c4b1c4);
    if (abResolveHeight)
        return arLocation.ResolveNavMeshLocation(filter);
    return arLocation.ResolveNavMeshInfo(filter);
}
}   // namespace f4m_1411e4270

// @f4 0x1411e4300
// CombatPathBuilder::SetupPath   combatpathbuilder.cpp:508
namespace f4m_1411e4310 {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T, class Allocator> class BSTArray;
class MovementMessage;
class BSPathingCell;
class BSNavmeshInfo;

// Field names and offsets are from the PDB.
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& arLocation);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// 0x48 bytes; only the location at +0 is used here (member name is a guess).
class BSPathingNode {
public:
    void SetActionAtNode(const BSTSmartPointer<MovementMessage>& arspAction);

    BSPathingLocation Location;
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
};

// 0x38 bytes; the location at +0 and the action read by GetActionAtNode at +0x30 (member names are guesses).
class BSVirtualPathingNode {
public:
    bool IsVirtualTeleportDoorNode() const;

    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage> spActionAtNode;
};

// Keeps up to N bytes of elements inside the array; the top bit of the capacity is set while it does.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() {
        return (uiCapacity & 0x80000000u) ? static_cast<void*>(&kData) : kData.pHeapBuffer;
    }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];   // real in-object element buffer of the small array
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U>
    unsigned int Add(U aItem);
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// 0x20 bytes; only the flags byte at +0x1C is read here.
class BSPathingActorAttributes {
public:
    uint64_t uiUnknown00;      // meaning unknown
    uint64_t uiUnknown08;      // meaning unknown
    uint64_t uiUnknown10;      // meaning unknown
    uint32_t uiUnknown18;      // meaning unknown
    uint8_t ucUnknownFlags1C;  // meaning unknown; bit 3 asks for height smoothing
};

// Field offsets are from the PDB; the members before ActorAttributes are not used here.
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();

    uint64_t uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38;   // Start
    uint64_t uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68;   // Start, Goal
    uint64_t uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98;   // Goal
    uint64_t uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8;   // Restrictions, SearchParameters
    BSPathingActorAttributes ActorAttributes;
};

// Field names and offsets are from the PDB.
class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    void SetLoadedVirtualNodeIndices(int aiFirst, int aiLast);
    void SmoothHeights(const BSPathingRequest* apRequest);

    const BSPathingNode* GetFirstNode() const {
        if (CurrentPathingNodes.size == 0)
            return 0;
        return static_cast<const BSPathingNode*>(CurrentPathingNodes.data);
    }
    BSPathingNode* GetLastNode() {
        if (CurrentPathingNodes.size == 0)
            return 0;
        return &static_cast<BSPathingNode*>(CurrentPathingNodes.data)[CurrentPathingNodes.size - 1];
    }
    BSVirtualPathingNode* GetVirtualNode(unsigned int auiIndex) {
        return &static_cast<BSVirtualPathingNode*>(VirtualPathingNodes.GetData())[auiIndex];
    }

    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

class BSPathing {
public:
    bool AdjustPathStartTangent(const BSPathingRequest& arRequest, BSPathingSolution& arPath);
    bool AdjustPathEndTangent(const BSPathingRequest& arRequest, BSPathingSolution& arPath);
    bool ComputePathTangents(BSPathingSolution& arPath, bool abAdjustedStart, bool abAdjustedEnd) const;
};

extern BSPathing* DAT_1458ceb18;   // BSPathing::pInstanceS

class CombatPathBuilder {
public:
    static void SetupPath(const BSPathingRequest& arRequest, BSPathingSolution& arPath);
};

// src: PC_PDB_2019 0x1411e4310
void CombatPathBuilder::SetupPath(const BSPathingRequest& arRequest, BSPathingSolution& arPath)
{
    if (arPath.VirtualPathingNodes.size == 0) {
        arPath.VirtualPathingNodes.Add(arPath.GetFirstNode()->Location);
        arPath.VirtualPathingNodes.Add(arPath.GetLastNode()->Location);
        arPath.SetLoadedVirtualNodeIndices(0, 1);
    }

    BSVirtualPathingNode* pLastVirtualNode = arPath.iLastLoadedVirtualNodeIndex >= 0
        ? arPath.GetVirtualNode(arPath.iLastLoadedVirtualNodeIndex) : 0;
    if (pLastVirtualNode->IsVirtualTeleportDoorNode()) {
        BSVirtualPathingNode* pVirtualNode = arPath.iLastLoadedVirtualNodeIndex >= 0
            ? arPath.GetVirtualNode(arPath.iLastLoadedVirtualNodeIndex) : 0;
        arPath.GetLastNode()->SetActionAtNode(pVirtualNode->spActionAtNode);
    }

    if (arRequest.ActorAttributes.ucUnknownFlags1C & 8)
        arPath.SmoothHeights(&arRequest);

    bool bAdjustedStart = DAT_1458ceb18->AdjustPathStartTangent(arRequest, arPath);
    bool bAdjustedEnd = DAT_1458ceb18->AdjustPathEndTangent(arRequest, arPath);
    DAT_1458ceb18->ComputePathTangents(arPath, bAdjustedStart, bAdjustedEnd);
}
}   // namespace f4m_1411e4310

// @f4 0x1411e4490
// CombatPathBuilder::SetupIncompletePath   combatpathbuilder.cpp:535
namespace f4m_1411e44a0 {
extern float NiPoint3_ZERO; // a global point (x, y, z)
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// src: reasoned (a 48-byte value built from a handle)
struct Value48_1411e44a0
{
    uint64_t q[6];
};

Value48_1411e44a0* BSPathingLocation_ctor_2(Value48_1411e44a0* out, void* handle);
void BSTArray_Add(void* target, Value48_1411e44a0* value, const NiPoint3* point);

// src: reasoned
struct Owner_1411e44a0
{
    bool CombatPathBuilder_SetupIncompletePath();

    uint8_t  unk00[0x90];
    void*    handle; // 0x90
    uint64_t unk98;
    uint32_t state;  // 0xA0
};

// In state 1, applies the global point through the handle at 0x90. Always succeeds.
bool Owner_1411e44a0::CombatPathBuilder_SetupIncompletePath()
{
    if (state == 1)
    {
        NiPoint3 point;
        point.x = NiPoint3_ZERO;
        point.y = DAT_145c08da4;
        point.z = DAT_145c08da8;
        Value48_1411e44a0 value;
        BSTArray_Add(&handle, BSPathingLocation_ctor_2(&value, handle), &point);
    }
    return true;
}
}   // namespace f4m_1411e44a0

// @f4 0x1411e4680
// CombatPathBuilder::CheckSearchFinished   combatpathbuilder.cpp:546
namespace f4m_1411e4690 {
struct FUN_1411e4690_Data
{
    uint8_t unk000[0x118];
    void*   object; // 0x118
};

// Reasoned: whether there is no data (0x50) or it holds no object.
struct FUN_1411e4690_Owner
{
    bool CombatPathBuilder_CheckSearchFinished() const;

    uint8_t             unk00[0x50];
    FUN_1411e4690_Data* data; // 0x50
};

bool FUN_1411e4690_Owner::CombatPathBuilder_CheckSearchFinished() const
{
    if (!data || !data->object)
        return true;
    return false;
}
}   // namespace f4m_1411e4690

// @f4 0x1411e4d40
// CombatPathBuilder::CreateStartNodeArray   combatpathbuilder.cpp:841
namespace f4m_1411e4d50 {
class ScrapHeap;
class BSNavmesh;
class BSNavmeshInfo;
class BSPathingCell;

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1411e4d50Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// src: PC_PDB_2019 NiPoint3
struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 BSFastNavmeshTriHandle
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavMesh(arHandle.pNavMesh), usTriangle(arHandle.usTriangle) {}

    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// src: PC_PDB_2019 BSFastNavmeshTriLocation
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arLocation) : BSFastNavmeshTriHandle(arLocation), Location(arLocation.Location) {}

    NiPoint3 Location;
};

// src: f4decomp_symbols.json (FindTriangleForLocationWaterFilter), PC_PDB_2019 (size)
struct FindTriangleForLocationFilter {
    void* pVtable;
    uint64_t unk08;
    uint64_t unk10;
};

struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter {
};

struct FindTriangleForLocationWaterFilter : public FindTriangleForLocationTraversableFilter {
    FindTriangleForLocationWaterFilter(float afWaterHeight, uint8_t aucTraversalFlags, float afMaxDistAbove, float afMaxDistBelow);

    float fWaterHeight;
    bool bCanFloat;
};

// src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation {
public:
    bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation& arLocation) const;
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);

    float fX;
    float fY;
    float fZ;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// src: PC_PDB_2019 BSPathingStart
struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};

// A position in the start array.
struct Unknown1411e4d50Iterator {
    explicit Unknown1411e4d50Iterator(BSPathingStart* item) : item(item) {}
    BSPathingStart& operator*() const { return *item; }
    Unknown1411e4d50Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1411e4d50Iterator& other) const { return item != other.item; }

    BSPathingStart* item;
};

// A BSTArray<BSPathingStart, BSTArrayHeapAllocator>.
struct Unknown1411e4d50StartArray {
    Unknown1411e4d50Iterator begin()
    {
        BSPathingStart* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<BSPathingStart*>(allocator.data);
        }
        return Unknown1411e4d50Iterator(first);
    }
    Unknown1411e4d50Iterator end()
    {
        BSPathingStart* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BSPathingStart*>(allocator.data) + base.size;
        }
        return Unknown1411e4d50Iterator(last);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The pathing request of a combat path.  src: PC_PDB_2019 BSPathingRequest, CombatPathingRequest (layout)
class CombatPathingRequest {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    float fRadius;
    float fHeight;
    float fFloatHeight;
    void* spLockData;
    uint32_t uiData;
    uint8_t ucTraversalFlags;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    Unknown1411e4d50StartArray OptionalStartArray;
};

// Answers water heights for pathing.
class Unknown1411e4d50WaterInterface {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual float GetWaterHeight(const BSPathingLocation& arLocation);
};

class Unknown1411e4d50Manager {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Unknown1411e4d50WaterInterface WaterInterface;
};

extern "C" Unknown1411e4d50Manager* DAT_1458cd038;

// src: PC_PDB_2019 0x1411e4d50 (parameter type)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const T& item)
    {
        Unknown1411e4d50Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(pBuffer) + index) T(item);
        }
    }
};

// src: PC_PDB_2019 CombatPathBuilder (layout)
class CombatPathBuilder {
public:
    void* pVtable;
    CombatPathingRequest* spRequest;
    void* spSolution;
    BSPathingLocation StartLocation;

protected:
    bool CreateStartNodeArray(BSScrapArray<BSFastNavmeshTriLocation>& arStartNodeArray) const;
};

// Collects the navmesh triangles the path may start from.  src: PC_PDB_2019 0x1411e4d50
bool CombatPathBuilder::CreateStartNodeArray(BSScrapArray<BSFastNavmeshTriLocation>& arStartNodeArray) const
{
    BSFastNavmeshTriLocation startNode;
    if (StartLocation.GetFastNavMeshTriLocation(startNode)) {
        arStartNodeArray.Add(startNode);
    }
    for (auto& start : spRequest->OptionalStartArray) {
        uint8_t ucTraversalFlags = spRequest->ucTraversalFlags;
        FindTriangleForLocationWaterFilter filter(DAT_1458cd038->WaterInterface.GetWaterHeight(start.Location), ucTraversalFlags, 0.0f, 64.0f);
        if (start.Location.ResolveNavMeshInfo(filter) && start.Location.GetFastNavMeshTriLocation(startNode)) {
            arStartNodeArray.Add(startNode);
        }
    }
    return arStartNodeArray.size > 0;
}
}   // namespace f4m_1411e4d50

// @f4 0x1411e4f50
// CombatPathBuilder::CreateSearch   combatpathbuilder.cpp:860
namespace f4m_1411e4f60 {
// The scratch-array allocator used for the temporary list.  src: RTTI
// (BSScrapArrayAllocator)
struct ScrapAllocator {
    void* data;         // +0x00
    uint64_t size;      // +0x08
    uint32_t extra;     // +0x10
};

// The allocator functor handed to the shared array code.  src: RTTI
struct AllocatorFunctor {
    void* vtable;                    // +0x00
    ScrapAllocator* allocator;       // +0x08
};

// The temporary array: the allocator followed by the shared array base.
// src: reasoned name (BSScrapArray)
struct ScrapArray {
    ScrapAllocator allocator;  // +0x00
    BSTArrayBase base;         // +0x18
};

// A reference-counted pathing request.  src: reasoned name
struct PathingRequest {
    void** vtable;   // +0x00
    long refCount;   // +0x08
};

// The object the request list belongs to.  src: reasoned name
struct RequestHolder {
    void** vtable;               // +0x00
    char pad08[0x48];
    PathingRequest* request;     // +0x50
};

// The functor's vtable.  src: RTTI
extern "C" char DAT_142c49db8[];

// Constructs the shared array base.  src: BSTArray
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

// Adds uninitialised elements through the functor.  src: BSTArray
extern "C" uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* base, AllocatorFunctor* functor,
                                  uint32_t count, uint32_t itemSize);

// Frees the scratch array's block.  src: BSTArray
extern "C" void BSScrapArrayAllocator_Deallocate(ScrapAllocator* allocator);

// Destroys the shared array base.  src: BSTArray
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);

// Fills the temporary list from the holder.  src: reasoned name
extern "C" bool CombatPathBuilder_CreateStartNodeArray(RequestHolder* self, ScrapAllocator* list);

// Returns whether the holder has a request, building one when it has none.
// src: reasoned name
bool CombatPathBuilder_CreateSearch(RequestHolder* self)
{
    ScrapArray array;

    array.allocator.data = NULL;
    array.allocator.size = 0;
    array.allocator.extra = 0;

    BSTArrayBase_ctor(&array.base);

    AllocatorFunctor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = &array.allocator;

    BSTArrayBase_InitialReserve(&array.base, &functor, 2, 0x20);

    if (self->request == NULL)
    {
        if (CombatPathBuilder_CreateStartNodeArray(self, &array.allocator))
        {
            typedef void* (*GetRequestFn)(void* self);
            PathingRequest* request = static_cast<PathingRequest*>(
                reinterpret_cast<GetRequestFn>(self->vtable[6])(self));

            PathingRequest* old = self->request;
            if (request != old)
            {
                if (request != NULL)
                    _InterlockedIncrement(&request->refCount);

                self->request = request;

                if (old != NULL && _InterlockedDecrement(&old->refCount) == 0)
                    reinterpret_cast<void (*)(void*, uint32_t)>(old->vtable[0])(old, 1);
            }

            reinterpret_cast<void (*)(void*, ScrapAllocator*)>(
                self->request->vtable[4])(self->request, &array.allocator);
        }
    }

    bool result = self->request != NULL;

    if (array.allocator.size != 0)
    {
        BSScrapArrayAllocator_Deallocate(&array.allocator);
        array.base.size = 0;
    }

    BSTArrayBase_dtor(&array.base);

    return result;
}
}   // namespace f4m_1411e4f60

// @f4 0x1411e5040
// CombatPathBuilder::RetryPathSearch   combatpathbuilder.cpp:878
namespace f4m_1411e5050 {
class BSPathingNode {
public:
    ~BSPathingNode();

    uint64_t unk00[9];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void clear()
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            size = 0;
        }
    }
};

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        char local[N];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
};

class BSVirtualPathingNode {
public:
    uint64_t unk00[7];
};

class BSPathingLocation {
public:
    uint64_t unk00[6];
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

class IPathBuilder {
public:
    virtual ~IPathBuilder();
};

class CombatPathingRequest;

class CombatPathBuilder : public IPathBuilder {
public:
    enum STATE {
    };

protected:
    void RetryPathSearch(unsigned int auiStage);

    BSTSmartPointer<CombatPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;
    BSPathingLocation StartLocation;
    STATE eState;
    unsigned int uiStage;
};

// src: PC_PDB_2019 0x1411e5050
void CombatPathBuilder::RetryPathSearch(unsigned int auiStage)
{
    spSolution->CurrentPathingNodes.clear();
    uiStage = auiStage;
}
}   // namespace f4m_1411e5050

// @f4 0x1411e50d0
// CombatPathBuilder::GetTargetRadius   combatpathbuilder.cpp:643
namespace f4m_1411e50e0 {
extern float DAT_142c52e94;

float CombatPathBuilder_GetTargetRadius(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0xad);
    if (!(value2 == 0)) {
        const float value3 = DAT_142c52e94;
        return value3;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const float value4 = *reinterpret_cast<const float*>(value3 + 0x8c);
    return value4;
}
}   // namespace f4m_1411e50e0

// @f4 0x1411e5100
// CombatPathBuilder::GetTargetHeight   combatpathbuilder.cpp:651
namespace f4m_1411e5110 {
struct ValueSettings
{
    std::aligned_storage<0x148, 8>::type settings;
    float configuredValue;
};

struct ValueOverride
{
    std::aligned_storage<0xad, 1>::type state;
    bool useDefault;
};

struct ValueQuery
{
    const void* dispatch;
    const ValueSettings* settings;
    const ValueOverride* overrideState;
};

float CombatPathBuilder_GetTargetHeight(const ValueQuery* query)
{
    if (query->overrideState->useDefault) {
        return 10.0f;
    }
    return query->settings->configuredValue;
}
}   // namespace f4m_1411e5110

// @f4 0x1411e5130
// CombatPathBuilder::AdvanceStage   combatpathbuilder.cpp:552
namespace f4m_1411e5140 {
uint32_t CombatPathBuilder_AdvanceStage(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x48);
    if (!(value1 <= 1)) {
        if (!(value1 != 2)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x48) = 0;
            return value1;
        }
        return value1;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x4c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x4c) + 1);
    *reinterpret_cast<uint32_t*>(arg1 + 0x48) = 0;
    return value1;
}
}   // namespace f4m_1411e5140

// @f4 0x1411e53f0
// CombatPathBuilderStandard::GetGoalRadius   combatpathbuilder.cpp:1288
namespace f4m_1411e5400 {
struct ActorBase_1411e5400
{
    uint8_t unk00[0xAD];
    uint8_t unkAD;
};

struct ActorData_1411e5400
{
    uint8_t unk00[0x8C];
    float unk8C;
};

struct Actor_1411e5400
{
    uint64_t unk00;
    ActorData_1411e5400* data;   
    ActorBase_1411e5400* base;   
    uint8_t unk18[0xBC - 0x18];
    float unkBC;
};

extern float DAT_142c52e94;

float CombatPathBuilderStandard_GetGoalRadius(Actor_1411e5400* actor)
{
    float result = actor->unkBC;
    if (result > 0.0f)
        return result;
    if (actor->base->unkAD != 0)
        return DAT_142c52e94;
    return actor->data->unk8C;
}
}   // namespace f4m_1411e5400

// @f4 0x1411e5430
// CombatPathBuilderStandard::BuildPathStep   combatpathbuilder.cpp:997
namespace f4m_1411e5440 {
struct StateObject_1411e5440
{
    uint8_t unk00[0x4c];
    uint32_t state;  
};

void CombatPathBuilderStandard_BuildHighLevelPath(StateObject_1411e5440* object);
void CombatPathBuilderStandard_BuildStraightRaycastPath(StateObject_1411e5440* object);
void CombatPathBuilderStandard_ValidateStartAndGoal(StateObject_1411e5440* object);
void CombatPathBuilderStandard_BuildStraightPath(StateObject_1411e5440* object);
void CombatPathBuilderStandard_BuildDetailedPath(StateObject_1411e5440* object);
void CombatPathBuilderStandard_ConstructDetailedPath(StateObject_1411e5440* object);

void CombatPathBuilderStandard_BuildPathStep(StateObject_1411e5440* object)
{
    switch (object->state)
    {
    case 0: CombatPathBuilderStandard_BuildHighLevelPath(object); break;
    case 1: CombatPathBuilderStandard_BuildStraightRaycastPath(object); break;
    case 2: CombatPathBuilderStandard_ValidateStartAndGoal(object); break;
    case 3: CombatPathBuilderStandard_BuildStraightPath(object); break;
    case 4: CombatPathBuilderStandard_BuildDetailedPath(object); break;
    case 5: CombatPathBuilderStandard_ConstructDetailedPath(object); break;
    }
}
}   // namespace f4m_1411e5440

// @f4 0x1411e59c0
// CombatPathBuilderStandard::BuildStraightRaycastPath   combatpathbuilder.cpp:1123
namespace f4m_1411e59d0 {
// src: PC_PDB_2019 0x1411e59d0
struct NiPoint3 {
    float x, y, z;
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3 operator-(const NiPoint3& rhs) const { NiPoint3 d(*this); d.x -= rhs.x; d.y -= rhs.y; d.z -= rhs.z; return d; }
    float SqrLength() const { return y*y + x*x + z*z; }
};
class BSPathingLocation {
public:
    NiPoint3 position;
    char locationState[0x24];
    bool HasNavMeshData() const;
};
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class P> class BSTSmartPointer { T* ptr; };
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> SolutionPtr;
class CombatRayCastPath {
public:
    bool BuildPath(const BSPathingLocation&, const BSPathingLocation&);
    bool GetResult();
    void CopyToPath(const SolutionPtr&);
};
extern float DAT_1437240e0;
class CombatPathBuilderStandard {
    char builderState[0x10];
    SolutionPtr solution;
    BSPathingLocation start;
    unsigned state;
    char pathState[0x34];
    BSPathingLocation goal;
    char rayState[0x10];
    CombatRayCastPath ray;
public:
    void BuildStraightRaycastPath();
};
void CombatPathBuilderStandard::BuildStraightRaycastPath() {
    if (state != 1) {
        bool startOnMesh = start.HasNavMeshData();
        goal.HasNavMeshData();
        if (!startOnMesh && !((start.position - goal.position).SqrLength() > DAT_1437240e0 * DAT_1437240e0))
            state = ray.BuildPath(start, goal) ? 1 : 3;
    } else {
        if (ray.GetResult()) {
            ray.CopyToPath(solution);
            state = 4;
        }
    }
}
}   // namespace f4m_1411e59d0

// @f4 0x1411e5ac0
// CombatPathBuilderStandard::ValidateStartAndGoal   combatpathbuilder.cpp:1148
namespace f4m_1411e5ad0 {
extern float DAT_1437242d8;
extern float DAT_1437242f0;

struct PathingLocation_1411e5ad0
{
    uint8_t unk00[0x30];                     
};

struct NiPoint3_1411e5ad0
{
    float x;                                 
    float y;                                 
    float z;                                 
};

struct ScrapAllocator_1411e5ad0
{
    void* unk00;                             
    void* block;                             
    uint32_t capacity;                       
    uint32_t unk14;                          
};

struct BSTArrayBase_1411e5ad0
{
    uint32_t size;                           
};

struct EdgeArray_1411e5ad0
{
    ScrapAllocator_1411e5ad0 allocator;      
    BSTArrayBase_1411e5ad0 base;             
};

struct RayCastPath_1411e5ad0
{
    uint8_t unk00[0x88];                     
};

struct CombatPathBuilder_1411e5ad0
{
    virtual float unk00_1411e5ad0();
    virtual float unk08_1411e5ad0();
    virtual float unk10_1411e5ad0();
    virtual float getRadius_1411e5ad0();

    uint8_t unk08[0x10];                     
    PathingLocation_1411e5ad0 start;         
    uint32_t status;                         
    uint8_t unk4c[0x34];                     
    PathingLocation_1411e5ad0 goal;          
    NiPoint3_1411e5ad0 point;                
    uint8_t unkbc[4];                        
    RayCastPath_1411e5ad0 raycast1;          
    RayCastPath_1411e5ad0 raycast2;          
};

void BSTArrayBase_ctor(BSTArrayBase_1411e5ad0* base);
void BSTArrayBase_dtor(BSTArrayBase_1411e5ad0* base);
void BSScrapArrayAllocator_Deallocate(ScrapAllocator_1411e5ad0* allocator);
bool BSPathingLocation_HasNavMeshData(PathingLocation_1411e5ad0* location);
bool CombatPathBuilder_FindCloseEdges(CombatPathBuilder_1411e5ad0* builder, PathingLocation_1411e5ad0* location,
                   float radius, EdgeArray_1411e5ad0* edges);
bool CombatRayCastPath_BuildPath_3(RayCastPath_1411e5ad0* path, PathingLocation_1411e5ad0* location,
                   EdgeArray_1411e5ad0* edges);
bool CombatPathBuilder_FindCloseLocation(CombatPathBuilder_1411e5ad0* builder, NiPoint3_1411e5ad0* point, float radius,
                   PathingLocation_1411e5ad0* location, EdgeArray_1411e5ad0* edges,
                   PathingLocation_1411e5ad0* goal);
bool CombatRayCastPath_BuildPath_4(RayCastPath_1411e5ad0* path, EdgeArray_1411e5ad0* edges,
                   PathingLocation_1411e5ad0* goal);
bool CombatRayCastPath_GetResult(RayCastPath_1411e5ad0* path, PathingLocation_1411e5ad0* location);

void CombatPathBuilderStandard_ValidateStartAndGoal(CombatPathBuilder_1411e5ad0* builder)
{
    if (builder->status != 1)
    {
        EdgeArray_1411e5ad0 edges;
        edges.allocator.unk00 = 0;
        edges.allocator.block = 0;
        edges.allocator.capacity = 0;
        BSTArrayBase_ctor(&edges.base);

        if (!BSPathingLocation_HasNavMeshData(&builder->start))
        {
            if (CombatPathBuilder_FindCloseEdges(builder, &builder->start, DAT_1437242d8, &edges))
            {
                if (CombatRayCastPath_BuildPath_3(&builder->raycast1, &builder->start, &edges))
                    builder->status = 1;
                else
                    builder->status = 3;
            }
            else
                builder->status = 5;
        }

        PathingLocation_1411e5ad0* goal = &builder->goal;
        if (!BSPathingLocation_HasNavMeshData(goal) && builder->status != 5)
        {
            if (CombatPathBuilder_FindCloseEdges(builder, goal, DAT_1437242f0, &edges))
            {
                float radius = builder->getRadius_1411e5ad0();
                if (!CombatPathBuilder_FindCloseLocation(builder, &builder->point, radius, &builder->start, &edges, goal))
                {
                    if (!CombatRayCastPath_BuildPath_4(&builder->raycast2, &edges, goal))
                        builder->status = 3;
                    else if (builder->status != 3)
                        builder->status = 1;
                }
            }
            else
                builder->status = 5;
        }

        if (edges.allocator.block != 0)
        {
            BSScrapArrayAllocator_Deallocate(&edges.allocator);
            edges.base.size = 0;
        }
        BSTArrayBase_dtor(&edges.base);
    }
    else
    {
        if (!CombatRayCastPath_GetResult(&builder->raycast1, &builder->start) ||
            !CombatRayCastPath_GetResult(&builder->raycast2, &builder->goal))
            builder->status = 5;
    }
}
}   // namespace f4m_1411e5ad0

// @f4 0x1411e5c70
// CombatPathBuilderStandard::BuildStraightPath   combatpathbuilder.cpp:1194
namespace f4m_1411e5c80 {
// src: PDB 1.10.155
struct BSPathingNode;

// The engine's dynamic array of BSPathingNodes (the template itself is not in the shared headers yet).
// src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

struct BSPathingLocation;

// src: PDB 1.10.155
template <class T>
class BSTSmartPointer {
public:
    T* pPtr;
};

// src: PDB 1.10.155
struct BSPathingLocation {
    NiPoint3 Location;            // 0x00
    void* pNavMesh;               // 0x10
    void* pNavMeshes;             // 0x18
    void* spCell;                 // 0x20
    unsigned short usTriangle;    // 0x28
    unsigned char uiFlags;        // 0x2A
    unsigned char uiClientData;   // 0x2B
};

// src: PDB 1.10.155
class BSPathingSolution {
public:
    char pad0[0x90];
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;  // 0x90
};

// src: PDB 1.10.155
class CombatPathingRequest;

// The request's virtual table; only the entry this function calls is modelled.
// src: PDB 1.10.155
struct CombatPathingRequestVtbl {
    char pad0[0x58];
    void (*FinishedPath)(CombatPathingRequest* pRequest, BSTSmartPointer<BSPathingSolution>* pSolution);  // 0x58
};

// src: PDB 1.10.155
class CombatPathingRequest {
public:
    const CombatPathingRequestVtbl* vftable;  // 0x00
private:
    char pad0[0x13C];
public:
    unsigned int uiFlags;  // 0x144, CombatFlagsT<int> Flags
};

// src: PDB 1.10.155
class CombatRayCastPath {
public:
    BSTSmartPointer<CombatPathingRequest> spRequest;  // 0x00
    BSPathingLocation StartLocation;                  // 0x08
    BSPathingLocation EndLocation;                    // 0x38
    int eResult;                                      // 0x68
    char pad6C[4];
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> PathNodeArray;  // 0x70
};

// src: PDB 1.10.155
class CombatPathBuilder {
public:
    void* vftable;                                    // 0x00
    BSTSmartPointer<CombatPathingRequest> spRequest;  // 0x08
    BSTSmartPointer<BSPathingSolution> spSolution;    // 0x10
    BSPathingLocation StartLocation;                  // 0x18
    int eState;                                       // 0x48
    char pad4C[0x34];                                 // uiStage, spSearch, NavmeshLock, BadLinkArray, uiRetryCount
};

// src: PDB 1.10.155
class CombatPathBuilderStandard : public CombatPathBuilder {
public:
    BSPathingLocation GoalLocation;          // 0x80
    NiPoint3 GoalRadiusLocation;             // 0xB0
    float fGoalRadiusOverride;               // 0xBC
    CombatRayCastPath RayCastPathArray[2];   // 0xC0
protected:
    void BuildStraightPath();  // src: PC_PDB_2019 0x1411e5c80
};

// NiPoint3::ZERO
extern "C" float NiPoint3_ZERO;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

extern "C" bool CombatPathBuilder_CheckStraightPath(CombatPathBuilder* pBuilder, BSPathingLocation* pStart, BSPathingLocation* pGoal, bool bCheckStart);
extern "C" void CombatRayCastPath_CopyToPath(CombatRayCastPath* pPath, BSTSmartPointer<BSPathingSolution>* pSolution);
extern "C" BSPathingLocation* BSPathingLocation_ctor_2(BSPathingLocation* pDest, const BSPathingLocation* pSource);
extern "C" void BSTArray_Add(BSTArray<BSPathingNode, BSTArrayHeapAllocator>* pArray, const BSPathingLocation* pLocation, const NiPoint3* pOffset);

void CombatPathBuilderStandard::BuildStraightPath()
{
    if ((this->spRequest.pPtr->uiFlags & 0x30000) != 0)
        return;

    if (!CombatPathBuilder_CheckStraightPath(this, &this->StartLocation, &this->GoalLocation, false))
        return;

    CombatRayCastPath_CopyToPath(&this->RayCastPathArray[0], &this->spSolution);

    // Insert the start of the path, then its goal; each location is copied into the array's element.
    BSPathingSolution* pSolution = this->spSolution.pPtr;
    NiPoint3 offset = { NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8 };  // NiPoint3::ZERO
    BSPathingLocation location;  // filled in by the copy constructor
    BSTArray_Add(&pSolution->CurrentPathingNodes, BSPathingLocation_ctor_2(&location, &this->StartLocation), &offset);

    pSolution = this->spSolution.pPtr;
    offset.x = NiPoint3_ZERO;
    offset.y = DAT_145c08da4;
    offset.z = DAT_145c08da8;
    BSTArray_Add(&pSolution->CurrentPathingNodes, BSPathingLocation_ctor_2(&location, &this->GoalLocation), &offset);

    CombatRayCastPath_CopyToPath(&this->RayCastPathArray[1], &this->spSolution);

    CombatPathingRequest* pRequest = this->spRequest.pPtr;
    pRequest->vftable->FinishedPath(pRequest, &this->spSolution);

    this->eState = 4;
}
}   // namespace f4m_1411e5c80

// @f4 0x1411e5dc0
// CombatPathBuilderStandard::BuildDetailedPath   combatpathbuilder.cpp:1220
namespace f4m_1411e5dd0 {
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pObject;
  BSTSmartPointer(T *p) : pObject(p) {
    if (pObject)
      _InterlockedIncrement(&pObject->refCount);
  }
  ~BSTSmartPointer() {
    T *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};

class BSPathManager {
public:
  static BSPathManager *QInstance() throw(); // Q14: conditional temporary cleanup
  bool QueueHavokPathRequest(const BSTSmartPointer<BSPathingRequest> &arspRequest) throw(); // Q14: conditional temporary cleanup
};
namespace BSPathManagerUtils {
bool QIsTaskletThread();
}

class ExpiredNavmeshesReadLock {
public:
  void *pLock;
  void Lock();
};

struct CombatPathingRequest : public BSPathingRequest {
  char Start[56];
  char Goal[80];
  char Restrictions[24];
  struct {
    float fPreferredCostFactor, fTangentSmoothingFactor;
    unsigned short uiRetryCount;
    unsigned short uiFlags;
  } SearchParameters;
  bool IsFlagSet(unsigned bit) const { return ((SearchParameters.uiFlags >> bit) & 1) != 0; }
};

struct CombatNavmeshSearchNode {
  char triangle[0x10];
  NiPoint3 Location;
  char locationAlignment[4];
  float fDistance;
  unsigned short usUserData;
  unsigned char ucGoalIndex, Flags;
};
struct CombatNavmeshSearchNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
  unsigned GetSize() const { return size; }
  CombatNavmeshSearchNode &Last() { return (*this)[size - 1]; }
  CombatNavmeshSearchNode &operator[](unsigned i) { return static_cast<CombatNavmeshSearchNode *>(data)[i]; }
};

class CombatPathBuilder;
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual unsigned GetSearchResult();
  char searchData[0x168 - 8];
  CombatPathBuilder *pBuilder;
  CombatPathingRequest *spRequest;
  CombatNavmeshSearchNodeArray NodeArray;
  char LinkArray[24], WaypointArray[24];
  const void *pAlternateGoalNode;
  unsigned eState;
};

class CombatPathBuilder {
public:
  virtual ~CombatPathBuilder();
  CombatPathingRequest *spRequest;
  struct BSPathingSolution {
    char pathData[0xad];
    bool bRequestGoalUnused;
  } *spSolution;
  char StartLocation[0x30];
  unsigned eState, uiStage;
  CombatNavmeshSearch *spSearch;
  ExpiredNavmeshesReadLock NavmeshLock;

protected:
  char BadLinkArray[24];
  unsigned uiRetryCount;
  bool CreateSearch();
};

struct CombatRayCastPath {
  CombatPathingRequest *spRequest;
  char StartLocation[48], EndLocation[48];
  unsigned eResult;
  char PathNodeArray[24];
  void ClearPath();
};
class CombatPathBuilderStandard : public CombatPathBuilder {
protected:
  char GoalLocation[48];
  NiPoint3 GoalRadiusLocation;
  float fGoalRadiusOverride;
  CombatRayCastPath RayCastPathArray[2];
  bool CheckGoalRadius(const NiPoint3 &) const;
  void BuildDetailedPath();
};
extern float DAT_143724158;

// src: PC_PDB_2019 0x1411e5dd0
void CombatPathBuilderStandard::BuildDetailedPath() {
  if (spRequest->IsFlagSet(4) && BSPathManagerUtils::QIsTaskletThread()) {
    eState = eState == 0 && BSPathManager::QInstance()->QueueHavokPathRequest(
                                BSTSmartPointer<BSPathingRequest>(spRequest))
                 ? 3
                 : (spSearch && spSearch->eState == 1 ? 0 : 5);
  } else {
    unsigned eResult = 2;
    NavmeshLock.Lock();
    if (CreateSearch()) {
      eResult = spSearch->GetSearchResult();
      if (eResult == 2) {
        if (spSearch->NodeArray.GetSize() >= 2) {
          if (!CheckGoalRadius(spSearch->NodeArray.Last().Location)) {
            if (!(spRequest->SearchParameters.uiFlags & 1)) goto finish;
            const NiPoint3 &last = spSearch->NodeArray.Last().Location;
            const NiPoint3 &first = spSearch->NodeArray[0].Location;
            float x = first.x - last.x;
            float y = first.y - last.y;
            float z = first.z - last.z;
            if (!(x * x + y * y + z * z > DAT_143724158 * DAT_143724158)) goto finish;
          }
          eResult = 1;
          spSearch->eState = 1;
          RayCastPathArray[1].ClearPath();
        }
      } else if (eResult == 1 && spSolution->bRequestGoalUnused) {
        GoalRadiusLocation = spSearch->NodeArray.Last().Location;
      }
    }
    finish:
    eState = eState == 1 ? 3 : (eResult != 2 ? 0 : 5);
  }
}
}   // namespace f4m_1411e5dd0

// @f4 0x1411e6000
// CombatPathBuilderStandard::ConstructDetailedPath   combatpathbuilder.cpp:1255
namespace f4m_1411e6010 {
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class CombatNavmeshSearch;
class MovementMessage;

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019, intrusive smart pointer type in CopyToPath
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pointer; }
    T& operator*() const { return *pointer; }

    T* pointer;
};

// src: PC_PDB_2019, pathing array type in Add
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& value);
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    bool Empty() const { return this->size == 0; }
};

// src: PC_PDB_2019, location type and named accessors
class BSPathingLocation
{
public:
    virtual ~BSPathingLocation();

    NiPoint3 Position;
    BSTSmartPointer<BSPathingCell> Cell;
    uint16_t TriangleIndex;
    uint8_t Flags;
    const BSNavmeshInfo* NavmeshInfo;
};

// src: PC_PDB_2019, node type in GetLastNode
class BSPathingNode
{
public:
    NiPoint3 Position;
    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage> ActionAtNode;
};

// src: PC_PDB_2019, GetFirstNode and GetLastNode
class BSPathingSolution
{
public:
    bool HasNodes() const { return !Nodes.Empty(); }

    const BSPathingNode* GetFirstNode() const
    {
        return Nodes.size ? static_cast<const BSPathingNode*>(Nodes.data) : nullptr;
    }

    BSPathingNode* GetLastNode()
    {
        if (Nodes.Empty())
            return nullptr;
        return &Nodes[Nodes.size - 1];
    }

    // src: reasoned names for the solution data preceding its detailed nodes
    std::aligned_storage<0x90, 8>::type SolutionData;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> Nodes;
};

// src: PC_PDB_2019, RTTI and ConstructPath argument
class CombatNavmeshSearch
{
public:
    virtual ~CombatNavmeshSearch();

    // src: reasoned from the intrusive release operation
    long ReferenceCount;
};

// src: PC_PDB_2019, CheckGoalLocation and FinishedSearch
class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual void CopyTo(BSPathingRequest*) const;
    virtual void Write(BSPathingStreamWrite&) const;
    virtual void Read(BSPathingStreamRead&);
    virtual bool UpdateRequest();
    virtual void RequestSlot05();
    virtual void RequestSlot06();
    virtual void RequestSlot07();
    virtual void RequestSlot08();
    virtual void RequestSlot09();
    virtual void RequestSlot10();
    virtual void RequestSlot11();
    virtual void FinishedSearch(CombatNavmeshSearch* search);

    bool CheckGoalLocation(const NiPoint3& position, float radius) const;

    // src: reasoned names for the request data and retry settings
    std::aligned_storage<0xb0, 8>::type RequestData;
    uint16_t MaxSearchRetries;
    uint8_t Flags;
};

// src: PC_PDB_2019, BuildPath and CopyToPath
class CombatRayCastPath
{
public:
    void CopyToPath(const BSTSmartPointer<BSPathingSolution>& solution);

    // src: reasoned names for the raycast state, endpoints and generated nodes
    std::aligned_storage<0x10, 8>::type RayCastState;
    BSPathingLocation Start;
    BSPathingLocation End;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> Nodes;
};

// src: PC_PDB_2019, builder methods
class CombatPathBuilder
{
public:
    virtual ~CombatPathBuilder();
    virtual bool BuildPath();

    static bool SetupIncompletePath(BSPathingSolution& solution);

protected:
    virtual void FinishPath();
    virtual float GetGoalRadius() const;

    bool ConstructPath(const CombatNavmeshSearch* search);
    void RetryPathSearch(unsigned int reason);

    // src: reasoned names from the build state transitions and retry check
    enum PathState : uint32_t
    {
        kPathPending = 2,
        kPathReady = 4,
        kPathFailed = 5
    };

    BSTSmartPointer<CombatPathingRequest> Request;
    BSTSmartPointer<BSPathingSolution> Solution;
    BSPathingLocation StartLocation;
    PathState State;
    PathState NextState;
    BSTSmartPointer<CombatNavmeshSearch> Search;
    std::aligned_storage<0x18, 8>::type SearchData;
    uint32_t SearchRevision;
    uint32_t SearchStatus;
    uint32_t SearchRetryCount;
};

// src: PC_PDB_2019, class layout and member declarations
class CombatPathBuilderStandard : public CombatPathBuilder
{
protected:
    void ConstructDetailedPath();
    bool CheckGoalRadius(const NiPoint3& position) const;

    BSPathingLocation GoalLocation;
    NiPoint3 GoalRadiusLocation;
    float fGoalRadiusOverride;
    CombatRayCastPath RayCastPathArray[2];
};

// src: PC_PDB_2019, game setting
extern SettingT<GameSettingCollection> fCombatPathingIncompletePathMinDistance;

// src: PC_PDB_2019 0x1411e6010
void CombatPathBuilderStandard::ConstructDetailedPath()
{
    // src: reasoned names for the endpoints, path results and retry state
    enum : unsigned int { kTrimEndpoint = 2, kAllowIncompletePath = 1, kRetryDetailedSearch = 4 };
    const uint32_t searchRevision = SearchRevision;
    BSTSmartPointer<BSPathingSolution>& solution = Solution;
    CombatRayCastPath* rayCastPaths = RayCastPathArray;
    if (const int count = static_cast<int>(rayCastPaths[0].Nodes.size))
    {
        if ((rayCastPaths[0].Start.Flags & kTrimEndpoint) <= 0u)
        {
            int endIndex = count;
            if ((rayCastPaths[0].End.Flags & kTrimEndpoint) > 0u)
                --endIndex;
            for (int index = 0; index < endIndex; ++index)
                solution->Nodes.Add(rayCastPaths[0].Nodes[static_cast<uint32_t>(index)]);
        }
        else
        {
            for (int index = count - 2; index >= 0; --index)
                solution->Nodes.Add(rayCastPaths[0].Nodes[static_cast<uint32_t>(index)]);
        }
    }

    bool constructed = ConstructPath(Search.pointer);
    if (constructed)
        rayCastPaths[1].CopyToPath(solution);

    Request->FinishedSearch(Search.pointer);
    CombatNavmeshSearch* search = Search.pointer;
    if (search)
    {
        Search.pointer = nullptr;
        if (_InterlockedDecrement(&search->ReferenceCount) == 0)
            delete search;
    }

    if (!constructed && solution->HasNodes() &&
        CheckGoalRadius(solution->GetLastNode()->Position) &&
        Request->CheckGoalLocation(solution->GetLastNode()->Position, GetGoalRadius()))
    {
        constructed = SetupIncompletePath(*solution);
    }

    if (!constructed)
    {
        if (SearchRevision != searchRevision && ++SearchRetryCount < Request->MaxSearchRetries)
        {
            RetryPathSearch(kRetryDetailedSearch);
        }
        else if (solution->HasNodes() && (Request->Flags & kAllowIncompletePath) != 0)
        {
            const NiPoint3& last = solution->GetLastNode()->Position;
            const NiPoint3& first = solution->GetFirstNode()->Position;
            const float dx = first.x - last.x;
            const float dy = first.y - last.y;
            const float dz = first.z - last.z;
            const float distanceSquared = dy * dy + dx * dx + dz * dz;
            if (distanceSquared > fCombatPathingIncompletePathMinDistance.uValue.f *
                                      fCombatPathingIncompletePathMinDistance.uValue.f)
            {
                constructed = SetupIncompletePath(*solution);
            }
        }
    }

    if (constructed)
        State = kPathReady;
    else
        State = NextState == kPathReady ? kPathPending : kPathFailed;
}
}   // namespace f4m_1411e6010

// @f4 0x1411e62a0
// CombatPathBuilderStandard::CheckGoalRadius   combatpathbuilder.cpp:1296
namespace f4m_1411e62b0 {
// src: PC_PDB_2019 0x1411e62b0

// Helper reached through the path builder's query pointer; the two floats are read at +0xc4 and +0x148.
struct PathingQueryData {
    char unk00[0xc4];
    float fDistanceScale;
    char unkc8[0x148 - 0xc8];
    float fGoalRadiusDistance;
};

// Object reached through the path builder's second pointer; the flag lives at +0xad.
struct GoalRadiusState {
    char unk00[0xad];
    bool bUseDefaultRadius;
};

class CombatUtilities {
public:
    static float CalculatePathingDistanceSquared(NiPoint3 const& arFrom, NiPoint3 const& arTo, float aScale, float aRadius);
};

extern "C" float DAT_142c52e94;

class CombatPathBuilder {
public:
    virtual void vf00() = 0;
    virtual void vf08() = 0;
    virtual void vf10() = 0;
    virtual float GetGoalRadius() const = 0;

    PathingQueryData* m_pkQuery;
    GoalRadiusState* m_pkState;
    char unk18[0x68];
};

class CombatPathBuilderStandard : public CombatPathBuilder {
public:
    char unk80[0x30];
    NiPoint3 GoalRadiusLocation;
    float fGoalRadiusOverride;
    char unkc0[0x110];

protected:
    bool CheckGoalRadius(NiPoint3 const& arLocation) const;
};

bool CombatPathBuilderStandard::CheckGoalRadius(NiPoint3 const& arLocation) const
{
    float goalRadius = GetGoalRadius();
    float radius = m_pkState->bUseDefaultRadius ? DAT_142c52e94 : m_pkQuery->fGoalRadiusDistance;
    float distSquared = CombatUtilities::CalculatePathingDistanceSquared(arLocation, GoalRadiusLocation, m_pkQuery->fDistanceScale, radius);
    return distSquared < goalRadius * goalRadius;
}
}   // namespace f4m_1411e62b0

// @f4 0x1411e6320
// CombatPathBuilderOpen::CombatPathBuilderOpen   combatpathbuilder.cpp:1308
namespace f4m_1411e6330 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct BSTSmartPointerIntrusiveRefCount {};

class BSIntrusiveRefCounted {
public:
    virtual void DeleteThis(int flags);

    void IncRef() {
        _InterlockedIncrement(&uiRefCount);
    }

    void DecRef() {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            DeleteThis(1);
        }
    }

    volatile long uiRefCount;
};

class CombatPathingRequest : public BSIntrusiveRefCounted {
public:
    uint64_t unk10[9];
    NiPoint3 Destination;
};

class BSPathingSolution;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther) {
        T* pNew = arOther.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld) {
            if (pNew) {
                pNew->IncRef();
            }
            pPtr = pNew;
            if (pOld) {
                pOld->DecRef();
            }
        }
        return *this;
    }

    T* pPtr;
};

class BSPathingLocation {
public:
    BSPathingLocation();
    uint64_t unk00[6];
};

class PathNodeArray {
public:
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    PathNodeArray() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

class CombatRayCastPath {
public:
    CombatRayCastPath()
        : spRequest()
        , StartLocation()
        , EndLocation()
        , eResult(1)
        , PathNodes()
    {
    }

    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation EndLocation;
    int32_t eResult;
    PathNodeArray PathNodes;
};

class CombatPathBuilder {
public:
    virtual void v0();

    CombatPathBuilder(
        const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest,
        const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspSolution);

    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    uint64_t unk10[14];
};

class CombatPathBuilderOpen : public CombatPathBuilder {
public:
    virtual void v0();

    // src: PC_PDB_2019 0x1411e6330
    CombatPathBuilderOpen(
        const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest,
        const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspSolution);

    CombatRayCastPath RayCastPath;
    NiPoint3 Destination;
};

// src: PC_PDB_2019 0x1411e6330
CombatPathBuilderOpen::CombatPathBuilderOpen(
    const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest,
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspSolution)
    : CombatPathBuilder(arspRequest, arspSolution)
    , RayCastPath()
{
    RayCastPath.spRequest = spRequest;
    Destination = arspRequest.pPtr->Destination;
}
}   // namespace f4m_1411e6330

// @f4 0x1411e6400
// CombatPathBuilderOpen::BuildPathStep   combatpathbuilder.cpp:1315
namespace f4m_1411e6410 {
struct FUN_1411e6410_Object;
void CombatPathBuilderOpen_ValidateStart(FUN_1411e6410_Object* object);
void CombatPathBuilderOpen_BuildDetailedPath(FUN_1411e6410_Object* object);
void CombatPathBuilderOpen_ConstructDetailedPath(FUN_1411e6410_Object* object);

// Reasoned: dispatches on the state (0x4c).
struct FUN_1411e6410_Object
{
    void CombatPathBuilderOpen_BuildPathStep();

    uint8_t unk00[0x4c];
    int32_t state; // 0x4c
};

void FUN_1411e6410_Object::CombatPathBuilderOpen_BuildPathStep()
{
    switch (state)
    {
    case 0:
        CombatPathBuilderOpen_ValidateStart(this);
        break;
    case 1:
        CombatPathBuilderOpen_BuildDetailedPath(this);
        break;
    case 2:
        CombatPathBuilderOpen_ConstructDetailedPath(this);
        break;
    }
}
}   // namespace f4m_1411e6410

// @f4 0x1411e6430
// CombatPathBuilderOpen::ValidateStart   combatpathbuilder.cpp:1327
namespace f4m_1411e6440 {
struct BSTArrayBase;

struct SubObject_1411e6440
{
    uint64_t unk00;                     
    uint64_t unk08;                     
};

struct State_1411e6440
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t field18;                   
    uint64_t unk20;                     
    uint64_t unk28;                     
    uint64_t unk30;                     
    uint64_t unk38;                     
    uint64_t unk40;                     
    uint32_t status;                    
    uint32_t unk4c;                     
    uint64_t unk50;                     
    uint64_t unk58;                     
    uint64_t unk60;                     
    uint64_t unk68;                     
    uint64_t unk70;                     
    uint64_t unk78;                     
    SubObject_1411e6440 sub;            
};

struct Holder_1411e6440
{
    uint32_t value;                     
    uint32_t unk04;                     
};

struct Local_1411e6440
{
    void* data;                         
    uint64_t unk08;                     
    uint32_t unk10;                     
    uint32_t unk14;                     
    Holder_1411e6440 holder;            
};

extern float DAT_1437242d8;

bool BSPathingLocation_HasNavMeshData(void* field, void* arg);
bool CombatRayCastPath_GetResult(void* sub, void* field);
void* BSTArrayBase_ctor(BSTArrayBase*);
bool CombatPathBuilder_FindCloseEdges(void* state, void* field, float threshold, void* local);
bool CombatRayCastPath_BuildPath_3(void* sub, void* field, void* local);
void BSScrapArrayAllocator_Deallocate(void* local);
void BSTArrayBase_dtor(void* holder);

void CombatPathBuilderOpen_ValidateStart(State_1411e6440* state, void* arg)
{
    if (state->status != 1)
    {
        if (BSPathingLocation_HasNavMeshData(&state->field18, arg))
            return;

        Local_1411e6440 local;
        local.data = 0;
        local.unk08 = 0;
        local.unk10 = 0;
        BSTArrayBase_ctor((BSTArrayBase*)&local.holder);

        if (CombatPathBuilder_FindCloseEdges(state, &state->field18, DAT_1437242d8, &local))
        {
            bool ok = CombatRayCastPath_BuildPath_3(&state->sub, &state->field18, &local);
            state->status = ok ? 1 : 3;
        }
        else
        {
            state->status = 5;
        }

        if (local.unk08 != 0)
        {
            BSScrapArrayAllocator_Deallocate(&local);
            local.holder.value = 0;
        }
        BSTArrayBase_dtor(&local.holder);
        return;
    }

    if (!CombatRayCastPath_GetResult(&state->sub, &state->field18))
        state->status = 5;
}
}   // namespace f4m_1411e6440

// @f4 0x1411e6940
// CombatNavmeshSearch::CombatNavmeshSearch   combatpathbuilder.cpp:224
namespace f4m_1411e6950 {
struct CombatNavmeshSearch;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct CombatNavmeshSearch
{
    void* m0; // +0x0
    uint8_t pad8[0x160];
    void* pBuilder; // +0x168
    void* m170; // +0x170
    unsigned char m178; // +0x178
    uint8_t pad179[0x17];
    unsigned char m190; // +0x190
    uint8_t pad191[0x17];
    unsigned char m1a8; // +0x1a8
    uint8_t pad1a9[0xf];
    unsigned char m1b8; // +0x1b8
    uint8_t pad1b9[0x7];
    void* pAlternateGoalNode; // +0x1c0
    int m1c8; // +0x1c8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object5
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};


extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_142d79ea8[];
void AStarSearch_ctor(void*, void*, void*);
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);

void* CombatNavmeshSearch_ctor(CombatNavmeshSearch* apThis, void* apBuilder, Object2* arspRequest)
{
    StackObj20 tmp;
    StackObj30 tmp2;
    AStarSearch_ctor(apThis, apBuilder, arspRequest);
    apThis->pBuilder = apBuilder;
    (&apThis->m0)[0] = DAT_142d79ea8;
    apThis->m170 = arspRequest->m0;
    if (arspRequest->m0 != 0)
    {
        _InterlockedIncrement((long*)&arspRequest->m0->m8);
    }
    BSTArrayHeapAllocator_ctor(&apThis->m178);
    Object4* sub = (Object4*)&apThis->m178;
    BSTArrayBase_ctor(&sub->m10);
    tmp.m0 = DAT_142c4a948;
    tmp.m8 = sub;
    BSTArrayBase_InitialReserve(&sub->m10, &tmp, 0x28 - 8, 0x28);
    BSTArrayHeapAllocator_ctor(&apThis->m190);
    Object5* sub2 = (Object5*)&apThis->m190;
    BSTArrayBase_ctor(&sub2->m10);
    tmp2.m0 = DAT_142c4a948;
    tmp2.m8 = sub2;
    BSTArrayBase_InitialReserve(&sub2->m10, &tmp2, 0x18 + 8, 0x18);
    BSTArrayHeapAllocator_ctor(&apThis->m1a8);
    BSTArrayBase_ctor(&apThis->m1b8);
    apThis->pAlternateGoalNode = 0;
    apThis->m1c8 = 0;
    return apThis;
}
}   // namespace f4m_1411e6950

// @f4 0x1411e6a50
// CombatNavmeshSearch::GetOrAddNode   combatpathbuilder.cpp:234
namespace f4m_1411e6a60 {
// src: PDB 1.10.155
struct BSNavmesh
{
	virtual ~BSNavmesh();
	virtual unsigned int QNavmeshID();
};

// src: PDB 1.10.155
struct __declspec(align(8)) BSFastNavmeshTriHandle
{
	BSNavmesh* pNavMesh;
	unsigned __int16 usTriangle;
};

// src: PDB 1.10.155
struct __declspec(align(8)) BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
};

// src: PDB 1.10.155
struct BSFastNavmeshEdgeHandle;

// src: PDB 1.10.155
struct CombatNavmeshSearchNode : BSFastNavmeshTriLocation
{
	float fDistance;
	unsigned __int16 usUserData;
	unsigned __int8 ucGoalIndex;
	unsigned __int8 ucFlags;
};

// src: PDB 1.10.155
template <class T_NodeData, class T_LinkData>
struct AStarNode;

// src: PDB 1.10.155
struct CombatNavmeshSearch
{
	virtual void dtr_AStarSearch();
	virtual bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pNode, void* pConnections);
	virtual bool IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pNode);
	virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation* pLocation, float fCost);
	virtual void AddStartNodes(const void* pLocations);
	virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(const CombatNavmeshSearchNode* pNode, const BSFastNavmeshEdgeHandle* pLink, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pParentNode, float fCostMult);

	AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* GetOrAddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode, float afCostMult);
};

AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AStarSearch_GetAStarNode(CombatNavmeshSearch* pSearch, unsigned int uiKey);

AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearch::GetOrAddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode, float afCostMult)
{
	AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pResult = this->AddNode(&arNode, &arLink, apParentNode, afCostMult);
	if (pResult == nullptr)
	{
		unsigned int uiNavmeshID = arNode.pNavMesh->QNavmeshID();
		return AStarSearch_GetAStarNode(this, (uiNavmeshID << 16) | arNode.usTriangle);
	}
	return pResult;
}
}   // namespace f4m_1411e6a60

// @f4 0x1411e6ab0
// CombatNavmeshSearch::AddWaypoint   combatpathbuilder.cpp:244
namespace f4m_1411e6ac0 {
struct Placement {
    uint64_t target;
    uint16_t flags;
    uint16_t field_0a;
    uint32_t field_0c;
    float x;
    float y;
    float z;
    uint32_t field_1c;
    float scale;
    uint16_t group;
    uint8_t kind;
    uint8_t mode;
};

struct Record {
    char field_00[8];
    uint64_t target;
    uint16_t flags;
    char field_12[6];
    float x;
    float y;
    float z;
    char field_24[4];
    float scale;
    uint16_t group;
    uint8_t kind;
    uint8_t mode;
    uint64_t data;
    uint16_t dataFlags;
    char field_3a[6];
    uint32_t dataValue;
    char field_44[12];
    uint64_t extra;
};

struct PlacementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Owner {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual Record* Create(Placement* placement, float value);

    char field_08[0x1a0];
    PlacementArray placements;
};

void AStarSearch_ClearSearchData(Owner* owner);

Record* CombatNavmeshSearch_AddWaypoint(Owner* owner, Record* source)
{
    AStarSearch_ClearSearchData(owner);
    Placement placement;
    placement.target = source->target;
    placement.flags = source->flags;
    placement.x = source->x;
    placement.y = source->y;
    placement.z = source->z;
    placement.scale = source->scale;
    placement.group = source->group;
    placement.kind = source->kind;
    placement.mode = source->mode;
    Record* created = owner->Create(&placement, 0.0f);
    created->extra = source->extra;
    created->data = source->data;
    created->dataFlags = source->dataFlags;
    created->dataValue = source->dataValue;
    PlacementArray& array = owner->placements;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array.allocator);
    uint32_t index = array.base.AddUninitialized(functor, array.allocator.capacity, sizeof(Placement));
    if (index != 0xFFFFFFFF) {
        Placement* slot = &static_cast<Placement*>(array.allocator.data)[index];
        if (slot) {
            slot->target = placement.target;
            slot->flags = placement.flags;
            slot->x = placement.x;
            slot->y = placement.y;
            slot->z = placement.z;
            slot->scale = placement.scale;
            slot->group = placement.group;
            slot->kind = placement.kind;
            slot->mode = placement.mode;
        }
    }
    return created;
}
}   // namespace f4m_1411e6ac0

// @f4 0x1411e7370
// <lambda_4ec4e1701e0b4a2a9b00d01660272ed8>::operator()   combatpathbuilder.cpp:395
namespace f4m_1411e7380 {
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int GetID() const;
};

struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavMesh(arHandle.pNavMesh), usTriangle(arHandle.usTriangle) {}

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arLocation) : BSFastNavmeshTriHandle(arLocation)
    {
        Location.x = arLocation.Location.x;
        Location.y = arLocation.Location.y;
        Location.z = arLocation.Location.z;
    }

    NiPoint3 Location;
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum { kPreferredLocation = 4 };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arLocation), fDistance(0.0f), usUserData(0), ucGoalIndex(0),
          Flags(aFlags)
    {
    }

    unsigned int GetKey() const { return usTriangle | (pNavMesh->GetID() << 16); }

    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;
};

template <class NodeData, class Link>
class AStarNode;

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

struct BSPathingActorAttributes
{
    float fRadius;
};

class CombatPathingRequest
{
public:
    uint8_t pad000[0xc0];
    BSPathingActorAttributes ActorAttributes;
    uint8_t pad0c4[0x158 - 0xc4];
    CombatPathingSearchArea* spSearchArea;
};

extern float DAT_143724140;

template <class NodeData, class Link, int ConnectedCount>
class AStarSearch
{
public:
    typedef AStarNode<NodeData, Link> Node;

    virtual ~AStarSearch();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual Node* AddNode(const NodeData& arNode, const Link& arLink, Node* apParent, float afCost);

protected:
    Node* GetAStarNode(unsigned __int64 aiKey);

    uint8_t pad008[0x170 - 8];
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    // The lambda that adds a neighbouring triangle to the search.
    struct AddNeighbour
    {
        void lambda_4ec4e170_op_call(const BSFastNavmeshTriLocation& arLocation, const BSFastNavmeshEdgeHandle& arEdge) const;

        Node*& rpNode;
        CombatNavmeshSearch* pSearch;
    };

    bool IsPreferredLocation(const BSFastNavmeshTriLocation& arLocation) const
    {
        return spRequest->spSearchArea && spRequest->spSearchArea->CheckPreferredLocation(arLocation.Location, spRequest->ActorAttributes.fRadius);
    }

    Node* FindOrAddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arEdge, Node* apParent, float afCost)
    {
        Node* pNode = AddNode(arNode, arEdge, apParent, afCost);
        if (!pNode)
            pNode = GetAStarNode(arNode.GetKey());
        return pNode;
    }

    CombatPathingRequest* spRequest;
};

// <lambda_4ec4e1701e0b4a2a9b00d01660272ed8>::operator()
void CombatNavmeshSearch::AddNeighbour::lambda_4ec4e170_op_call(const BSFastNavmeshTriLocation& arLocation, const BSFastNavmeshEdgeHandle& arEdge) const
{
    const float fCost = DAT_143724140;
    rpNode = pSearch->FindOrAddNode(CombatNavmeshSearchNode(arLocation, pSearch->IsPreferredLocation(arLocation) ? CombatNavmeshSearchNode::kPreferredLocation : 0), arEdge, rpNode, fCost);
}
}   // namespace f4m_1411e7380

// @f4 0x1411e74a0
// <lambda_d0701c5c0bb3d527b728174819210830>::operator()   combatpathbuilder.cpp:585
namespace f4m_1411e74b0 {
uint64_t SortedFind_f(uint64_t);

uint32_t lambda_d0701c5c_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = SortedFind_f(value1);
    *reinterpret_cast<uint8_t*>(arg3) = static_cast<uint8_t>(static_cast<uint32_t>(callResult1) == 0xffffffffu);
    return 1;
}
}   // namespace f4m_1411e74b0

// @f4 0x1411e7ac0
// <lambda_a99c5b84d34366088be00b3b1ffbc473>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1411e7ad0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a99c5b84_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411e7ad0

// @f4 0x1411e7b40
// <lambda_08499a816ec98028e722419144d7755d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1411e7b50 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_08499a81_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411e7b50

// @f4 0x1411e7bd0
// <lambda_b23e4202dce799a4efa26710c49c639f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1411e7be0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_b23e4202_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1411e7be0

// @f4 0x1411e7bf0
// <lambda_b23e4202dce799a4efa26710c49c639f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1411e7c00 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_b23e4202(void* item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1411e7c00

// @f4 0x1411e7c40
// <lambda_2a56639ce79eb53556a0f5130f5ad66c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1411e7c50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2a56639c_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1411e7c50

// @f4 0x1411e7c90
// <lambda_2a56639ce79eb53556a0f5130f5ad66c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1411e7ca0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2a56639c(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1411e7ca0

// @f4 0x1411e7d20
// <lambda_f0cb45f3630aa90e9d45baeb2a49fa5c>::operator()   combatpathbuilder.inl:114
namespace f4m_1411e7d30 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a,float b,float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) { x=p.x; y=p.y; z=p.z; return *this; }
    NiPoint3& operator+=(const NiPoint3& p) { x+=p.x; y+=p.y; z+=p.z; return *this; }
    NiPoint3 operator+(const NiPoint3& p) const { return NiPoint3(x+p.x,y+p.y,z+p.z); }
    NiPoint3 operator-(const NiPoint3& p) const { return NiPoint3(x-p.x,y-p.y,z-p.z); }
    NiPoint3 operator*(float k) const { return NiPoint3(x*k,y*k,z*k); }
};
struct Triangle {
    unsigned short vertex[3], adjacent[3];
    unsigned flags, cover, extra;
};
class BSNavmesh {
public:
    void* vtable;
    void* parent;
    NiPoint3* vertices;
    unsigned vertexCapacity, vertexSize;
    void* triangleAllocator;
    Triangle* triangles;
    bool GetEdgeVertices(unsigned short,int,NiPoint3*,NiPoint3*);
    NiPoint3 Center(unsigned short index) const {
        const Triangle& t = triangles[index];
        NiPoint3 center = vertices[t.vertex[0]];
        center += vertices[t.vertex[1]];
        center += vertices[t.vertex[2]];
        return center * 0.333333f;
    }
};
class BSNavmeshMath {
public: static bool Find2DIntersection(const NiPoint3&,const NiPoint3&,const NiPoint3&,const NiPoint3&,NiPoint3*);
};
struct Edge { BSNavmesh* mesh; unsigned short triangle; unsigned edgeFlags; int edge; };
struct Location { BSNavmesh* mesh; unsigned short triangle; unsigned locationFlags; NiPoint3 point; };
extern const NiPoint3 NiPoint3_ZERO;
extern float DAT_1437240f8;
class Route;
void lambda_4ec4e170_op_call(Route*,const Location&,const Edge&);
struct PathVisitor {
    const Location& goal;
    bool& reached;
    const Location& start;
    Route& route;
    int& lastEdge;
    int lambda_f0cb45f3_op_call(const Edge& from,const Edge& to) const;
};
int PathVisitor::lambda_f0cb45f3_op_call(const Edge& from,const Edge& to) const {
    NiPoint3 ends[2];
    from.mesh->GetEdgeVertices(from.triangle,from.edge,&ends[0],&ends[1]);
    NiPoint3 crossing = NiPoint3_ZERO;
    NiPoint3 point;
    if (to.mesh == goal.mesh && to.triangle == goal.triangle) {
        point = goal.point;
        reached = true;
    } else {
        point = to.mesh->Center(to.triangle);
        if (BSNavmeshMath::Find2DIntersection(ends[0],ends[1],start.point,goal.point,&crossing))
            point = crossing + (point - crossing) * DAT_1437240f8;
    }
    Location next;
    next.mesh = to.mesh;
    next.triangle = to.triangle;
    next.point = point;
    lambda_4ec4e170_op_call(&route,next,from);
    lastEdge = to.edge;
    return reached ? 0 : 1;
}
}   // namespace f4m_1411e7d30

// @f4 0x1411e7f50
// BSScrapArray<BSFastNavmeshEdgeHandle>::BSScrapArray<BSFastNavmeshEdgeHandle><BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>   bsscraparray.inl:84
namespace f4m_1411e7f60 {
struct PathData;

void BSTArray_ctor(PathData* data);

// Path data that is set up by one helper.
struct PathData
{
    PathData* BSScrapArray_ctor();
};

// Initialises the object and returns it.
PathData* PathData::BSScrapArray_ctor()
{
    BSTArray_ctor(this);
    return this;
}
}   // namespace f4m_1411e7f60

// @f4 0x1411e7f70
// BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>::BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator><BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>   bstarray.inl:121
namespace f4m_1411e7f80 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class BSNavmesh;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1411e7f80Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown1411e7f80Functor& functor, uint32_t count, uint32_t itemSize);

// A triangle of a navmesh.  src: PC_PDB_2019 (layout)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}

    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// An edge of a navmesh triangle.  src: PC_PDB_2019 (layout)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

// A BSTArray of edge handles on the heap allocator.
class Unknown1411e7f80Source : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const BSFastNavmeshEdgeHandle* begin() const
    {
        const BSFastNavmeshEdgeHandle* first = nullptr;
        if (size) {
            first = static_cast<const BSFastNavmeshEdgeHandle*>(data);
        }
        return first;
    }
    const BSFastNavmeshEdgeHandle* end() const
    {
        const BSFastNavmeshEdgeHandle* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const BSFastNavmeshEdgeHandle*>(data) + size;
        }
        return last;
    }
};

// A BSTArray of edge handles on the scrap heap.
class Unknown1411e7f80 : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Builds the array as a copy of a heap array.  src: PC_PDB_2019 0x1411e7f80 (copy constructor)
    Unknown1411e7f80* BSTArray_ctor(const Unknown1411e7f80Source& aCopy);

    void InitialReserve(uint32_t count)
    {
        Unknown1411e7f80Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(BSFastNavmeshEdgeHandle));
    }

    void Add(const BSFastNavmeshEdgeHandle& item)
    {
        Unknown1411e7f80Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BSFastNavmeshEdgeHandle));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BSFastNavmeshEdgeHandle*>(pBuffer) + index) BSFastNavmeshEdgeHandle(item);
        }
    }
};

Unknown1411e7f80* Unknown1411e7f80::BSTArray_ctor(const Unknown1411e7f80Source& aCopy)
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(this);
    InitialReserve(aCopy.size);
    const BSFastNavmeshEdgeHandle* item = aCopy.begin();
    const BSFastNavmeshEdgeHandle* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_1411e7f80

// @f4 0x1411e8090
// BSScrapArray<BSFastNavmeshTriLocation>::BSScrapArray<BSFastNavmeshTriLocation><CombatNavmeshSearchNode,BSTArrayHeapAllocator>   bsscraparray.inl:84
namespace f4m_1411e80a0 {
void BSTArray_ctor_2(void* apThis);

void* BSScrapArray_ctor_2(void* apThis)
{
	BSTArray_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_1411e80a0

// @f4 0x1411e80b0
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator><CombatNavmeshSearchNode,BSTArrayHeapAllocator>   bstarray.inl:121
namespace f4m_1411e80c0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class BSNavmesh;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1411e80c0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown1411e80c0Functor& functor, uint32_t count, uint32_t itemSize);

// A point in space.  src: PC_PDB_2019 (layout)
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// A triangle of a navmesh.  src: PC_PDB_2019 (layout)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}

    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// A point on a navmesh triangle.  src: PC_PDB_2019 (layout)
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

// A node of a combat navmesh search.  src: PC_PDB_2019 (layout)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    int8_t Flags;
};

// A BSTArray of search nodes on the heap allocator.
class Unknown1411e80c0Source : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const CombatNavmeshSearchNode* begin() const
    {
        const CombatNavmeshSearchNode* first = nullptr;
        if (size) {
            first = static_cast<const CombatNavmeshSearchNode*>(data);
        }
        return first;
    }
    const CombatNavmeshSearchNode* end() const
    {
        const CombatNavmeshSearchNode* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const CombatNavmeshSearchNode*>(data) + size;
        }
        return last;
    }
};

// A BSTArray of navmesh locations on the scrap heap.
class Unknown1411e80c0 : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Builds the array from the locations of the search nodes.
    Unknown1411e80c0* BSTArray_ctor_2(const Unknown1411e80c0Source& aCopy);

    void InitialReserve(uint32_t count)
    {
        Unknown1411e80c0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(BSFastNavmeshTriLocation));
    }

    void Add(const BSFastNavmeshTriLocation& item)
    {
        Unknown1411e80c0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BSFastNavmeshTriLocation));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BSFastNavmeshTriLocation*>(pBuffer) + index) BSFastNavmeshTriLocation(item);
        }
    }
};

Unknown1411e80c0* Unknown1411e80c0::BSTArray_ctor_2(const Unknown1411e80c0Source& aCopy)
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(this);
    InitialReserve(aCopy.size);
    const CombatNavmeshSearchNode* node = aCopy.begin();
    const CombatNavmeshSearchNode* last = aCopy.end();
    for (; node != last; ++node) {
        Add(BSFastNavmeshTriLocation(*node));
    }
    return this;
}
}   // namespace f4m_1411e80c0

// @f4 0x1411e8200
// BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>::operator=<CombatPathingRequest>   bstsmartpointer.h:224
namespace f4m_1411e8210 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_op_assign(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace f4m_1411e8210

// @f4 0x1411e8250
// BSTArray<BSVirtualPathingNode,BSTSmallArrayHeapAllocator<112> >::Add<BSNavmeshInfo const *>   bstarray.inl:629
namespace f4m_1411e8260 {
// The owning object holds an inline-capable element array; bit 31 of `flags`
// selects inline storage at offset 8, otherwise offset 8 is a data pointer.
struct Target {
    uint32_t flags;                 // +0x00
    void* data;                     // +0x08
    uint32_t unk10, unk14, unk18, unk1c;
    uint32_t unk20, unk24, unk28, unk2c;
    uint32_t unk30, unk34, unk38, unk3c;
    uint32_t unk40, unk44, unk48, unk4c;
    uint32_t unk50, unk54, unk58, unk5c;
    uint32_t unk60, unk64, unk68, unk6c;
    uint32_t unk70, unk74;
    BSTArrayBase array;             // +0x78
};

// The two vtables used by the temporary allocator functor.
extern "C" {
extern void* DAT_142c543e0;         // BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>
extern void* DAT_142c496c8;         // BSTArrayBase::IAllocatorFunctor
void BSVirtualPathingNode_ctor(void* element, void* arg);
}

struct Functor {
    void* vtable;
    void* alloc;
};

uint32_t BSTArray_Add_2(Target* self, void* arg) {
    uint32_t index = self->flags & 0x7fffffffu;
    Functor functor;
    functor.vtable = &DAT_142c543e0;
    functor.alloc = self;
    uint32_t result = self->array.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), index, 0x38u);
    functor.vtable = &DAT_142c496c8;

    if (result != 0xffffffffu) {
        void* data = (self->flags & 0x80000000u) ? (char*)self + 8 : self->data;
        void* element = (char*)data + (size_t)result * 0x38u;
        if (element)
            BSVirtualPathingNode_ctor(element, arg);
    }
    return result;
}
}   // namespace f4m_1411e8260

// @f4 0x1411e82e0
// BSTArray<BSVirtualPathingNode,BSTSmallArrayHeapAllocator<112> >::Add<BSNavmeshInfo const *,NiPoint3,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> >   bstarray.inl:653
namespace f4m_1411e82f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    int m0;
    uint8_t pad4[0x74];
    unsigned char m78;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    virtual void* vf0(int);
    int m8;
};

struct Object4
{
    float m0;
    float m4;
    float m8;
};

struct StackObj30
{
    float m0;
    float m4;
    float m8;
};

struct StackObj40
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c543e0[];
void BSTArray_ConstructItems(Object*, int, int, void*, void*, void*);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

int BSTArray_Add_3(Object* apArg1, void* apArg2, Object4* apArg3, Object2* apArg4)
{
    StackObj40 tmp;
    void* tmp2;
    StackObj30 tmp3;
    int value = apArg1->m0;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c543e0;
    int result = BSTArrayBase_AddUninitialized(&apArg1->m78, &tmp, value & 0x7fffffff, 0x38);
    if (result != -1)
    {
        tmp2 = apArg4->m0;
        if (tmp2 != 0)
        {
            _InterlockedIncrement((long*)&apArg4->m0->m8);
        }
        float value4 = apArg3->m4;
        tmp3.m0 = apArg3->m0;
        float value5 = apArg3->m8;
        tmp3.m4 = value4;
        tmp3.m8 = value5;
        BSTArray_ConstructItems(apArg1, result, 1, apArg2, &tmp3, &tmp2);
    }
    Object3* value7 = apArg4->m0;
    if (value7 != 0)
    {
        if (_InterlockedDecrement((long*)&value7->m8) == 0)
        {
            value7->vf0(1);
        }
    }
    return result;
}
}   // namespace f4m_1411e82f0

// @f4 0x1411e83c0
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::Add<CombatNavmeshSearchNode>   bstarray.inl:629
namespace f4m_1411e83d0 {
class ScrapHeap;
class BSScrapArrayAllocator {public: ScrapHeap* pScrapHeap; void* pBuffer; unsigned int uiAllocSize;};
class BSNavmesh;
struct BSFastNavmeshTriHandle {
 BSNavmesh* pNavMesh; unsigned short usTriangle;
 BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& h):pNavMesh(h.pNavMesh),usTriangle(h.usTriangle) {}
};
class NiPoint3 {public:float x,y,z; NiPoint3(const NiPoint3& p):x(p.x),y(p.y),z(p.z) {}};
struct BSFastNavmeshTriLocation:BSFastNavmeshTriHandle {
 NiPoint3 Location;
 BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& p):BSFastNavmeshTriHandle(p),Location(p.Location) {}
};
template<class T>class CombatFlagsT {public:T bits;};
class CombatNavmeshSearchNode:public BSFastNavmeshTriLocation {public:float fDistance; unsigned short usUserData; unsigned char ucGoalIndex; CombatFlagsT<char> Flags;};
template<class T,class Allocator>class BSTArray:public Allocator,public BSTArrayBase {public:template<class A>unsigned int Add(A aP0);};
// src: PC_PDB_2019 0x1411e83d0
template<>template<>unsigned int BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::Add<CombatNavmeshSearchNode>(CombatNavmeshSearchNode aP0) {
 BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
 unsigned int index=AddUninitialized(allocator,uiAllocSize,sizeof(BSFastNavmeshTriLocation));
 if(index!=~0u) {
  CombatNavmeshSearchNode node(aP0);
  new(static_cast<BSFastNavmeshTriLocation*>(pBuffer)+index)BSFastNavmeshTriLocation(node);
 }
 return index;
}
}   // namespace f4m_1411e83d0

// @f4 0x1411e8450
// ArrayPartitionRecursive<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,ArrayQuickSortFunctor<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> >,BSScrapArrayAllocator>   bstarrayalg.inl:49
namespace f4m_1411e8460 {
class BSNavmesh;

// Reference-counting policy of BSTSmartPointer for objects that carry their own count.  src: PC_PDB_2019 (name)
struct BSTSmartPointerIntrusiveRefCount {
};

// An owning pointer: one object pointer, compared by address.  src: PC_PDB_2019 (name)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    operator T*() const { return pObject; }

    T* pObject;
};

// The engine's dynamic array: the allocator holds the buffer, BSTArrayBase the element count.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }
};

// Three-way comparison used by the array sort and sorted-search helpers: 1 when a > b, -1 when a < b, else 0.
// src: PC_PDB_2019 (name)
template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& a, const T& b) const {
        if (a > b) return 1;
        if (a < b) return -1;
        return 0;
    }
};

// Exchanges two 8-byte elements bit for bit, without copying them as objects.
template <class T>
inline void ArraySwap(T& arA, T& arB) {
    static_assert(sizeof(T) == sizeof(uint64_t), "ArraySwap exchanges 8-byte elements");
    uint64_t* pA = reinterpret_cast<uint64_t*>(&arA);
    uint64_t* pB = reinterpret_cast<uint64_t*>(&arB);
    uint64_t temp = *pA;
    *pA = *pB;
    *pB = temp;
}

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex,
                                     unsigned int aiHighIndex);

// One partition step of the array quicksort: moves the elements greater than the first one above it and returns the
// pivot's final index.
// src: PC_PDB_2019 0x1411e8460
template <>
unsigned int ArrayPartitionRecursive<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>,
                                     ArrayQuickSortFunctor<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> >,
                                     BSScrapArrayAllocator>(
    BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>& arArray,
    const ArrayQuickSortFunctor<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> >& arFunctor,
    unsigned int aiLowIndex, unsigned int aiHighIndex) {
    unsigned int low = aiLowIndex;
    unsigned int high = aiHighIndex;
    const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& pivot = arArray[aiLowIndex];
    while (low < high) {
        while (low < high && arFunctor(arArray[high], pivot) > 0) {
            --high;
        }
        while (low < high && arFunctor(arArray[low], pivot) <= 0) {
            ++low;
        }
        if (low < high) {
            ArraySwap(arArray[low], arArray[high]);
        }
    }
    ArraySwap(arArray[aiLowIndex], arArray[high]);
    return high;
}
}   // namespace f4m_1411e8460

// @f4 0x1411e8510
// ArrayQuickSortRecursive<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,ArrayQuickSortFunctor<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> >,BSScrapArrayAllocator>   bstarrayalg.inl:75
namespace f4m_1411e8520 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_f(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_1411e8520

// @f4 0x1411e85a0
// BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles,<lambda_f0cb45f3630aa90e9d45baeb2a49fa5c> >   bsnavmeshraycast.h:78
namespace f4m_1411e85b0 {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int BSNavmesh_FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool BSNavmesh_GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool BSNavmesh_ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE BSNavmesh_GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool BSNavmesh_GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool BSNavmeshMath_LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::BSNavmesh_GetMatchingEdge(edge, matchingEdge);
    }
};

// A lambda that decides edge by edge whether the ray may cross (its type has no name in C++).
struct EdgeFilterLambda_1411e85b0 {
    bool operator()(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return lambda_f0cb45f3_op_call(from, to, edgeType);
    }

    // the lambda's operator()  // src: modding community (Buffout 4 PDB)
    bool lambda_f0cb45f3_op_call(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType);
};

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    bool BSNavmeshRaycast_Cast(FindMatchingEdgeFunctorUseHandles& matchEdge, EdgeFilterLambda_1411e85b0& canTraverse,
                       BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
bool BSNavmeshRaycast::BSNavmeshRaycast_Cast(FindMatchingEdgeFunctorUseHandles& matchEdge,
                                     EdgeFilterLambda_1411e85b0& canTraverse, BSFastNavmeshEdgeLocation& result)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 position = start->location;
        NiPoint3 target = *end;
        BSFastNavmeshEdgeLocation current = *start;
        uint32_t steps = 0;
        do {
            current.edge = current.navmesh->BSNavmesh_FindExitEdge(current.triangle, position, target, current.location);
            if (current.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::BSNavmesh_GetEdgeType(current);
            BSFastNavmeshEdgeHandle next;
            success = matchEdge(current, next) && canTraverse(current, next, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeStart;
                NiPoint3 edgeEnd;
                success = next.navmesh->BSNavmesh_GetEdgeVertices(next.triangle, next.edge, &edgeStart, &edgeEnd);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::BSNavmeshMath_LineSegmentToLine2DIntersection(edgeStart, edgeEnd, position, target, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                position = edgeStart + (edgeEnd - edgeStart) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(next.navmesh->triangles.data)[next.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(next.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                position += (centre - position) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeEnd - edgeStart;
                NiPoint3 toTarget = target - position;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    target = position;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(current) = next;
        } while (current.edge != -1);

        result = current;
        if (success) {
            result.edge = -1;
            float z = target.z;
            current.navmesh->BSNavmesh_ComputeTriangleZForLocation(current.triangle, target, z);
            result.location.x = target.x;
            result.location.y = target.y;
            result.location.z = z;
        }
    }
    return success;
}
}   // namespace f4m_1411e85b0

// @f4 0x1411e8a20
// BSTBTreePolicy<unsigned __int64,AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTS   bstbtree.h:359
namespace f4m_1411e8a30 {
extern "C" void BSTBTreePolicy_ClearNode(void* a, void* b, void* c, uint8_t d);
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* self, void* node);

struct Cls_1411e8a30 {
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

extern "C" void BSTBTreePolicy_ClearEachImpl(Cls_1411e8a30* self, void* a2, uint8_t a3)
{
    BSTBTreePolicy_ClearNode(self, &self->unk08, a2, a3);
    if (a3 != 0) {
        void* node = self->unk10;
        if (node != nullptr) {
            do {
                void* cur = node;
                node = *reinterpret_cast<void**>(static_cast<uint8_t*>(node) + 0x540);
                BSTObjectArenaHeapAlloc_Deallocate(self, cur);
            } while (node != nullptr);
        }
    }
    self->unk00 = 0;
}
}   // namespace f4m_1411e8a30

// @f4 0x1411e8a80
// BSTBTreePolicy<unsigned __int64,AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTS   bstbtree.h:1145
namespace f4m_1411e8a90 {
// The tree node the sweep walks: the child links at 0x540 and the child count
// at 0x7E8.  src: reasoned name
struct TreeNode {
    char pad00[0x540];
    TreeNode* firstChild;  // +0x540
    char pad548[0x2A0];
    uint32_t childCount;   // +0x7E8
};

// The owner of the tree.  src: reasoned name
struct TreeOwner {
    uint32_t field00;   // +0x00
    uint32_t field04;   // +0x04
    char pad08[8];
    TreeNode* root;     // +0x10
};

// Puts the node back on the free list.  src: reasoned name
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(TreeOwner* self, TreeNode* node);

// Tears the tree down depth first, returning each node to the free list (or
// running the other teardown when the flag is set).  src: reasoned name
void BSTBTreePolicy_ClearNode(TreeOwner* self, TreeNode** slot, void* context, bool alternate)
{
    TreeNode* node = *slot;

    if (node != NULL)
    {
        uint32_t count = node->childCount;
        if (count != 0)
        {
            TreeNode** child = &node->firstChild;
            uint32_t remaining = count;
            do
            {
                BSTBTreePolicy_ClearNode(self, child, context, alternate);
                ++child;
            } while (--remaining);

            BSTBTreePolicy_ClearNode(self, child, context, alternate);
        }

        if (alternate)
        {
            BSTObjectArenaHeapAlloc_Deallocate(self, node);
            self->field04 -= 0x54;
        }
        else
        {
            node->firstChild = self->root;
            node->childCount = 0;
            self->root = node;
        }
    }

    *slot = NULL;
}
}   // namespace f4m_1411e8a90

// @f4 0x1411e8d20
// BSTArray<BSNavmeshEdgeLocation,BSTArrayHeapAllocator>::ConstructItems<BSNavmeshEdgeLocation const &>   bstarray.inl:1352
namespace f4m_1411e8d30 {
class BSNavmeshInfo;
struct BSNavmeshTriangleHandle {
    const BSNavmeshInfo* meshInfo;
    unsigned short triangle;
    BSNavmeshTriangleHandle(const BSNavmeshTriangleHandle& rhs)
        : meshInfo(rhs.meshInfo), triangle(rhs.triangle) {}
};

struct BSNavmeshEdgeHandle {
    BSNavmeshTriangleHandle triangle;
    int edge;
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};

struct BSNavmeshEdgeLocation {
    BSNavmeshEdgeHandle edge;
    NiPoint3 location;

};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned, unsigned, P);
};

template<> template<>
// src: PC_PDB_2019 0x1411e8d30
void BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::ConstructItems<const BSNavmeshEdgeLocation&>(
    unsigned aiStartIndex, unsigned aiCount, const BSNavmeshEdgeLocation& aP0) {
    BSNavmeshEdgeLocation* next = static_cast<BSNavmeshEdgeLocation*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSNavmeshEdgeLocation(aP0);
}
}   // namespace f4m_1411e8d30

// @f4 0x1411e8e90
// BSTArray<BSVirtualPathingNode,BSTSmallArrayHeapAllocator<112> >::ConstructItems<BSNavmeshInfo const *>   bstarray.inl:1352
namespace f4m_1411e8ea0 {
extern "C" void BSVirtualPathingNode_ctor(void* self, void* src);

struct Cls_1411e8ea0 {
    uint32_t flags;
    uint32_t pad04;
    void* data;
};

extern "C" void BSTArray_ConstructItems_2(Cls_1411e8ea0* self, uint32_t index, uint32_t count, void* src)
{
    void* base;
    if (self->flags & 0x80000000U) {
        base = &self->data;
    } else {
        base = self->data;
    }
    uint8_t* item = static_cast<uint8_t*>(base) + static_cast<uint64_t>(index) * 0x38;
    if (count != 0) {
        uint64_t n = count;
        do {
            if (item != nullptr) {
                BSVirtualPathingNode_ctor(item, src);
            }
            item += 0x38;
            --n;
        } while (n != 0);
    }
}
}   // namespace f4m_1411e8ea0

// @f4 0x1411e8ef0
// BSTArray<BSVirtualPathingNode,BSTSmallArrayHeapAllocator<112> >::ConstructItems<BSNavmeshInfo const *,NiPoint3,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> >   bstarray.inl:1380
namespace f4m_1411e8f00 {
class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    volatile long refCount;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    BSTSmartPointer(const BSTSmartPointer&);
    ~BSTSmartPointer() {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};
typedef BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> DoorPointer;

class BSNavmeshInfo;
class BSVirtualPathingNode;
extern void BSVirtualPathingNode_ctor_2(BSVirtualPathingNode*, const BSNavmeshInfo*, const NiPoint3&, const DoorPointer&) throw();

class BSVirtualPathingNode {
    BSPathingLocation Location;
    void* spActionAtNode;
public:
    BSVirtualPathingNode(const BSNavmeshInfo* info, const NiPoint3& point, const DoorPointer& door) {
        BSVirtualPathingNode_ctor_2(this, info, point, door);
    }
};

template <unsigned Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return (capacity & 0x80000000u) ? local : heap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class P0, class P1, class P2>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2);
};

template <> template <>
// src: PC_PDB_2019 0x1411e8f00
void BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> >::ConstructItems<const BSNavmeshInfo*, NiPoint3, DoorPointer>(unsigned aiStartIndex, unsigned aiCount, const BSNavmeshInfo* aP0, NiPoint3 aP1, DoorPointer aP2)
{
    BSVirtualPathingNode* next = static_cast<BSVirtualPathingNode*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSVirtualPathingNode(aP0, aP1, aP2);
}
}   // namespace f4m_1411e8f00

// @f4 0x1411e8fa0
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::ConstructItems<CombatNavmeshSearchNode>   bstarray.inl:1352
namespace f4m_1411e8fb0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

class BSNavmesh;
struct BSFastNavmeshTriHandle {
    const BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other)
        : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
    unsigned __int64 searchData;
};

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x1411e8fb0
void BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::ConstructItems<CombatNavmeshSearchNode>(
    unsigned aiStartIndex, unsigned aiCount, CombatNavmeshSearchNode aP0)
{
    BSFastNavmeshTriLocation* next = static_cast<BSFastNavmeshTriLocation*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFastNavmeshTriLocation(aP0);
}
}   // namespace f4m_1411e8fb0

// @f4 0x1411e90e0
// BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>::CopyTo<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_1411e90f0 {
class BSNavmeshInfo;

// A navmesh and one of its triangles.
struct BSNavmeshTriangleHandle
{
    const BSNavmeshInfo* pNavmeshInfo;
    uint16_t usTriangle;
};

// A triangle handle and one of the triangle's edges.
struct BSFastNavmeshEdgeHandle : public BSNavmeshTriangleHandle
{
    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& arRHS)
    {
        pNavmeshInfo = arRHS.pNavmeshInfo;
        usTriangle = arRHS.usTriangle;
        uiEdge = arRHS.uiEdge;
        return *this;
    }

    uint32_t uiEdge;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1411e90f0
template <>
template <>
bool BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::CopyTo<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>(BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray[uiIndex++] = *it;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSFastNavmeshEdgeHandle))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = *it;
                else
                    arDestArray.Add(*it);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1411e90f0

// @f4 0x1411e9220
// BSTArray<BSNavmeshEdgeLocation,BSScrapArrayAllocator>::CopyTo<BSNavmeshEdgeLocation,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_1411e9230 {
struct NavPoint
{
    NavPoint& operator=(const NavPoint& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

struct BSNavmeshEdgeLocation
{
    void* pNavmesh;
    uint16_t usTriangle;
    __declspec(align(8)) uint32_t unk10;
    __declspec(align(8)) NavPoint kPoint;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1411e9230
template <>
template <>
bool BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>::CopyTo<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>(BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSNavmeshEdgeLocation)))
        {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1411e9230

// @f4 0x1411e93d0
// BSTArray<BSPathingNode,BSScrapArrayAllocator>::CopyTo<BSPathingNode,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_1411e93e0 {
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 BSIntrusiveRefCounted
struct BSIntrusiveRefCounted {
    uint32_t IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;
};

// src: PC_PDB_2019 MovementMessage
class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage();
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        if (arRHS.pPtr != pPtr) {
            T* pOld = pPtr;
            T* pNew = arRHS.pPtr;
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }

    T* pPtr;
};

class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation& arRHS);

    unsigned char Data[0x30];
};

inline void AssignPoint(NiPoint3& arDest, const NiPoint3& arSource)
{
    arDest.x = arSource.x;
    arDest.y = arSource.y;
    arDest.z = arSource.z;
}

class BSPathingNode {
public:
    BSPathingNode& operator=(const BSPathingNode& arRHS)
    {
        Location = arRHS.Location;
        spActionAtNode = arRHS.spActionAtNode;
        AssignPoint(Tangent, arRHS.Tangent);
        return *this;
    }

    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;
    NiPoint3 Tangent;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apEntry) : pEntry(apEntry) {}

        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arRhs) const { return pEntry != arRhs.pEntry; }

        const T* pEntry;
    };

    const_iterator begin() const
    {
        const T* first = 0;
        if (size)
            first = static_cast<const T*>(this->data);
        return const_iterator(first);
    }

    const_iterator end() const
    {
        const T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<const T*>(this->data) + size;
        return const_iterator(last);
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1411e93e0 (same source as the verified sibling 0x1411e95c0, instantiated for the scrap-array source)
template <>
template <>
bool BSTArray<BSPathingNode, BSScrapArrayAllocator>::CopyTo<BSPathingNode, BSTArrayHeapAllocator>(BSTArray<BSPathingNode, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (const BSPathingNode& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size
            || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPathingNode)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (const BSPathingNode& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1411e93e0

// @f4 0x1411e95b0
// BSTArray<BSPathingNode,BSTArrayHeapAllocator>::CopyTo<BSPathingNode,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_1411e95c0 {
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 BSIntrusiveRefCounted
struct BSIntrusiveRefCounted {
    uint32_t IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;
};

// src: PC_PDB_2019 MovementMessage
class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage();
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        if (arRHS.pPtr != pPtr) {
            T* pOld = pPtr;
            T* pNew = arRHS.pPtr;
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }

    T* pPtr;
};

class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation& arRHS);

    unsigned char Data[0x30];
};

inline void AssignPoint(NiPoint3& arDest, const NiPoint3& arSource)
{
    arDest.x = arSource.x;
    arDest.y = arSource.y;
    arDest.z = arSource.z;
}

class BSPathingNode {
public:
    BSPathingNode& operator=(const BSPathingNode& arRHS)
    {
        Location = arRHS.Location;
        spActionAtNode = arRHS.spActionAtNode;
        AssignPoint(Tangent, arRHS.Tangent);
        return *this;
    }

    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;
    NiPoint3 Tangent;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apEntry) : pEntry(apEntry) {}

        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arRhs) const { return pEntry != arRhs.pEntry; }

        const T* pEntry;
    };

    const_iterator begin() const
    {
        const T* first = 0;
        if (size)
            first = static_cast<const T*>(this->data);
        return const_iterator(first);
    }

    const_iterator end() const
    {
        const T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<const T*>(this->data) + size;
        return const_iterator(last);
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1411e95c0
template <>
template <>
bool BSTArray<BSPathingNode, BSTArrayHeapAllocator>::CopyTo<BSPathingNode, BSTArrayHeapAllocator>(BSTArray<BSPathingNode, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (const BSPathingNode& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size
            || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPathingNode)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (const BSPathingNode& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1411e95c0

// @f4 0x1411e99c0
// FindFirstGreaterEqualSorted<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,ArrayQuickSortFunctor<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> >,BSScrapArrayAllocator,BSTSma   bstarrayalg.inl:210
namespace f4m_1411e99d0 {
class ScrapHeap;

// The block of a BSTArray that lives on a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* m_pHeap;
    void* m_pData;
    uint32_t m_uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->m_pData)[auiIndex]; }
};

template<class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& left, const T& right) const { return right > left; }
};
// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x1411e99d0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class BSNavmesh;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy>
class BSTSmartPointer {
public:
    T* pPtr;
    bool operator>(const BSTSmartPointer& other) const { return pPtr > other.pPtr; }
};
typedef BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> SearchKey;
typedef ArrayQuickSortFunctor<SearchKey> CompareKeys;
template unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSScrapArrayAllocator, SearchKey>(
    const BSTArray<SearchKey, BSScrapArrayAllocator>&, const SearchKey&, const CompareKeys&, bool&);
}   // namespace f4m_1411e99d0

// @f4 0x1411e9a60
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::ForEach<<lambda_132c96cd47b956d4cf1e72a6d351f4eb> >   bstarray.h:712
namespace f4m_1411e9a70 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_132c96cd47b956d4cf1e72a6d351f4eb_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest132c96cd47b956d4cf1e72a6d351f4eb {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit != shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_132c96cd47b956d4cf1e72a6d351f4eb_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach<ShapeTest132c96cd47b956d4cf1e72a6d351f4eb>(ShapeTest132c96cd47b956d4cf1e72a6d351f4eb& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1411e9a70

// @f4 0x1411e9b30
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::ForEach<<lambda_1d2006d3e4fea93921697ac88e95cb47> >   bstarray.h:712
namespace f4m_1411e9b40 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_1d2006d3e4fea93921697ac88e95cb47_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest1d2006d3e4fea93921697ac88e95cb47 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_1d2006d3e4fea93921697ac88e95cb47_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_2(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_2<ShapeTest1d2006d3e4fea93921697ac88e95cb47>(ShapeTest1d2006d3e4fea93921697ac88e95cb47& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1411e9b40

// @f4 0x1411e9c00
// CombatPathBuilderUtilities::ForEachNavmeshEdgeLocation<<lambda_4ec4e1701e0b4a2a9b00d01660272ed8> >   combatpathbuilder.inl:104
namespace f4m_1411e9c10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    unsigned short m8;
    uint8_t pada[0x6];
    float m10;
    float m14;
    float m18;
};

struct Object2
{
    void* m0;
    unsigned short m8;
    uint8_t pada[0x6];
    unsigned char m10;
};

struct Object3
{
    int m0;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

struct StackObj30
{
    void* m0;
    unsigned short m8;
    uint8_t pada[0x6];
    int m10;
    uint8_t pad14[0x4];
    float m18;
    float m1c;
    float m20;
};

struct StackObj58
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
};

extern "C" void BSNavmeshRaycast_Cast(void*, void*, void*, void*);

unsigned char CombatPathBuilderUtilities_ForEachNavmeshEdgeLocation(Object* apArg1, Object2* apArg2, Object3* apArg3, void* apArg4)
{
    unsigned char tmp;
    StackObj58 tmp2;
    StackObj30 tmp3;
    StackObj20 tmp4;
    int tmp5;
    unsigned short value = apArg1->m8;
    tmp = 0;
    if (value != apArg2->m8)
    {
        goto rest;
    }
    if ((void*)apArg1->m0 != (void*)apArg2->m0)
    {
        goto rest;
    }
    return true;
rest:
    float value2 = apArg1->m10;
    float value3 = apArg1->m14;
    tmp2.m8 = &tmp;
    void* value4 = apArg1->m0;
    tmp2.m0 = apArg2;
    tmp3.m18 = value2;
    float value5 = apArg1->m18;
    tmp3.m1c = value3;
    tmp3.m0 = value4;
    int value6 = apArg3->m0;
    tmp2.m10 = apArg1;
    tmp3.m20 = value5;
    tmp3.m10 = value6;
    tmp2.m18 = apArg4;
    tmp4.m0 = &tmp3;
    tmp2.m20 = apArg3;
    tmp4.m8 = &apArg2->m10;
    tmp3.m8 = value;
    BSNavmeshRaycast_Cast(&tmp4, &tmp5, &tmp2, &tmp3);
    return tmp;
}
}   // namespace f4m_1411e9c10

// @f4 0x1411ea010
// QuickSort<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,ArrayQuickSortFunctor<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> >,BSScrapArrayAllocator>   bstarrayalg.inl:99
namespace f4m_1411ea020 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_f(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_f(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_f(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_1411ea020

// @f4 0x1411ea090
// QuickSort<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>   bstarrayalg.inl:107
namespace f4m_1411ea0a0 {
// The empty ordering functor passed by address.  src: reasoned name
struct Less {};

// An array sorted in place; the element count sits at +0x18.  src: reasoned name
struct SortedArray {
    char unknown000[0x18];
    uint32_t size;

    void QuickSort_2();
};

uint32_t ArrayPartitionRecursive_f(SortedArray* array, Less* less, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortedArray* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(SortedArray* array, Compare* compare)
{
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = ArrayPartitionRecursive_f(array, compare, 0, high);
            if (0 < pivot)
                ArrayQuickSortRecursive_f(array, compare, 0, pivot - 1);
            if (pivot < array->size - 1)
                ArrayQuickSortRecursive_f(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void SortedArray::QuickSort_2()
{
    SortAll(this, &Less());
}
}   // namespace f4m_1411ea0a0

// @f4 0x1411ea110
// SortedFind<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,ArrayQuickSortFunctor<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> >,BSScrapArrayAllocator,BSTSmartPointer<BSNavme   bstarrayalg.inl:372
namespace f4m_1411ea120 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class BSNavmeshInfo;

struct NavmeshInfoArray
{
    void* allocatorState;
    BSNavmeshInfo const** data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
    uint32_t pad1C;
};

struct NavmeshInfoCompareFunctor
{
    int32_t operator()(BSNavmeshInfo const* const& a, BSNavmeshInfo const* const& b) const
    {
        if (a > b)
            return 1;
        if (b <= a)
            return 0;
        return -1;
    }
};

// SortedFind<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,ArrayQuickSortFunctor<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> >,BSScr in the 2019 PC symbols; placeholder name kept (template: SortedFind<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,ArrayQuickSortFunctor<BSTSmartPointer<B)
uint32_t SortedFind_2(const NavmeshInfoArray& arArray, BSNavmeshInfo const* const& arValue,
                       const NavmeshInfoCompareFunctor& arFunctor)
{
    bool found = false;
    uint32_t index = 0xFFFFFFFF;
    int32_t low = 0;

    if (arArray.size == 0)
    {
        index = 0;
    }
    else
    {
        int32_t high = static_cast<int32_t>(arArray.size) - 1;
        while (low <= high && index == 0xFFFFFFFF)
        {
            int32_t mid = low + ((high - low) >> 1);
            int32_t cmp = arFunctor(arValue, arArray.data[static_cast<uint32_t>(mid)]);
            if (cmp > 0)
            {
                low = mid + 1;
            }
            else if (cmp == 0)
            {
                index = static_cast<uint32_t>(mid);
                found = true;
            }
            else
            {
                high = mid - 1;
            }
        }
        if (index == 0xFFFFFFFF)
        {
            index = static_cast<uint32_t>(low);
        }
    }

    return found ? index : 0xFFFFFFFF;
}
}   // namespace f4m_1411ea120

// @f4 0x1411ea1b0
// SortedFind<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>   bstarrayalg.inl:381
namespace f4m_1411ea1c0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class BSNavmeshInfo;

struct NavmeshInfoArray_1411ea1c0
{
    void* allocatorState;
    BSNavmeshInfo const** data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
    uint32_t pad1C;
};

struct NavmeshInfoCompareFunctor_1411ea1c0
{
    int32_t operator()(BSNavmeshInfo const* const& a, BSNavmeshInfo const* const& b) const
    {
        if (a > b)
            return 1;
        if (b <= a)
            return 0;
        return -1;
    }
};

// SortedFind<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator> in the 2019 PC symbols; placeholder name kept (template: SortedFind<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>)
uint32_t SortedFind_f(const NavmeshInfoArray_1411ea1c0& arArray, BSNavmeshInfo const* const& arValue,
                       const NavmeshInfoCompareFunctor_1411ea1c0& arFunctor)
{
    bool found = false;
    uint32_t index = 0xFFFFFFFF;
    int32_t low = 0;

    if (arArray.size == 0)
    {
        index = 0;
    }
    else
    {
        int32_t high = static_cast<int32_t>(arArray.size) - 1;
        while (low <= high && index == 0xFFFFFFFF)
        {
            int32_t mid = low + ((high - low) >> 1);
            int32_t cmp = arFunctor(arValue, arArray.data[static_cast<uint32_t>(mid)]);
            if (cmp > 0)
            {
                low = mid + 1;
            }
            else if (cmp == 0)
            {
                index = static_cast<uint32_t>(mid);
                found = true;
            }
            else
            {
                high = mid - 1;
            }
        }
        if (index == 0xFFFFFFFF)
        {
            index = static_cast<uint32_t>(low);
        }
    }

    return found ? index : 0xFFFFFFFF;
}
}   // namespace f4m_1411ea1c0

// @f4 0x1411ea270
// AStarQueue<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>::AStarQueue<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>   astarqueue.h:77
namespace f4m_1411ea280 {
// Sets the first float to -1 and clears the 0xA0 bytes after it (from +0x8); returns the object.
char* AStarQueue_ctor(char* object)
{
    *reinterpret_cast<float*>(object) = -1.0f;
    memset(object + 8, 0, 0xA0);
    return object;
}
}   // namespace f4m_1411ea280

// @f4 0x1411ea2a0
// AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3>::AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3>   astarsearch.h:281
namespace f4m_1411ea2b0 {
class BSNavmesh;

struct BSFastNavmeshTriHandle {
    BSNavmesh* mesh;
    unsigned short triangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriHandle handle;
    NiPoint3 point;
};

class CombatNavmeshSearchNode {
    BSFastNavmeshTriLocation location;
    float cost;
    unsigned short index;
    unsigned char edge;
    unsigned char flags;
};

template <class Node, class Edge>
class AStarNode {
    float cost;
    float heuristic;
    Node data;
    Edge parentLink;
    uint64_t key;
    AStarNode* parent;
    AStarNode** prev;
    AStarNode* next;
};

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    unsigned int refCount;
};

struct BSTObjectArenaHeapAlloc {
    void* Allocate(unsigned int size) const;
};

template <class T, class Allocator, unsigned int PageCapacity>
class __declspec(align(16)) BSTObjectArena : public Allocator {
    struct Page {
        T items[PageCapacity];
        Page* next;
    };

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* nextItem;
    Page* currentPage;
    unsigned int count;

public:
    BSTObjectArena() : head(nullptr), tailLink(&head), tail(nullptr), freePages(nullptr), nextItem(nullptr), currentPage(nullptr), count(0) {}
};

template <class Entry, class Allocator, unsigned int PageBytes>
class BSTBTreeStorage : private Allocator {
    struct Node;
    enum { Capacity = (PageBytes - sizeof(Node*) - sizeof(uint64_t)) / (sizeof(Entry) + sizeof(Node*)) };

    struct Node {
        Entry entries[Capacity];
        Node* children[Capacity + 1];
        unsigned int count;
    };

    unsigned int count;
    unsigned int nodeCapacity;
    Node* root;
    Node* freeNodes;

public:
    BSTBTreeStorage() : count(0), nodeCapacity(Capacity), root(nullptr), freeNodes(nullptr)
    {
        Node* node = static_cast<Node*>(this->Allocate(PageBytes));
        node->count = 0;
        node->children[0] = nullptr;
        root = node;
    }
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

template <unsigned int LocalBytes>
class BSTSmallArrayHeapAllocator {
    unsigned int capacityAndLocalFlag;
    union {
        void* heap;
        unsigned char local[LocalBytes];
    };

public:
    BSTSmallArrayHeapAllocator() : capacityAndLocalFlag(0x80000000u) {}
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
};

template <class Node, class Edge, unsigned int MaxLinks>
class AStarSearch : public BSIntrusiveRefCounted {
    typedef AStarNode<Node, Edge> SearchNode;

    struct MapEntry {
        uint64_t key;
        SearchNode* node;
    };

    BSTObjectArena<SearchNode, BSTObjectArenaHeapAlloc, 512> nodes;
    BSTBTreeStorage<MapEntry, BSTObjectArenaHeapAlloc, 2048> keyedNodes;
    float bestCost;
    struct OpenQueue {
        SearchNode* buckets[20];
        SearchNode* head;
        SearchNode* tail;

        OpenQueue()
        {
            memset(buckets, 0, sizeof(buckets));
            head = nullptr;
            tail = nullptr;
        }
    } open;
    SearchNode* fallbackNode;
    int64_t searchStartedAt;
    int64_t searchTimeBudget;
    BSTArray<SearchNode*, BSTSmallArrayHeapAllocator<MaxLinks * sizeof(SearchNode*)> > neighbors;
    bool runningOnTaskletThread;

public:
    AStarSearch();
    virtual ~AStarSearch();
    virtual bool IsGoalNode(const SearchNode* node) = 0;
    virtual void GetNodeLinks(const SearchNode* node) = 0;
};

// src: PC_PDB_2019 0x1411ea2b0
template <>
AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AStarSearch()
    : bestCost(-1.0f), fallbackNode(nullptr), searchStartedAt(0), searchTimeBudget(0), runningOnTaskletThread(false)
{
}
}   // namespace f4m_1411ea2b0

// @f4 0x1411ea380
// BSScrapArray<BSFastNavmeshTriLocation>::BSScrapArray<BSFastNavmeshTriLocation>   bsscraparray.inl:23
namespace f4m_1411ea390 {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_ctor_3(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_1411ea390

// @f4 0x1411ea3b0
// BSScrapArray<BSNavmeshEdgeLocation>::BSScrapArray<BSNavmeshEdgeLocation>   bsscraparray.inl:23
namespace f4m_1411ea3c0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSScrapArray_ctor_4(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1411ea3c0

// @f4 0x1411ea3e0
// BSScrapArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> >::BSScrapArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> >   bsscraparray.inl:23
namespace f4m_1411ea3f0 {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_ctor_5(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_1411ea3f0

// @f4 0x1411ea410
// BSScrapArray<BSPathingNode>::BSScrapArray<BSPathingNode>   bsscraparray.inl:23
namespace f4m_1411ea420 {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_ctor_6(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_1411ea420

// @f4 0x1411ea440
// BSTArray<AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> *,BSTSmallArrayHeapAllocator<24> >::BSTArray<AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> *,BSTSmallArrayHeapAllocator   bstarray.inl:43
namespace f4m_1411ea450 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_3(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_1411ea450

// @f4 0x1411ea470
// BSTArray<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>::BSTArray<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_1411ea480 {
struct Object;
struct Localm18;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

struct Localm18
{
	void** pVtable;
	Object* p8;
};

extern void* DAT_142c4a948[];
void BSTArrayHeapAllocator_ctor();
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, unsigned int, unsigned int);

Object* BSTArray_ctor_4(Object* apThis, unsigned int auiArg1)
{
	Localm18 kLocalm18;
	BSTArrayHeapAllocator_ctor();
	BSTArrayBase_ctor(&apThis->k10);
	kLocalm18.pVtable = DAT_142c4a948;
	kLocalm18.p8 = apThis;
	BSTArrayBase_InitialReserve(&apThis->k10, &kLocalm18, (unsigned int)auiArg1, 0x18);
	return apThis;
}
}   // namespace f4m_1411ea480

// @f4 0x1411ea4d0
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1411ea4e0 {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_ctor_5(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_1411ea4e0

// @f4 0x1411ea500
// BSTArray<BSNavmeshEdgeLocation,BSScrapArrayAllocator>::BSTArray<BSNavmeshEdgeLocation,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1411ea510 {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_ctor_6(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_1411ea510

// @f4 0x1411ea530
// BSTArray<BSNavmeshEdgeLocation,BSTArrayHeapAllocator>::BSTArray<BSNavmeshEdgeLocation,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1411ea540 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_7: construct the array allocator and base, then return it.
void* BSTArray_ctor_7(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1411ea540

// @f4 0x1411ea550
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1411ea560 {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_ctor_8(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_1411ea560

// @f4 0x1411ea580
// BSTArray<BSPathingNode,BSScrapArrayAllocator>::BSTArray<BSPathingNode,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1411ea590 {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_ctor_9(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_1411ea590

// @f4 0x1411ea5b0
// BSTArray<BSPathingNode,BSTArrayHeapAllocator>::BSTArray<BSPathingNode,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1411ea5c0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_10: construct the array allocator and base, then return it.
void* BSTArray_ctor_10(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1411ea5c0

// @f4 0x1411ea5d0
// BSTArray<CombatNavmeshSearchNode,BSTArrayHeapAllocator>::BSTArray<CombatNavmeshSearchNode,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_1411ea5e0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// An array of 40-byte elements: heap allocator followed by the shared base.
struct BSTArray40 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: reasoned name (array constructor that reserves an initial capacity of 40-byte elements)
BSTArray40* BSTArray40_ConstructWithCapacity(BSTArray40* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, capacity, 0x28);
    return array;
}
}   // namespace f4m_1411ea5e0

// @f4 0x1411ea630
// BSTArray<CombatNavmeshSearchNode,BSTArrayHeapAllocator>::BSTArray<CombatNavmeshSearchNode,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1411ea640 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_11: construct the array allocator and base, then return it.
void* BSTArray_ctor_11(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1411ea640

// @f4 0x1411ea680
// BSTBTree<unsigned __int64,AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> *,AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::BSTBTre   bstbtree.h:1212
namespace f4m_1411ea690 {
inline void* operator new(size_t, void* p) throw() { return p; }
struct Block_1411ea690 {
    char pad0[0x540];
    uint64_t f540;
    char pad1[0x7e8 - 0x548];
    uint32_t f7e8;
};
struct Arr_1411ea690 {
    uint32_t size;
    uint32_t cap;
    Block_1411ea690* data;
    uint64_t f18;
    Arr_1411ea690() throw() : cap(0x54), size(0), data(0), f18(0) {}
    Block_1411ea690* BSTObjectArenaHeapAlloc_Allocate(uint32_t n) throw();
};
struct Obj_1411ea690 {
    uint64_t f0;
    Arr_1411ea690 arr;
};
Obj_1411ea690* BSTBTree_ctor(Obj_1411ea690* self)
{
Arr_1411ea690* a = &self->arr; a->cap = 0x54; a->size = 0; a->data = 0; a->f18 = 0; Block_1411ea690* b = a->BSTObjectArenaHeapAlloc_Allocate(0x800); b->f7e8 = 0; b->f540 = 0; a->data = b; return self;
}
}   // namespace f4m_1411ea690

// @f4 0x1411ea6e0
// BSTBTreePolicy<unsigned __int64,AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> *,AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::B   bstbtree.h:212
namespace f4m_1411ea6f0 {
struct Allocated
{
    uint8_t unknown000[0x540];
    uint64_t unknown540;
    uint8_t unknown548[0x2a0];
    uint32_t unknown7e8;
};

struct Object
{
    uint32_t unknown000;
    uint32_t unknown004;
    void* unknown008;
    void* unknown010;
};

Allocated* BSTObjectArenaHeapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTreePolicy_ctor(Object* object)
{
    object->unknown000 = 0;
    object->unknown008 = nullptr;
    object->unknown010 = nullptr;
    object->unknown004 = 0x54;
    Allocated* allocated = BSTObjectArenaHeapAlloc_Allocate(object, 0x800);
    allocated->unknown7e8 = 0;
    allocated->unknown540 = 0;
    object->unknown008 = allocated;
    return object;
}
}   // namespace f4m_1411ea6f0

// @f4 0x1411ea730
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> *,BSTBTreePolicy<unsigned __int64,AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>   bsthashmap.h:151
namespace f4m_1411ea740 {
struct ArenaEntry {
    uint64_t unk00;
    uint64_t unk08;
};

struct ArenaPage {
    ArenaEntry entries[84];
    ArenaPage* next;
    uint64_t freeSlots[84];
    uint32_t count;
};

struct ArenaAllocator {
    uint32_t unk00;
    uint32_t pageCapacity;
    ArenaPage* head;
    ArenaPage* free;
    void* BSTObjectArenaHeapAlloc_Allocate(uint32_t size);
};

struct ObjectArena {
    uint64_t unk00;
    ArenaAllocator allocator;
    ObjectArena* BSTHashMapBase_ctor();
};

// Sets up the arena and allocates its first, empty page.
ObjectArena* ObjectArena::BSTHashMapBase_ctor()
{
    ArenaAllocator& arena = allocator;
    arena.unk00 = 0;
    arena.pageCapacity = 84;
    arena.head = 0;
    arena.free = 0;
    ArenaPage* page = static_cast<ArenaPage*>(arena.BSTObjectArenaHeapAlloc_Allocate(0x800));
    page->count = 0;
    page->next = 0;
    arena.head = page;
    return this;
}
}   // namespace f4m_1411ea740

// @f4 0x1411ea7b0
// BSTSmallArray<AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> *,3>::BSTSmallArray<AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> *,3>   bstsmallarray.inl:129
namespace f4m_1411ea7c0 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_1411ea7c0

// @f4 0x1411ea840
// BSRayCastPath::BSRayCastPath
namespace f4m_1411ea850 {
extern "C" void* BSTArrayHeapAllocator_ctor(void* aField);
extern "C" void* BSTArrayBase_ctor(void* aField);

struct Self
{
    char pad000[0x08];
    char m_a08[0x10];
    char m_a18[0x08];
};

Self* BSRayCastPath_ctor(Self* self)
{
    char* sub = (char*)self + 8;
    BSTArrayHeapAllocator_ctor(sub);
    BSTArrayBase_ctor(sub + 0x10);
    return self;
}
}   // namespace f4m_1411ea850

// @f4 0x1411ea870
// BSRayCastPathRequest::BSRayCastPathRequest
namespace f4m_1411ea880 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1411ea880 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1411ea880() throw() {}
};

struct Block_FUN_142488da0
{
    Block_FUN_142488da0() throw();
    char data[0x30];
};

struct Object_1411ea880
{
    Object_1411ea880() throw();

    char unknown00[8];
    void* unknown08;                    // 0x08
    Block_FUN_142488da0 first;          // 0x10
    Block_FUN_142488da0 second;         // 0x40
    BSTArray_1411ea880<void*> items;    // 0x70
};

Object_1411ea880::Object_1411ea880() throw()
    : unknown08(0)
{
}
}   // namespace f4m_1411ea880

// @f4 0x1411ea8c0
// `anonymous namespace'::CheckNavmeshPathFilter::CheckNavmeshPathFilter   combatpathbuilder.cpp:931
namespace f4m_1411ea8d0 {
extern void* DAT_142d79fc0[]; // ??_7CheckNavmeshPathFilter@?A0xdc4416ee@@6B@

// The filter's settings block.
struct Settings_1411ea8d0
{
    void Clear()
    {
        unk10 = 0x10000;
        unk00 = NULL;
        unk08 = NULL;
        unk14 = 0;
    }

    void*    unk00; // 0x08
    void*    unk08; // 0x10
    uint32_t unk10; // 0x18
    uint8_t  unk14; // 0x1c
};

void CombatPathingSearchPolicyStandard_Setup(Settings_1411ea8d0* settings);

// src: RTTI (CheckNavmeshPathFilter, in an anonymous namespace)
struct CheckNavmeshPathFilter_1411ea8d0
{
    CheckNavmeshPathFilter_1411ea8d0* CheckNavmeshPathFilter_ctor(); // constructor

    void**             vtable;   // 0x00
    Settings_1411ea8d0 settings; // 0x08
};

CheckNavmeshPathFilter_1411ea8d0* CheckNavmeshPathFilter_1411ea8d0::CheckNavmeshPathFilter_ctor()
{
    vtable = DAT_142d79fc0;
    settings.Clear();
    CombatPathingSearchPolicyStandard_Setup(&settings);
    return this;
}
}   // namespace f4m_1411ea8d0

// @f4 0x1411ea930
// CombatRayCastPath::CombatRayCastPath   combatpathbuilder.h:61
namespace f4m_1411ea940 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
void BSTArrayBase_ctor(BSTArrayBase* base);

class BSPathingLocation {
public:
    BSPathingLocation();
    uint64_t unk00[6];
};

class PathNodeArray {
public:
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    PathNodeArray() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

class CombatRayCastPath {
public:
    CombatRayCastPath();

    void* spRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation EndLocation;
    int32_t eResult;
    PathNodeArray PathNodes;
};

// src: PC_PDB_2019 0x1411ea940
CombatRayCastPath::CombatRayCastPath()
    : spRequest(0)
    , StartLocation()
    , EndLocation()
    , eResult(1)
    , PathNodes() {
}
}   // namespace f4m_1411ea940

// @f4 0x1411ea9a0
// BSScrapArray<BSNavmeshEdgeLocation>::~BSScrapArray<BSNavmeshEdgeLocation>
namespace f4m_1411ea9b0 {
struct BSNavmeshEdgeLocation;  // BSNavmeshEdgeLocation
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>
struct BSNavmeshEdgeLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSNavmeshEdgeLocationArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1411ea9b0

// @f4 0x1411ea9e0
// BSScrapArray<BSPathingNode>::~BSScrapArray<BSPathingNode>
namespace f4m_1411ea9f0 {
struct Entry
{
    uint8_t unknown000[0x48];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void BSPathingNode_dtor(Entry* entry);
void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSScrapArray_dtor_2(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                BSPathingNode_dtor(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace f4m_1411ea9f0

// @f4 0x1411eaa40
// BSTArray<BSNavmeshEdgeLocation,BSScrapArrayAllocator>::~BSTArray<BSNavmeshEdgeLocation,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1411eaa50 {
void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);

// src: REASONED; Releases the small array storage and base.
void BSTArray_dtor(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        BSScrapArrayAllocator_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x18);
}
}   // namespace f4m_1411eaa50

// @f4 0x1411eaa70
// BSTArray<BSNavmeshEdgeLocation,BSTArrayHeapAllocator>::~BSTArray<BSNavmeshEdgeLocation,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1411eaa80 {
struct BSNavmeshEdgeLocation;  // BSNavmeshEdgeLocation
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>
struct BSNavmeshEdgeLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshEdgeLocationArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1411eaa80

// @f4 0x1411eaab0
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::~BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1411eaac0 {
// A refcounted object: vtable at +0, refcount at +8.
struct RefObject {
    virtual void Release(int flags);
    long refCount;
};

// The owning structure: an 8-byte lock, then the heap allocator block, then the element count.
struct BSTRefArray {
    BSSpinLock lock;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern void BSScrapArrayAllocator_Deallocate(BSTRefArray* array);
extern void* BSTArrayBase_dtor(void* sizeField);

void* BSTArray_dtor_3(BSTRefArray* self)
{
    RefObject** data = static_cast<RefObject**>(self->allocator.data);
    if (data) {
        unsigned int count = self->base.size;
        if (count != 0) {
            RefObject** it = data;
            size_t n = count;
            do {
                RefObject* object = *it;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    object->Release(1);
                }
                ++it;
            } while (--n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        self->base.size = 0;
    }
    return BSTArrayBase_dtor(&self->base.size);
}
}   // namespace f4m_1411eaac0

// @f4 0x1411eab20
// BSTArray<BSPathingNode,BSScrapArrayAllocator>::~BSTArray<BSPathingNode,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1411eab30 {
struct Entry
{
    uint8_t unknown000[0x48];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void BSPathingNode_dtor(Entry* entry);
void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_dtor_4(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                BSPathingNode_dtor(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace f4m_1411eab30

// @f4 0x1411eabc0
// BSRayCastPath::~BSRayCastPath
namespace f4m_1411eabd0 {
struct BSTArrayHeapAllocator_FUN_141b11250 : BSTArrayHeapAllocator
{
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class BSPathingNode_FUN_1424cae30
{
public:
    ~BSPathingNode_FUN_1424cae30() throw();
    char pad[0x48];
};

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    void Clear()
    {
        if (data)
        {
            T* p = static_cast<T*>(data);
            uint32_t count = size;
            if (count != 0)
            {
                uint64_t i = count;
                do
                {
                    p->~T();
                    ++p;
                    --i;
                } while (i != 0);
            }
            Deallocate();
            size = 0;
        }
    }

    ~BSTArray() throw()
    {
    }
};

struct BSRayCastPath
{
    ~BSRayCastPath() throw();

    int eType;
    int eResult;
    BSTArray<BSPathingNode_FUN_1424cae30, BSTArrayHeapAllocator> Nodes;
};

// src: PC_PDB_2019 0x1411eabd0
BSRayCastPath::~BSRayCastPath() throw()
{
    Nodes.Clear();
}
}   // namespace f4m_1411eabd0

// @f4 0x1411eac30
// BSRayCastPathRequest::~BSRayCastPathRequest
namespace f4m_1411eac40 {
class VirtualRefCounted_1411eac40 {
public:
    virtual void Destroy(uint32_t flags) throw();
    long count;
};

struct StoredVirtualReference_1411eac40 {
    VirtualRefCounted_1411eac40* value;
    ~StoredVirtualReference_1411eac40() throw()
    {
        VirtualRefCounted_1411eac40* v = value;
        if (v && _InterlockedDecrement(&v->count) == 0)
            v->Destroy(1);
    }
};

void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();
struct StoredArray_1411eac40 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray_1411eac40() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

void BSPathingLocation_dtor(void*) throw();
struct ProcedureStorage_1411eac40 {
    unsigned char state[0x30];
    ~ProcedureStorage_1411eac40() throw() { BSPathingLocation_dtor(this); }
};

struct State_1411eac40 {
    unsigned char pad0[8];
    StoredVirtualReference_1411eac40 ref;      // 0x08
    ProcedureStorage_1411eac40 first;          // 0x10
    ProcedureStorage_1411eac40 second;         // 0x40
    StoredArray_1411eac40 array;               // 0x70

    void BSRayCastPathRequest_dtor();
};

void State_1411eac40::BSRayCastPathRequest_dtor()
{
    array.~StoredArray_1411eac40();
    second.~ProcedureStorage_1411eac40();
    first.~ProcedureStorage_1411eac40();
    ref.~StoredVirtualReference_1411eac40();
}
}   // namespace f4m_1411eac40

// @f4 0x1411eacf0
// BSTSmartPointer<CombatNavmeshSearch,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1411ead00 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_op_assign_2(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (apObject != pOld)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_1411ead00

// @f4 0x1411ead30
// BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1411ead40 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted1411ead40 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer1411ead40 {
    RefCounted1411ead40* object;

    SmartPointer1411ead40* BSTSmartPointer_op_assign_3(const SmartPointer1411ead40& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer1411ead40* SmartPointer1411ead40::BSTSmartPointer_op_assign_3(const SmartPointer1411ead40& other)
{
    RefCounted1411ead40* newObject = other.object;
    RefCounted1411ead40* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_1411ead40

// @f4 0x1411eada0
// BSPathingNode::operator=
namespace f4m_1411eadb0 {
extern "C" void BSPathingLocation_op_assign(void* self, void* other);

struct RefCounted_1411eadb0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_1411eadb0 {
    uint8_t unk00[0x30];
    RefCounted_1411eadb0* ptr30;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
};

extern "C" Cls_1411eadb0* BSPathingNode_op_assign(Cls_1411eadb0* self, Cls_1411eadb0* other)
{
    BSPathingLocation_op_assign(self, other);
    RefCounted_1411eadb0* rax = other->ptr30;
    RefCounted_1411eadb0* rcx = self->ptr30;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr30 = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&rcx->refCount) == 0) {
                void** vtbl = rcx->vtable;
                reinterpret_cast<void(*)(RefCounted_1411eadb0*, int)>(vtbl[0])(rcx, 1);
            }
        }
    }
    self->unk38 = other->unk38;
    self->unk3c = other->unk3c;
    self->unk40 = other->unk40;
    return self;
}
}   // namespace f4m_1411eadb0

// @f4 0x1411eafc0
// CombatPathMovementMessageEvent<CombatPathTeleportEvent>::`scalar deleting destructor'
namespace f4m_1411eafd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementMessage_dtor(void*, int);

void* CombatPathMovementMessageEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementMessage_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1411eafd0

// @f4 0x1411eb020
// `anonymous namespace'::CheckNavmeshPathFilter::`scalar deleting destructor'
namespace f4m_1411eb030 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUCheckLineOfSightFilter@BSPathing@@)
class BSPathing {
public:
    struct CheckLineOfSightFilter {
    public:
        virtual ~CheckLineOfSightFilter() {}
    };
};

// src: RTTI (.?AUCheckNavmeshPathFilter@?A0xdc4416ee@@; in an anonymous namespace in the original)
struct CheckNavmeshPathFilter : public BSPathing::CheckLineOfSightFilter {
public:
    virtual ~CheckNavmeshPathFilter() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of CheckNavmeshPathFilter's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* CheckNavmeshPathFilter::ScalarDeletingDestructor(unsigned int flags)
{
    this->CheckNavmeshPathFilter::~CheckNavmeshPathFilter();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1411eb030

// @f4 0x1411eb070
// CombatNavmeshSearch::`scalar deleting destructor'
namespace f4m_1411eb080 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatNavmeshSearch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatNavmeshSearch_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatNavmeshSearch_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1411eb080

// @f4 0x1411eb0d0
// CombatPathBuilder::`scalar deleting destructor'
namespace f4m_1411eb0e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatPathBuilder_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathBuilder_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatPathBuilder_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1411eb0e0

// @f4 0x1411eb130
// CombatPathBuilderOpen::`scalar deleting destructor'
namespace f4m_1411eb140 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member80
{
	char data[0x8];
};

struct Object
{
	char pad00[0x80];
	Member80 k80;
};
void CombatRayCastPath_dtor(void* apThis);
void CombatPathBuilder_dtor(Object* apThis);

Object* CombatPathBuilderOpen_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	CombatRayCastPath_dtor(&apThis->k80);
	CombatPathBuilder_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411eb140

// @f4 0x1411eb1a0
// CombatPathBuilderStandard::`scalar deleting destructor'
namespace f4m_1411eb1b0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

struct PathSearch
{
    uint8_t searchState[0x70];
    void* nodes;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

struct PathContext
{
    uint8_t contextState[0x20];
    void* reference;
    uint8_t pathState[0x18];
};

struct CombatPathBuilder
{
    uint8_t builderState[0x80];
};

struct CombatPathBuilderWithSearch : CombatPathBuilder
{
    PathContext context;
    PathSearch searches[2];

    CombatPathBuilderWithSearch* CombatPathBuilderStandard_scalar_deleting_destructor(uint32_t flags);
};

void CombatRayCastPath_dtor(PathSearch* search);
void BSPathingLocation_dtor(PathContext* context);
void CombatPathBuilder_dtor(CombatPathBuilder* builder);

CombatPathBuilderWithSearch* CombatPathBuilderWithSearch::CombatPathBuilderStandard_scalar_deleting_destructor(uint32_t flags)
{
    PathSearch* search = searches + 2;
    for (int remaining = 1; remaining >= 0; --remaining)
        CombatRayCastPath_dtor(--search);

    BSPathingLocation_dtor(&context);
    CombatPathBuilder_dtor(this);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1411eb1b0

// @f4 0x1411eb250
// CombatPathMovementMessage::`scalar deleting destructor'
namespace f4m_1411eb260 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementMessage_dtor(void*, int);

void* CombatPathMovementMessage_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementMessage_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1411eb260

// @f4 0x1411eb2b0
// IPathBuilder::`scalar deleting destructor'
namespace f4m_1411eb2c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IPathBuilder_dtor(void*, int);

void* IPathBuilder_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    IPathBuilder_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1411eb2c0

// @f4 0x1411eb330
// BSTArray<BSNavmeshEdgeLocation,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1411eb340 {
struct BSNavmeshInfo;
struct BSNavmeshTriHandle {
    BSNavmeshInfo* pNavMeshInfo;
    unsigned short usTriangle;
    BSNavmeshTriHandle(const BSNavmeshTriHandle& other) : pNavMeshInfo(other.pNavMeshInfo), usTriangle(other.usTriangle) {}
};
struct BSNavmeshEdgeHandle : BSNavmeshTriHandle {
    int iEdgeIndex;
    BSNavmeshEdgeHandle(const BSNavmeshEdgeHandle& other) : BSNavmeshTriHandle(other), iEdgeIndex(other.iEdgeIndex) {}
};
struct BSNavmeshEdgeLocation : BSNavmeshEdgeHandle {
    NiPoint3 Location;
    BSNavmeshEdgeLocation(const BSNavmeshEdgeLocation& other) : BSNavmeshEdgeHandle(other), Location(other.Location) {}
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }
    unsigned int Add(const T& aValue);
private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};
// src: PC_PDB_2019 0x1411eb340
template <>
unsigned int BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::Add(const BSNavmeshEdgeLocation& aValue)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BSNavmeshEdgeLocation));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<const BSNavmeshEdgeLocation&>(uiIndex, 1, aValue);
    }
    return uiIndex;
}
}   // namespace f4m_1411eb340

// @f4 0x1411eb3c0
// BSTArray<BSNavmeshEdgeLocation,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1411eb3d0 {
struct BSNavmeshEdgeLocation;  // BSNavmeshEdgeLocation

// BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>
struct BSNavmeshEdgeLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshEdgeLocationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BSNavmeshEdgeLocation) */);
}
}   // namespace f4m_1411eb3d0

// @f4 0x1411eb410
// BSPathingSolution::AddVirtualPathingNode   bspathingsolution.h:369
namespace f4m_1411eb420 {
class BSNavmeshInfo;

// A pathing door, reference counted at +8.  src: reasoned name
class BSPathingDoor {
public:
    virtual void v0();
    volatile long m_uRefCount;
};

// The intrusive smart pointer the engine passes by value.  src: reasoned name
template <class T>
class BSTSmartPointer {
public:
    T* m_pObject;

    BSTSmartPointer(const BSTSmartPointer& aRhs)
    {
        m_pObject = aRhs.m_pObject;
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uRefCount);
    }
};

// A point; the by-value copy is a float-wise member copy.  src: reasoned name
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& aRhs) : x(aRhs.x), y(aRhs.y), z(aRhs.z) {}
};

// The array's Add<...> instantiation.  src: traced callee
extern "C" unsigned int BSTArray_Add_3(void* nodes, const BSNavmeshInfo* apNavMeshInfo,
                                      NiPoint3 arLocation, BSTSmartPointer<BSPathingDoor> aspDoor);

// A computed path.  src: PC_PDB_2019 0x1411eb420
class BSPathingSolution {
public:
    // Appends one virtual node.  src: PC_PDB_2019 0x1411eb420
    unsigned int AddVirtualPathingNode(const BSNavmeshInfo* apNavMeshInfo,
                                       const NiPoint3& arLocation,
                                       const BSTSmartPointer<BSPathingDoor>& aspDoor);

    uint8_t m_pad000[8];
    uint8_t m_nodes[0x80];   // VirtualPathingNodes at +0x08
};

unsigned int BSPathingSolution::AddVirtualPathingNode(const BSNavmeshInfo* apNavMeshInfo,
                                                     const NiPoint3& arLocation,
                                                     const BSTSmartPointer<BSPathingDoor>& aspDoor)
{
    return BSTArray_Add_3(&m_nodes, apNavMeshInfo, arLocation, aspDoor);
}
}   // namespace f4m_1411eb420

// @f4 0x1411eb460
// `anonymous namespace'::CheckNavmeshPathFilter::CanCrossEdge   combatpathbuilder.cpp:932
namespace f4m_1411eb470 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void CombatPathingSearchPolicyStandard_CanCrossEdge(void*);

void CheckNavmeshPathFilter_CanCrossEdge(Object* apArg1)
{
    CombatPathingSearchPolicyStandard_CanCrossEdge(&apArg1->m8);
}
}   // namespace f4m_1411eb470

// @f4 0x1411eb470
// AStarQueue<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> >::Clear   astarqueue.h:180
namespace f4m_1411eb480 {
// src: reasoned layout from this function: the object (0xA0 bytes cleared from +8)
struct ClearedBlockOwner {
    void* unk00;            // 00
    uint8_t block[0xa0];    // 08
};

// src: the function's name is not known. Clears the 0xA0 bytes at +8.
void AStarQueue_Clear(ClearedBlockOwner* owner)
{
    memset(owner->block, 0, 0xa0);
}
}   // namespace f4m_1411eb480

// @f4 0x1411eb490
// BSTArray<BSNavmeshEdgeLocation,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1411eb4a0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1411eb4a0

// @f4 0x1411eb4c0
// BSTArray<BSNavmeshEdgeLocation,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1411eb4d0 {
struct BSNavmeshEdgeLocation;  // BSNavmeshEdgeLocation

// BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>
struct BSNavmeshEdgeLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshEdgeLocationArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1411eb4d0

// @f4 0x1411eb4f0
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1411eb500 {
// The block of a BSTArray on the scrap heap: the heap, then the data.  src: RTTI (class key)
class BSScrapArrayAllocator {
public: // members
    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}

    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

// A reference-counted object deleted through its virtual destructor.
class ScrapArrayRefObject {
public: // members
    virtual ~ScrapArrayRefObject();

    volatile long refCount;
};

// A BSTArray of smart pointers on the scrap heap.
struct RefObjectScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSScrapArrayAllocator_Deallocate(RefObjectScrapArray* array);  // frees the allocator's block

// src: reasoned name (releases every item, optionally frees the block, and empties the array)
void BSTArray_Clear_2(RefObjectScrapArray* array, bool freeMemory)
{
    ScrapArrayRefObject** entry = static_cast<ScrapArrayRefObject**>(array->allocator.data);
    if (entry) {
        if (array->base.size) {
            uint64_t remaining = array->base.size;
            do {
                ScrapArrayRefObject* object = *entry;
                if (object && _InterlockedDecrement(&object->refCount) == 0)
                    delete object;
                ++entry;
            } while (--remaining);
        }
        if (freeMemory)
            BSScrapArrayAllocator_Deallocate(array);
        array->base.size = 0;
    }
}
}   // namespace f4m_1411eb500

// @f4 0x1411eb570
// BSTArray<BSPathingNode,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1411eb580 {
void BSPathingNode_dtor(uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_Clear_3(int64_t argument1,char argument2)



{

  int64_t value1;

  uint64_t value2;

  

  value1 = *(int64_t *)(argument1 + 8);

  if (value1 != 0) {

    if (*(uint32_t *)(argument1 + 0x18) != 0) {

      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);

      do {

        BSPathingNode_dtor((uint64_t)(value1));

        value1 = value1 + 0x48;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    if (argument2 != '\0') {

      BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));

    }

    *(uint32_t *)(argument1 + 0x18) = 0;

  }

  return;

}
}   // namespace f4m_1411eb580

// @f4 0x1411eb5e0
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,BSTBTreePolicy<unsigned __int64,AStarNode<BSNavmesh   bsthashmap.h:283
namespace f4m_1411eb5f0 {
struct PoolBlock
{
    uint8_t unknown000[0x540];
    PoolBlock* next;
};

struct PoolRoot
{
    uint8_t unknown000[0x8];
};

struct BlockPool
{
    uint32_t count;
    uint8_t unknown004[0x4];
    PoolRoot root;
    PoolBlock* blocks;
};

struct Outer
{
    uint8_t unknown000[0x8];
    BlockPool pool;
};

void BSTBTreePolicy_ClearNode(BlockPool* pool, PoolRoot* root, uint32_t* scratch, bool release);
void BSTObjectArenaHeapAlloc_Deallocate(BlockPool* pool, PoolBlock* block);

void BSTHashMapBase_Clear(Outer* object, bool release)
{
    BlockPool* pool = &object->pool;
    uint32_t scratch;
    BSTBTreePolicy_ClearNode(pool, &pool->root, &scratch, release);
    if (release)
    {
        PoolBlock* block = pool->blocks;
        if (block)
        {
            do
            {
                PoolBlock* freed = block;
                block = block->next;
                BSTObjectArenaHeapAlloc_Deallocate(pool, freed);
            } while (block);
        }
    }
    pool->count = 0;
}
}   // namespace f4m_1411eb5f0

// @f4 0x1411eb660
// BSTBTreePolicy<unsigned __int64,AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTS   bstbtree.h:401
namespace f4m_1411eb670 {
// BSTBTreePolicy_ClearImpl: empties a block pool: BSTBTreePolicy_ClearNode clears what hangs from its root; when asked to release, every block
// of its chain (linked at +0x540) is given back (BSTObjectArenaHeapAlloc_Deallocate); the count goes to 0. The pool and its blocks are
// private stand-ins in own words.

struct PoolBlock
{
    uint8_t unknown000[0x540];
    PoolBlock* next;
};

struct PoolRoot
{
    uint8_t unknown000[0x8];
};

struct BlockPool
{
    void BSTBTreePolicy_ClearImpl(bool release);
    void BSTBTreePolicy_ClearNode(PoolRoot* root, uint32_t* scratch, bool release);
    void BSTObjectArenaHeapAlloc_Deallocate(PoolBlock* block);   // gives a block back

    uint32_t count;
    uint8_t unknown004[0x4];
    PoolRoot root;
    PoolBlock* blocks;
};

void BlockPool::BSTBTreePolicy_ClearImpl(bool release)
{
    uint32_t scratch;
    BSTBTreePolicy_ClearNode(&root, &scratch, release);
    if (release)
    {
        PoolBlock* block = blocks;
        while (block)
        {
            PoolBlock* freed = block;
            block = block->next;
            BSTObjectArenaHeapAlloc_Deallocate(freed);
        }
    }
    count = 0;
}
}   // namespace f4m_1411eb670

// @f4 0x1411eb6f0
// CombatRayCastPath::ClearPath   combatpathbuilder.h:72
namespace f4m_1411eb700 {
// src: PC_PDB_2019 0x1411eb700
// void CombatRayCastPath::ClearPath() (Game/AI/Combat/CombatPathBuilder.cpp): destroys the path nodes and frees the
// node list.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }

    void Clear(bool abFreeMemory)
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSPathingNode, 0x48 bytes; its destructor is out of line)
class BSPathingNode
{
public:
    ~BSPathingNode();

    char data[0x48];
};

// src: PC_PDB_2019 (CombatRayCastPath, reduced)
class CombatRayCastPath
{
public:
    void ClearPath();

    void* spRequest;                                           // 00
    char StartLocation[0x30];                                  // 08
    char EndLocation[0x30];                                    // 38
    uint32_t eResult;                                          // 68
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> PathNodeArray;   // 70
};

void CombatRayCastPath::ClearPath()
{
    PathNodeArray.Clear(true);
}
}   // namespace f4m_1411eb700

// @f4 0x1411eb760
// AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,22>::ClearSearchData   astarsearch.h:297
namespace f4m_1411eb770 {
class BSNavmeshInfo;
class BSPathingDoor;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer;

template <class L, class E>
class AStarNode;

struct BSTObjectArenaHeapAlloc
{
    void Deallocate(void* apMem) const;
};

template <class K, class V, class E, class A, int PAGE_SIZE, int FLAGS>
class BSTBTreePolicy : public A
{
public:
    enum { kMaxEntries = (PAGE_SIZE - 16) / (sizeof(E) + sizeof(void*)) };

    struct Node
    {
        E EntryA[kMaxEntries];
        Node* ChildA[kMaxEntries + 1];
        uint32_t uiCount;
    };

    struct NoOpFunctor
    {
    };

    void Clear(bool abFree = false)
    {
        NoOpFunctor functor;
        ClearNode(&pRoot, functor, abFree);
        uiSize = 0;
    }

private:
    template <class F>
    void ClearNode(Node** appNode, F& arFunctor, bool abFree);

public:
    uint32_t uiSize;
    uint32_t uiCapacity;
    Node* pRoot;
    Node* pFreeList;
};

// The complete header body of BSTBTreePolicy::ClearNode (bound out of line at 0x1411e8a90; the target inlines one level).
template <class K, class V, class E, class A, int PAGE_SIZE, int FLAGS>
template <class F>
void BSTBTreePolicy<K, V, E, A, PAGE_SIZE, FLAGS>::ClearNode(Node** appNode, F& arFunctor, bool abFree)
{
    Node* pNode = *appNode;
    if (pNode)
    {
        uint32_t uiCount = pNode->uiCount;
        if (uiCount)
        {
            Node** ppChild = pNode->ChildA;
            for (; uiCount; --uiCount)
            {
                ClearNode(ppChild, arFunctor, abFree);
                ++ppChild;
            }
            ClearNode(ppChild, arFunctor, abFree);
        }
        if (abFree)
        {
            this->Deallocate(pNode);
            uiCapacity -= kMaxEntries;
        }
        else
        {
            pNode->ChildA[0] = pFreeList;
            pNode->uiCount = 0;
            pFreeList = pNode;
        }
    }
    *appNode = 0;
}

template <class L, class E, int N>
class AStarSearch
{
public:
    struct MapEntry
    {
        uint64_t uiKey;
        AStarNode<L, E>* pNode;
    };

    typedef BSTBTreePolicy<uint64_t, AStarNode<L, E>*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> NodeMapPolicy;

    void ClearSearchData();

    virtual ~AStarSearch();

    uint32_t uiSearchState;                 // 0x08 (AStarSearchBase)
    char NodeHeap[0x38];                    // 0x10 AStarNodeHeap<L,E,512>
    void* pNodeMapUnknown;                  // 0x48 BSTBTree (8 bytes before its policy; not modelled)
    NodeMapPolicy AStarNodeMap;             // 0x50
    float fSearchQueueBest;                 // 0x68 AStarQueue<L,E>
    uint32_t uiSearchQueuePad;
    char SearchQueueData[0xa0];             // 0x70
    AStarNode<L, E>* pBestNodeSoFar;        // 0x110
    AStarNode<L, E>* pLastSearchedNode;     // 0x118
    AStarNode<L, E>* pStartAStarNode;       // 0x120
};

// src: PC_PDB_2019 0x1411eb770
template <>
void AStarSearch<const BSNavmeshInfo*, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, 22>::ClearSearchData()
{
    AStarNodeMap.Clear();
    memset(SearchQueueData, 0, sizeof(SearchQueueData));
    pBestNodeSoFar = 0;
    pLastSearchedNode = 0;
    pStartAStarNode = 0;
}
}   // namespace f4m_1411eb770

// @f4 0x1411eb830
// AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3>::ClearSearchData   astarsearch.h:297
namespace f4m_1411eb840 {
class CombatNavmeshSearchNode;
struct BSFastNavmeshEdgeHandle;

template <class L, class E>
class AStarNode;

struct BSTObjectArenaHeapAlloc
{
    void Deallocate(void* apMem) const;
};

template <class K, class V, class E, class A, int PAGE_SIZE, int FLAGS>
class BSTBTreePolicy : public A
{
public:
    enum { kMaxEntries = (PAGE_SIZE - 16) / (sizeof(E) + sizeof(void*)) };

    struct Node
    {
        E EntryA[kMaxEntries];
        Node* ChildA[kMaxEntries + 1];
        uint32_t uiCount;
    };

    struct NoOpFunctor
    {
    };

    void Clear(bool abFree = false)
    {
        NoOpFunctor functor;
        ClearNode(&pRoot, functor, abFree);
        uiSize = 0;
    }

private:
    template <class F>
    void ClearNode(Node** appNode, F& arFunctor, bool abFree);

public:
    uint32_t uiSize;
    uint32_t uiCapacity;
    Node* pRoot;
    Node* pFreeList;
};

// The complete header body of BSTBTreePolicy::ClearNode (bound out of line at 0x140856210; the target inlines one level).
template <class K, class V, class E, class A, int PAGE_SIZE, int FLAGS>
template <class F>
void BSTBTreePolicy<K, V, E, A, PAGE_SIZE, FLAGS>::ClearNode(Node** appNode, F& arFunctor, bool abFree)
{
    Node* pNode = *appNode;
    if (pNode)
    {
        uint32_t uiCount = pNode->uiCount;
        if (uiCount)
        {
            Node** ppChild = pNode->ChildA;
            for (; uiCount; --uiCount)
            {
                ClearNode(ppChild, arFunctor, abFree);
                ++ppChild;
            }
            ClearNode(ppChild, arFunctor, abFree);
        }
        if (abFree)
        {
            this->Deallocate(pNode);
            uiCapacity -= kMaxEntries;
        }
        else
        {
            pNode->ChildA[0] = pFreeList;
            pNode->uiCount = 0;
            pFreeList = pNode;
        }
    }
    *appNode = 0;
}

template <class L, class E, int N>
class AStarSearch
{
public:
    struct MapEntry
    {
        uint64_t uiKey;
        AStarNode<L, E>* pNode;
    };

    typedef BSTBTreePolicy<uint64_t, AStarNode<L, E>*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> NodeMapPolicy;

    void ClearSearchData();

    virtual ~AStarSearch();

    uint32_t uiSearchState;                 // 0x08 (AStarSearchBase)
    char NodeHeap[0x38];                    // 0x10 AStarNodeHeap<L,E,512>
    void* pNodeMapUnknown;                  // 0x48 BSTBTree (8 bytes before its policy; not modelled)
    NodeMapPolicy AStarNodeMap;             // 0x50
    float fSearchQueueBest;                 // 0x68 AStarQueue<L,E>
    uint32_t uiSearchQueuePad;
    char SearchQueueData[0xa0];             // 0x70
    AStarNode<L, E>* pBestNodeSoFar;        // 0x110
    AStarNode<L, E>* pLastSearchedNode;     // 0x118
    AStarNode<L, E>* pStartAStarNode;       // 0x120
};

// src: PC_PDB_2019 0x1411eb840
template <>
void AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::ClearSearchData()
{
    AStarNodeMap.Clear();
    memset(SearchQueueData, 0, sizeof(SearchQueueData));
    pBestNodeSoFar = 0;
    pLastSearchedNode = 0;
    pStartAStarNode = 0;
}
}   // namespace f4m_1411eb840

// @f4 0x1411eb910
// BSTArray<BSPathingNode,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1411eb920 {
// BSPathingNode (72 bytes)
struct BSPathingNode {
    // BSPathingNode::BSPathingNode  // src: modding community (Buffout 4 PDB)
    void BSPathingNode_ctor();

    uint8_t bytes[72];
};

// BSTArray<BSPathingNode, BSTArrayHeapAllocator>
struct BSPathingNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BSPathingNodeArray::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    BSPathingNode* item = &static_cast<BSPathingNode*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->BSPathingNode_ctor();
        }
        ++item;
    }
}
}   // namespace f4m_1411eb920

// @f4 0x1411eb960
// BSTBTreePolicy<unsigned __int64,AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTS   bstbtree.h:1122
namespace f4m_1411eb970 {
void BSTObjectArenaHeapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaHeapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 4)) -= 0x54;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x10));
        *((int32_t*)((uintptr_t)apArg2 + 0x7e8)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x540)) = value;
        *((void**)((uintptr_t)obj + 0x10)) = apArg2;
    }
}
}   // namespace f4m_1411eb970

// @f4 0x1411eb9c0
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1411eb9d0 {
// src: modding community (NiRefObject: virtual destructor, reference count at +8); a local stand-in name, because this
// unit already declares NiRefObject without the count
class RefCountedObjectView {
public:
    virtual ~RefCountedObjectView();

    volatile long refCount;  // 08
};

// src: modding community (NiPointer: drops its reference when it goes away)
class NiPointer {
public:
    ~NiPointer()
    {
        RefCountedObjectView* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    RefCountedObjectView* object;
};

// src: reasoned name. An array of NiPointers whose block sits at +8.
class NiPointerArray {
public:
    void BSTArray_DestructItems(uint32_t start, uint32_t count);

    void* unk00;      // 00
    NiPointer* data;  // 08
};

// Destroys count pointers from index start, dropping their references.
void NiPointerArray::BSTArray_DestructItems(uint32_t start, uint32_t count)
{
    NiPointer* item = data + start;
    for (uint32_t i = 0; i < count; ++i) {
        item[i].~NiPointer();
    }
}
}   // namespace f4m_1411eb9d0

// @f4 0x1411eba10
// BSTArray<BSPathingNode,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1411eba20 {
// BSPathingNode (72 bytes)
struct BSPathingNode {
    // BSPathingNode::~BSPathingNode  // src: modding community (Buffout 4 PDB)
    void BSPathingNode_dtor();

    uint8_t bytes[72];
};
class ScrapHeap;

// BSTArray<BSPathingNode, BSScrapArrayAllocator>
struct BSPathingNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingNodeArrayScrap::DestructItems(uint32_t start, uint32_t count)
{
    BSPathingNode* item = &static_cast<BSPathingNode*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->BSPathingNode_dtor();
        ++item;
    }
}
}   // namespace f4m_1411eba20

// @f4 0x1411eba50
// AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3>::GetAStarNode   astarsearch.h:750
namespace f4m_1411eba60 {
class CombatNavmeshSearchNode;
struct BSFastNavmeshEdgeHandle;

template <class TNode, class TEdge>
class AStarNode;

class AStarSearchBase {
public:
    virtual ~AStarSearchBase();
};

template <class TNode, class TEdge, int N>
class AStarSearch : public AStarSearchBase {
public:
    struct MapEntry {
        unsigned __int64 key;
        AStarNode<TNode, TEdge>* value;
    };

    struct Node {
        MapEntry entries[84];
        Node* children[85];
        unsigned int count;
    };

    struct NodeMap {
        char pad[16];
        Node* root;
    };

    char pad_08[64];
    NodeMap AStarNodeMap;

protected:
    // src: PC_PDB_2019 0x1411eba60
    AStarNode<TNode, TEdge>* GetAStarNode(unsigned __int64 aiKey);
};

template <class TNode, class TEdge, int N>
AStarNode<TNode, TEdge>* AStarSearch<TNode, TEdge, N>::GetAStarNode(unsigned __int64 aiKey)
{
    Node* node = this->AStarNodeMap.root;
    if (!node) return nullptr;
    do {
        unsigned int count = node->count;
        unsigned int low = 0;
        unsigned int high = count;
        while (low < high) {
            unsigned int mid = (high + low) >> 1;
            if (aiKey <= node->entries[mid].key)
                high = mid;
            else
                low = mid + 1;
        }
        if (high < count && node->entries[high].key == aiKey)
            return node->entries[high].value;
        node = node->children[high];
    } while (node);
    return nullptr;
}

template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::GetAStarNode(unsigned __int64);
}   // namespace f4m_1411eba60

// @f4 0x1411ebac0
// BSVirtualPathingNode::GetActionAtNode   bsvirtualpathingnode.h:149
namespace f4m_1411ebad0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* BSVirtualPathingNode_GetActionAtNode(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1411ebad0

// @f4 0x1411ebad0
// BSTArray<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>::GetAt   bstarray.inl:481
namespace f4m_1411ebae0 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTArray_GetAt(Entry18** apThis, unsigned int auiIndex)
{
	return &(*apThis)[auiIndex];
}
}   // namespace f4m_1411ebae0

// @f4 0x1411ebae0
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::GetAt   bstarray.inl:481
namespace f4m_1411ebaf0 {
// src: reasoned layout from this function: a 36-byte array element
struct IndexedEntry36 {
    uint8_t unk00[0x24];
};

// src: reasoned layout from this function: an array (its data first)
struct IndexedEntry36Array {
    IndexedEntry36* data;   // 00
};

// src: the function's name is not known. Returns the address of the element at the index.
IndexedEntry36* BSTArray_GetAt_2(IndexedEntry36Array* array, uint32_t index)
{
    return &array->data[index];
}
}   // namespace f4m_1411ebaf0

// @f4 0x1411ebaf0
// BSTArray<BSPathingNode,BSTArrayHeapAllocator>::GetAt   bstarray.inl:481
namespace f4m_1411ebb00 {
// src: reasoned layout from this function: a 72-byte array element
struct IndexedEntry72 {
    uint8_t unk00[0x48];
};

// src: reasoned layout from this function: an array (its data first)
struct IndexedEntry72Array {
    IndexedEntry72* data;   // 00
};

// src: the function's name is not known. Returns the address of the element at the index.
IndexedEntry72* BSTArray_GetAt_3(IndexedEntry72Array* array, uint32_t index)
{
    return &array->data[index];
}
}   // namespace f4m_1411ebb00

// @f4 0x1411ebb00
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::GetFirst   bstarray.inl:510
namespace f4m_1411ebb10 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSTArray_GetFirst(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1411ebb10

// @f4 0x1411ebb10
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::GetIndex   bstarray.inl:865
namespace f4m_1411ebb20 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};



unsigned __int64 BSTArray_GetIndex(Object* apThis, Arg1* apArg1)
{

	return (__int64)(apArg1->u0 - apThis->u8) >> 3;
}
}   // namespace f4m_1411ebb20

// @f4 0x1411ebb20
// BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>::GetLast   bstarray.inl:537
namespace f4m_1411ebb30 {
// src: reasoned layout from this function: a 24-byte array element
struct LastEntry24 {
    uint8_t unk00[0x18];
};

// src: reasoned layout from this function: an array (data at +8, count at +0x18)
struct LastEntry24Array {
    void* unk00;          // 00
    LastEntry24* data;    // 08
    uint64_t unk10;       // 10
    uint32_t count;       // 18
};

// src: the function's name is not known. Returns the address of the array's last element.
LastEntry24* BSTArray_GetLast(LastEntry24Array* array)
{
    return &array->data[array->count - 1];
}
}   // namespace f4m_1411ebb30

// @f4 0x1411ebb40
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::GetLast   bstarray.inl:537
namespace f4m_1411ebb50 {
// src: reasoned layout from this function: a 32-byte array element
struct LastEntry32 {
    uint8_t unk00[0x20];
};

// src: reasoned layout from this function: an array (data at +8, count at +0x18)
struct LastEntry32Array {
    void* unk00;          // 00
    LastEntry32* data;    // 08
    uint64_t unk10;       // 10
    uint32_t count;       // 18
};

// src: the function's name is not known. Returns the address of the array's last element.
LastEntry32* BSTArray_GetLast_2(LastEntry32Array* array)
{
    return &array->data[array->count - 1];
}
}   // namespace f4m_1411ebb50

// @f4 0x1411ebb50
// BSTArray<BSPathingNode,BSTArrayHeapAllocator>::GetLast   bstarray.inl:546
namespace f4m_1411ebb60 {
// A 72-byte element.
struct Element {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

struct ElementArray {
    Element* elements;
    uint64_t unk08;
    uint32_t count;
};

// BSTArray_GetLast_3: returns the address of the last element.  src: reasoned name (placeholder kept)
Element* BSTArray_GetLast_3(ElementArray* array)
{
    return &array->elements[array->count - 1];
}
}   // namespace f4m_1411ebb60

// @f4 0x1411ebb70
// BSVirtualPathingNode::GetLocation   bsvirtualpathingnode.h:121
namespace f4m_1411ebb80 {
void* BSVirtualPathingNode_GetLocation(void* value)
{
    return value;
}
}   // namespace f4m_1411ebb80

// @f4 0x1411ebb80
// BSPathingAvoidNode::GetPoint1   bspathingavoidnode.h:62
namespace f4m_1411ebb90 {
void* BSPathingAvoidNode_GetPoint1(void* value)
{
    return value;
}
}   // namespace f4m_1411ebb90

// @f4 0x1411ebb90
// GetPtr   bstsmartpointer.h:74
namespace f4m_1411ebba0 {
__int64 GetPtr_f(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1411ebba0

// @f4 0x1411ebba0
// BSPathingAvoidNode::GetRadius   bspathingavoidnode.h:64
namespace f4m_1411ebbb0 {
struct Self1411ebbb0 {
    void* f000; void* f008; void* f010;
    float value;
};

// src: reasoned - float accessor at offset 0x18
float BSPathingAvoidNode_GetRadius(Self1411ebbb0* self)
{
    return self->value;
}
}   // namespace f4m_1411ebbb0

// @f4 0x1411ebbb0
// BSPathingRequest::GetRetryCount   bspathingrequest.h:250
namespace f4m_1411ebbc0 {
// BSPathingRequest_GetRetryCount: returns the 16-bit value at +0xB8.
// src: reasoned (name unknown)
struct Object_1411ebbc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint16_t value;  // B8

    uint16_t BSPathingRequest_GetRetryCount();
};

uint16_t Object_1411ebbc0::BSPathingRequest_GetRetryCount()
{
    return value;
}
}   // namespace f4m_1411ebbc0

// @f4 0x1411ebbc0
// CombatPathMovementMessageEvent<CombatPathTeleportEvent>::GetType   combatpathutilities.h:286
namespace f4m_1411ebbd0 {
void CombatPathMovementMessageEvent_GetClassType();

void CombatPathMovementMessageEvent_GetType(void)
{
    CombatPathMovementMessageEvent_GetClassType();
    return;
}
}   // namespace f4m_1411ebbd0

// @f4 0x1411ebbd0
// BSTArray<CombatNavmeshSearchNode,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1411ebbe0 {
// BSTArray_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 40-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1411ebbe0 {
    void BSTArray_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_1411ebbe0::BSTArray_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 40);
}
}   // namespace f4m_1411ebbe0

// @f4 0x1411ebc10
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1411ebc20 {
// src: reasoned name. A scrap-heap array, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

// src: reasoned name (BSTArray<T>::MoveItems for 8-byte items, one instance of the template). Moves count items
// within the array's block.
void BSTArray_MoveItems(ScrapArrayParts* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->base.MoveItems(array->allocator.data, destIndex, srcIndex, count, 8);
}
}   // namespace f4m_1411ebc20

// @f4 0x1411ebc40
// CombatPathMovementMessageEvent<CombatPathTeleportEvent>::ProcessMessage   combatpathutilities.h:284
namespace f4m_1411ebc50 {
uint64_t CombatEventSource_NotifyInternal(uint64_t, uint64_t);

void CombatPathMovementMessageEvent_ProcessMessage(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x328);
    if (value1 == 0) {
        return;
    }
    outputValue1 = arg2;
    CombatEventSource_NotifyInternal(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    return;
}
}   // namespace f4m_1411ebc50

// @f4 0x1411ebd00
// BSPathManager::QUpdateTimeRemaining   bspathmanager.h:179
namespace f4m_1411ebd10 {
extern "C" int64_t BSPrecisionTimer_GetTimer();

struct BSPrecisionTimer
{
    int64_t accumulatedTicks;
    int64_t startTick;
    int64_t Remaining() const { return (startTick - BSPrecisionTimer_GetTimer()) + accumulatedTicks; }
    int64_t Remaining2() const { return accumulatedTicks + (startTick - BSPrecisionTimer_GetTimer()); }
};

class BSPathManager
{
public:
    float QUpdateTimeRemaining() const;

private:
    void* pImpl;
    BSPrecisionTimer UpdateTimer;
    uint8_t PerformanceTimer;
    bool bForceImmediate;
};


extern float BSPrecisionTimer_fFrequencyMSRecip;
extern float DAT_142c48d68;

// src: PC_PDB_2019 0x1411ebd10
float BSPathManager::QUpdateTimeRemaining() const
{
    if (UpdateTimer.startTick)
    {
        const int64_t remaining = UpdateTimer.Remaining();
        return static_cast<float>(remaining) * BSPrecisionTimer_fFrequencyMSRecip;
    }
    return DAT_142c48d68;
}
}   // namespace f4m_1411ebd10

// @f4 0x1411ebda0
// BSPrecisionTimer::RemainingTime   bsprecisiontimer.h:46
namespace f4m_1411ebdb0 {
extern "C" long long BSPrecisionTimer_GetTimer();
extern "C" float BSPrecisionTimer_fFrequencyMSRecip;

struct Self
{
    long long m_u0;
    long long m_u8;
};

float BSPrecisionTimer_RemainingTime(Self* self)
{
    return (float)(self->m_u8 + self->m_u0 - BSPrecisionTimer_GetTimer()) * BSPrecisionTimer_fFrequencyMSRecip;
}
}   // namespace f4m_1411ebdb0

// @f4 0x1411ebdd0
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::Remove   bstarray.inl:1040
namespace f4m_1411ebde0 {
class NiRefObject_1411ebde0
{
public:
    virtual void Destroy(uint32_t flags);   // 0x00 scalar deleting dtor

    volatile long refCount;      // 0x08
};

class PointerArray_1411ebde0
{
public:
    uint64_t pad00;
    NiRefObject_1411ebde0** data;   // 0x08
    uint32_t capacity;              // 0x10
    uint32_t pad14;
    BSTArrayBase base;              // 0x18

    void BSTArray_Remove(uint32_t index, uint32_t n);
};

void PointerArray_1411ebde0::BSTArray_Remove(uint32_t index, uint32_t n)
{
    if (n == base.size)
    {
        NiRefObject_1411ebde0** it = data;
        if (it)
        {
            if (base.size != 0)
            {
                uint64_t cnt = base.size;
                do
                {
                    NiRefObject_1411ebde0* object = *it;
                    if (object && _InterlockedDecrement(&object->refCount) == 0)
                        object->Destroy(1);
                    ++it;
                    --cnt;
                } while (cnt != 0);
            }
            base.size = 0;
        }
    }
    else
    {
        NiRefObject_1411ebde0** it = data + index;
        if (n != 0)
        {
            uint64_t cnt = n;
            do
            {
                NiRefObject_1411ebde0* object = *it;
                if (object && _InterlockedDecrement(&object->refCount) == 0)
                    object->Destroy(1);
                ++it;
                --cnt;
            } while (cnt != 0);
        }
        base.MoveItems(data, index, index + n, base.size - index - n, sizeof(NiRefObject_1411ebde0*));
        base.size -= n;
    }
}
}   // namespace f4m_1411ebde0

// @f4 0x1411ebec0
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1411ebed0 {
class BSNavmesh;

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1411ebed0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace f4m_1411ebed0

// @f4 0x1411ebf30
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1411ebf40 {
void BSTArray_RemoveFast(uint8_t *, uint32_t, uint32_t);

uint8_t * BSTArray_RemoveFast_2(uint8_t *self,uint8_t *a1,int64_t *a3)
{
    struct { uint64_t v; } w_v1;

    w_v1.v = (*a3 - *(int64_t *)(self + 8)) >> 3;
    BSTArray_RemoveFast(self,(uint32_t)w_v1.v,1);
    if (*(int *)(self + 0x18) == 0) {
        *(int64_t *)a1 = 0;
        return a1;
    }
    *(uint64_t *)a1 = *(int64_t *)(self + 8) + (w_v1.v & 0xffffffff) * 8;
    return a1;
}
}   // namespace f4m_1411ebf40

// @f4 0x1411ebfa0
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1411ebfb0 {
struct BSIntrusiveRefCounted {
    long refCount;
};
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
};

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
public:
    T* ptr;

};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void RemoveFast(unsigned aiIndex, unsigned aiHowMany);
};
typedef BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> NavmeshPtr;

template<>
// src: PC_PDB_2019 0x1411ebfb0
void BSTArray<NavmeshPtr, BSScrapArrayAllocator>::RemoveFast(unsigned aiIndex, unsigned aiHowMany)
{
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    NavmeshPtr* item = static_cast<NavmeshPtr*>(pBuffer) + aiIndex;
    for (unsigned i = 0; i < aiHowMany; ++i) {
        BSNavmesh* object = item[i].ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
    MoveItems(pBuffer, aiIndex, size - moved, moved, sizeof(NavmeshPtr));
    size -= aiHowMany;
}
}   // namespace f4m_1411ebfb0

// @f4 0x1411ec050
// BSTArray<BSNavmeshEdgeLocation,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1411ec060 {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // sets the capacity for count items

// src: reasoned name (one instance of a BSTArray template). Passes the current capacity and the wanted count of
// 0x28-byte items to 0x141b10f40 with a heap-allocator functor.
void BSTArray_SetAllocSize(HeapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_SetAllocSize(&static_cast<BSTArrayBase&>(*array), allocator, capacity, count, 0x28);
}
}   // namespace f4m_1411ec060

// @f4 0x1411ec100
// AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3>::SetSearchTime   astarsearch.h:236
namespace f4m_1411ec110 {
struct Countdown
{
    int64_t startTick;
    int64_t remainingTicks;
};

struct TimedController
{
    static const size_t CountdownOffset = 0x128;

    Countdown& GetCountdown()
    {
        char* storage = reinterpret_cast<char*>(this);
        return *reinterpret_cast<Countdown*>(storage + CountdownOffset);
    }

    void AStarSearch_SetSearchTime(float seconds);
};

extern float BSPrecisionTimer_fFrequencyMS;
int64_t BSPrecisionTimer_GetTimer();

void TimedController::AStarSearch_SetSearchTime(float seconds)
{
    if (!(seconds >= FLT_MAX))
    {
        GetCountdown().startTick = BSPrecisionTimer_GetTimer();
        GetCountdown().remainingTicks = static_cast<int64_t>(BSPrecisionTimer_fFrequencyMS * seconds);
    }
    else
    {
        GetCountdown().remainingTicks = 0;
    }
}
}   // namespace f4m_1411ec110

// @f4 0x1411ec170
// BSTArray<BSNavmeshEdgeLocation,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1411ec180 {
struct BSNavmeshEdgeLocation;  // BSNavmeshEdgeLocation
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>
struct BSNavmeshEdgeLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSNavmeshEdgeLocationArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 40  /* sizeof(BSNavmeshEdgeLocation) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 40  /* sizeof(BSNavmeshEdgeLocation) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1411ec180

// @f4 0x1411ec200
// BSTArray<BSPathingNode,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1411ec210 {
extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_ConstructDefaultItems(void*, uint32_t, uint32_t);
void __fastcall BSTArray_DestructItems_2(void*, uint32_t, uint32_t);
void __fastcall BSPathingNode_dtor(void*);
}

struct ArrElem {
    uint8_t data[0x48];
    __forceinline ~ArrElem() {
        BSPathingNode_dtor(this);
    }
};

struct ArrAlloc {
    ArrElem* data;
    uint32_t capacity;
    uint32_t pad;
};

struct DynArray : public ArrAlloc {
    uint32_t size;

    __forceinline void Clear() {
        if (data) {
            ArrElem* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~ArrElem();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // Resizes the array, allocating/reallocating and constructing or destructing elements.
    // src: PC_PDB_2019 0x1411ec210
    bool SetSize(uint32_t newSize);
};

bool DynArray::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(ArrElem));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(ArrElem));
        }
        if (ok) {
            BSTArray_ConstructDefaultItems(this, size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems_2(this, newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_1411ec210

// @f4 0x142ac0350
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac0360 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ac0360

// @f4 0x142ac0380
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac0390 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac0390

// @f4 0x142ac0390
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ac03a0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ac03a0

// @f4 0x142ac03a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ac03b0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ac03b0

// @f4 0x142ac03b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ac03c0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ac03c0

// @f4 0x142ac03c0
// `dynamic initializer for 'CombatEventT<CombatPathTeleportEvent>::uiEventID''   combatevent.inl:23
namespace f4m_142ac03d0 {
extern uint32_t DAT_145a594e0;
extern uint32_t CombatEventT_uiEventID;

void init_uiEventID()
{
    uint32_t value = DAT_145a594e0;
    CombatEventT_uiEventID = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142ac03d0

// @f4 0x142ac03e0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac03f0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ac03f0

// @f4 0x142ac0400
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac0410 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac0410

// @f4 0x142ac0420
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac0430 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac0430

// @f4 0x142ac0490
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac04a0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac04a0

// @f4 0x142ac04b0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac04c0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac04c0

// @f4 0x142ac04d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac04e0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac04e0

// @f4 0x142ac04f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac0500 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac0500

// @f4 0x142ac0510
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac0520 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ada574;
extern float DAT_145ada578;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ada574 = fBS2HkScaleSC_f;
	DAT_145ada578 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac0520

// @f4 0x142ac0540
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac0550 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ada564;
extern float DAT_145ada568;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ada564 = fHk2BSScaleSC;
	DAT_145ada568 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac0550

// @f4 0x142bed830
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bed840 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bed840() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bed840

// @f4 0x142bed890
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bed8a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bed8a0

// @f4 0x142bed8a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bed8b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bed8b0

// @f4 0x142bed8b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bed8c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bed8c0
