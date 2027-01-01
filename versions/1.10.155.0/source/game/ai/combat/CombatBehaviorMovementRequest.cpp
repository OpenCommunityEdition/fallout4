#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include <windows.h>
#include <emmintrin.h>

// @f4 0x140882370
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140882380 {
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
}   // namespace f4m_140882380

// @f4 0x140882390
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1408823a0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1408823a0

// @f4 0x1408823d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1408823e0 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& lambda_3917b636_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::lambda_3917b636_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_1408823e0

// @f4 0x1408823e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1408823f0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408823f0

// @f4 0x140882430
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140882440 {
// A reference-counted engine object: the heap block, the count and the state
// bits packed above them.  src: reasoned name
struct RefObject {
    void* data;               // 0x00
    int32_t count;            // 0x08
    volatile uint32_t flags;  // 0x0c
};

extern unsigned char* DAT_1458cd0a0;
extern "C" void BSResource_EntryDBBase_ForceLoadEntry(void* manager, RefObject* object);

// Returns the object to the manager when its state is ready.
// src: reasoned name (state transition and manager hand-off)
bool CombatObject_ReturnToManager(void* unused, RefObject** objectPtr)
{
    RefObject* object = *objectPtr;
    unsigned char* manager = DAT_1458cd0a0;
    uint32_t state = object->flags & 0x70000000;
    if ((state + 0xf0000000) & 0xefffffff)
        return true;
    BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, object);
    (void)object->flags;
    return true;
}
}   // namespace f4m_140882440

// @f4 0x140882490
// CombatBehaviorContextMovementRequest::SetRequest   combatbehaviormovementrequest.cpp:66
namespace f4m_1408824a0 {
// CombatBehaviorContextMovementRequest::SetRequest: a new request of no higher priority than an active one is
// marked as superseded; otherwise the current request is finished and replaced.
// src: symbol map (?SetRequest@CombatBehaviorContextMovementRequest@@QEAAXPEAVCombatMovementRequest@@@Z)

class CombatMovementRequest
{
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void Finish();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    // The state lives in the top three bits of the flags, the priority in the two below.
    int32_t GetState() const { return (flags >> 29) & 7; }
    void SetState(int32_t state)
    {
        flags &= 0x1fffffff;
        flags |= state << 29;
    }
    int32_t GetPriority() const { return flags & 0x18000000; }
    bool IsDone() const { return GetState() == 2 || GetState() == 3; }

    long refCount;
    uint32_t unk0c;
    int32_t flags;
};

class CombatBehaviorContextMovementRequest
{
public:
    void SetRequest(CombatMovementRequest* apRequest);

    CombatMovementRequest* spRequest;
};

void CombatBehaviorContextMovementRequest::SetRequest(CombatMovementRequest* apRequest)
{
    if (apRequest && spRequest && spRequest->GetState() == 1 && spRequest->GetPriority() >= apRequest->GetPriority())
    {
        apRequest->SetState(3);
        return;
    }
    if (spRequest)
    {
        spRequest->SetState(spRequest->IsDone() ? spRequest->GetState() : 3);
        spRequest->Finish();
    }
    CombatMovementRequest* old = spRequest;
    if (old != apRequest)
    {
        if (apRequest)
            apRequest->IncRefCount();
        spRequest = apRequest;
        if (old)
            old->DecRefCount();
    }
}
}   // namespace f4m_1408824a0

// @f4 0x140882560
// CombatBehaviorContextMovementRequest::SaveGame   combatbehaviormovementrequest.cpp:85
namespace f4m_140882570 {
struct Actor;
struct SaveBuffer;
struct CombatState
{
    Actor* owner;

    void CombatBehaviorContextMovementRequest_SaveGame(SaveBuffer* buffer);
};

void CombatStaticBlackboard_SaveGame(CombatState* state, SaveBuffer* buffer);
void CombatObjectT_Save(SaveBuffer* buffer, Actor* actor);

void CombatState::CombatBehaviorContextMovementRequest_SaveGame(SaveBuffer* buffer)
{
    CombatStaticBlackboard_SaveGame(this, buffer);
    return CombatObjectT_Save(buffer, owner);
}
}   // namespace f4m_140882570

// @f4 0x140882590
// CombatBehaviorContextMovementRequest::LoadGame   combatbehaviormovementrequest.cpp:94
namespace f4m_1408825a0 {
// A reference-counted object whose second virtual slot releases it.  src: reasoned name
struct RefCounted {
    virtual void slot0();
    virtual void Release();   // +0x08
    int32_t refCount;         // +0x08
};

// The owner holding one reference-counted slot.  src: reasoned name
struct Owner {
    RefCounted* object;       // +0x00
};

extern "C" void CombatStaticBlackboard_LoadGame(Owner* self);
extern "C" void* CombatObjectT_Load(void* arg);

// Rebinds the owner's reference-counted object.  src: reasoned name
void CombatBehaviorContextMovementRequest_LoadGame(Owner* self, void* arg)
{
    CombatStaticBlackboard_LoadGame(self);

    RefCounted* object = (RefCounted*)CombatObjectT_Load(arg);
    RefCounted* previous = self->object;
    if (previous != object) {
        if (object != NULL)
            _InterlockedIncrement((long*)&object->refCount);

        self->object = object;

        if (previous != NULL) {
            long count = _InterlockedDecrement((long*)&previous->refCount);
            if (count == 0)
                previous->Release();
        }
    }
}
}   // namespace f4m_1408825a0

// @f4 0x1408825f0
// CombatBehaviorWaitForMovementRequest::ProcessEvent   combatbehaviormovementrequest.cpp:103
namespace f4m_140882600 {
// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// The stack of behavior objects of one behavior thread.  src: PC_PDB_2019 CombatBehaviorStack
class CombatBehaviorStack {
public:
    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

class CombatBehaviorTreeNode;

// A BSTTuple<const CombatBehaviorTreeNode*, unsigned int>: a node and the stack position of its object.
// src: PC_PDB_2019 BSTTuple
struct Unknown140882600FrameTuple {
    const CombatBehaviorTreeNode* first;
    uint32_t second;
};

// A BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>.  src: PC_PDB_2019 BSTSmallArray
class Unknown140882600FrameArray {
public:
    Unknown140882600FrameTuple* Data() { return (allocator.capacityAndFlag & 0x80000000) ? local : heap; }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        Unknown140882600FrameTuple* heap;
        Unknown140882600FrameTuple local[16];
    };
    BSTArrayBase base;
};

// A thread running a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorThread
class CombatBehaviorThread {
public:
    // The thread and stack frame of a behavior object.  src: PC_PDB_2019 CombatBehaviorThread::ObjectPtr
    class ObjectPtr {
    public:
        template <class T>
        T* Get() const
        {
            return reinterpret_cast<T*>(pThread->Stack.pBuffer + pThread->StackFrameArray.Data()[uiStackIndex].second);
        }

        CombatBehaviorThread* pThread;
        uint32_t uiStackIndex;
    };

    void Resume();  // src: PC_PDB_2019 0x1410c7de0

    ObjectPtr GetContextPtr() const { return ContextPtr; }

    CombatBehaviorStack Stack;
    Unknown140882600FrameArray StackFrameArray;
    uint32_t uiStackPosition;
    ObjectPtr ContextPtr;
};

// The behavior thread of the current OS thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Combat behavior flags.  src: PC_PDB_2019 (CombatFlagsT<int>)
struct Unknown140882600Flags {
    bool IsSet(int flag) const { return ((static_cast<uint32_t>(value) >> flag) & 1) != 0; }
    void Clear(int flag) { value &= ~(1 << flag); }

    int value;
};

class CombatMovementRequest;

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// Sent when a movement request is made.  src: PC_PDB_2019 (CombatMovementRequestEvent)
class CombatMovementRequestEvent {
public:
    NiPointer<CombatMovementRequest> spRequest;
};

// The behavior context that keeps the current movement request.  src: PC_PDB_2019 (CombatBehaviorContextMovementRequest)
class CombatBehaviorContextMovementRequest {
public:
    void SetRequest(CombatMovementRequest* apRequest);
};

// Waits for a movement request and hands it to the movement request context.
// src: PC_PDB_2019 (CombatBehaviorWaitForMovementRequest)
class CombatBehaviorWaitForMovementRequest {
public:
    void ProcessEvent(const CombatMovementRequestEvent& arEvent);

    uint32_t unk00;
    Unknown140882600Flags Flags;
};

// If the behavior is waiting, stops waiting and resumes the behavior thread; then hands the request to the context.
// src: PC_PDB_2019 0x140882600
void CombatBehaviorWaitForMovementRequest::ProcessEvent(const CombatMovementRequestEvent& arEvent)
{
    if (Flags.IsSet(2)) {
        Flags.Clear(2);
        CombatBehaviorController_pCurrentThread->Resume();
    }
    CombatBehaviorController_pCurrentThread->GetContextPtr().Get<CombatBehaviorContextMovementRequest>()->SetRequest(arEvent.spRequest);
}
}   // namespace f4m_140882600

// @f4 0x140882690
// CombatBehaviorMovementRequest::Enter   combatbehaviormovementrequest.cpp:112
namespace f4m_1408826a0 {
// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // Takes a reference on the new object before the old one is let go.
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPointer)
    {
        if (m_pObject != arPointer.m_pObject) {
            T* pOld = m_pObject;
            T* pNew = arPointer.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatMovementRequest: a counted object; its status in the top three bits of the flags at 10)
class CombatMovementRequest : public NiRefObject
{
public:
    // src: reasoned names (the request's state)
    enum STATUS
    {
        STATUS_COMPLETE = 2,
        STATUS_FAILED = 3,
        STATUS_STARTED = 4
    };

    virtual void Unk02() = 0;
    virtual void Unk03();
    virtual void Unk04();
    virtual void Start();   // 28  src: reasoned name (starts the request)

    // src: reasoned name (the status bits)
    STATUS GetStatus() const { return static_cast<STATUS>((iFlags >> 29) & 7); }
    // src: reasoned name (the request has finished, either way)
    bool IsFinished() const { return GetStatus() == STATUS_COMPLETE || GetStatus() == STATUS_FAILED; }

    int iFlags;   // 10
};

// One context on the behavior thread's stack: its offset in the stack's buffer at 0x8 (16 bytes).
struct CombatBehaviorStackEntry
{
    void* pBehavior;
    unsigned int uiOffset;
    unsigned int uiPad0C;
};

// The behavior thread's context stack: a buffer, and a small array of entries (local while bit 31 of the size is set).
struct CombatBehaviorStack
{
    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiPad0C;
    unsigned int uiEntryAllocSize;
    unsigned int uiPad14;
    union
    {
        CombatBehaviorStackEntry* pEntries;
        CombatBehaviorStackEntry kLocalEntries[1];
    };

    template <class T>
    T* GetContext(unsigned int auiIndex) const
    {
        const CombatBehaviorStackEntry* pArray = (uiEntryAllocSize & 0x80000000) ? kLocalEntries : pEntries;
        return reinterpret_cast<T*>(pBuffer + pArray[auiIndex].uiOffset);
    }
};

// src: PC_PDB_2019 (CombatBehaviorThread: the context stack at 0x128, the current index at 0x130)
class CombatBehaviorThread
{
public:
    template <class T>
    T* GetCurrentContext() const { return pStack->GetContext<T>(uiStackIndex); }
    void SetFailed(bool abFailed);
    void Ascend();

    char cThreadData[0x128];
    CombatBehaviorStack* pStack;            // 0x128
    unsigned int uiStackIndex;              // 0x130
};

// src: reasoned name (the combat behavior thread running on this thread)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 (CombatBehaviorMovementRequest)
class CombatBehaviorMovementRequest
{
public:
    void Enter();

    NiPointer<CombatMovementRequest> spRequest;   // 00
};

// src: PC_PDB_2019 0x1408826a0
void CombatBehaviorMovementRequest::Enter()
{
    spRequest = *CombatBehaviorController_pCurrentThread->GetCurrentContext<NiPointer<CombatMovementRequest> >();
    if (spRequest && !spRequest->IsFinished()) {
        if (spRequest->GetStatus() != CombatMovementRequest::STATUS_STARTED)
            spRequest->Start();
    } else {
        const bool bFailed = spRequest && spRequest->GetStatus() == CombatMovementRequest::STATUS_FAILED;
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        pThread->SetFailed(bFailed);
        pThread->Ascend();
    }
}
}   // namespace f4m_1408826a0

// @f4 0x140882780
// CombatBehaviorMovementRequest::Update   combatbehaviormovementrequest.cpp:129
namespace f4m_140882790 {
// src: PC_PDB_2019 0x140882790

class CombatBehaviorThread;
class CombatMovementRequest;

class CombatMovementRequest : public NiRefObject
{
public:
    enum STATE
    {
        STATE_NONE = 0,
        STATE_RUNNING = 1,
        STATE_SUCCEEDED = 2,
        STATE_FAILED = 3,
        STATE_ABORTED = 4
    };

    virtual void GetObjectType() = 0;   // slot 2 (+0x10)
    virtual void SaveGame();            // slot 3 (+0x18)
    virtual void LoadGame();            // slot 4 (+0x20)
    virtual void Start();               // slot 5 (+0x28)
    virtual void Update();              // slot 6 (+0x30)
    virtual void Stop();                // slot 7 (+0x38)

    int32_t iFlags;                     // +0x10: priority in bits 27..28, state in bits 29..31

    int32_t GetState() const { return (iFlags >> 29) & 7; }
    bool IsFinished() const { return static_cast<uint32_t>(GetState() - STATE_SUCCEEDED) <= 1; }
};

struct CombatBehaviorStackEntry882790
{
    void* pNode;                        // +0x00
    uint32_t uiContextOffset;           // +0x08
    uint32_t unk0C;                     // +0x0C
};

struct CombatBehaviorNodeAlloc882790
{
    uint32_t uiCapacity : 31;           // +0x00
    uint32_t bLocal : 1;                // +0x00 (bit 31)
    uint32_t unk04;                     // +0x04
    union                               // +0x08
    {
        CombatBehaviorStackEntry882790 aLocal[16];
        CombatBehaviorStackEntry882790* pHeap;
    };

    CombatBehaviorStackEntry882790* QBuffer()
    {
        if (bLocal)
            return aLocal;
        return pHeap;
    }
};

struct CombatBehaviorContextRef882790
{
    CombatBehaviorThread* pThread;      // +0x00
    uint32_t uiIndex;                   // +0x08
};

class CombatBehaviorThread
{
public:
    void* pBuffer;                          // +0x00
    uint32_t uiCapacity;                    // +0x08
    uint32_t uiTop;                         // +0x0C
    CombatBehaviorNodeAlloc882790 nodes;    // +0x10
    uint32_t uiDepth;                       // +0x118
    uint32_t unk11C;                        // +0x11C
    uint32_t uiSavedIndex;                  // +0x120
    uint32_t unk124;                        // +0x124
    CombatBehaviorContextRef882790 context; // +0x128

    void Ascend();
    void Restart();
    void SetFailed(bool bFailed);
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextMovementRequest
{
public:
    CombatMovementRequest* spRequest;   // +0x00
};

template <class T>
class CombatBehaviorContextAction
{
public:
    T* GetContext() const
    {
        CombatBehaviorContextRef882790 ref = CombatBehaviorController_pCurrentThread->context;
        uint32_t uiOffset = ref.pThread->nodes.QBuffer()[ref.uiIndex].uiContextOffset;
        return reinterpret_cast<T*>(static_cast<char*>(ref.pThread->pBuffer) + uiOffset);
    }
};

class CombatBehaviorMovementRequest : public CombatBehaviorContextAction<CombatBehaviorContextMovementRequest>
{
public:
    CombatMovementRequest* spRequest;   // +0x00
    void Update();
};

// src: PC_PDB_2019 0x140882790
void CombatBehaviorMovementRequest::Update()
{
    if (!spRequest->IsFinished())
        spRequest->Update();

    CombatMovementRequest* pRequest = spRequest;
    if (!pRequest->IsFinished())
        return;

    if (GetContext()->spRequest && GetContext()->spRequest != pRequest)
    {
        CombatBehaviorController_pCurrentThread->Restart();
    }
    else
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        // Q14: reading via spRequest keeps the state reload after the context check
        pThread->SetFailed(spRequest->GetState() == CombatMovementRequest::STATE_FAILED);
        pThread->Ascend();
    }
}
}   // namespace f4m_140882790

