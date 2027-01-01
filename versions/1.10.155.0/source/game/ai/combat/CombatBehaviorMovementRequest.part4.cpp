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

// @f4 0x140886a90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_140886aa0 {
void CombatObjectT_Save(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_2(void* apUnused, char* apThis, void* apArg)
{
	CombatObjectT_Save(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_140886aa0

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
