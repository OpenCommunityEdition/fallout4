#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x1425309e0
// MovementAvoidBoxManager::MovementAvoidBoxManager   movementavoidboxmanager.cpp:103
namespace f4m_1425309f0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};


class MovementAvoidBoxManager;
// The one MovementAvoidBoxManager.  src: reasoned (.data)
extern MovementAvoidBoxManager* DAT_145a6bda8;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Keeps the boxes moving actors avoid.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MovementAvoidBoxManager : public BSTSingletonSDM<MovementAvoidBoxManager, &DAT_145a6bda8> {
public:
    MovementAvoidBoxManager();

    uint32_t unknown00;
    BSReadWriteLock lock;
    BSTArray boxes;
};

// src: modding community (Buffout 4 PDB)
MovementAvoidBoxManager::MovementAvoidBoxManager()
{
}
}   // namespace f4m_1425309f0

// @f4 0x142530a30
// MovementAvoidBoxManager::~MovementAvoidBoxManager   movementavoidboxmanager.cpp:110
namespace f4m_142530a40 {
extern void* DAT_145a6bda8;  // the current instance

void MovementAvoidBoxManager_RemoveAllPendingOperations(void* object, uint32_t mode);
void BSTArray_dtor(void* member);

// Shuts the object down: MovementAvoidBoxManager_RemoveAllPendingOperations with mode 0, BSTArray_dtor on the member at +0x10, then clears the instance
// pointer DAT_145a6bda8.
void MovementAvoidBoxManager_dtor(char* object)
{
    MovementAvoidBoxManager_RemoveAllPendingOperations(object, 0);
    BSTArray_dtor(object + 0x10);
    DAT_145a6bda8 = 0;
}
}   // namespace f4m_142530a40

// @f4 0x142530a60
// MovementAvoidBoxManager::AddOperation   movementavoidboxmanager.cpp:132
namespace f4m_142530a70 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Arg {
    uint8_t unk0[0x30];
    float f30;
    float f34;
    float f38;
};

struct Elem {
    uint32_t id;
    uint32_t unk0;
    uint8_t m_08[0x30];
    float f38;
    float f3c;
    float f40;
    uint32_t unk1;
    void* m_48;
};

struct ElemArray {
    Elem* data;
    uint32_t capacity;
    uint32_t unk;
    uint32_t size;
};

extern "C" {
    void __fastcall BSPathingLocation_ctor(void* dst, Arg* arg);
    void __fastcall BSTArray_Add(void* arr, Elem* e);
    void __fastcall BSPathingLocation_dtor(void* p);
}

struct Obj {
    uint32_t unk0;
    BSSpinLock m_04;
    uint32_t unk1;
    ElemArray m_10;

    bool target(uint32_t id, Arg* arg, void* p4);
};

// src: PC_PDB_2019 0x142530a70
bool Obj::target(uint32_t id, Arg* arg, void* p4) {
    LockGuard guard(&m_04);
    ElemArray* ops = &m_10;
    int32_t idx = -1;
    for (uint32_t i = 0; i < ops->size && idx == -1; ++i) {
        if (ops->data[i].id == id) {
            idx = i;
        }
    }
    bool add = (idx == -1);
    if (add) {
        Elem e;
        e.id = id;
        BSPathingLocation_ctor(e.m_08, arg);
        e.f38 = arg->f30;
        e.f3c = arg->f34;
        e.f40 = arg->f38;
        e.m_48 = p4;
        BSTArray_Add(ops, &e);
        BSPathingLocation_dtor(e.m_08);
    }
    return add;
}
}   // namespace f4m_142530a70

// @f4 0x142530b80
// MovementAvoidBoxManager::RemoveOperation   movementavoidboxmanager.cpp:155
namespace f4m_142530b90 {
class MovementAvoidBoxOperation
{
public:
    uint32_t senderID;              // 0x00
    char pad04[0x50 - 4];
};

struct BSAutoLock_142530b90
{
    explicit BSAutoLock_142530b90(BSSpinLock* l) throw() : lock(l) { lock->Lock(); }
    ~BSAutoLock_142530b90() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Remove(uint32_t index, uint32_t count) throw();
    T& operator[](uint32_t index) { return ((T*)this->data)[index]; }
};

class MovementAvoidBoxManager
{
public:
    bool RemoveOperation(uint32_t aiSenderID);

