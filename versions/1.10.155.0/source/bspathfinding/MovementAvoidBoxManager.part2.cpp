#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include <new>

// @f4 0x142530c40
// MovementAvoidBoxManager::RemoveAllPendingOperations   movementavoidboxmanager.cpp:177
namespace f4m_142530c50 {
// src: PC_PDB_2019 0x142530c50

class Ref_142530c50 {
public:
    virtual void Delete(uint32_t flags);
    volatile long m_refCount;
};

struct RefPtr_142530c50 {
    RefPtr_142530c50& operator=(Ref_142530c50* ptr) {
        if (m_ptr) {
            Ref_142530c50* old = m_ptr;
            m_ptr = ptr;
            if (_InterlockedDecrement(&old->m_refCount) == 0) {
                old->Delete(1);
            }
        }
        return *this;
    }
    Ref_142530c50* m_ptr;
};

struct Sub_142530c50 {
    uint32_t m_val0;
    uint32_t m_unk04;
    RefPtr_142530c50 m_ref;
    volatile long m_lock;
};

class BSPathingLocation {
public:
    ~BSPathingLocation();
    uint8_t m_unk00[0x40];
};

struct Elem_142530c50 {
    uint64_t m_unk00;
    BSPathingLocation m_loc;
    Sub_142530c50* m_sub;
};

struct Array_142530c50 : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Clear() {
        Elem_142530c50* it = static_cast<Elem_142530c50*>(data);
        if (it) {
            uint32_t count = size;
            if (count) {
                BSPathingLocation* loc = &it->m_loc;
                uint64_t n = count;
                do {
                    loc->~BSPathingLocation();
                    loc = reinterpret_cast<BSPathingLocation*>(reinterpret_cast<uint8_t*>(loc) + sizeof(Elem_142530c50));
                    --n;
                } while (n);
            }
            Deallocate();
            size = 0;
        }
    }
};

class Host_142530c50 {
public:
    void Clear_142530c50(uint32_t val);

    uint32_t m_unk00;
    BSSpinLock m_lock;
    uint32_t m_unk0C;
    Array_142530c50 m_arr;
};

void Host_142530c50::Clear_142530c50(uint32_t val) {
    BSAutoLock<BSSpinLock> guard(m_lock);
    for (uint32_t i = 0; i < m_arr.size; ++i) {
        Sub_142530c50* s = static_cast<Elem_142530c50*>(m_arr.data)[i].m_sub;
        while (_InterlockedCompareExchange(&s->m_lock, -1, 0) != 0) {
        }
        s->m_val0 = val;
        s->m_ref = nullptr;
        _InterlockedExchange(&s->m_lock, 1);
    }
    m_arr.Clear();
}
}   // namespace f4m_142530c50

// @f4 0x142530d70
// MovementAvoidBoxManager::Update   movementavoidboxmanager.cpp:199
namespace f4m_142530d80 {
extern __declspec(thread) int etMemContextS;
extern unsigned int DAT_1438a7b10;

void BSPathingLocation_dtor(BSPathingLocation* apLocation);

class BSPathingDoor : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingDoor();
};

struct DoorPointer {
    DoorPointer() : pPtr(0) {}
    ~DoorPointer() {
        BSPathingDoor* p = pPtr;
        if (p && _InterlockedExchangeAdd((long*)&p->uiRefCount, -1) - 1 == 0) {
            delete p;
        }
    }
    DoorPointer& operator=(const DoorPointer& arRhs) {
        BSPathingDoor* pOld = pPtr;
        BSPathingDoor* pNew = arRhs.pPtr;
        if (pNew != pOld) {
            if (pNew) {
                _InterlockedIncrement((long*)&pNew->uiRefCount);
            }
            pPtr = pNew;
            if (pOld && _InterlockedExchangeAdd((long*)&pOld->uiRefCount, -1) - 1 == 0) {
                delete pOld;
            }
        }
        return *this;
    }
    BSPathingDoor* pPtr;
};

class MovementAvoidBoxResultSignal {
public:
    class Result {
    public:
        Result() : eType(-1) {}
        int eType;
        DoorPointer spDoor;
    };

    void Set(const Result& arResult) {
        while (_InterlockedCompareExchange(&eState, -1, 0) != 0) {
        }
        kValue = arResult;
        _InterlockedExchange(&eState, 1);
    }