// @f4 0x140882870
// CombatBehaviorMovementRequest::Exit   combatbehaviormovementrequest.cpp:147
namespace f4m_140882880 {
// addr: 0x140882880
// src: reasoned from PC_PDB_2019 0x140882880 (CombatBehaviorMovementRequest::Exit)

class CombatMovementRequest140882880 {
public:
    void* pad00[2];
    int iFlags;
};

class CombatBehaviorContextMovementRequest140882880;
class CombatBehaviorMovementRequest140882880;

// CombatBehaviorContextChild<CombatBehaviorContextMovementRequest, CombatBehaviorAction>::GetContext
CombatBehaviorContextMovementRequest140882880* CombatBehaviorContextChild_GetContext(const CombatBehaviorMovementRequest140882880* apThis);
// CombatBehaviorContextMovementRequest::ClearRequest
bool CombatBehaviorContextMovementRequest_ClearRequest(CombatBehaviorContextMovementRequest140882880* apThis);

struct CombatBehaviorStackEntry140882880 {
    void* pData;
    unsigned int uiOffset;
};

struct CombatBehaviorStack140882880 {
    char* pBase;
    void* pad08;
    unsigned int uiFlags;
    unsigned int pad14;
    union {
        CombatBehaviorStackEntry140882880* pEntries;
        CombatBehaviorStackEntry140882880 kEntries[1];
    };
    CombatBehaviorStackEntry140882880* GetEntries() { return (uiFlags & 0x80000000) ? kEntries : pEntries; }
};

struct CombatBehaviorStackRef140882880 {
    CombatBehaviorStack140882880* pStack;
    unsigned int uiIndex;
};

struct CombatBehaviorThread140882880 {
    char pad000[0x128];
    CombatBehaviorStackRef140882880 kCurrent;
};

extern __declspec(thread) CombatBehaviorThread140882880* CombatBehaviorController_pCurrentThread;

class CombatBehaviorMovementRequest140882880 {
public:
    CombatMovementRequest140882880* spRequest;
    void CombatBehaviorMovementRequest_Exit();
};

void CombatBehaviorMovementRequest140882880::CombatBehaviorMovementRequest_Exit()
{
    CombatMovementRequest140882880* pRequest = spRequest;
    if (pRequest && ((pRequest->iFlags >> 29) & 7) != 1) {
        CombatBehaviorThread140882880* pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorStackRef140882880 kRef = pThread->kCurrent;
        if (*(CombatMovementRequest140882880**)(kRef.pStack->pBase + kRef.pStack->GetEntries()[kRef.uiIndex].uiOffset) == pRequest) {
            CombatBehaviorContextMovementRequest_ClearRequest(CombatBehaviorContextChild_GetContext(this));
        }
    }
}
}   // namespace f4m_140882880

// @f4 0x140882920
// CombatBehaviorMovementRequest::LoadGame   combatbehaviormovementrequest.cpp:176
namespace f4m_140882930 {
// The combat behavior thread that runs the current actor's behavior tree.  src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread {
public:
    void Abort();
};

// The behavior thread of the current OS thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatMovementRequest)
class CombatMovementRequest : public CombatSharedObject {
};

// src: PC_PDB_2019 (CombatObjectSharedSaveLoadManager)
class CombatObjectSharedSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// The behavior context action base of a movement request.  src: PC_PDB_2019 (CombatBehaviorContextAction<CombatBehaviorContextMovementRequest>)
class Unknown140882930ContextAction {
};

// A behavior that keeps a combat movement request.  src: PC_PDB_2019 CombatBehaviorMovementRequest
class CombatBehaviorMovementRequest : public Unknown140882930ContextAction {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatMovementRequest> spRequest;
};

// Reads the movement request from a save game; without one the behavior thread stops.  src: PC_PDB_2019 0x140882930
void CombatBehaviorMovementRequest::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spRequest = static_cast<CombatMovementRequest*>(CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    if (!spRequest) {
        CombatBehaviorController_pCurrentThread->Abort();
    }
}
}   // namespace f4m_140882930

// @f4 0x140882990
// CombatMovementRequest::SaveGame   combatbehaviormovementrequest.cpp:190
namespace f4m_1408829a0 {
class SharedArgument;
class InnerPart;

// src: reasoned name. An object whose base part and inner part at +0x10 both receive the same argument.
class TwoPartObject {
public:
    void CombatObjectT_SaveGame(SharedArgument* argument);  // hands the argument to the base part
    void CombatMovementRequest_SaveGame(SharedArgument* argument);

    char unk00[0x10];
    char inner[1];  // 10
};

void CombatFlagsT_SaveGame(void* inner, SharedArgument* argument);  // hands the argument to the inner part

// Gives the argument to the base part, then to the inner part at +0x10.
void TwoPartObject::CombatMovementRequest_SaveGame(SharedArgument* argument)
{
    CombatObjectT_SaveGame(argument);
    CombatFlagsT_SaveGame(inner, argument);
}
}   // namespace f4m_1408829a0

// @f4 0x1408829d0
// CombatMovementRequest::LoadGame   combatbehaviormovementrequest.cpp:199
namespace f4m_1408829e0 {
// CombatMovementRequest_LoadGame: hands the argument to the object itself, then to its member at +0x10.
// src: reasoned (name unknown)

struct Arg_1408829e0;

struct Member_1408829e0 {
    uint64_t unk00;  // 00

    void CombatFlagsT_LoadGame(Arg_1408829e0* a_arg);
};

struct Object_1408829e0 {
    uint64_t         unk00;   // 00
    uint64_t         unk08;   // 08
    Member_1408829e0 member;  // 10

    void CombatObjectT_LoadGame(Arg_1408829e0* a_arg);
    void CombatMovementRequest_LoadGame(Arg_1408829e0* a_arg);
};

void Object_1408829e0::CombatMovementRequest_LoadGame(Arg_1408829e0* a_arg)
{
    CombatObjectT_LoadGame(a_arg);
    member.CombatFlagsT_LoadGame(a_arg);
}
}   // namespace f4m_1408829e0

// @f4 0x140882a50
// CombatMovementRequestFollowActor::CombatMovementRequestFollowActor   combatbehaviormovementrequest.cpp:215
namespace f4m_140882a60 {
extern uint8_t DAT_142c4cc38[];
extern uint8_t DAT_142d0c708[];
extern uint32_t NiRefObject_ms_uiObjects;

uint64_t *
CombatMovementRequestFollowActor_ctor(uint64_t *argument1,uint32_t *argument2,uint32_t *argument3,float argument4,
             int argument5)

{
  *argument1 = (uint64_t)DAT_142c4cc38;
  *(uint32_t *)(argument1 + 1) = 0;
  _InterlockedIncrement((long *)(&NiRefObject_ms_uiObjects));
  *(int *)(argument1 + 2) = argument5 << 0x1b;
  *argument1 = (uint64_t)DAT_142d0c708;
  argument1[3] = 0;
  *(uint32_t *)(argument1 + 4) = *argument2;
  *(uint32_t *)((int64_t)argument1 + 0x24) = *argument3;
  *(float *)(argument1 + 5) = argument4;
  return argument1;
}
}   // namespace f4m_140882a60

// @f4 0x140882aa0
// CombatMovementRequestFollowActor::CombatMovementRequestFollowActor   combatbehaviormovementrequest.cpp:224
namespace f4m_140882ab0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char DAT_142c4cc38[];
extern volatile long NiRefObject_ms_uiObjects;
extern unsigned char DAT_142d0c708[];

uint64_t CombatMovementRequestFollowActor_ctor_2(uint64_t arg1, uint64_t arg2, uint64_t arg3, float arg4, uint64_t arg5, uint64_t arg6)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (static_cast<uint32_t>(arg6) << 0x1b);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d0c708);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg5;
    if (arg5 == 0) {
        const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2);
        *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value7;
        const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg3);
        *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value9;
        *reinterpret_cast<float*>(arg1 + 0x28) = arg4;
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg5)->value);
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value10;
    *reinterpret_cast<float*>(arg1 + 0x28) = arg4;
    return arg1;
}
}   // namespace f4m_140882ab0

// @f4 0x140882d60
// CombatMovementRequestFollowActor::Clear   combatbehaviormovementrequest.cpp:263
namespace f4m_140882d70 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CountedObject_140882d70 {
public:
    virtual ~CountedObject_140882d70();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. An object holding a counted reference at +0x18.
struct HolderAt18_140882d70 {
    char unk00[0x18];
    CountedObject_140882d70* object;  // 18
};

// src: reasoned name (a reset, written out). Forgets the reference at +0x18 and releases it.
void CombatMovementRequestFollowActor_Clear(HolderAt18_140882d70* holder)
{
    CountedObject_140882d70* held = holder->object;
    if (held) {
        holder->object = 0;
        if (_InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }
}
}   // namespace f4m_140882d70

// @f4 0x140882d90
// CombatMovementRequestFollowActor::SaveGame   combatbehaviormovementrequest.cpp:282
namespace f4m_140882da0 {
class BGSSaveGameBuffer;
class Actor;
class CombatPath;

struct BSPointerHandleBits {
    uint32_t bits;
};

struct NiPointerActor {
    Actor* ptr;
};

struct NiPointerActorWide {
    Actor* ptr;
    uint8_t padding[8];
};

struct NiRefObject {
    virtual void Destroy() = 0;     // vtable slot 0
    virtual void DeleteThis() = 0;  // vtable slot 1
    uint32_t refCount;              // 0x08
};

class BGSSaveGameBuffer {
public:
    void* vftable;             // 0x00
    void* Buffer;              // 0x08
    uint32_t iBufferSize;      // 0x10
    uint32_t iBufferPosition;  // 0x14
};

class CombatMovementRequestFollowActor {
public:
    void* vftable;       // 0x00
    uint8_t padding0[8]; // 0x08
    int Flags;           // 0x10
    uint8_t padding1[4]; // 0x14
    CombatPath* spPath;  // 0x18
    uint32_t hActor;     // 0x20
    uint32_t hTarget;    // 0x24
    float fDistance;     // 0x28

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;  // src: PC_PDB_2019 0x140882da0
};

void CombatObjectT_SaveGame(void* self, BGSSaveGameBuffer* buffer);
void CombatFlagsT_SaveGame(const void* flags, BGSSaveGameBuffer* buffer);
void CombatObjectT_Save_2(BGSSaveGameBuffer* buffer, void* object);
void BSPointerHandleManagerInterface_GetSmartPointer(const BSPointerHandleBits* handle, NiPointerActor* out);
void BSPointerHandleManagerInterface_GetSmartPointer(const BSPointerHandleBits* handle, NiPointerActorWide* out);
void BGSSaveGameBuffer_SaveFormID(BGSSaveGameBuffer* buffer, const Actor* form, unsigned int flags);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, unsigned int size);

void CombatMovementRequestFollowActor::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    union {
        Actor* actorPtr;
        uint32_t position;
    } scratch;

    CombatObjectT_SaveGame((void*)this, apSaveGameBuffer);
    CombatFlagsT_SaveGame(&Flags, apSaveGameBuffer);
    CombatObjectT_Save_2(apSaveGameBuffer, spPath);

    BSPointerHandleBits handleActor;
    handleActor.bits = hActor;
    NiPointerActor actorOut;
    actorOut.ptr = nullptr;

    uint32_t reserved;
    if (&reserved == nullptr) {
        return;
    }

    BSPointerHandleManagerInterface_GetSmartPointer(&handleActor, &actorOut);
    scratch.actorPtr = actorOut.ptr;
    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, scratch.actorPtr, 0);
    if (scratch.actorPtr) {
        NiRefObject* refObject = (NiRefObject*)((char*)scratch.actorPtr + 0x20);
        if ((_InterlockedDecrement((long*)&refObject->refCount) & 0x3ff) == 0) {
            refObject->DeleteThis();
        }
    }

    BSPointerHandleBits handleTarget;
    handleTarget.bits = hTarget;
    NiPointerActorWide targetOut;
    targetOut.ptr = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(&handleTarget, &targetOut);
    scratch.actorPtr = targetOut.ptr;
    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, scratch.actorPtr, 0);
    if (scratch.actorPtr) {
        NiRefObject* refObject = (NiRefObject*)((char*)scratch.actorPtr + 0x20);
        if ((_InterlockedDecrement((long*)&refObject->refCount) & 0x3ff) == 0) {
            refObject->DeleteThis();
        }
    }

    float distance = fDistance;
    scratch.position = apSaveGameBuffer->iBufferPosition + 4;
    if (scratch.position > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, scratch.position);
    }
    *(float*)((char*)apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = distance;
    apSaveGameBuffer->iBufferPosition = scratch.position;
}
}   // namespace f4m_140882da0

// @f4 0x140882eb0
// CombatMovementRequestFollowActor::LoadGame   combatbehaviormovementrequest.cpp:295
namespace f4m_140882ec0 {
// An untyped handle to a reference.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A typed handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

class Actor;

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);

    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public NiRefObject {
public:
    virtual void LoadGame(LoadBuffer* apLoadGameBuffer);

    static Object* Load(LoadBuffer* apLoadGameBuffer);

    // CombatObjectT::LoadGame, called directly.  src: PC_PDB_2019 0x14108b4d0
    void CombatObjectT_LoadGame(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// src: PC_PDB_2019 (CombatObjectSharedSaveLoadManager)
class CombatObjectSharedSaveLoadManager;

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

// A set of combat flags.  src: PC_PDB_2019 CombatFlagsT
template <class T>
class CombatFlagsT {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    T Flags;
};

// A request to move in combat.  src: PC_PDB_2019 CombatMovementRequest
class CombatMovementRequest : public CombatSharedObject {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatObjectT_LoadGame(apLoadGameBuffer);
        Flags.LoadGame(apLoadGameBuffer);
    }

    CombatFlagsT<int> Flags;
};

// A request to follow an actor.  src: PC_PDB_2019 CombatMovementRequestFollowActor
class CombatMovementRequestFollowActor : public CombatMovementRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    float fDistance;
};

// Reads the request, its path, the two actors and the distance from a save game.  src: PC_PDB_2019 0x140882ec0
void CombatMovementRequestFollowActor::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatMovementRequest::LoadGame(apLoadGameBuffer);
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    apLoadGameBuffer->LoadFormID(hActor);
    apLoadGameBuffer->LoadFormID(hTarget);
    apLoadGameBuffer->LoadDataEndian(&fDistance, sizeof(fDistance), sizeof(fDistance));
}
}   // namespace f4m_140882ec0

// @f4 0x140882f40
// CombatMovementRequestFollowActor::GetObjectType   combatbehaviormovementrequest.cpp:25
namespace f4m_140882f50 {
extern uint32_t DAT_145a5c874;
extern const char DAT_142d0c748[];
extern uint32_t DAT_145a5c870;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatMovementRequestFollowActor_GetObjectType()
{
    if ((DAT_145a5c874 & 1) == 0) {
        DAT_145a5c874 |= 1;
        DAT_145a5c870 = CombatObjectBase_GenerateClassType(DAT_142d0c748);
    }
    return DAT_145a5c870;
}
}   // namespace f4m_140882f50