    char pad00[4];
    BSSpinLock PendingOperationsLock;       // 0x04
    char padC[4];
    BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator> PendingOperationsA;   // 0x10 (data, capacity), size at 0x20
};

// src: PC_PDB_2019 0x142530b90
bool MovementAvoidBoxManager::RemoveOperation(uint32_t aiSenderID)
{
    BSAutoLock_142530b90 lock(&PendingOperationsLock);
    BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>& ops = PendingOperationsA;
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < ops.size; ++i)
    {
        if (found != 0xffffffff)
            break;
        if (ops[i].senderID == aiSenderID)
            found = i;
    }
    bool result = found != 0xffffffff;
    if (result)
        ops.Remove(found, 1);
    return result;
}
}   // namespace f4m_142530b90

// @f4 0x142531660
// Find<MovementAvoidBoxOperation,FindAvoidBoxOperationByNumericID,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.h:197
namespace f4m_142531670 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride50FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 20 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_142531670

// @f4 0x1425316b0
// BSTArray<MovementAvoidBoxOperation,BSTArrayHeapAllocator>::BSTArray<MovementAvoidBoxOperation,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1425316c0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_1425316c0

// @f4 0x142531700
// MovementAvoidBoxOperation::MovementAvoidBoxOperation   movementavoidboxmanager.cpp:63
namespace f4m_142531710 {
class BSPathingLocation
{
public:
    BSPathingLocation(BSPathingLocation const& rOther);

    unsigned __int64 m_pad_0000[6];                        // +0x00, 48 bytes
};

class MovementAvoidBoxQuery
{
public:
    BSPathingLocation Location;                             // +0x00
    float fRadius;                                          // +0x30
    float fHeightOffset;                                    // +0x34
    float fZAngle;                                          // +0x38
};

class MovementAvoidBoxResultSignal
{
public:
    unsigned char m_pad_0000[24];
};

class MovementAvoidBoxOperation
{
public:
    MovementAvoidBoxOperation(MovementAvoidBoxOperation const& arOperation);
    MovementAvoidBoxOperation(unsigned int aiSenderID, MovementAvoidBoxQuery const& arQuery,
                              MovementAvoidBoxResultSignal& arResult);

    unsigned int iSenderID;                                 // +0x00
    MovementAvoidBoxQuery Query;                            // +0x08
    MovementAvoidBoxResultSignal* pResult;                  // +0x48
};

// src: PC_PDB_2019 0x142531710
MovementAvoidBoxOperation::MovementAvoidBoxOperation(MovementAvoidBoxOperation const& arOperation)
    : iSenderID(arOperation.iSenderID)
    , Query(arOperation.Query)
    , pResult(arOperation.pResult)
{
}
}   // namespace f4m_142531710

// @f4 0x142531770
// MovementAvoidBoxOperation::MovementAvoidBoxOperation   movementavoidboxmanager.cpp:55
namespace f4m_142531780 {
class BSPathingLocation
{
public:
    BSPathingLocation(BSPathingLocation const& rOther);

    unsigned __int64 m_pad_0000[6];                        // +0x00, 48 bytes
};

class MovementAvoidBoxQuery
{
public:
    BSPathingLocation Location;                             // +0x00
    float fRadius;                                          // +0x30
    float fHeightOffset;                                    // +0x34
    float fZAngle;                                          // +0x38
};

class MovementAvoidBoxResultSignal
{
public:
    unsigned char m_pad_0000[24];
};

class MovementAvoidBoxOperation
{
public:
    MovementAvoidBoxOperation(MovementAvoidBoxOperation const& arOperation);
    MovementAvoidBoxOperation(unsigned int aiSenderID, MovementAvoidBoxQuery const& arQuery,
                              MovementAvoidBoxResultSignal& arResult);

