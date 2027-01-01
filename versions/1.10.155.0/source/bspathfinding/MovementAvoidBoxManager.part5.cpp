#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <intrin.h>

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