// @f4 0x140882fc0
// <lambda_86ccd29d550d72b1d5211e491da2e0a6>::operator()   combatpathingrequest.h:70
namespace f4m_140882fd0 {
struct Node_140882fd0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_140882fd0* a_node, Node_140882fd0* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_140882fd0
{
    Node_140882fd0* node;
};

uint32_t lambda_86ccd29d_op_call(NodeRef_140882fd0* a_this, Node_140882fd0* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_140882fd0

// @f4 0x140883030
// <lambda_e1edc553fb2e7dab8f8aff1304e9f909>::operator()   combatpathingrequest.h:71
namespace f4m_140883040 {
struct Node_140883040
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_140883040* a_node, Node_140883040* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_140883040
{
    Node_140883040* node;
};

uint32_t lambda_e1edc553_op_call(NodeRef_140883040* a_this, Node_140883040* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_140883040

// @f4 0x1408830a0
// <lambda_845e2f592113bde041b6280d0dbd8250>::operator()   combatpathingrequest.h:72
namespace f4m_1408830b0 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** CombatMathUtilities_pCheckIntersectionFunctionArray;  // a collision pair dispatch table, indexed by the two shape types

// src: reasoned name. The head of a collision shape: its type index at +2 and flags at +3.
struct CollisionShapeHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    uint8_t flags;   // 03
};

// src: reasoned name. A query holding the shape tested against.
struct CollisionPairQuery {
    CollisionShapeHeader* other;  // 00
};

// Looks up the pair handler for the two shape types and asks it about the pair.
inline bool Handle_145a5cf50(CollisionShapeHeader* shape, CollisionShapeHeader* other)
{
    return reinterpret_cast<bool (*)(CollisionShapeHeader*, CollisionShapeHeader*)>(
        CombatMathUtilities_pCheckIntersectionFunctionArray[shape->type][other->type])(shape, other);
}

// src: reasoned name (one instance of a collision filter template). 1 unless the shape takes part (flag 0x80) and the pair handler disagrees with its expected answer (flag bit 0).
uint32_t lambda_845e2f59_op_call(CollisionPairQuery* query, CollisionShapeHeader* shape)
{
    if (shape->flags & 0x80) {
        if (Handle_145a5cf50(shape, query->other) != (shape->flags & 1)) {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1408830b0

// @f4 0x140883100
// CombatBehaviorTreeMovementRequest::Initialize   combatbehaviormovementrequest.cpp:38
namespace f4m_140883110 {
struct BehaviorTree;
struct MemoryManager;
struct FixedString { const char* text; };
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct TreeBranch : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSTArrayBase_dtor(BSTArrayBase*);
inline void TreeBranch::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
void CombatBehaviorTreeNode_ctor(TreeNode*);
TreeBranch* CombatBehaviorTree_AddNode(TreeBranch*, const char*, TreeNode*);
TreeBranch* CombatBehaviorTree_TreeBuilder_op_convert(TreeBranch*, TreeBranch*);
TreeBranch* CombatBehaviorTree_TreeBuilder_op_at(TreeBranch*, TreeBranch*);
TreeNode* CombatBehaviorTree_TreeBuilder_GetNode(TreeBranch*);
void CombatBehaviorTreeNode_AddChild(TreeNode*, TreeNode*);
void CombatBehaviorTree_CreateTree(BehaviorTree*, TreeNode*);
FixedString* BSFixedString_ctor(FixedString*, const char*);
void BSFixedString_op_assign(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(T), 0, false));
}


extern const char DAT_142d0cba8;
extern const char DAT_142d0cae8;
extern const char DAT_142d0ca18;
extern const char DAT_142d0cc28;
extern const char DAT_142d0ad98;
extern const char DAT_142d0c9b8;
extern const char DAT_142d0c8f8;
struct MovementContext;
struct Blackboard;
struct Flag;
bool CombatBehaviorContextMovementRequest_ClearRequest(MovementContext*);
bool CombatBlackboard_CheckFlag(const Blackboard*, const Flag*);
extern Flag CombatBlackboardDisableMovementRequestFlag_f;
extern FixedString CombatMovementResource;
void BSFixedString_ctor_2(FixedString*,const FixedString*);
struct ResourceNode : TreeNode { FixedString resource; unsigned priority; };
struct EvaluateNode : TreeNode { bool (*evaluate)(MovementContext*); };
struct Expression { bool (*test)(const Blackboard*,const Flag*); const Flag* flag; };
struct ConditionNode : TreeNode { Expression predicate; bool inverted; };

void CombatBehaviorTreeMovementRequest_Initialize(BehaviorTree* tree) {
    TreeNode* movement;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0cba8;
        movement=storage;
    } else {
        movement=0;
    }
    ResourceNode* resource;
    if (ResourceNode* storage=AllocateNode<ResourceNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0cae8;
        BSFixedString_ctor_2(&storage->resource,&CombatMovementResource);
        storage->priority=5;
        resource=storage;
    } else {
        resource=0;
    }
    EvaluateNode* evaluate;
    if (EvaluateNode* storage=AllocateNode<EvaluateNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0ca18;
        storage->evaluate=CombatBehaviorContextMovementRequest_ClearRequest;
        evaluate=storage;
    } else {
        evaluate=0;
    }
    Expression predicate={CombatBlackboard_CheckFlag,&CombatBlackboardDisableMovementRequestFlag_f};
    ConditionNode* condition;
    if (ConditionNode* storage=AllocateNode<ConditionNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0cc28;
        storage->predicate=predicate;
        storage->inverted=false;
        condition=storage;
    } else {
        condition=0;
    }

    char label[260];
    FormatTextBuffer(label,sizeof(label),"ConditionalNode - %s","Check Movement Request Disabled");
    FixedString text;
    BSFixedString_op_assign(&condition->name,BSFixedString_ctor(&text,label));
    BSFixedString_dtor(&text);
    CombatBehaviorTreeNode_AddChild(condition,evaluate);
    TreeBranch checked;
    CombatBehaviorTree_AddNode(&checked,"Check Movement Request Disabled",evaluate);
    TreeNode* sequence;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0ad98;
        sequence=storage;
    } else {
        sequence=0;
    }
    TreeNode* wait;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0c9b8;
        wait=storage;
    } else {
        wait=0;
    }
    TreeNode* context;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0c8f8;
        context=storage;
    } else {
        context=0;
    }

    TreeBranch movementBranch,resourceBranch,sequenceBranch,waitBranch,contextBranch;
    TreeBranch* children=CombatBehaviorTree_AddNode(&movementBranch,"Movement Request",movement);
    children=CombatBehaviorTree_TreeBuilder_op_at(CombatBehaviorTree_AddNode(&resourceBranch,"Acquire Movement Resource",resource),children);
    children=CombatBehaviorTree_TreeBuilder_op_convert(&checked,children);
    children=CombatBehaviorTree_TreeBuilder_op_at(CombatBehaviorTree_AddNode(&sequenceBranch,"Acquire Movement Resource Sequence",sequence),children);
    children=CombatBehaviorTree_TreeBuilder_op_at(CombatBehaviorTree_AddNode(&waitBranch,"Wait For Movement Request",wait),children);
    children=CombatBehaviorTree_TreeBuilder_op_at(CombatBehaviorTree_AddNode(&contextBranch,"Movement Request Context",context),children);
    CombatBehaviorTree_CreateTree(tree,CombatBehaviorTree_TreeBuilder_GetNode(children));
    contextBranch.Release();
    waitBranch.Release();
    sequenceBranch.Release();
    checked.Release();
    resourceBranch.Release();
    movementBranch.Release();
}
}   // namespace f4m_140883110

// @f4 0x1408835f0
// <lambda_c8cafc33cb32f68b77b32bf9f43736b6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140883600 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_c8cafc33_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140883600

// @f4 0x140883670
// <lambda_b173648e91b3e69353a8e8ee439aa86d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140883680 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_b173648e_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140883680

// @f4 0x140883700
// <lambda_78739313ba03bb6629fb330990294826>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140883710 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_78739313_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140883710

// @f4 0x140883720
// <lambda_78739313ba03bb6629fb330990294826>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140883730 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_78739313(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140883730

// @f4 0x140883770
// <lambda_435c43ed8103a2d4822895c742c70501>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140883780 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140883780 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140883780 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140883780* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140883780* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_435c43ed_op_call(void* context, Entry140883780** item)
{
    EntryManager140883780* manager = DAT_1438ccfd0;
    Entry140883780* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140883780

// @f4 0x1408837c0
// <lambda_435c43ed8103a2d4822895c742c70501>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1408837d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_435c43ed(ManagedObject* const& object)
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
}   // namespace f4m_1408837d0

// @f4 0x140883860
// CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard,bool (__cdecl CombatBlackboard::*)(CombatBlackboardFlag const *)const,CombatBlackboardFlag *> >::operator<bool> bool   combatbehaviorexpression.h:63
namespace f4m_140883870 {
struct CallbackContext;
struct Callback
{
    void (*invoke)(CallbackContext* context, void* payload);
    void* payload;
};

CallbackContext* CombatBehaviorController_GetCurrentCombatBlackboard();

void CombatBehaviorExpression_op_lessbool(const Callback* callback)
{
    CallbackContext* context = CombatBehaviorController_GetCurrentCombatBlackboard();
    return callback->invoke(context, callback->payload);
}
}   // namespace f4m_140883870

// @f4 0x1408838d0
// CombatBehaviorMemberFunc1<CombatBlackboard,bool (__cdecl CombatBlackboard::*)(CombatBlackboardFlag const *)const,CombatBlackboardFlag *>::operator<bool> bool   combatbehaviorexpression.h:157
namespace f4m_1408838e0 {
struct Callback {
    void* (*fn)(void*, void*);
    void* arg;
    void* CombatBehaviorMemberFunc1_op_lessbool();
};

void* CombatBehaviorController_GetCurrentCombatBlackboard();

void* Callback::CombatBehaviorMemberFunc1_op_lessbool()
{
    void* r = CombatBehaviorController_GetCurrentCombatBlackboard();
    return fn(r, arg);
}
}   // namespace f4m_1408838e0

// @f4 0x1408839f0
// CombatBehaviorStack::Allocate<CombatBehaviorAcquireResource>   combatbehaviorstack.inl:74
namespace f4m_140883a00 {
// class key unknown (no RTTI)
class CombatBehaviorAcquireResource {
public:
    // CombatBehaviorAcquireResource::CombatBehaviorAcquireResource  // src: modding community (Buffout 4 PDB)
    CombatBehaviorAcquireResource* CombatBehaviorAcquireResource_ctor();

    uint8_t data[0x18];  // src: reasoned (the size the code reserves)
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object sits on the stack.  src: reasoned
    struct Handle {
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    template <class T>
    Handle Allocate();

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// Pushes a new T (its size rounded up to 4 bytes) and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::Handle CombatBehaviorStack::Allocate<CombatBehaviorAcquireResource>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorAcquireResource) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    Handle handle;
    handle.stack = this;
    handle.offset = size;
    size = newSize;
    CombatBehaviorAcquireResource* object = reinterpret_cast<CombatBehaviorAcquireResource*>(buffer + handle.offset);
    if (object) {
        object->CombatBehaviorAcquireResource_ctor();
    }
    return handle;
}
}   // namespace f4m_140883a00

// @f4 0x140883a40
// CombatBehaviorStack::Allocate<CombatBehaviorAcquireResource,BSFixedString,enum CombatBehaviorResource::PRIORITY>   combatbehaviorstack.inl:99
namespace f4m_140883a50 {
// Appends a 0x18-byte record to the byte buffer: makes room (CombatBehaviorStack_CheckBuffer), returns a reference (buffer, offset) to
// the new record and constructs it in place from `source` and `value` (CombatBehaviorAcquireResource_ctor_2 with a trailing 0, skipped for
// a null address like a placement new). Real names unknown.

struct Source140883a50;

struct Record140883a50
{
    void CombatBehaviorAcquireResource_ctor_2(Source140883a50* source, uint32_t value, uint32_t flags);   // constructor

    char data[0x18];
};

struct ByteBuffer140883a50;

struct RecordRef140883a50
{
    ByteBuffer140883a50* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer140883a50
{
    RecordRef140883a50 Append(Source140883a50* source, const uint32_t& value);
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef140883a50 ByteBuffer140883a50::Append(Source140883a50* source, const uint32_t& value)
{
    uint32_t newSize = size + sizeof(Record140883a50);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordRef140883a50 ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    Record140883a50* record = (Record140883a50*)(data + ref.offset);
    if (record)
        record->CombatBehaviorAcquireResource_ctor_2(source, value, 0);
    return ref;
}
}   // namespace f4m_140883a50

// @f4 0x140883ac0
// CombatBehaviorStack::Allocate<CombatBehaviorContextMovementRequest>   combatbehaviorstack.inl:74
namespace f4m_140883ad0 {
// Stand-in for the descriptor returned by the element-info query.
struct ItemInfo {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t itemSize;
};

// Stand-in for the growable container stored at the first argument.
struct Container {
    void* data;
    uint32_t unk08;
    uint32_t count;
};

struct RangeOut {
    Container* container;
    uint32_t start;
};

ItemInfo* BSTSingletonImplicit_QInstance(Container* container);
void CombatBehaviorStack_CheckBuffer(Container* container, uint32_t size);
void CombatStaticBlackboard_ctor(void* block);

RangeOut* CombatBehaviorStack_Allocate(Container* container, RangeOut* out) {
    ItemInfo* info = BSTSingletonImplicit_QInstance(container);
    uint32_t size = (info->itemSize + 3) & ~3u;
    size = (size + 8) & ~3u;
    size += container->count;

    CombatBehaviorStack_CheckBuffer(container, size);

    uint32_t start = container->count;
    container->count = size;

    out->container = container;
    out->start = start;

    void* oldBlock = (char*)container->data + start;
    if (oldBlock) {
        CombatStaticBlackboard_ctor(oldBlock);
        *(void**)oldBlock = 0;
    }
    return out;
}
}   // namespace f4m_140883ad0

// @f4 0x140883b30
// CombatBehaviorStack::Allocate<CombatBehaviorMovementRequest>   combatbehaviorstack.inl:74
namespace f4m_140883b40 {
struct Elem8_140883b40 { uint64_t unk00_64; };

struct Iter_140883b40 {
    void* arr;
    uint32_t off;
    Iter_140883b40(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr_140883b40 {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    Iter_140883b40 CombatBehaviorStack_Allocate_2();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter_140883b40 Arr_140883b40::CombatBehaviorStack_Allocate_2() {
    uint32_t newSize = sizeBytes + 8;
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t oldSize = sizeBytes;
    Iter_140883b40 it(this, oldSize);
    sizeBytes = newSize;
    Elem8_140883b40* p = reinterpret_cast<Elem8_140883b40*>(data + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace f4m_140883b40

// @f4 0x140883b80
// CombatBehaviorStack::Allocate<CombatBehaviorWaitForMovementRequest>   combatbehaviorstack.inl:74
namespace f4m_140883b90 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorEventSink_ctor(void* ptr);

struct Cls_140883b90 {
    void* data;
    uint32_t unk08;
    uint32_t offset;
};

struct Out_140883b90 {
    Cls_140883b90* owner;
    uint32_t offset;
};

extern "C" Out_140883b90* CombatBehaviorStack_Allocate_3(Cls_140883b90* self, Out_140883b90* out)
{
    uint32_t newOffset = self->offset + 8;
    CombatBehaviorStack_CheckBuffer(self, newOffset);
    uint32_t oldOffset = self->offset;
    self->offset = newOffset;
    out->owner = self;
    out->offset = oldOffset;
    uint8_t* p = static_cast<uint8_t*>(self->data) + oldOffset;
    if (p != nullptr) {
        CombatBehaviorEventSink_ctor(p + 1);
        *reinterpret_cast<uint32_t*>(p + 4) = 3;
    }
    return out;
}
}   // namespace f4m_140883b90

// @f4 0x140883be0
// CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard,bool (__cdecl CombatBlackboard::*)(CombatBlackboardFlag const *)const,CombatBlackboardFlag   combatbehaviortree.inl:178
namespace f4m_140883bf0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900() throw();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x28 - 0x8];
};

class CombatBlackboardFlag
{
};

class CombatBlackboard
{
};

template <class Context, class Function, class Argument>
class CombatBehaviorMemberFunc1
{
public:
    Function function;
    Argument argument;
};

template <class Expression>
class CombatBehaviorExpression
{
public:
    Expression expression;
};

template <class Expression>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeConditionalNode(const Expression& expression, bool negate) throw() : expression(expression), negate(negate) {}
    virtual ~CombatBehaviorTreeConditionalNode();

    Expression expression;   // 0x28
    bool negate;             // 0x38
};

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(const CombatBlackboardFlag*) const, CombatBlackboardFlag*> > FlagExpression_140883bf0;

// Allocates a conditional node for the flag expression.
CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900* CombatBehaviorTree_CreateConditionalNode(const FlagExpression_140883bf0* expression, bool negate)
{
    return new CombatBehaviorTreeConditionalNode<FlagExpression_140883bf0>(*expression, negate);
}
}   // namespace f4m_140883bf0

// @f4 0x140883c80
// CombatBehaviorTree::CreateContext<CombatBehaviorContextMovementRequest>   combatbehaviortree.inl:186
namespace f4m_140883c90 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI

// src: RTTI
class CombatBehaviorContextMovementRequest;

// src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeCreateContextNode();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node that creates the combat context)
template <class Context>
CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<Context>::Create()
{
    return new CombatBehaviorTreeCreateContextNode<Context>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::Create();
}   // namespace f4m_140883c90

// @f4 0x140883d10
// CombatBehaviorTree::CreateObject<CombatBehaviorAcquireResource,BSFixedString,enum CombatBehaviorResource::PRIORITY>   combatbehaviortree.inl:119
namespace f4m_140883d20 {
extern uint8_t DAT_142d0cae8[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void CombatBehaviorTreeNode_ctor(uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint32_t, uint64_t, uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t * CombatBehaviorTree_CreateObject(uint64_t arg1,uint32_t *arg2)
{
  uint64_t *value1;
  
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)((uint64_t)&DAT_1438cce00));
  }
  value1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(DAT_1438cc980), (uint32_t)(0x38), (uint64_t)(0), (uint64_t)(0));
  if (value1 != (uint64_t *)0x0) {
    CombatBehaviorTreeNode_ctor((uint64_t)(value1));
    *value1 = (uint64_t)DAT_142d0cae8;
    BSFixedString_ctor_2((uint64_t)(value1 + 5), (uint64_t)(arg1));
    *(uint32_t *)(value1 + 6) = *arg2;
    return value1;
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_140883d20

// @f4 0x140883db0
// CombatBehaviorTree::CreateObject<CombatBehaviorMovementRequest>   combatbehaviortree.inl:100
namespace f4m_140883dc0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorMovementRequest;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorMovementRequest>::Create();
}   // namespace f4m_140883dc0

// @f4 0x140883e20
// CombatBehaviorTree::CreateObject<CombatBehaviorWaitForMovementRequest>   combatbehaviortree.inl:100
namespace f4m_140883e30 {
struct MemoryManager;
class CombatBehaviorWaitForMovementRequest;
class CombatBehaviorTreeNode;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node) throw();

class __declspec(novtable) CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNode() throw() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode() {}

private:
    const char* name;
    CombatBehaviorTreeNode* child;
    CombatBehaviorTreeNode* sibling;
    uint32_t state;
};

template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNodeObject() throw() {}
    virtual ~CombatBehaviorTreeNodeObject() {}
};

CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_2()
{
    typedef CombatBehaviorTreeNodeObject<CombatBehaviorWaitForMovementRequest> WaitNode;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(WaitNode), 0, false);
    return memory ? new (memory) WaitNode : 0;
}
}   // namespace f4m_140883e30

// @f4 0x140883e90
// CombatBehaviorStack::Deallocate<CombatBehaviorAcquireResource>   combatbehaviorstack.inl:138
namespace f4m_140883ea0 {
// src: reasoned name. A 0x18-byte element of a byte stack; 0x1410c6370 destroys one.
struct StackElement_1410c6370 {
    char bytes[0x18];