    unsigned int iSenderID;                                 // +0x00
    MovementAvoidBoxQuery Query;                            // +0x08
    MovementAvoidBoxResultSignal* pResult;                  // +0x48
};

// src: PC_PDB_2019 0x142531780
MovementAvoidBoxOperation::MovementAvoidBoxOperation(unsigned int aiSenderID, MovementAvoidBoxQuery const& arQuery,
                                                   MovementAvoidBoxResultSignal& arResult)
    : iSenderID(aiSenderID)
    , Query(arQuery)
    , pResult(&arResult)
{
}
}   // namespace f4m_142531780

// @f4 0x1425317d0
// MovementAvoidBoxQuery::MovementAvoidBoxQuery   movementavoidboxquery.h:64
namespace f4m_1425317e0 {
void BSPathingLocation_ctor(void* object, const void* source);

// Copies the common part from the source (BSPathingLocation_ctor) and the three 32-bit values at +0x30; returns the object.
char* MovementAvoidBoxQuery_ctor(char* object, const char* source)
{
    BSPathingLocation_ctor(object, source);
    uint32_t* target = reinterpret_cast<uint32_t*>(object + 0x30);
    const uint32_t* values = reinterpret_cast<const uint32_t*>(source + 0x30);
    target[0] = values[0];
    target[1] = values[1];
    target[2] = values[2];
    return object;
}
}   // namespace f4m_1425317e0

// @f4 0x142531830
// BSTArray<MovementAvoidBoxOperation,BSTArrayHeapAllocator>::~BSTArray<MovementAvoidBoxOperation,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_142531840 {
// src: PC_PDB_2019 0x142531840

extern "C" {
    void BSTArrayBase_dtor(BSTArrayBase*);
    void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
}

class BSPathingLocation {
public:
    ~BSPathingLocation();
    char pad[0x30];
};

class MovementAvoidBoxOperation {
public:
    uint32_t pad00;
    uint32_t pad04;
    BSPathingLocation location;
    uint32_t pad38;
    uint32_t pad3c;
    uint32_t pad40;
    uint32_t pad44;
    void* pad48;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray();

    void DestructItems(uint32_t a_start, uint32_t a_count) {
        if (!a_count) return;
        T* p = (T*)this->data + a_start;
        for (uint32_t i = 0; i < a_count; ++i) {
            p[i].~T();
        }
    }
};

BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::~BSTArray() {
    if (this->data) {
        DestructItems(0, this->size);
        this->Deallocate();
        this->size = 0;
    }
    BSTArrayBase_dtor(static_cast<BSTArrayBase*>(this));
    BSTArrayHeapAllocator_dtor(static_cast<BSTArrayHeapAllocator*>(this));
}
}   // namespace f4m_142531840