    Result kValue;
    long eState;
};

class MovementAvoidBoxQuery {
public:
    BSPathingLocation Location;
    float fRadius;
    float fHeightOffset;
    float fZAngle;
};

struct MovementAvoidBoxOperation {
    unsigned int iSenderID;
    MovementAvoidBoxQuery Query;
    MovementAvoidBoxResultSignal* pResult;

    ~MovementAvoidBoxOperation() { BSPathingLocation_dtor(&Query.Location); }
};

template <> class BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    MovementAvoidBoxOperation* Buffer() { return static_cast<MovementAvoidBoxOperation*>(data); }

    __forceinline void Clear() {
        if (data) {
            MovementAvoidBoxOperation* pItem = Buffer();
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i) {
                pItem[i].~MovementAvoidBoxOperation();
            }
            size = 0;
        }
    }

    __forceinline void RemoveFirst() {
        if (size == 1) {
            Clear();
        } else {
            Buffer()->~MovementAvoidBoxOperation();
            MoveItems(data, 0, 1, size - 1, sizeof(MovementAvoidBoxOperation));
            --size;
        }
    }
};

struct ScopedMemoryContext {
    __forceinline ScopedMemoryContext(int aiContext) { iSaved = etMemContextS; etMemContextS = aiContext; }
    __forceinline ~ScopedMemoryContext() { etMemContextS = iSaved; }
    int iSaved;
};

class MovementAvoidBoxManager {
public:
    void Update();

private:
    bool CheckAvoidBox(const MovementAvoidBoxQuery& arQuery, MovementAvoidBoxResultSignal::Result& arResult);

public:
    uint32_t uiUnk00;
    BSSpinLock PendingOperationsLock;
    BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator> PendingOperationsA;
};

// src: PC_PDB_2019 0x142530d80
void MovementAvoidBoxManager::Update()
{
    ScopedMemoryContext kContext(0x47);
    uint32_t uiChecked = 0;
    PendingOperationsLock.Lock();
    while (PendingOperationsA.size) {
        if (uiChecked >= DAT_1438a7b10) {
            break;
        }
        MovementAvoidBoxOperation* pOperation = PendingOperationsA.Buffer();
        ++uiChecked;
        MovementAvoidBoxResultSignal::Result result;
        if (CheckAvoidBox(pOperation->Query, result)) {
            pOperation->pResult->Set(result);
            PendingOperationsA.RemoveFirst();
        }
    }
    PendingOperationsLock.Unlock();
}
}   // namespace f4m_142530d80

// @f4 0x1425315c0
// BSTArray<MovementAvoidBoxOperation,BSTArrayHeapAllocator>::ConstructItems<MovementAvoidBoxOperation const &>   bstarray.inl:1352
namespace f4m_1425315d0 {
class MovementAvoidBoxResultSignal;

struct BSNavmeshInfo;
struct BSPathingCell;
struct BSPathingLocation;
void BSPathingLocation_dtor(BSPathingLocation* location);
struct BSPathingLocation {
    float Location[3];
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    ~BSPathingLocation() { BSPathingLocation_dtor(this); }
    BSPathingLocation(const BSPathingLocation& other);
};
void BSPathingLocation_ctor(BSPathingLocation* query, const BSPathingLocation& other);
inline BSPathingLocation::BSPathingLocation(const BSPathingLocation& other) {
    BSPathingLocation_ctor(this, other);
}
struct MovementAvoidBoxQuery {
    BSPathingLocation data;
    float x, y, z;
};
class MovementAvoidBoxOperation {
    unsigned int iSenderID;
    MovementAvoidBoxQuery Query;
    MovementAvoidBoxResultSignal* pResult;
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class Arg> void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, Arg aP0);
};

template <> template <>
// src: PC_PDB_2019 0x1425315d0
void BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::ConstructItems<const MovementAvoidBoxOperation&>(
    unsigned int aiStartIndex, unsigned int aiCount, const MovementAvoidBoxOperation& aP0)
{
    MovementAvoidBoxOperation* next = static_cast<MovementAvoidBoxOperation*>(data) + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            new (next) MovementAvoidBoxOperation(aP0);
            ++next;
        } while (--remaining);
    }
}
}   // namespace f4m_1425315d0