    void CombatBehaviorAcquireResource_dtor();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x18-byte element and pops it.
void CombatBehaviorStack_Deallocate(ByteStack* stack)
{
    reinterpret_cast<StackElement_1410c6370*>(stack->block + (stack->used - 0x18))->CombatBehaviorAcquireResource_dtor();
    stack->used -= 0x18;
}
}   // namespace f4m_140883ea0

// @f4 0x140883ec0
// CombatBehaviorStack::Deallocate<CombatBehaviorContextMovementRequest>   combatbehaviorstack.inl:138
namespace f4m_140883ed0 {
// Global block allocator returned by the shared accessor.
struct BlockAllocator {
    uint32_t unknown0;
    uint32_t unknown4;
    uint32_t unknown8;
    uint32_t unknownC;
    uint32_t unknown10;
    uint32_t unknown14;
    uint32_t overhead;   // +0x18
};

BlockAllocator* BSTSingletonImplicit_QInstance();
void CombatBehaviorContextMovementRequest_dtor(void* block);

// A bump allocator working downwards through its buffer.  src: reasoned name
struct BlockPool {
    char* base;            // +0x0
    uint32_t unknown8;     // +0x8
    uint32_t remaining;    // +0xc

    void Release();
};

void BlockPool::Release()
{
    uint32_t size = ((BSTSingletonImplicit_QInstance()->overhead + 3) & ~3u) + 8;
    CombatBehaviorContextMovementRequest_dtor(base + (remaining - size));
    remaining -= (size + 3) & ~3u;
}
}   // namespace f4m_140883ed0

// @f4 0x140883f00
// CombatBehaviorStack::Deallocate<CombatBehaviorMovementRequest>   combatbehaviorstack.inl:138
namespace f4m_140883f10 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class RefCountedStackObject {
public:
    virtual ~RefCountedStackObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

// src: reasoned name. A stack entry whose first field holds a reference to an object; destroying it releases that
// reference.
struct ObjectStackEntry {
    ~ObjectStackEntry()
    {
        RefCountedStackObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    RefCountedStackObject* object;  // 00
};

// src: reasoned name (one instance of a template). Destroys the top 0x8-byte entry, which releases the object it
// holds, then pops it.
void CombatBehaviorStack_Deallocate_2(EntryByteStackTop* stack)
{
    reinterpret_cast<ObjectStackEntry*>(stack->data + (stack->top - 0x8))->~ObjectStackEntry();
    stack->top -= 0x8;
}
}   // namespace f4m_140883f10

// @f4 0x140883f30
// CombatBehaviorStack::Deallocate<CombatBehaviorWaitForMovementRequest>   combatbehaviorstack.inl:138
namespace f4m_140883f40 {
// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

void CombatBehaviorWaitForMovementRequest_scalar_deleting_destructor(void* entry, uint32_t unk);  // destroys one 0x8-byte entry

// src: reasoned name (one instance of a template). Destroys the top 0x8-byte entry and pops it.
void CombatBehaviorStack_Deallocate_3(EntryByteStackTop* stack)
{
    CombatBehaviorWaitForMovementRequest_scalar_deleting_destructor(stack->data + (stack->top - 0x8), 0);
    stack->top -= 0x8;
}
}   // namespace f4m_140883f40

// @f4 0x140883f60
// CombatBehaviorTree::EvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest,bool (__cdecl CombatBehaviorContextMovementRequest::*)(void)> > >   combatbehaviortree.inl:160
namespace f4m_140883f70 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d0ca18;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_EvaluateFunction(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d0ca18;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_140883f70

// @f4 0x140883fe0
// Find<CombatStaticBlackboardMemberBase const *,bool __cdecl(CombatBlackboardMemberBase const *,BSFixedString const &),BSTArrayHeapAllocator,BSFixedString>   bstarrayalg.h:197
namespace f4m_140883ff0 {
class CombatBlackboardMemberBase {};
class CombatStaticBlackboardMemberBase : public CombatBlackboardMemberBase {};
class BSFixedString;
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};

template<class T, class Predicate, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator>&, const Value&, unsigned, Predicate&);

typedef bool MemberPredicate(const CombatBlackboardMemberBase*, const BSFixedString&);

template<>
// src: PC_PDB_2019 0x140883ff0
unsigned Find<const CombatStaticBlackboardMemberBase*, MemberPredicate, BSTArrayHeapAllocator, BSFixedString>(
    const BSTArray<const CombatStaticBlackboardMemberBase*, BSTArrayHeapAllocator>& arArray, const BSFixedString& arValue,
    unsigned aiStartIndex, MemberPredicate& arFunctor)
{
    unsigned found = ~0u;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const CombatStaticBlackboardMemberBase* const* entries = static_cast<const CombatStaticBlackboardMemberBase* const*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace f4m_140883ff0

// @f4 0x140884190
// CombatBehaviorStack::GetObjectSize<CombatBehaviorContextMovementRequest>   combatbehaviorstack.h:97
namespace f4m_1408841a0 {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* BSTSingletonImplicit_QInstance(SizedSource* source);  // the description of the source

// src: reasoned name. Returns the source's size rounded up to a multiple of 4, plus an 8-byte header.
uint32_t CombatBehaviorStack_GetObjectSize(SizedSource* source)
{
    return ((BSTSingletonImplicit_QInstance(source)->size + 3) & ~3u) + 8;
}
}   // namespace f4m_1408841a0

// @f4 0x1408841b0
// CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextMovementRequest>   combatbehaviorstack.h:50
namespace f4m_1408841c0 {
struct UnkStruct_140886900 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_140886900* BSTSingletonImplicit_QInstance();

extern "C" uint32_t CombatBehaviorStackUtilities_GetObjectSize()
{
    UnkStruct_140886900* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 8;
    return val;
}
}   // namespace f4m_1408841c0

// @f4 0x140884210
// CombatObjectT<CombatSharedObject,CombatObjectSharedSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load<CombatMovementRequest>   combatobject.h:47
namespace f4m_140884220 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* CombatObjectT_Load(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_2(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = CombatObjectT_Load(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_140884220

// @f4 0x140884270
// AutoRegisterCombatObject<CombatMovementRequestFollowActor>::AutoRegisterCombatObject<CombatMovementRequestFollowActor>   combatobject.h:106
namespace f4m_140884280 {
struct CombatFactoryRegistration
{
    const void* vtable;
};
struct FactoryEntry
{
    uint32_t key;
    CombatFactoryRegistration* creator;
    FactoryEntry* next;
};

struct FactoryTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};

struct FactoryManager
{
    const void* vtable;
    FactoryTable table;
};

struct FactoryKeyPolicy {};

extern const char DAT_142d0c7b8;
extern const char DAT_142d0c7f8;
extern uint32_t DAT_145a5c870;
extern uint32_t DAT_145a5c874;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
FactoryManager* BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
                   const uint32_t* key, CombatFactoryRegistration* const* creator, const FactoryKeyPolicy* policy);
void BSTScatterTableBase_Rehash(FactoryTable* table);

__forceinline void RegisterCreator(CombatFactoryRegistration* registration, const uint32_t& key,
                            CombatFactoryRegistration* registrationCreator)
{
    uint32_t keyEntry = key;
    uint32_t hash;
    CombatFactoryRegistration* creator = registrationCreator;
    registration->vtable = &DAT_142d0c7b8;
    FactoryTable* table = &BSTSingletonImplicit_QInstance_2()->table;
    BSCRC32_GenerateCRC(&hash, key, 0);
    const uint32_t creatorHash = hash;
    FactoryKeyPolicy policy;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, creatorHash, &keyEntry, &creator, &policy))
    {
        do
        {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, creatorHash, &keyEntry, &creator, &policy));
    }
}

CombatFactoryRegistration* AutoRegisterCombatObject_ctor(CombatFactoryRegistration* registration)
{
    uint32_t key;
    if (!(DAT_145a5c874 & 1))
    {
        DAT_145a5c874 |= 1;
        key = CombatObjectBase_GenerateClassType("CombatMovementRequestFollowActor");
        DAT_145a5c870 = key;
    }
    else
    {
        key = DAT_145a5c870;
    }

    RegisterCreator(registration, key, registration);
    registration->vtable = &DAT_142d0c7f8;
    return registration;
}
}   // namespace f4m_140884280

// @f4 0x140884360
// AutoRegisterCreator<CombatMovementRequestFollowActor,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatMovementRequestFollowActor,BSTCreateFactoryManager<unsigned   bstcreatefactory.h:124
namespace f4m_140884370 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMovementRequestFollowActor;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMovementRequestFollowActor, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMovementRequestFollowActor, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_140884370

// @f4 0x1408843b0
// AutoRegisterFactory<BSTDerivedCreator<CombatMovementRequestFollowActor,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatMovem   bstfactory.h:205
namespace f4m_1408843c0 {
// Registers the CombatMovementRequestFollowActor creator with the combat
// object factory on construction.  src: RTTI (AutoRegisterFactory vftable)

extern "C" char DAT_142d0c7b8[];

extern "C" void* BSTSingletonImplicit_QInstance_2(void* self);
extern "C" void BSTScatterTableBase_SetAtImpl(void* manager, void* key, void** creatorOut);

void* CombatMovementRequestFollowActorFactoryAutoRegisterCtor(void* self, void* key)
{
    *(void**)self = &DAT_142d0c7b8;
    void* local = self;
    void* manager = BSTSingletonImplicit_QInstance_2(self);
    BSTScatterTableBase_SetAtImpl((void*)((uintptr_t)manager + 8), key, &local);
    return self;
}
}   // namespace f4m_1408843c0

// @f4 0x140884420
// CombatBehaviorContext<CombatBehaviorContextMovementRequest>::CombatBehaviorContext<CombatBehaviorContextMovementRequest>
namespace f4m_140884430 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorContext_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140884430

// @f4 0x140884440
// CombatBehaviorContextChild<CombatBehaviorContextMovementRequest,CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest,CombatMovementRequestEvent> >::CombatBehaviorContextChild<CombatBeha
namespace f4m_140884450 {
void CombatBehaviorEventSink_ctor(char* part);  // sets up the part

// src: reasoned name. An object with a set-up part at +1 and a kind at +4.
struct KindedPart {
    char unk00[4];
    uint32_t kind;  // 04
};

// src: reasoned name (a constructor, written out). Sets up the part, makes the kind 3 and returns the object.
KindedPart* CombatBehaviorContextChild_ctor(KindedPart* object)
{
    CombatBehaviorEventSink_ctor(reinterpret_cast<char*>(object) + 1);
    object->kind = 3;
    return object;
}
}   // namespace f4m_140884450

// @f4 0x140884470
// CombatBehaviorEventSink<CombatBehaviorWaitForMovementRequest,CombatMovementRequestEvent const >::CombatBehaviorEventSink<CombatBehaviorWaitForMovementRequest,CombatMovementRequestEvent const >   combatbehaviorflowcontrol.inl:336
namespace f4m_140884480 {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};

struct Request {
    void* field_00;
    void* field_08;
    void* callback;
};

extern __declspec(thread) Context* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_uiEventID;

void CombatPtr_ctor(Request* request, Context* context, char* item);
void CombatBehaviorEventSink_EvalBehaviorFunction();
void CombatEventSource_Register(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* CombatBehaviorEventSink_ctor(char* object)
{
    Context* context = CombatBehaviorController_pCurrentThread;
    Request request;
    CombatPtr_ctor(&request, context, object ? object - 1 : 0);
    request.callback = CombatBehaviorEventSink_EvalBehaviorFunction;
    CombatEventSource_Register(context->manager->target, CombatEventT_uiEventID, &request);
    return object;
}
}   // namespace f4m_140884480

// @f4 0x140884540
// CombatBehaviorStaticBlackboard<CombatBehaviorContextMovementRequest,CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard<CombatBehaviorContextMovementRequest,CombatBehaviorContextBase>
namespace f4m_140884550 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140884550

// @f4 0x140884560
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard,bool (__cdecl CombatBlackboard::*)(CombatBlackboardFlag const *)const,CombatBlackboardFlag *> > >:   combatbehaviortreenode.h:224
namespace f4m_140884570 {
extern void* DAT_142d0cc28[];  // the vtable of CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc1@VCombatBlackboard@@P81@EBA_NPEBVCombatBlackboardFlag@@@ZPEAV2@@@@@@@) (src: RTTI)

// src: reasoned name. The 2 words copied into the object.
struct CopiedWords2 {
    void* words[2];
};

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc1@VCombatBlackboard@@P81@EBA_NPEBVCombatBlackboardFlag@@@ZPEAV2@@@@@@@)), seen as its vtable, the copied words and the flag.
struct CombatBehaviorTreeConditionalNodeView_140884570 {
    void** vtable;  // 00
    char unk08[0x20];
    void* copied0;  // 28
    void* copied1;  // 30
    bool flag;  // 38
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeConditionalNodeView_140884570* object);  // the base part's constructor

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc1@VCombatBlackboard@@P81@EBA_NPEBVCombatBlackboardFlag@@@ZPEAV2@@@@@@@)'s constructor, written out as a free function). Builds the base part, sets the vtable,
// copies the 2 words and stores the flag; returns the object.
CombatBehaviorTreeConditionalNodeView_140884570* CombatBehaviorTreeConditionalNode_ctor(CombatBehaviorTreeConditionalNodeView_140884570* object, const CopiedWords2* words, bool flag)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = DAT_142d0cc28;
    object->copied0 = words->words[0];
    object->copied1 = words->words[1];
    object->flag = flag;
    return object;
}
}   // namespace f4m_140884570

// @f4 0x1408845b0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>
namespace f4m_1408845c0 {
extern char DAT_142d0c8f8;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeCreateContextNode_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0c8f8;
    return object;
}
}   // namespace f4m_1408845c0

// @f4 0x1408845e0
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest,bool (__cdecl CombatBehaviorContextMovementRequest::*)(void)> > >::CombatB   combatbehaviortreenode.h:194
namespace f4m_1408845f0 {
extern void* DAT_142d0ca18[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeEvaluateFunction_ctor(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = DAT_142d0ca18;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_1408845f0

// @f4 0x140884620
// CombatBehaviorTreeNodeObject2<CombatBehaviorAcquireResource,BSFixedString,enum CombatBehaviorResource::PRIORITY>::CombatBehaviorTreeNodeObject2<CombatBehaviorAcquireResource,BSFixedString,enum CombatB   combatbehaviortreenode.h:122
namespace f4m_140884630 {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void BSFixedString_ctor_2(void* self, void* src);
extern "C" void* DAT_142d0cae8;

struct Cls_140884630 {
    void* vtable;
    uint8_t unk08[0x20];
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" Cls_140884630* CombatBehaviorTreeNodeObject2_ctor(Cls_140884630* self, void* src, uint32_t* priority)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &DAT_142d0cae8;
    BSFixedString_ctor_2(&self->unk28, src);
    self->unk30 = *priority;
    return self;
}
}   // namespace f4m_140884630

// @f4 0x140884670
// CombatBehaviorTreeNodeObject<CombatBehaviorMovementRequest>::CombatBehaviorTreeNodeObject<CombatBehaviorMovementRequest>
namespace f4m_140884680 {
extern char DAT_142d0cba8;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0cba8;
    return object;
}
}   // namespace f4m_140884680

// @f4 0x1408846a0
// CombatBehaviorTreeNodeObject<CombatBehaviorWaitForMovementRequest>::CombatBehaviorTreeNodeObject<CombatBehaviorWaitForMovementRequest>
namespace f4m_1408846b0 {
extern char DAT_142d0c9b8;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_ctor_2(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0c9b8;
    return object;
}
}   // namespace f4m_1408846b0

// @f4 0x1408846d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>
namespace f4m_1408846e0 {
extern char DAT_142d0ca88;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0ca88;
    return object;
}
}   // namespace f4m_1408846e0

// @f4 0x140884700
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>
namespace f4m_140884710 {
class CombatBehaviorMovementRequest;
class CombatBehaviorTreeNode;

CombatBehaviorTreeNode* CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node);

class __declspec(novtable) CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode() {}
};

template <class Behavior>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNodeObjectBase() {}
    virtual ~CombatBehaviorTreeNodeObjectBase() {}

    CombatBehaviorTreeNodeObjectBase* CombatBehaviorTreeNodeObjectBase_ctor_2()
    {
        this->CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase();
        return this;
    }
};

template class CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>;
}   // namespace f4m_140884710

// @f4 0x140884730
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>
namespace f4m_140884740 {
extern char DAT_142d0c958;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor_3(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0c958;
    return object;
}
}   // namespace f4m_140884740