// @f4 0x142531910
// MovementAvoidBoxResultSignal::Result::operator=   movementavoidboxresultsignal.h:69
namespace f4m_142531920 {
struct RefCounted_141341290 {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct Obj_141341290 {
    uint32_t unk00;
    uint32_t pad04;
    RefCounted_141341290* ptr;
};

typedef void (*FUN_VTABLE_DTOR_141341290)(RefCounted_141341290*, int);

extern "C" Obj_141341290* MovementAvoidBoxResultSignal_Result_op_assign(Obj_141341290* self, Obj_141341290* src)
{
    self->unk00 = src->unk00;
    RefCounted_141341290* newPtr = src->ptr;
    RefCounted_141341290* oldPtr = self->ptr;
    if (newPtr != oldPtr) {
        if (newPtr != nullptr) {
            _InterlockedIncrement(&newPtr->refCount);
        }
        self->ptr = newPtr;
        if (oldPtr != nullptr) {
            if (_InterlockedDecrement(&oldPtr->refCount) == 0) {
                FUN_VTABLE_DTOR_141341290 dtor =
                    reinterpret_cast<FUN_VTABLE_DTOR_141341290>(oldPtr->vtable[0]);
                dtor(oldPtr, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_142531920

// @f4 0x142531990
// MovementAvoidBoxOperation::`scalar deleting destructor'
namespace f4m_1425319a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingLocation_dtor(void*, int);

void* MovementAvoidBoxOperation_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPathingLocation_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1425319a0

// @f4 0x142531ad0
// BSTArray<MovementAvoidBoxOperation,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142531ae0 {
struct MovementAvoidBoxOperation;  // MovementAvoidBoxOperation

// BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>
struct MovementAvoidBoxOperationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t MovementAvoidBoxOperationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 80  /* sizeof(MovementAvoidBoxOperation) */);
}
}   // namespace f4m_142531ae0

// @f4 0x142531b10
// BSTArray<MovementAvoidBoxOperation,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_142531b20 {
extern "C" void BSPathingLocation_dtor(void* member);

struct _142531b20_Elem {
    uint8_t pad00[0x8];
    uint8_t member[0x48];
    ~_142531b20_Elem() { BSPathingLocation_dtor(member); }
};

struct _ElementArray_142531b20 : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(_142531b20_Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_142531b20_Elem();
            ++p;
        }
    }

    void ClearElements_142531b20(bool dealloc);
};

// Destroys all array elements via BSPathingLocation_dtor and optionally frees the buffer.
// src: reasoned name
void _ElementArray_142531b20::ClearElements_142531b20(bool dealloc) {
    if (data) {
        if (size) {
            DestroyItems((_142531b20_Elem*)data, size);
        }
        if (dealloc) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142531b20

// @f4 0x142531b80
// BSTArray<MovementAvoidBoxOperation,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_142531b90 {
struct PathLocation;
extern void BSPathingLocation_dtor(PathLocation* location);

struct PathLocation {
    float position[3];
    unsigned char locationData[36];
    ~PathLocation() { BSPathingLocation_dtor(this); }
};

class MovementAvoidBoxOperation {
    unsigned char operationData[8];
    PathLocation location;
    unsigned char boxData[24];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x142531b90
void BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    MovementAvoidBoxOperation* first = static_cast<MovementAvoidBoxOperation*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~MovementAvoidBoxOperation();
}
}   // namespace f4m_142531b90

// @f4 0x142531bc0
// BSTArray<MovementAvoidBoxOperation,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_142531bd0 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize50(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x50);
}
}   // namespace f4m_142531bd0

// @f4 0x142531c20
// BSTArray<MovementAvoidBoxOperation,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_142531c30 {
class MovementAvoidBoxResultSignal;

struct BSNavmeshInfo;
struct BSPathingCell;
struct BSPathingLocation {
    float Location[3];
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    ~BSPathingLocation();
};
struct MovementAvoidBoxQuery {
    BSPathingLocation data;
    float x, y, z;
};
class MovementAvoidBoxOperation {
    unsigned int iSenderID;
    MovementAvoidBoxQuery Query;
    MovementAvoidBoxResultSignal* pResult;
};
template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

template <>
// src: PC_PDB_2019 0x142531c30
void BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        MovementAvoidBoxOperation* item = static_cast<MovementAvoidBoxOperation*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~MovementAvoidBoxOperation();
            size = 0;
        }
    } else {
        MovementAvoidBoxOperation* item = static_cast<MovementAvoidBoxOperation*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~MovementAvoidBoxOperation();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(MovementAvoidBoxOperation));
        size -= aiHowMany;
    }
}
}   // namespace f4m_142531c30

// @f4 0x142531cf0
// MovementAvoidBoxResultSignal::Set   movementavoidboxresultsignal.h:120
namespace f4m_142531d00 {
// src: PC_PDB_2019 0x142531d00

class BSPathingDoor
{
public:
    virtual void Destroy(int aDelete);  // vtable +0x00