// @f4 0x140884760
// CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest,CombatMovementRequestEvent>::CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest,CombatMovementRequestEvent>   combatbehaviorflowcontrol.h:356
namespace f4m_140884770 {
// src: reasoned name. The part built at +1.
struct BytePart3 {
    char unk[3];
};

void CombatBehaviorEventSink_ctor(BytePart3* part);  // builds the part

// src: reasoned name. A 32-bit value passed as a struct.
struct WordValue {
    uint32_t value;  // 00
};

// src: reasoned name. A byte, a three-byte part and a 32-bit value.
struct PartAndValue {
    char unk00;        // 00
    BytePart3 part;    // 01
    WordValue value;   // 04
};

// src: reasoned name. Builds the part, then stores the value.
PartAndValue* CombatBehaviorWaitForEventBase_ctor(PartAndValue* object, WordValue value)
{
    CombatBehaviorEventSink_ctor(&object->part);
    object->value = value;
    return object;
}
}   // namespace f4m_140884770

// @f4 0x140884790
// CombatDelegate<void __cdecl(CombatMovementRequestEvent const &)>::CombatDelegate<void __cdecl(CombatMovementRequestEvent const &)>   combatdelegate.h:87
namespace f4m_1408847a0 {
extern "C" {
    void CombatPtr_ctor(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
};

TargetObject* CombatDelegate_ctor(TargetObject* self, void* unk_arg1, void* unk_arg2, void* unk_arg3) {
    void* arg_r9 = unk_arg3;
    
    CombatPtr_ctor(self);
    
    self->unk_field_2 = arg_r9;
    
    return self;
}
}   // namespace f4m_1408847a0

// @f4 0x1408847f0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest,CombatBehaviorContextBase> >::CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorCon   combatblackboard.inl:580
namespace f4m_140884800 {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x8 is described by a layout.
struct LayoutData8 {
    char unk00[0x8];
    char block[1];  // 8
};

DataLayout* BSTSingletonImplicit_QInstance();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData8* CombatStaticBlackboard_ctor(LayoutData8* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace f4m_140884800

// @f4 0x140884870
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest,CombatBehaviorContextBase> >::CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboard
namespace f4m_140884880 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* CombatStaticBlackboardMemberArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140884880

// @f4 0x1408848b0
// CombatBehaviorContextMovementRequest::CombatBehaviorContextMovementRequest
namespace f4m_1408848c0 {
void CombatStaticBlackboard_ctor(void* object);  // tears the object's contents down

// src: reasoned name. A holder cleared after its contents are torn down.
struct ClearedHolder {
    void* pointer;  // 00
};

// src: reasoned name. Tears the contents down, clears the pointer and returns the holder.
ClearedHolder* CombatBehaviorContextMovementRequest_ctor(ClearedHolder* holder)
{
    CombatStaticBlackboard_ctor(holder);
    holder->pointer = 0;
    return holder;
}
}   // namespace f4m_1408848c0

// @f4 0x1408848e0
// CombatBehaviorTreeMovementRequest::CombatBehaviorTreeMovementRequest   combatbehaviormovementrequest.cpp:32
namespace f4m_1408848f0 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMovementRequest {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeMovementRequest (src: RTTI)
extern const void* const DAT_142d0c818[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "MovementRequest": constructor of CombatBehaviorTreeMovementRequest
CombatBehaviorTreeMovementRequest* ConstructCombatBehaviorTreeMovementRequest(CombatBehaviorTreeMovementRequest* tree)
{
    CombatBehaviorTree_ctor(tree, "MovementRequest");
    tree->vtable = DAT_142d0c818;
    return tree;
}
}   // namespace f4m_1408848f0

// @f4 0x140884910
// CombatBehaviorWaitForMovementRequest::CombatBehaviorWaitForMovementRequest
namespace f4m_140884920 {
struct CombatObjectRegistration {};

void CombatBehaviorEventSink_ctor(CombatObjectRegistration* registration);

struct CombatActionFactory
{
    bool enabled;
    CombatObjectRegistration registration;
    int32_t actionType;

    CombatActionFactory* CombatBehaviorWaitForMovementRequest_ctor();
};

CombatActionFactory* CombatActionFactory::CombatBehaviorWaitForMovementRequest_ctor()
{
    CombatBehaviorEventSink_ctor(&registration);
    actionType = 3;
    return this;
}
}   // namespace f4m_140884920

// @f4 0x1408849f0
// CombatBehaviorContext<CombatBehaviorContextMovementRequest>::~CombatBehaviorContext<CombatBehaviorContextMovementRequest>
namespace f4m_140884a00 {
// Runs every registered field handler on this object: each handler gets the address of its field, found at the
// handler's offset from the start of the object.


class FieldHandler
{
public:
    // Slots 0-3 are not used here and their purpose is not known.
    virtual void FirstFunction();
    virtual void SecondFunction();
    virtual void ThirdFunction();
    virtual void FourthFunction();
    virtual void Handle(void* field);

    unsigned char unknown008[8];
    uint32_t offset;
};

// A BSTArray of handler pointers; a private stand-in until include/ has the BSTArray template.
struct HandlerArray
{
    FieldHandler* operator[](uint32_t index) const { return static_cast<FieldHandler**>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

HandlerArray* BSTSingletonImplicit_QInstance();  // the registered handlers

class HandledObject
{
public:
    void CombatBehaviorContext_dtor();
};

void HandledObject::CombatBehaviorContext_dtor()
{
    HandlerArray* handlers = BSTSingletonImplicit_QInstance();
    if (handlers->items.size != 0)
    {
        for (uint32_t index = 0; index < handlers->items.size; ++index)
        {
            FieldHandler* handler = (*handlers)[index];
            handler->Handle(reinterpret_cast<char*>(this) + handler->offset);
        }
    }
}
}   // namespace f4m_140884a00

// @f4 0x140884a50
// CombatBehaviorContextChild<CombatBehaviorContextMovementRequest,CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest,CombatMovementRequestEvent> >::~CombatBehaviorContextChild<CombatBeh
namespace f4m_140884a60 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectHeldPart {
    char unk;

    EventObjectHeldPart* Part()
    {
        return this;
    }
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct HeldEventObject1 : public EventObjectFront1, public EventObjectHeldPart {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* CombatPtr_ctor(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorContextChild_dtor(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_uiEventID, CombatPtr_ctor(&handle, state, object));
}
}   // namespace f4m_140884a60

// @f4 0x140884ab0
// CombatBehaviorEventSink<CombatBehaviorWaitForMovementRequest,CombatMovementRequestEvent const >::~CombatBehaviorEventSink<CombatBehaviorWaitForMovementRequest,CombatMovementRequestEvent const >   combatbehaviorflowcontrol.inl:349
namespace f4m_140884ac0 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* CombatPtr_ctor(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorEventSink_dtor(EventObjectBack* part)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_uiEventID, CombatPtr_ctor(&handle, state, object));
}
}   // namespace f4m_140884ac0

// @f4 0x140884b10
// CombatBehaviorStaticBlackboard<CombatBehaviorContextMovementRequest,CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard<CombatBehaviorContextMovementRequest,CombatBehaviorContextBase>
namespace f4m_140884b20 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance(void* object);

void CombatBehaviorStaticBlackboard_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_140884b20

// @f4 0x140884ba0
// CombatBehaviorTreeNodeObject2<CombatBehaviorAcquireResource,BSFixedString,enum CombatBehaviorResource::PRIORITY>::~CombatBehaviorTreeNodeObject2<CombatBehaviorAcquireResource,BSFixedString,enum Combat
namespace f4m_140884bb0 {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);
void CombatBehaviorTreeNode_dtor(Object* obj);

void CombatBehaviorTreeNodeObject2_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    CombatBehaviorTreeNode_dtor(obj);
}
}   // namespace f4m_140884bb0

// @f4 0x140884c10
// CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest,CombatMovementRequestEvent>::~CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest,CombatMovementRequestEvent>
namespace f4m_140884c20 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectHeldPart {
    char unk;

    EventObjectHeldPart* Part()
    {
        return this;
    }
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct HeldEventObject1 : public EventObjectFront1, public EventObjectHeldPart {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* CombatPtr_ctor(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorWaitForEventBase_dtor(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_uiEventID, CombatPtr_ctor(&handle, state, object));
}
}   // namespace f4m_140884c20

// @f4 0x140884c80
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest,CombatBehaviorContextBase> >::~CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorCo   combatblackboard.inl:601
namespace f4m_140884c90 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance(void* object);

void CombatStaticBlackboard_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_140884c90

// @f4 0x140884ce0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest,CombatBehaviorContextBase> >::~CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboar
namespace f4m_140884cf0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CombatStaticBlackboardMemberArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140884cf0

// @f4 0x140884d20
// CombatBehaviorContextMovementRequest::~CombatBehaviorContextMovementRequest
namespace f4m_140884d30 {
class Counted {
public:
    virtual void V00();
    virtual void DeleteThis();
    int32_t refCount;
};

class Listener {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void Apply(void* target);

    uint64_t unk08;
    uint32_t offset;
};

struct SingletonArray_140886900 {
    Listener** data;
    uint64_t capacity;
    uint32_t size;
};

SingletonArray_140886900* GetSingletonArray_140886900();

class CombatBehaviorContextMovementRequest {
public:
    Counted* owner;
    ~CombatBehaviorContextMovementRequest();
};

// src: PC_PDB_2019 0x140884d30
CombatBehaviorContextMovementRequest::~CombatBehaviorContextMovementRequest()
{
    CombatBehaviorContextMovementRequest* self = this;
    Counted* old = self->owner;
    if (old) {
        uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
        if (remaining == 0)
            old->DeleteThis();
    }
    SingletonArray_140886900* array = GetSingletonArray_140886900();
    uint32_t count = array->size;
    if (count) {
        uint32_t i = 0;
        while (i < array->size) {
            {
                Listener* l = array->data[i];
                l->Apply((uint8_t*)self + l->offset);
                ++i;
            }
        }
    }
}
}   // namespace f4m_140884d30

// @f4 0x140884dc0
// CombatBehaviorWaitForMovementRequest::~CombatBehaviorWaitForMovementRequest
namespace f4m_140884dd0 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectHeldPart {
    char unk;

    EventObjectHeldPart* Part()
    {
        return this;
    }
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct HeldEventObject1 : public EventObjectFront1, public EventObjectHeldPart {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* CombatPtr_ctor(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorWaitForMovementRequest_dtor(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_uiEventID, CombatPtr_ctor(&handle, state, object));
}
}   // namespace f4m_140884dd0

// @f4 0x140884e30
// CombatMovementRequestFollowActor::~CombatMovementRequestFollowActor
namespace f4m_140884e40 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class RefCountedHeldObject {
public:
    virtual ~RefCountedHeldObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. An object that holds a counted reference at +0x18.
struct RefHolder18 {
    char pad00[0x18];               // 00
    RefCountedHeldObject* object;  // 18
};

void CombatObjectBase_dtor(RefHolder18* holder);  // the rest of the teardown

// src: reasoned name (one instance of a teardown, written out as a free function). Releases the reference held at
// +0x18, then hands the object on to 0x14108a530.
void CombatMovementRequestFollowActor_dtor(RefHolder18* holder)
{
    RefCountedHeldObject* held = holder->object;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        held->DeleteThis();
    }
    CombatObjectBase_dtor(holder);
}
}   // namespace f4m_140884e40

// @f4 0x140884e70
// NiPointer<CombatMovementRequest>::operator=   nismartpointer.h:143
namespace f4m_140884e80 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140884e80

// @f4 0x140884ee0
// AutoRegisterCombatObject<CombatMovementRequestFollowActor>::`scalar deleting destructor'
namespace f4m_140884ef0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatObject_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140884ef0

// @f4 0x140884f30
// AutoRegisterCreator<CombatMovementRequestFollowActor,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_140884f40 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140884f40

// @f4 0x140884f80
// AutoRegisterFactory<BSTDerivedCreator<CombatMovementRequestFollowActor,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_140884f90 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140884f90

// @f4 0x140884fd0
// BSTDerivedCreator<CombatMovementRequestFollowActor,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_140884fe0 {
struct MemoryManager140884fe0;
extern MemoryManager140884fe0 DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager140884fe0* pool, int* initFlag);
void MemoryManager_Deallocate(MemoryManager140884fe0* pool, void* block, int flags);

class CombatObjectBase;

template <class T> class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual T* Create() = 0;
};

// src: RTTI IBSTCreator<CombatObjectBase> (scalar deleting destructor)
IBSTCreator<CombatObjectBase>* IBSTCreator_CombatObjectBase_ScalarDelete(IBSTCreator<CombatObjectBase>* creator,
                                                                         unsigned int flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140884fe0

// @f4 0x140885020
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard,bool (__cdecl CombatBlackboard::*)(CombatBlackboardFlag const *)const,CombatBlackboardFlag *> > >:
namespace f4m_140885030 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeConditionalNode_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_140885030

// @f4 0x140885080
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::`scalar deleting destructor'
namespace f4m_140885090 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNode_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_140885090

// @f4 0x1408850e0
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest,bool (__cdecl CombatBehaviorContextMovementRequest::*)(void)> > >::`scalar
namespace f4m_1408850f0 {
// Owner per the pack: CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<
// CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest>>>, virtual slot 0. The
// node's block is handed back to the engine heap when the caller asks for it.

// The engine heap object and its init-state word (2 once ready).
extern unsigned char DAT_1438cc980;
extern int DAT_1438cce00;

void CombatBehaviorTreeNode_dtor(void* a1, int a2);
void MemoryManager_UpdateInitState(unsigned char* heap, int* state);
void MemoryManager_Deallocate(unsigned char* heap, void* block, bool a3);

// Notifies the node's helper first, then releases the block back to the engine heap when
// the caller asks, initializing the heap first if needed; the pointer is returned either way.
void* CombatBehaviorTreeNodeEvaluateFunction_scalar_deleting_destructor(void* a1, int freeIt) {
    CombatBehaviorTreeNode_dtor(a1, freeIt);
    if ((freeIt & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, a1, false);
    }
    return a1;
}
}   // namespace f4m_1408850f0

// @f4 0x140885140
// CombatBehaviorTreeNodeObject2<CombatBehaviorAcquireResource,BSFixedString,enum CombatBehaviorResource::PRIORITY>::`scalar deleting destructor'
namespace f4m_140885150 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSFixedString_dtor(void* ptr);
void CombatBehaviorTreeNode_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* CombatBehaviorTreeNodeObject2_scalar_deleting_destructor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 40);
    CombatBehaviorTreeNode_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140885150

// @f4 0x1408851b0
// CombatBehaviorTreeNodeObject<CombatBehaviorMovementRequest>::`scalar deleting destructor'
namespace f4m_1408851c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1408851c0

// @f4 0x140885210
// CombatBehaviorTreeNodeObject<CombatBehaviorWaitForMovementRequest>::`scalar deleting destructor'
namespace f4m_140885220 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_140885220

// @f4 0x140885270
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::`scalar deleting destructor'
namespace f4m_140885280 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_140885280

// @f4 0x1408852d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::`scalar deleting destructor'
namespace f4m_1408852e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1408852e0

// @f4 0x140885330
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>::`scalar deleting destructor'
namespace f4m_140885340 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_140885340

// @f4 0x140885390
// CombatObjectT<CombatSharedObject,CombatObjectSharedSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::`scalar deleting destructor'
namespace f4m_1408853a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatObjectBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatObjectT_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatObjectBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1408853a0

// @f4 0x1408853f0
// CombatBehaviorAcquireResource::`scalar deleting destructor'
namespace f4m_140885400 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorAcquireResource_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorAcquireResource_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorAcquireResource_dtor(apArg1, apArg2);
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
}   // namespace f4m_140885400

// @f4 0x140885450
// CombatBehaviorContextMovementRequest::`scalar deleting destructor'
namespace f4m_140885460 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorContextMovementRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextMovementRequest_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorContextMovementRequest_dtor(apArg1, apArg2);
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
}   // namespace f4m_140885460

// @f4 0x1408854b0
// CombatBehaviorMovementRequest::`scalar deleting destructor'
namespace f4m_1408854c0 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
CountedRefHolder* CombatBehaviorMovementRequest_scalar_deleting_destructor(CountedRefHolder* holder, uint32_t flags)
{
    CountedRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_1408854c0

// @f4 0x140885520
// CombatBehaviorWaitForMovementRequest::`scalar deleting destructor'
namespace f4m_140885530 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern unsigned int CombatEventT_uiEventID;

class MemoryManager
{
public:
    friend class CombatBehaviorWaitForMovementRequest;
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class CombatBehaviorThread;
struct MovementRequestListener;

class CombatPtr
{
public:
    void* thread;
    void* behavior;
};

class CombatEventSource
{
protected:
    friend struct MovementRequestListener;
    void Unregister(unsigned int event, const CombatPtr& listener);
};

struct CombatEventState
{
    unsigned char state[0x68];
    CombatEventSource* source;
};

class CombatBehaviorThread
{
public:
    unsigned char threadState[0x158];
    CombatEventState* events;
};

struct MovementRequestContext {};
struct MovementRequestListener
{
    ~MovementRequestListener();
};

class CombatBehaviorWaitForMovementRequest : public MovementRequestContext, public MovementRequestListener
{
public:
    void* CombatBehaviorWaitForMovementRequest_scalar_deleting_destructor(unsigned int flags);
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
const CombatPtr& CombatPtr_ctor(CombatPtr* listener, CombatBehaviorThread* thread, CombatBehaviorWaitForMovementRequest* behavior);

inline MovementRequestListener::~MovementRequestListener()
{
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorWaitForMovementRequest* behavior = static_cast<CombatBehaviorWaitForMovementRequest*>(this);
    CombatEventSource* source = thread->events->source;
    CombatPtr listener;
    const CombatPtr& listenerPtr = CombatPtr_ctor(&listener, thread, behavior);
    source->Unregister(CombatEventT_uiEventID, listenerPtr);
}

// src: PC_PDB_2019 0x140885530 (scalar deleting destructor)
void* CombatBehaviorWaitForMovementRequest::CombatBehaviorWaitForMovementRequest_scalar_deleting_destructor(unsigned int flags)
{
    this->~CombatBehaviorWaitForMovementRequest();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140885530

// @f4 0x1408855d0
// CombatMovementRequest::`scalar deleting destructor'
namespace f4m_1408855e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatObjectBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatMovementRequest_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatObjectBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1408855e0

// @f4 0x140885630
// CombatMovementRequestFollowActor::`scalar deleting destructor'
namespace f4m_140885640 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. An object that holds a counted reference at +0x18 on top of its base part.
struct CountedRefMemberHolder18 {
    char base[0x18];          // 00 (destroyed by the base destructor)
    CountedRefObject* member;  // 18
};

void CombatObjectBase_dtor(void* object);  // the base part's destructor

// src: reasoned name (the scalar deleting destructor of such an object, written out). Drops the counted
// reference, runs the base destructor, and returns the memory to the engine heap when bit 0 of flags is set.
CountedRefMemberHolder18* CombatMovementRequestFollowActor_scalar_deleting_destructor(CountedRefMemberHolder18* object, uint32_t flags)
{
    CountedRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140885640

// @f4 0x1408856a0
// CombatSharedObject::`scalar deleting destructor'
namespace f4m_1408856b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatObjectBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatSharedObject_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatObjectBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1408856b0

// @f4 0x140885700
// CombatBehaviorContext<CombatBehaviorContextMovementRequest>::Abort   combatbehaviorcontext.inl:23
namespace f4m_140885710 {
struct CombatBehaviorContext;
struct CombatBehaviorContextData
{
    uint8_t behaviorState[0x148];
    int32_t movementState;
    int32_t requestState;
    uint32_t flags;
    uint8_t childLinkState[0xc];
    CombatBehaviorContextData* child;
};

extern __declspec(thread) CombatBehaviorContextData* CombatBehaviorController_pCurrentThread;
void CombatBehaviorContext_Fail(CombatBehaviorContext* context);

inline bool HasPendingMovement(uint32_t flags)
{
    return (flags >> 3) & 1;
}

void CombatBehaviorContext_Abort(CombatBehaviorContext* context)
{
    CombatBehaviorContextData* active = CombatBehaviorController_pCurrentThread;
    if (active->movementState == 2)
    {
        const uint32_t flags = active->flags;
        if (HasPendingMovement(flags))
        {
            const CombatBehaviorContextData* child = active->child;
            if (!child || child->movementState != 2)
            {
                active->movementState = 0;
                active->flags = flags & ~8u;
            }
        }
    }
    CombatBehaviorContext_Fail(context);
}
}   // namespace f4m_140885710

// @f4 0x140885770
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::Abort   combatbehaviortreenode.inl:287
namespace f4m_140885780 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread140885780 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode140885780 {
    void CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread140885780* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode140885780::CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread140885780* thread)
{
    CombatBehaviorContext_Abort(thread->stack + thread->frameOffset);
}
}   // namespace f4m_140885780

// @f4 0x140885780
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::Abort   combatbehaviortreenode.inl:48
namespace f4m_140885790 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread140885790 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAcquireResource_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode140885790 {
    void CombatBehaviorTreeNodeObjectBase_Abort(BehaviorThread140885790* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode140885790::CombatBehaviorTreeNodeObjectBase_Abort(BehaviorThread140885790* thread)
{
    CombatBehaviorAcquireResource_Abort(thread->stack + thread->frameOffset);
}
}   // namespace f4m_140885790

// @f4 0x140885790
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1408857a0 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_2()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1408857a0

// @f4 0x1408857c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1408857d0 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_3()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1408857d0

// @f4 0x1408857f0
// BGSLoadGameBuffer::AdvanceBuffer   bgsloadgamebuffer.h:71
namespace f4m_140885800 {
// Struct_140885800: stand-in for an unknown 0x28-byte structure with a
// 32-bit field at 0x24.
// BGSLoadGameBuffer_AdvanceBuffer stores the sum of two 32-bit values in that field.

struct Struct_140885800
{
    void BGSLoadGameBuffer_AdvanceBuffer(int a, int b);

    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
};

static_assert(offsetof(Struct_140885800, unk24) == 0x24, "");

void Struct_140885800::BGSLoadGameBuffer_AdvanceBuffer(int a, int b)
{
    unk24 = a + b;
}
}   // namespace f4m_140885800

// @f4 0x140885800
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest,CombatBehaviorContextBase>::AllocateBuffer   combatblackboard.inl:697
namespace f4m_140885810 {
struct Obj {
    char m_pad_0[0x8];
    char m_arr[1];
};

extern "C" void memset_f(void*, int, int);
void CombatBehaviorStaticBlackboardBase_AllocateBuffer(Obj* self, int a) { memset_f(self->m_arr, 0, a); }
}   // namespace f4m_140885810

// @f4 0x140885810
// CombatBlackboard::CheckFlag   combatblackboard.h:124
namespace f4m_140885820 {
// src: reasoned name. The fields this function touches.
struct Record_140885820 {
    char unk0[0x48];
    uint32_t mask;  // 48
};

// src: reasoned name. What is tested against the mask.
struct MaskedThing {
    char unk00[8];
    uint32_t bits;  // 08
};

// src: reasoned name. Whether the thing has any of the record's mask bits.
bool CombatBlackboard_CheckFlag(const Record_140885820* record, const MaskedThing* thing)
{
    if (thing && (thing->bits & record->mask) > 0) {
        return true;
    }
    return false;
}
}   // namespace f4m_140885820

// @f4 0x140885830
// CombatMovementRequest::Clear   combatbehaviormovementrequest.h:84
namespace f4m_140885840 {
// Does nothing (an empty override or callback).
void CombatMovementRequest_Clear()
{
}
}   // namespace f4m_140885840

// @f4 0x140885840
// CombatBehaviorContextMovementRequest::ClearRequest   combatbehaviormovementrequest.h:41
namespace f4m_140885850 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x140885850 (declaration types; members are read and written at byte offsets)

struct Vol140885850_10_uint32_t
{
    uint8_t pad0[0x10];
    uint32_t volatile f;
};

bool CombatBehaviorContextMovementRequest_ClearRequest(uint8_t* self)
{
    uint32_t v0;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    t0 = *(uint64_t*)(self);
    if ((t0 != (uint64_t)0)) {
        if (((((uint32_t)((int32_t)((Vol140885850_10_uint32_t*)((uint8_t*)(uint8_t*)t0))->f >> (int8_t)0x1d) & 7) - 2) <= 1)) {
            v0 = ((uint32_t)((int32_t)*(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10) >> (int8_t)0x1d) & 7);
        } else {
            v0 = 3;
        }
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10) = (*(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10) & 0x1fffffff);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10) = (*(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10) | (v0 << (uint8_t)0x1d));
        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self)) + 0x38))(*(uint64_t*)(self));
    }
    t1 = *(uint64_t*)(self);
    if ((t1 != (uint64_t)0)) {
        *(uint64_t*)(self) = (uint64_t)0;
        r2 = _InterlockedExchangeAdd((long*)((uint8_t*)(uint8_t*)t1 + 0x8), -1);
        if ((((uint32_t)r2 - 1) == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))(t1);
        }
    }
    return false;
}
}   // namespace f4m_140885850

// @f4 0x1408858c0
// BSTDerivedCreator<CombatMovementRequestFollowActor,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1408858d0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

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

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// The base of this kind of combat object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatMovementRequest : public CombatObjectBase {
public:
    CombatMovementRequest() : flags(0) {}
    virtual ~CombatMovementRequest();

    uint32_t flags;
};

// A combat movement request to follow an actor.  src: RTTI (vtable name); layout src: reasoned
class CombatMovementRequestFollowActor : public CombatMovementRequest {
public:
    CombatMovementRequestFollowActor()
    {
    }
    ~CombatMovementRequestFollowActor();

    NiPointer<void> actor;
    NiPointer<void> path;
    Counter state;
};

// Allocates and constructs a new CombatMovementRequestFollowActor.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x30, 0, false);  // sizeof(CombatMovementRequestFollowActor)
    return memory ? new (memory) CombatMovementRequestFollowActor : 0;
}
}   // namespace f4m_1408858d0

// @f4 0x140885950
// BSTDerivedCreator<CombatMovementRequestFollowActor,CombatObjectBase>::Destroy   bstcreatefactory.h:111
namespace f4m_140885960 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_140885960

// @f4 0x140885970
// CombatBehaviorContext<CombatBehaviorContextMovementRequest>::Enter   combatbehaviorcontext.h:54
namespace f4m_140885980 {
// Does nothing (an empty override or callback).
void CombatBehaviorContext_Enter()
{
}
}   // namespace f4m_140885980

// @f4 0x140885980
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard,bool (__cdecl CombatBlackboard::*)(CombatBlackboardFlag const *)const,CombatBlackboardFlag *> > >:   combatbehaviortreenode.inl:214
namespace f4m_140885990 {
// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();

    char pad08[0x28 - 0x8];
};

class CombatBlackboardFlag
{
};

class CombatBlackboard
{
};

struct NodeContext_140885990
{
    char pad[0x148];
    int state;
};

CombatBlackboard* CombatBehaviorController_GetCurrentCombatBlackboard();
void CombatBehaviorThread_Descend(NodeContext_140885990* ctx, int arg);
void CombatBehaviorThread_Ascend(NodeContext_140885990* ctx);

template <class Context, class Function, class Argument>
class CombatBehaviorMemberFunc1
{
public:
    Function function;
    Argument argument;
};

template <class Expression>
class CombatBehaviorExpression
{
public:
    Expression expression;
};

template <class Expression>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeConditionalNode(const Expression& expression, bool negate);
    virtual ~CombatBehaviorTreeConditionalNode();
    virtual void Slot1();
    virtual void CombatBehaviorTreeConditionalNode_Enter(NodeContext_140885990* ctx);

    Expression expression;   // 0x28
    bool negate;             // 0x38
};

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(const CombatBlackboardFlag*) const, const CombatBlackboardFlag*> > FlagExpression_140885990;

template <>
void CombatBehaviorTreeConditionalNode<FlagExpression_140885990>::CombatBehaviorTreeConditionalNode_Enter(NodeContext_140885990* ctx)
{
    CombatBlackboard* bb = CombatBehaviorController_GetCurrentCombatBlackboard();
    if ((bb->*expression.expression.function)(expression.expression.argument)) {
        CombatBehaviorThread_Descend(ctx, 0);
        return;
    }
    if (negate)
        ctx->state = 1;
    CombatBehaviorThread_Ascend(ctx);
}
}   // namespace f4m_140885990

// @f4 0x140885aa0
// CombatBehaviorTreeNodeObject2<CombatBehaviorAcquireResource,BSFixedString,enum CombatBehaviorResource::PRIORITY>::Enter   combatbehaviortreenode.inl:119
namespace f4m_140885ab0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x28];
	Member28_Object k28;
	unsigned int u30;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void CombatBehaviorAcquireResource_ctor_2(unsigned __int64, void*, unsigned int, unsigned int);
void CombatBehaviorAcquireResource_Enter(unsigned __int64);

void CombatBehaviorTreeNodeObject2_Enter(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apArg1->uc + 0x18;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apArg1->u0;
	if ((v2))
	{
	CombatBehaviorAcquireResource_ctor_2(v2, &apThis->k28, apThis->u30, 0);
	}
	CombatBehaviorAcquireResource_Enter((unsigned __int64)apArg1->u120 + apArg1->u0);
}
}   // namespace f4m_140885ab0

// @f4 0x140885b00
// CombatBehaviorTreeNodeObject<CombatBehaviorMovementRequest>::Enter   combatbehaviortreenode.inl:95
namespace f4m_140885b10 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorMovementRequest_Enter(void* self);

struct Target_140885b10 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter(void* unused_rcx, Target_140885b10* self)
{
    uint32_t newSize = self->size + 8;
    CombatBehaviorStack_CheckBuffer(self, newSize);
    uint32_t oldSize = self->size;
    self->size = newSize;
    uint8_t* slot = self->data + oldSize;
    if (slot != nullptr) {
        *reinterpret_cast<uint64_t*>(slot) = 0;
    }
    void* tail = self->data + self->unk120;
    CombatBehaviorMovementRequest_Enter(tail);
}
}   // namespace f4m_140885b10

// @f4 0x140885b50
// CombatBehaviorTreeNodeObject<CombatBehaviorWaitForMovementRequest>::Enter   combatbehaviortreenode.inl:95
namespace f4m_140885b60 {
struct Stream_140885b60
{
    uint8_t* data;              // 0x00
    char pad08[4];
    uint32_t size;              // 0x0c
    char pad10[0x120 - 0x10];
    uint32_t headerOffset;      // 0x120
};

struct Chunk_140885b60
{
    char pad00;
    char body[3];               // 0x01
    uint32_t type;              // 0x04
};

struct ThreadCtx_140885b60
{
    char pad00[0x150];
    uint32_t flags;             // 0x150
};

extern __declspec(thread) ThreadCtx_140885b60* CombatBehaviorController_pCurrentThread;

void CombatBehaviorStack_CheckBuffer(Stream_140885b60* stream, uint32_t newSize);
void CombatBehaviorEventSink_ctor(void* chunk) throw();

class CombatBehaviorWaitForMovementRequest;

template <class Behavior>
class CombatBehaviorTreeNodeObject
{
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void CombatBehaviorTreeNodeObject_Enter_2(Stream_140885b60* stream);
};

template <class Behavior>
void CombatBehaviorTreeNodeObject<Behavior>::CombatBehaviorTreeNodeObject_Enter_2(Stream_140885b60* stream)
{
    uint32_t newSize = stream->size + 8;
    CombatBehaviorStack_CheckBuffer(stream, newSize);
    uint32_t oldSize = stream->size;
    stream->size = newSize;
    Chunk_140885b60* chunk = (Chunk_140885b60*)(stream->data + oldSize);
    if (chunk)
    {
        CombatBehaviorEventSink_ctor(chunk->body);
        chunk->type = 3;
    }
    *(uint32_t*)(stream->data + stream->headerOffset + 4) |= 4;
    CombatBehaviorController_pCurrentThread->flags |= 1;
}

template class CombatBehaviorTreeNodeObject<CombatBehaviorWaitForMovementRequest>;
}   // namespace f4m_140885b60

// @f4 0x140885c00
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::EnterContext   combatbehaviortreenode.inl:332
namespace f4m_140885c10 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The context CombatBehaviorContextMovementRequest behaviors run in.  src: RTTI
class CombatBehaviorContextMovementRequest {
public:
    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextMovementRequest* context = object.Get<CombatBehaviorContextMovementRequest>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->CombatBehaviorThread_Descend(0);
        }
    }
}
}   // namespace f4m_140885c10