    long m_refCount;                    // +0x08
};

// Keeps the door alive while the signal holds it.
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}

    T* pObject;     // +0x00

    void Assign(T* pNew)
    {
        if (pNew != pObject)
        {
            T* pOld = pObject;
            if (pNew)
                _InterlockedIncrement(&pNew->m_refCount);
            pObject = pNew;
            if (pOld && _InterlockedDecrement(&pOld->m_refCount) == 0)
                pOld->Destroy(1);
        }
    }
};

class MovementAvoidBoxResultSignal
{
public:
    // What the signal carries, copied as a whole into the signal.
    struct Result
    {
        enum RESULT_TYPE
        {
            RESULT_NONE = 0,
            RESULT_SUCCESS = 1
        };

        RESULT_TYPE eType;                              // +0x00
        BSTSmartPointer<BSPathingDoor> spDoor;          // +0x08
    };

    void Set(const Result& arValue);

private:
    Result Value;       // +0x00
    long   eState;      // +0x10
};

// Stores the result while the other readers are kept out.
void MovementAvoidBoxResultSignal::Set(const MovementAvoidBoxResultSignal::Result& arValue)
{
    while (_InterlockedCompareExchange(&eState, -1, 0) != 0)
    {
    }

    Value.eType = arValue.eType;
    Value.spDoor.Assign(arValue.spDoor.pObject);

    _InterlockedExchange(&eState, 1);
}
}   // namespace f4m_142531d00

// @f4 0x142b3c120
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3c130 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3c130

// @f4 0x142b3c140
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142b3c150 {
extern float DEG_1_f;
extern float DAT_142c9737c;
extern float DEG_45_f;

void init_DEG_45()
{
	DEG_45_f = DAT_142c9737c * DEG_1_f;
}
}   // namespace f4m_142b3c150

// @f4 0x142b3c160
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142b3c170 {
extern float DAT_142c48d60;
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

void bhkConvert_init_fBS2HkScaleSC()
{
	fBS2HkScaleSC_f = DAT_142c48d60 / fHk2BSScaleSC;
}
}   // namespace f4m_142b3c170

// @f4 0x142b3c180
// `dynamic initializer for 'iMaxAvoidBoxCheckPerFrame''   movementavoidboxmanager.cpp:36
namespace f4m_142b3c190 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting iMaxAvoidBoxCheckPerFrame_f;   // INISetting "iMaxAvoidBoxCheckPerFrame:Pathfinding"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_iMaxAvoidBoxCheckPerFrame();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMaxAvoidBoxCheckPerFrame:Pathfinding": registers it with the INISettingCollection.
// src: STRING "iMaxAvoidBoxCheckPerFrame:Pathfinding" (the key of the setting at iMaxAvoidBoxCheckPerFrame_f)
void InitINISetting_iMaxAvoidBoxCheckPerFrame_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&iMaxAvoidBoxCheckPerFrame_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_iMaxAvoidBoxCheckPerFrame);
}
}   // namespace f4m_142b3c190

// @f4 0x142b3c1e0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142b3c1f0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_146594a24;
extern float DAT_146594a28;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_146594a24 = fBS2HkScaleSC_f;
	DAT_146594a28 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142b3c1f0

// @f4 0x142b3c210
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142b3c220 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_146594a14;
extern float DAT_146594a18;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_146594a14 = fHk2BSScaleSC;
	DAT_146594a18 = fHk2BSScaleSC;
}
}   // namespace f4m_142b3c220

// @f4 0x142c03090
// `dynamic atexit destructor for 'iMaxAvoidBoxCheckPerFrame''
namespace f4m_142c030a0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* iMaxAvoidBoxCheckPerFrame_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iMaxAvoidBoxCheckPerFrame:Pathfinding" (the key of the setting at iMaxAvoidBoxCheckPerFrame_f)
void DestroyINISetting_iMaxAvoidBoxCheckPerFrame_Pathfinding()
{
	iMaxAvoidBoxCheckPerFrame_f = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&iMaxAvoidBoxCheckPerFrame_f));
	Setting_dtor(&iMaxAvoidBoxCheckPerFrame_f);
}
}   // namespace f4m_142c030a0