// @f4 0x140885c80
// CombatBehaviorEventSink<CombatBehaviorWaitForMovementRequest,CombatMovementRequestEvent const >::EvalBehaviorFunction   combatbehaviorflowcontrol.inl:329
namespace f4m_140885c90 {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ObjectCallGuard* guard, void* target);  // takes the guard
void AutoSetCurrentCombatBehaviorThread_dtor(ObjectCallGuard* guard);                // releases the guard
void* CombatPtr_GetObjectA(void* owner);                          // the object to call
void CombatBehaviorWaitForMovementRequest_ProcessEvent(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void CombatBehaviorEventSink_EvalBehaviorFunction(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, owner->target);
    CombatBehaviorWaitForMovementRequest_ProcessEvent(CombatPtr_GetObjectA(owner), argument);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace f4m_140885c90

// @f4 0x140885cd0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::Exit   combatbehaviortreenode.inl:297
namespace f4m_140885ce0 {
class CombatBehaviorContextBase;
class CombatBehaviorTreeNode;
template <class T, class Base> class CombatBehaviorStaticBlackboardBase;

class CombatBehaviorContextMovementRequest
{
public:
    bool ClearRequest();
    ~CombatBehaviorContextMovementRequest();
};

template <class T>
class CombatStaticBlackboardMemberArray
{
public:
    char pad00[0x18];
    uint32_t uiSize;            // 0x18
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

class CombatBehaviorStack
{
public:
    template <class T>
    void Pop(T& arValue)
    {
        const T* p = (const T*)(pBuffer + (uint32_t)(uiSize - sizeof(T)));
        arValue = *p;
        uiSize -= sizeof(T);
    }

    template <class T>
    void Deallocate()
    {
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 8;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct StackFrameArray_140885ce0
{
    typedef BSTTuple<const CombatBehaviorTreeNode*, unsigned int> Frame;

    Frame* GetData() const { return (uiCapacity & 0x80000000) ? (Frame*)&pHeap : pHeap; }

    uint32_t uiCapacity;        // 0x00 (flag 0x80000000: local storage)
    uint32_t pad04;
    Frame* pHeap;               // 0x08 (or the first local element)
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* Get() const
        {
            return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiFrame].second);
        }

        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    CombatBehaviorStack Stack;                  // 0x000
    StackFrameArray_140885ce0 StackFrameArray;  // 0x010
    char pad020[0x128 - 0x20];
    ObjectPtr ContextPtr;                       // 0x128
};

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    char pad08[0x28 - 0x8];
};

template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x140885ce0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->ContextPtr.Get<CombatBehaviorContextMovementRequest>()->ClearRequest();
    apThread->Stack.Deallocate<CombatBehaviorContextMovementRequest>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace f4m_140885ce0

// @f4 0x140885d80
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::Exit   combatbehaviortreenode.inl:25
namespace f4m_140885d90 {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void CombatBehaviorAcquireResource_Exit(void* entry);  // called on the marked entry
void CombatBehaviorAcquireResource_dtor(void* entry);  // destroys one 0x18-byte entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Handles the marked
// entry, then destroys the top 0x18-byte entry and pops it.
void CombatBehaviorTreeNodeObjectBase_Exit(void* owner, EntryByteStack* stack)
{
    CombatBehaviorAcquireResource_Exit(stack->data + stack->markOffset);
    CombatBehaviorAcquireResource_dtor(stack->data + (stack->top - 0x18));
    stack->top -= 0x18;
}
}   // namespace f4m_140885d90

// @f4 0x140885db0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::Exit   combatbehaviortreenode.inl:25
namespace f4m_140885dc0 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorMovementRequest {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
    };

    // CombatBehaviorMovementRequest::Exit  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorMovementRequest_Exit();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::Exit(CombatBehaviorThread* thread)
{
    thread->GetObject<CombatBehaviorMovementRequest>()->CombatBehaviorMovementRequest_Exit();
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorMovementRequest::Context) + 3) & ~3u;
    CombatBehaviorMovementRequest::Context* context = reinterpret_cast<CombatBehaviorMovementRequest::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace f4m_140885dc0

// @f4 0x140885df0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>::Exit   combatbehaviortreenode.inl:25
namespace f4m_140885e00 {
// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

void CombatBehaviorWaitForMovementRequest_scalar_deleting_destructor(void* entry, uint32_t unk);  // destroys one 0x8-byte entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Destroys the top 0x8-byte entry and pops it.
void CombatBehaviorTreeNodeObjectBase_Exit_2(void* owner, EntryByteStackTop* stack)
{
    CombatBehaviorWaitForMovementRequest_scalar_deleting_destructor(stack->data + (stack->top - 0x8), 0);
    stack->top -= 0x8;
}
}   // namespace f4m_140885e00

// @f4 0x140885e20
// CombatBehaviorContext<CombatBehaviorContextMovementRequest>::Fail   combatbehaviorcontext.inl:35
namespace f4m_140885e30 {
struct ScrapStackEntry_140885e30
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_140885e30
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_140885e30* heap;
        ScrapStackEntry_140885e30 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_140885e30* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_140885e30& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_140885e30
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_140885e30 entries; // 010
};

__declspec(thread) extern ScrapStack_140885e30* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack_140885e30* stack, bool flag);
void CombatBehaviorThread_Ascend(ScrapStack_140885e30* stack);
void CombatBehaviorThread_Abort(ScrapStack_140885e30* stack);

void CombatBehaviorContext_Fail(void* address)
{
    ScrapStack_140885e30* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->entries.size - 1;
    if (stack->base + stack->entries[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace f4m_140885e30

// @f4 0x140885e90
// FindCombatBlackboardMember   combatblackboard.inl:561
namespace f4m_140885ea0 {
// src: reasoned name. An object with a pointer at +0x8.
struct KeyAt8 {
    char unk00[0x8];
    void* key;  // 8
};

// src: reasoned name (one instance of a comparison template). Whether the object's pointer at +0x8 is the one
// the handle holds.
bool FindCombatBlackboardMember_f(const KeyAt8* object, void* const* key)
{
    return object->key == *key;
}
}   // namespace f4m_140885ea0

// @f4 0x140885ea0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest,CombatBehaviorContextBase> >::FindMember   combatblackboard.inl:568
namespace f4m_140885eb0 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember_f(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember(EntryArray* array, void* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember_f(entries[i], key)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace f4m_140885eb0

// @f4 0x140885f20
// CombatBehaviorAccessors::Finish   combatbehavior.h:55
namespace f4m_140885f30 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

void CombatBehaviorThread_SetFailed(ThreadState* state, bool flag);  // the first step
void CombatBehaviorThread_Ascend(ThreadState* state);  // the second step

// src: reasoned name (one instance of a template). Runs both steps on this thread's state object, the first with
// the flag.
void CombatBehaviorAccessors_Finish(bool flag)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(state, flag);
    CombatBehaviorThread_Ascend(state);
}
}   // namespace f4m_140885f30

// @f4 0x140885fa0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard,bool (__cdecl CombatBlackboard::*)(CombatBlackboardFlag const *)const,CombatBlackboardFlag *> > >:   combatbehaviortreenode.h:231
namespace f4m_140885fb0 {
extern int DAT_145a5c8f0;
extern unsigned char DAT_145a5c8e8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetClassType()
{
    if ((DAT_145a5c8f0 & 1) == 0)
    {
        DAT_145a5c8f0 = DAT_145a5c8f0 | 1;
        BSFixedString_ctor(DAT_145a5c8e8, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145a5c8e8;
}
}   // namespace f4m_140885fb0

// @f4 0x140886000
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest,bool (__cdecl CombatBehaviorContextMovementRequest::*)(void)> > >::GetClas   combatbehaviortreenode.h:199
namespace f4m_140886010 {
extern int DAT_145a5c898;
extern unsigned char DAT_145a5c890[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeNodeEvaluateFunction_GetClassType()
{
    if ((DAT_145a5c898 & 1) == 0)
    {
        DAT_145a5c898 = DAT_145a5c898 | 1;
        BSFixedString_ctor(DAT_145a5c890, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145a5c890;
}
}   // namespace f4m_140886010

// @f4 0x140886060
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_140886070 {
extern int DAT_145a5c8a8;
extern unsigned char DAT_145a5c8a0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeNodeObjectBase_GetClassType()
{
    if ((DAT_145a5c8a8 & 1) == 0)
    {
        DAT_145a5c8a8 = DAT_145a5c8a8 | 1;
        BSFixedString_ctor(DAT_145a5c8a0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145a5c8a0;
}
}   // namespace f4m_140886070

// @f4 0x1408860c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1408860d0 {
extern int DAT_145a5c8b8;
extern unsigned char DAT_145a5c8b0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_2()
{
    if ((DAT_145a5c8b8 & 1) == 0)
    {
        DAT_145a5c8b8 = DAT_145a5c8b8 | 1;
        BSFixedString_ctor(DAT_145a5c8b0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145a5c8b0;
}
}   // namespace f4m_1408860d0

// @f4 0x140886120
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_140886130 {
extern int DAT_145a5c888;
extern unsigned char DAT_145a5c880[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_3()
{
    if ((DAT_145a5c888 & 1) == 0)
    {
        DAT_145a5c888 = DAT_145a5c888 | 1;
        BSFixedString_ctor(DAT_145a5c880, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145a5c880;
}
}   // namespace f4m_140886130

// @f4 0x140886180
// CombatMovementRequestFollowActor::GetClassType   combatbehaviormovementrequest.h:124
namespace f4m_140886190 {
extern uint32_t DAT_145a5c874;
extern const char DAT_142d0c748[];
extern uint32_t DAT_145a5c870;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatMovementRequestFollowActor_GetClassType()
{
    if ((DAT_145a5c874 & 1) == 0) {
        DAT_145a5c874 |= 1;
        DAT_145a5c870 = CombatObjectBase_GenerateClassType(DAT_142d0c748);
    }
    return DAT_145a5c870;
}
}   // namespace f4m_140886190

// @f4 0x140886260
// CombatBehaviorContextChild<CombatBehaviorContextMovementRequest,CombatBehaviorAction>::GetContext   combatbehaviorcontext.inl:16
namespace f4m_140886270 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. One entry of a script frame: the data offset at +8.
struct ScriptFrameEntry {
    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t offset;  // 08
    uint32_t unk0C;   // 0C
};

// src: reasoned name. A script frame: its data block, then a small array of entries (inline when the top bit of
// the capacity word is set).
struct ScriptFrame {
    char* data;                  // 00
    char unk08[8];               // 08
    uint32_t capacityAndFlag;    // 10
    uint32_t pad14;              // 14
    union {
        ScriptFrameEntry* heapEntries;    // 18
        ScriptFrameEntry inlineEntries[1];  // 18
    };
};

// src: reasoned name. The part of the state object that tracks the current frame and entry.
struct ThreadStateFrame {
    char unk000[0x128];
    ScriptFrame* frame;   // 128
    uint64_t index;       // 130
};

// src: reasoned name (one instance of a template). The address of the current entry's data in the current frame.
char* CombatBehaviorContextChild_GetContext()
{
    ThreadStateFrame* state = reinterpret_cast<ThreadStateFrame*>(CombatBehaviorController_pCurrentThread);
    ScriptFrame* frame = state->frame;
    uint64_t index = state->index;
    ScriptFrameEntry* entries = (frame->capacityAndFlag & 0x80000000) ? frame->inlineEntries : frame->heapEntries;
    return frame->data + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace f4m_140886270

// @f4 0x1408862b0
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest,CombatBehaviorContextBase>::GetMemberSize   combatblackboard.inl:733
namespace f4m_1408862c0 {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance();

int CombatBehaviorStaticBlackboardBase_GetMemberSize()
{
    Object* obj = BSTSingletonImplicit_QInstance();
    return obj->field;
}
}   // namespace f4m_1408862c0

// @f4 0x1408862d0
// CombatBehaviorContext<CombatBehaviorContextMovementRequest>::GetObjectExtraSize   combatbehaviorcontext.inl:67
namespace f4m_1408862e0 {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* BSTSingletonImplicit_QInstance(SizedSource* source);  // the description of the source

// src: reasoned name (one instance of a size getter template). Returns the source's size rounded up to a multiple
// of 4.
uint32_t CombatBehaviorContext_GetObjectExtraSize(SizedSource* source)
{
    return (BSTSingletonImplicit_QInstance(source)->size + 3) & ~3u;
}
}   // namespace f4m_1408862e0

// @f4 0x1408862f0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard,bool (__cdecl CombatBlackboard::*)(CombatBlackboardFlag const *)const,CombatBlackboardFlag *> > >:   combatbehaviortreenode.h:230
namespace f4m_140886300 {
extern int DAT_145a5c8f0;
extern unsigned char DAT_145a5c8e8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetType()
{
    if ((DAT_145a5c8f0 & 1) == 0)
    {
        DAT_145a5c8f0 = DAT_145a5c8f0 | 1;
        BSFixedString_ctor(DAT_145a5c8e8, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145a5c8e8;
}
}   // namespace f4m_140886300

// @f4 0x140886350
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest,bool (__cdecl CombatBehaviorContextMovementRequest::*)(void)> > >::GetType   combatbehaviortreenode.h:198
namespace f4m_140886360 {
extern int DAT_145a5c898;
extern unsigned char DAT_145a5c890[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeNodeEvaluateFunction_GetType()
{
    if ((DAT_145a5c898 & 1) == 0)
    {
        DAT_145a5c898 = DAT_145a5c898 | 1;
        BSFixedString_ctor(DAT_145a5c890, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145a5c890;
}
}   // namespace f4m_140886360

// @f4 0x1408863b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::GetType   combatbehaviortreenode.h:91
namespace f4m_1408863c0 {
extern int DAT_145a5c8a8;
extern unsigned char DAT_145a5c8a0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeNodeObjectBase_GetType()
{
    if ((DAT_145a5c8a8 & 1) == 0)
    {
        DAT_145a5c8a8 = DAT_145a5c8a8 | 1;
        BSFixedString_ctor(DAT_145a5c8a0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145a5c8a0;
}
}   // namespace f4m_1408863c0

// @f4 0x140886410
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::GetType   combatbehaviortreenode.h:91
namespace f4m_140886420 {
extern int DAT_145a5c8b8;
extern unsigned char DAT_145a5c8b0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeObjectBase_GetType_2()
{
    if ((DAT_145a5c8b8 & 1) == 0)
    {
        DAT_145a5c8b8 = DAT_145a5c8b8 | 1;
        BSFixedString_ctor(DAT_145a5c8b0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145a5c8b0;
}
}   // namespace f4m_140886420

// @f4 0x140886470
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>::GetType   combatbehaviortreenode.h:91
namespace f4m_140886480 {
extern int DAT_145a5c888;
extern unsigned char DAT_145a5c880[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetType_3()
{
    if ((DAT_145a5c888 & 1) == 0)
    {
        DAT_145a5c888 = DAT_145a5c888 | 1;
        BSFixedString_ctor(DAT_145a5c880, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145a5c880;
}
}   // namespace f4m_140886480

// @f4 0x1408865e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1408865f0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorAcquireResource_ctor(void* ptr);
extern "C" void CombatBehaviorAcquireResource_LoadGame(void* ptr, void* src);

struct Target_1408865f0 {
    uint8_t* base;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame(Target_1408865f0* self, Target_1408865f0* other, void* src)
{
    uint32_t newSize = other->size + 0x18;
    CombatBehaviorStack_CheckBuffer(other, newSize);
    uint32_t oldSize = other->size;
    other->size = newSize;
    void* dst = other->base + oldSize;
    if (dst != nullptr) {
        CombatBehaviorAcquireResource_ctor(dst);
    }
    void* dst2 = other->base + other->offset120;
    CombatBehaviorAcquireResource_LoadGame(dst2, src);
}
}   // namespace f4m_1408865f0

// @f4 0x1408866f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_140886700 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorEventSink_ctor(uint8_t* field);
void CombatFlagsT_LoadGame(void* destination, void* source);

struct Element
{
    uint8_t unknown000;
    uint8_t unknown001;
    uint8_t unknown002[2];
    uint32_t unknown004;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_2(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 8;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        CombatBehaviorEventSink_ctor(&element->unknown001);
        element->unknown004 = 3;
    }
    CombatFlagsT_LoadGame(object->base + object->unknown120 + 4, source);
}
}   // namespace f4m_140886700

// @f4 0x140886770
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest,CombatBehaviorContextBase> >::LoadGame   combatblackboard.inl:644
namespace f4m_140886780 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor_3(void*);
void BGSLoadGameBuffer_LoadStringA(void*, void*);
bool FindCombatBlackboardMember_f(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember_f(*(void**)((char*)data+off), local); }
struct ShapeList140886780 {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner140886780 {
    char pad[0x24];
    uint32_t value;
};

struct Context140886780 {
    void CombatStaticBlackboard_LoadGame(void* arg2);
};

void Context140886780::CombatStaticBlackboard_LoadGame(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)BSTSingletonImplicit_QInstance(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor_3(&local);
        BGSLoadGameBuffer_LoadStringA(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner140886780*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner140886780*)arg2)->value < total)
            ((ShapeOwner140886780*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace f4m_140886780

// @f4 0x1408868f0
// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest,CombatBehaviorContextBase> > >::QInstance   bstsingleton.h:412
namespace f4m_140886900 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());
void QInstance_10_destroy_instance();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_140886900 {
    SingletonArray_140886900() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145a5c8bc;
extern uint32_t DAT_145a5c8e0;
extern SingletonArray_140886900 DAT_145a5c8c0;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_140886900* GetSingletonArray_140886900()
{
    long state = DAT_145a5c8bc;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145a5c8bc, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145a5c8bc;
            } while (state == 1);
        }
    }
    if (!(DAT_145a5c8e0 & 1)) {
        DAT_145a5c8e0 |= 1;
        DAT_145a5c8c0.SingletonArray_140886900::SingletonArray_140886900();
        atexit_f(QInstance_10_destroy_instance);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145a5c8bc = 2;
    }
    return &DAT_145a5c8c0;
}
}   // namespace f4m_140886900

// @f4 0x140886a30
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::SaveGame   combatbehaviortreenode.inl:357
namespace f4m_140886a40 {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void CombatStaticBlackboard_SaveGame(void* entry, void* argument);  // works on the entry
void CombatObjectT_Save(void* argument, void* value);  // the follow-up

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Works on the marked
// entry with the argument, then passes the argument and the entry's first word to 0x14108bd10.
void CombatBehaviorTreeCreateContextNode_SaveGame(void* owner, EntryByteStack* stack, void* argument)
{
    void** entry = reinterpret_cast<void**>(stack->data + stack->markOffset);
    CombatStaticBlackboard_SaveGame(entry, argument);
    CombatObjectT_Save(argument, *entry);
}
}   // namespace f4m_140886a40

// @f4 0x140886a70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_140886a80 {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorAcquireResource_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_SaveGame(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorAcquireResource_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_140886a80

// @f4 0x140886a90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_140886aa0 {
void CombatObjectT_Save(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_2(void* apUnused, char* apThis, void* apArg)
{
	CombatObjectT_Save(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_140886aa0

// @f4 0x140886ab0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_140886ac0 {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void CombatFlagsT_SaveGame(void* entry, void* argument);  // works on the entry with the argument

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Passes the 4 bytes
// after the marked entry's start and the argument to 0x1408ab100.
void CombatBehaviorTreeNodeObjectBase_SaveGame_3(void* owner, EntryByteStack* stack, void* argument)
{
    CombatFlagsT_SaveGame(stack->data + (static_cast<uint64_t>(stack->markOffset) + 4), argument);
}
}   // namespace f4m_140886ac0

// @f4 0x140886ad0
// CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest,CombatMovementRequestEvent>::SaveGame   combatbehaviorflowcontrol.inl:405
namespace f4m_140886ae0 {
struct Object;

struct Object
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
};

void CombatFlagsT_SaveGame(void*);

void CombatBehaviorWaitForEventBase_SaveGame(Object* apArg1)
{
    CombatFlagsT_SaveGame(&apArg1->m4);
}
}   // namespace f4m_140886ae0

// @f4 0x140886ae0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest,CombatBehaviorContextBase> >::SaveGame   combatblackboard.inl:623
namespace f4m_140886af0 {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(Stream* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Stream* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(Stream* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame(Owner* owner, Stream* stream)
{
    EntryList* list = BSTSingletonImplicit_QInstance(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(stream, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_2(stream, stream->position - start, mark);
    }
}
}   // namespace f4m_140886af0

// @f4 0x140886bf0
// CombatMovementRequest::Start   combatbehaviormovementrequest.h:82
namespace f4m_140886c00 {
// Does nothing (an empty override or callback).
void CombatMovementRequest_Start()
{
}
}   // namespace f4m_140886c00

// @f4 0x140886c00
// CombatBehaviorContext<CombatBehaviorContextMovementRequest>::Update   combatbehaviorcontext.h:55
namespace f4m_140886c10 {
// Does nothing (an empty override or callback).
void CombatBehaviorContext_Update()
{
}
}   // namespace f4m_140886c10

// @f4 0x140886c10
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest,bool (__cdecl CombatBehaviorContextMovementRequest::*)(void)> > >::Update   combatbehaviortreenode.inl:181
namespace f4m_140886c20 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x140886c20
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee,
// bool (CombatBehaviorContextFlee::*)() const> > >::Update_140886c20

// The game keeps the active behavior context holder in a thread-local pointer (its .tls offset is 0x8f0).
extern "C" __declspec(thread) void* g_146a8c8f0;

class CombatBehaviorThread;
class CombatBehaviorTreeNode;

// The context the expression evaluates: an empty base is enough, the code only calls a stored member function on it.
class CombatBehaviorContextFlee {
public:
    bool IsFleeing() const;
};

// One entry of the context table: the low dword pair is unused here, the offset at +8 locates the context.
struct ContextEntry {
    uint64_t unk00;
    uint32_t offset;
    uint32_t unk0C;
};

// The context table: a base address the entry offsets are relative to, a flag word and the entry storage, which is
// either inline at +0x18 or a heap block whose pointer sits there.
struct ContextTable {
    uint8_t* base;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t flags;
    uint32_t unk14;
    union {
        ContextEntry* pHeap;
        ContextEntry inlineEntries[1];
    };
};

// The thread-local holder: the table pointer and the index of the context in use.
struct ContextHolder {
    uint8_t unk00[0x128];
    ContextTable* pTable;
    uint32_t index;
};

// The stored evaluation target of the expression.
template <class TContext, class TFunc>
class CombatBehaviorMemberFunc {
public:
    bool Evaluate(TContext* apContext) const { return (apContext->*pFunc)(); }

    TFunc pFunc;
};

// The expression wrapping the member function call.
template <class TMemberFunc>
class CombatBehaviorExpression {
public:
    template <class TContext>
    bool Evaluate(TContext* apContext) const { return m_MemberFunc.Evaluate(apContext); }

    TMemberFunc m_MemberFunc;
};

class CombatBehaviorThread {
public:
    void Ascend();

    uint8_t unk00[0x138];
    const CombatBehaviorTreeNode* pCurrentNode;   // 0x138
    const CombatBehaviorTreeNode* pPreviousNode;  // 0x140
    uint32_t eStatus;                             // 0x148
};

class CombatBehaviorTreeNode {
public:
    uint8_t unk00[0x20];
};

template <class TExpression>
class CombatBehaviorTreeNodeEvaluateFunction : public CombatBehaviorTreeNode {
public:
    virtual void Update_140886c20(CombatBehaviorThread* apThread) const;

    TExpression Expression;
};

template <class TExpression>
void CombatBehaviorTreeNodeEvaluateFunction<TExpression>::Update_140886c20(CombatBehaviorThread* apThread) const
{
    const CombatBehaviorTreeNode* pCurrentNode = apThread->pCurrentNode;
    ContextHolder* pHolder = static_cast<ContextHolder*>(g_146a8c8f0);
    uint32_t uiIndex = pHolder->index;
    ContextTable* pTable = pHolder->pTable;
    ContextEntry* pEntries = (pTable->flags & 0x80000000u) ? pTable->inlineEntries : pTable->pHeap;
    CombatBehaviorContextFlee* pContext = reinterpret_cast<CombatBehaviorContextFlee*>(pTable->base + pEntries[uiIndex].offset);
    if (!Expression.Evaluate(pContext))
        apThread->eStatus = 1;
    if (pCurrentNode == apThread->pCurrentNode)
        apThread->Ascend();
}

template class CombatBehaviorTreeNodeEvaluateFunction<
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee, bool (CombatBehaviorContextFlee::*)() const> > >;
}   // namespace f4m_140886c20

// @f4 0x140886ca0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::Update   combatbehaviortreenode.inl:38
namespace f4m_140886cb0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread140886cb0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAcquireResource_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode140886cb0 {
    void CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread140886cb0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode140886cb0::CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread140886cb0* thread)
{
    CombatBehaviorAcquireResource_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_140886cb0

// @f4 0x140886cb0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::Update   combatbehaviortreenode.inl:38
namespace f4m_140886cc0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread140886cc0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorMovementRequest_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode140886cc0 {
    void CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread140886cc0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode140886cc0::CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread140886cc0* thread)
{
    CombatBehaviorMovementRequest_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_140886cc0

// @f4 0x140886cc0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>::Update   combatbehaviortreenode.inl:38
namespace f4m_140886cd0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread140886cd0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorWaitForEventBase_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode140886cd0 {
    void CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread140886cd0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode140886cd0::CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread140886cd0* thread)
{
    CombatBehaviorWaitForEventBase_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_140886cd0

// @f4 0x140886cd0
// CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest,CombatMovementRequestEvent>::Update   combatbehaviorflowcontrol.inl:368
namespace f4m_140886ce0 {
class CombatMovementRequestEvent;
class CombatBehaviorWaitForMovementRequest;

class CombatBehaviorThread {
public:
    uint8_t unk00[0x148];
    int iStatus;
    uint32_t unk14c;
    uint32_t uiFlags;
    bool GetAscendingUpdate() const;
    void Ascend();
    void Descend(unsigned int);
    void SetFailed(bool);
    bool IsSucceeded() const { return iStatus == 1; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class T>
class CombatFlagsT {
public:
    T flags;
    bool Get0() const { return (flags & 1) != 0; }
    bool Get1() const { return ((flags >> 1) & 1) != 0; }
};

class CombatBehaviorBranch {
public:
    uint32_t unk00;
};

template <class E>
class CombatBehaviorWaitForEvent;

template <class T, class E>
class CombatBehaviorWaitForEventBase : public CombatBehaviorBranch {
public:
    CombatFlagsT<unsigned int> Flags;
    void Update();
};

// src: PC_PDB_2019 0x140886ce0
template <class T, class E>
void CombatBehaviorWaitForEventBase<T, E>::Update()
{
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    if (pThread->GetAscendingUpdate()) {
        const bool bSucc = CombatBehaviorController_pCurrentThread->IsSucceeded(); if ((bSucc && Flags.Get1()) || (!bSucc && Flags.Get0())) {
            CombatBehaviorController_pCurrentThread->SetFailed(false);
            Flags.flags |= 4;
            pThread->uiFlags |= 1;
        } else {
            CombatBehaviorController_pCurrentThread->Ascend();
        }
    } else {
        CombatBehaviorController_pCurrentThread->Descend(0);
    }
}

template void CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest, CombatMovementRequestEvent>::Update();
}   // namespace f4m_140886ce0

// @f4 0x140886d80
// CombatMovementRequest::Update   combatbehaviormovementrequest.h:83
namespace f4m_140886d90 {
// Does nothing (an empty override or callback).
void CombatMovementRequest_Update()
{
}
}   // namespace f4m_140886d90

// @f4 0x140886d90
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::UpdateContext   combatbehaviortreenode.inl:271
namespace f4m_140886da0 {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_MovementRequest_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace f4m_140886da0

// @f4 0x140886dc0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard,bool (__cdecl CombatBlackboard::*)(CombatBlackboardFlag const *)const,CombatBlackboardFlag *> > >:   combatbehaviortreenode.inl:231
namespace f4m_140886dd0 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeConditionalNode_Validate(const StateRecord* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeConditionalNode_Validate(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_140886dd0

// @f4 0x140886dd0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::Validate   combatbehaviortreenode.inl:319
namespace f4m_140886de0 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeCreateContextNode_Validate(const StateRecord* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeCreateContextNode_Validate(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_140886de0

// @f4 0x140886de0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::Validate   combatbehaviortreenode.h:89
namespace f4m_140886df0 {
extern void CombatBehaviorBranch_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate(void*, void* value)
{
    CombatBehaviorBranch_Validate(value);
}
}   // namespace f4m_140886df0

// @f4 0x140886df0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::Validate   combatbehaviortreenode.h:89
namespace f4m_140886e00 {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_2(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace f4m_140886e00

// @f4 0x140886e00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>::Validate   combatbehaviortreenode.h:89
namespace f4m_140886e10 {
extern void CombatBehaviorBranch_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_3(void*, void* value)
{
    CombatBehaviorBranch_Validate(value);
}
}   // namespace f4m_140886e10

// @f4 0x142a71350
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a71360 {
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
}   // namespace f4m_142a71360

// @f4 0x142a71380
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a71390 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a71390

// @f4 0x142a71390
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a713a0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a713a0

// @f4 0x142a713a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a713b0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a713b0

// @f4 0x142a713b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a713c0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a713c0

// @f4 0x142a713c0
// `dynamic initializer for 'CombatEventT<CombatMovementRequestEvent>::uiEventID''   combatevent.inl:23
namespace f4m_142a713d0 {
extern uint32_t DAT_145a594e0;
extern uint32_t CombatEventT_uiEventID;

void init_uiEventID()
{
    uint32_t value = DAT_145a594e0;
    CombatEventT_uiEventID = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a713d0

// @f4 0x142a713e0
// `dynamic initializer for 'CombatBlackboardDisableMovementRequestFlag''   combatbehaviormovementrequest.cpp:21
namespace f4m_142a713f0 {
extern unsigned char CombatBlackboardDisableMovementRequestFlag_f[];
void CombatBlackboardFlag_ctor(void*, const char*, int);
void atexit_f(void (*)());
void destroy_CombatBlackboardDisableMovementRequestFlag();

void init_CombatBlackboardDisableMovementRequestFlag()
{
    CombatBlackboardFlag_ctor(CombatBlackboardDisableMovementRequestFlag_f, "Disable Movement Request", 3);
    atexit_f(destroy_CombatBlackboardDisableMovementRequestFlag);
}
}   // namespace f4m_142a713f0

// @f4 0x142a71410
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a71420 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a71420

// @f4 0x142a71430
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a71440 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a71440

// @f4 0x142a71450
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a71460 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a71460

// @f4 0x142a71460
// `dynamic initializer for 'MovementRequestTree''   combatbehaviormovementrequest.cpp:55
namespace f4m_142a71470 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMovementRequest {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeMovementRequest MovementRequestTree_f;
// vtable of CombatBehaviorTreeMovementRequest (src: RTTI)
extern const void* const DAT_142d0c818[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_MovementRequestTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "MovementRequest": dynamic initializer of the global CombatBehaviorTreeMovementRequest
void InitCombatBehaviorTreeMovementRequest()
{
    CombatBehaviorTree_ctor(&MovementRequestTree_f, "MovementRequest");
    MovementRequestTree_f.vtable = DAT_142d0c818;
    atexit_f(destroy_MovementRequestTree);
}
}   // namespace f4m_142a71470

// @f4 0x142a714a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a714b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a714b0

// @f4 0x142a714c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a714d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a714d0

// @f4 0x142a714e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a714f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a714f0

// @f4 0x142a71500
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a71510 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a71510

// @f4 0x142a71520
// `dynamic initializer for 'registerCombatMovementRequestFollowActor''   combatbehaviormovementrequest.cpp:22
namespace f4m_142a71530 {
extern unsigned char registerCombatMovementRequestFollowActor_f[];
void AutoRegisterCombatObject_ctor(void*);
void atexit_f(void (*)());
void destroy_registerCombatMovementRequestFollowActor();

void init_registerCombatMovementRequestFollowActor()
{
    AutoRegisterCombatObject_ctor(registerCombatMovementRequestFollowActor_f);
    atexit_f(destroy_registerCombatMovementRequestFollowActor);
}
}   // namespace f4m_142a71530

// @f4 0x142a71540
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a71550 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5c864;
extern float DAT_145a5c868;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5c864 = fBS2HkScaleSC_f;
	DAT_145a5c868 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a71550

// @f4 0x142a71570
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a71580 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5c854;
extern float DAT_145a5c858;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5c854 = fHk2BSScaleSC;
	DAT_145a5c858 = fHk2BSScaleSC;
}
}   // namespace f4m_142a71580

// @f4 0x142bc50c0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc50d0 {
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
void DestroyNiPtrArray_142bc50d0() {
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
}   // namespace f4m_142bc50d0

// @f4 0x142bc5120
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc5130 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bc5130

// @f4 0x142bc5130
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc5140 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bc5140

// @f4 0x142bc5140
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc5150 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc5150

// @f4 0x142bc5150
// `dynamic atexit destructor for 'CombatBlackboardDisableMovementRequestFlag''
namespace f4m_142bc5160 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBlackboardDisableMovementRequestFlag_f;
void BSFixedString_dtor(void *object);

void destroy_CombatBlackboardDisableMovementRequestFlag() { BSFixedString_dtor(&CombatBlackboardDisableMovementRequestFlag_f); }
}   // namespace f4m_142bc5160

// @f4 0x142bc5160
// `dynamic atexit destructor for 'MovementRequestTree''
namespace f4m_142bc5170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MovementRequestTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_MovementRequestTree_2() { CombatBehaviorTree_dtor(&MovementRequestTree_f); }
}   // namespace f4m_142bc5170

// @f4 0x142bc5170
// `BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest,CombatBehaviorContextBase> > >::QInstance'::`10'::`dynamic atexit destru
namespace f4m_142bc5180 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a5c8c0;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void QInstance_10_destroy_instance()
{
    if (DAT_145a5c8c0.heap.data) {
        BSTArray_DestructItems(&DAT_145a5c8c0, 0, DAT_145a5c8c0.base.size);
        DAT_145a5c8c0.heap.Deallocate();
        DAT_145a5c8c0.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145a5c8c0.base);
    BSTArrayHeapAllocator_dtor(&DAT_145a5c8c0.heap);
}
}   // namespace f4m_142bc5180

// @f4 0x142bc51d0
// `dynamic atexit destructor for 'registerCombatMovementRequestFollowActor''
namespace f4m_142bc51e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* registerCombatMovementRequestFollowActor_f;

void destroy_registerCombatMovementRequestFollowActor()
{
    registerCombatMovementRequestFollowActor_f = &DAT_142d096b8;
}
}   // namespace f4m_142bc51e0

// @f4 0x142bc51e0
// `CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard,bool (__cdecl CombatBlackboard::*)(CombatBlackboardFlag const *)const,CombatBlackboardFlag *> > >
namespace f4m_142bc51f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c8e8;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type() { BSFixedString_dtor(&DAT_145a5c8e8); }
}   // namespace f4m_142bc51f0

// @f4 0x142bc51f0
// `CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest,bool (__cdecl CombatBehaviorContextMovementRequest::*)(void)> > >::GetCla
namespace f4m_142bc5200 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c890;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_2() { BSFixedString_dtor(&DAT_145a5c890); }
}   // namespace f4m_142bc5200

// @f4 0x142bc5200
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc5210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c8a0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_3() { BSFixedString_dtor(&DAT_145a5c8a0); }
}   // namespace f4m_142bc5210

// @f4 0x142bc5210
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc5220 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c8b0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_4() { BSFixedString_dtor(&DAT_145a5c8b0); }
}   // namespace f4m_142bc5220

// @f4 0x142bc5220
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc5230 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c880;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_5() { BSFixedString_dtor(&DAT_145a5c880); }
}   // namespace f4m_142bc5230
