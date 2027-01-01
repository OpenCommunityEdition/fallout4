#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <cstdint>
#include <intrin.h>

// @f4 0x1410c7660
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410c7670 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410c7670

// @f4 0x1410c76b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410c76c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410c76c0

// @f4 0x1410c7700
// CombatBehaviorThread::CombatBehaviorThread   combatbehaviorthread.cpp:29
namespace f4m_1410c7710 {
class CombatBehaviorTreeNode;
class CombatBehaviorController;

void BSTArrayBase_ctor(BSTArrayBase* apArray);     // BSTArrayBase::BSTArrayBase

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
public:
    BSTSmallArray()
    {
        this->capacity = 0x80000000;
        BSTArrayBase_ctor(this);
    }
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

class CombatBehaviorStack {
public:
    CombatBehaviorStack() : pBuffer(0), uiSize(0) {}

    void* pBuffer;
    uint64_t uiSize;
};

template <class T>
class CombatFlagsT {
public:
    CombatFlagsT() : iFlags(0) {}

    T iFlags;
};

class CombatBehaviorController {
public:
    uint8_t ResourceMap[0x30];
    uint8_t ThreadArray[0x18];
    uint8_t CurrentThreadStack[0x18];
    class CombatBehaviorThread* pDefaultThread;     // 0x60
    void* pCombatController;                        // 0x68
    uint32_t uiNextThreadID;                        // 0x70

    uint32_t GetNextThreadID() { return uiNextThreadID++; }
};

class CombatBehaviorThread {
public:
    enum STATUS { STATUS_NONE = 0 };
    enum STATE { STATE_NONE = 0, STATE_READY = 2 };

    struct ObjectPtr {
        ObjectPtr() : pObject(0), uiType(0) {}

        void* pObject;
        uint32_t uiType;
    };

    CombatBehaviorThread(CombatBehaviorController* apController, CombatBehaviorThread* apParentThread);
    void AddChildThread(CombatBehaviorThread* apThread);

    CombatBehaviorStack Stack;                                                      // 0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16> StackFrameArray;    // 0x010
    uint32_t uiStackPosition;                                                       // 0x120
    ObjectPtr ContextPtr;                                                           // 0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // 0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // 0x140
    STATUS eStatus;                                                                 // 0x148
    STATE eState;                                                                   // 0x14c
    CombatFlagsT<int> Flags;                                                        // 0x150
    uint32_t uiThreadID;                                                            // 0x154
    CombatBehaviorController* pController;                                          // 0x158
    CombatBehaviorThread* pParentThread;                                            // 0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // 0x168
};

// src: PC_PDB_2019 0x1410c7710
CombatBehaviorThread::CombatBehaviorThread(CombatBehaviorController* apController, CombatBehaviorThread* apParentThread)
    : uiStackPosition(0),
      pCurrentNode(0),
      pPreviousNode(0),
      eStatus(STATUS_NONE),
      eState(STATE_READY),
      pController(apController),
      pParentThread(apParentThread)
{
    uiThreadID = apController->GetNextThreadID();
    if (pParentThread) {
        pParentThread->AddChildThread(this);
        ContextPtr = pParentThread->ContextPtr;
    }
}
}   // namespace f4m_1410c7710

// @f4 0x1410c7800
// CombatBehaviorThread::~CombatBehaviorThread   combatbehaviorthread.cpp:40
namespace f4m_1410c7810 {
// src: PC_PDB_2019 0x1410c7810
// Small arrays keep their elements inline when bit 31 of the capacity is set;
// otherwise the field at +8 is a pointer to the heap block.  src: RTTI
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacityAndFlags;
    uint32_t reserved;
    union {
        void* heapData;
        uint8_t inlineData[32];
    };
};

// src: RTTI
template <uint32_t InlineBytes>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
};

// src: RTTI
template <class T, class Allocator>
class BSTArray : public Allocator {
public:
    void Remove(uint32_t index, uint32_t count);

    BSTArrayBase base;
};

class CombatBehaviorStack {
public:
    void* data;
    uint8_t rest[8];
};

class FrameArray {
public:
    BSTSmallArrayHeapAllocatorCore allocator;
    uint8_t remainingInline[0xE0];
    BSTArrayBase base;
    uint8_t padding[4];
};

class CombatBehaviorController;

// src: PC_PDB_2019 0x1410c7810
class CombatBehaviorThread {
public:
    ~CombatBehaviorThread();

    CombatBehaviorStack Stack;
    FrameArray StackFrameArray;
    uint32_t uiStackPosition;
    uint8_t gap[0x34];
    CombatBehaviorController* pController;
    CombatBehaviorThread* pParentThread;
    BSTArray<CombatBehaviorThread*, BSTSmallArrayHeapAllocator<32> > ChildThreadArray;
};

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    void Deallocate(void* block, bool freeImmediately);
};

struct MemoryManagerInit : MemoryManager {
    static void Init(char* buffer, uint32_t* fence) { UpdateInitState(buffer, fence); }
};

extern "C" {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void BSTArrayBase_dtor(void* base);
}

CombatBehaviorThread::~CombatBehaviorThread()
{
    CombatBehaviorThread* parent = pParentThread;
    if (parent) {
        BSTArray<CombatBehaviorThread*, BSTSmallArrayHeapAllocator<32> >& children = parent->ChildThreadArray;
        uint32_t index = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < children.base.size && index == 0xFFFFFFFFu; ++i) {
            CombatBehaviorThread** elements = (children.capacityAndFlags & 0x80000000u)
                ? reinterpret_cast<CombatBehaviorThread**>(children.inlineData)
                : reinterpret_cast<CombatBehaviorThread**>(children.heapData);
            if (elements[i] == this)
                index = i;
        }
        if (index != 0xFFFFFFFFu)
            children.Remove(index, 1);
    }

    BSTArray<CombatBehaviorThread*, BSTSmallArrayHeapAllocator<32> >& children = ChildThreadArray;
    if ((children.capacityAndFlags & 0x80000000u) ? children.inlineData
                                                   : children.heapData) {
        children.Deallocate();
        children.base.size = 0;
    }
    BSTArrayBase_dtor(&children.base);

    FrameArray& frames = this->StackFrameArray;
    if ((frames.allocator.capacityAndFlags & 0x80000000u) ? frames.allocator.inlineData
                                                           : frames.allocator.heapData) {
        frames.allocator.Deallocate();
        frames.base.size = 0;
    }
    BSTArrayBase_dtor(&frames.base);

    void* stack = Stack.data;
    if (DAT_1438cce00 != 2)
        MemoryManagerInit::Init(DAT_1438cc980, &DAT_1438cce00);
    reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(stack, false);
}
}   // namespace f4m_1410c7810

// @f4 0x1410c7920
// CombatBehaviorThread::StartUpdate   combatbehaviorthread.cpp:59
namespace f4m_1410c7930 {
// src: PC_PDB_2019 (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    void BGSLoadGameBuffer_LoadStringA(BSFixedString& string);     // loads a pooled string

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormData)
class BGSLoadFormData
{
public:
    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// src: symbol map (SaveGameWarning)
void SaveGameWarning(const char* format, ...);

// src: symbol map (BSTSmallArrayHeapAllocator<N>); the local buffer is used while bit 31 of the capacity word is set
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t m_capacity;        // 00
    union {
        void* m_heap;
        uint8_t m_local[N];
    };                          // 08
};

// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class A, class B>
    uint32_t Add(A a, B b);
};

// src: symbol map (BSTSmallArray<T, N>)
template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
public:
    T* GetData() const { return (this->m_capacity & 0x80000000) != 0 ? (T*)this->m_local : (T*)this->m_heap; }
    T& operator[](uint32_t index) const { return GetData()[index]; }
};

// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: symbol map (CombatFlagsT<T>)
template <class T>
class CombatFlagsT
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (bit index test)
    bool IsFlagSet(uint32_t bit) const { return (m_flags & (1 << bit)) != 0; }
    // src: reasoned name
    void ClearFlag(uint32_t bit) { m_flags &= ~(1 << bit); }

    T m_flags;
};

class CombatBehaviorThread;

// src: RTTI (CombatBehaviorTreeNode)
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    // src: reasoned name (slot 7, loads the node's state for the thread)
    virtual void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer) const;
    virtual void vf08();
    virtual void vf09();
    // src: reasoned name (slot 10, updates the context object the node keeps on the thread's stack)
    virtual void UpdateContext(CombatBehaviorThread* thread, void* context) const;

    CombatBehaviorTreeNode* FindChild(const BSFixedString& name) const;

    BSFixedString Name;                 // 08
    CombatBehaviorTreeNode* pParent;    // 10
};

// src: symbol map (CombatBehaviorTreeManager)
class CombatBehaviorTreeManager
{
public:
    CombatBehaviorTreeNode* FindRootNode(const BSFixedString& name) const;
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: symbol map (CombatBehaviorController)
class CombatBehaviorController
{
public:
    void QueueThread(CombatBehaviorThread* thread);
    void RemoveThread(CombatBehaviorThread* thread);
};

// the TLS slot that holds the behavior thread being loaded or run (real name unknown)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 (CombatBehaviorStack)
class CombatBehaviorStack
{
public:
    // src: reasoned name (the stack's memory block)
    char* pBuffer;              // 00
    uint8_t pad08[0x0c - 0x08];
    // src: reasoned name (used size of the stack)
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    // src: PC_PDB_2019 (CombatBehaviorThread::ObjectPtr)
    struct ObjectPtr
    {
        // src: reasoned name (the thread whose stack holds the object)
        CombatBehaviorThread* pThread;      // 00
        // src: reasoned name (the stack frame of the object)
        uint32_t uiFrame;                   // 08

        // src: reasoned name (the node that owns the object)
        const CombatBehaviorTreeNode* GetNode() const { return pThread->StackFrameArray[uiFrame].first; }
        // src: reasoned name (the object's memory on the thread's stack)
        void* GetObject() const { return pThread->Stack.pBuffer + pThread->StackFrameArray[uiFrame].second; }
    };

    bool StartUpdate();

    CombatBehaviorStack Stack;                                                  // 00
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, uint32_t>, 16> StackFrameArray; // 10
    uint32_t uiStackPosition;                                                   // 120
    ObjectPtr ContextPtr;                                                       // 128
    const CombatBehaviorTreeNode* pCurrentNode;                                 // 138
    const CombatBehaviorTreeNode* pPreviousNode;                                // 140
    uint32_t eStatus;                                                           // 148
    uint32_t eState;                                                            // 14c
    CombatFlagsT<int> Flags;                                                    // 150
    uint32_t uiThreadID;                                                        // 154
    CombatBehaviorController* pController;                                      // 158
    CombatBehaviorThread* pParentThread;                                        // 160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                   // 168
};

// src: PC_PDB_2019 0x1410c7930
bool CombatBehaviorThread::StartUpdate()
{
    const bool update = (Flags.m_flags & 3) == 0;
    Flags.ClearFlag(2);
    CombatBehaviorThread* context = ContextPtr.pThread;
    if (update && context && !context->Flags.IsFlagSet(2) && context->eStatus != 2) {
        ContextPtr.GetNode()->UpdateContext(context, ContextPtr.GetObject());
        context->Flags.m_flags |= context->eStatus == 2 ? 0xc : 4;
    }
    return update;
}
}   // namespace f4m_1410c7930

// @f4 0x1410c79e0
// CombatBehaviorThread::Update   combatbehaviorthread.cpp:80
namespace f4m_1410c79f0 {
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BSFixedString;
class CombatBehaviorController;


enum MEM_CONTEXT
{
    MC_AI_COMBAT = 0x71
};



extern __declspec(thread) MEM_CONTEXT etMemContextS;


class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
        : iOldMemContext(etMemContextS)
    {
        etMemContextS = memContext;
    }

    ~AutoMemContext()
    {
        etMemContextS = iOldMemContext;
    }

    MEM_CONTEXT iOldMemContext;
};


template <class TFirst, class TSecond>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const TFirst& arFirst, const TSecond& arSecond) : First(arFirst), Second(arSecond) {}
    BSTTuple(const BSTTuple& arOther) : First(arOther.First), Second(arOther.Second) {}
    BSTTuple& operator=(const BSTTuple& arOther)
    {
        First = arOther.First;
        Second = arOther.Second;
        return *this;
    }

    TFirst First;    
    TSecond Second;  
};



class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};


template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};



template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int QSize() const { return size; }

    void RemoveLast() { --size; }
    bool QEmpty() const { return size == 0; }   // src: reasoned
    T& QLast() { return (*this)[size - 1]; }   // src: reasoned

    template <class TFirst, class TSecond>
    unsigned int Add(TFirst aP0, TSecond aP1);
};


template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};


class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;     
    unsigned int uiBufferSize;  
    unsigned int uiSize;        
};

class CombatBehaviorThread;


class CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNode();

    virtual ~CombatBehaviorTreeNode();
    virtual const BSFixedString& GetName() const;
    virtual void Enter(CombatBehaviorThread*) const;
    virtual void Exit(CombatBehaviorThread*) const;
    virtual void Update(CombatBehaviorThread* apThread) const;
    virtual void Abort(CombatBehaviorThread* apThread) const;
    virtual void SaveGame(CombatBehaviorThread*, BGSSaveFormBuffer*) const;
    virtual void LoadGame(CombatBehaviorThread*, BGSLoadFormBuffer*) const;
    virtual bool Validate(const CombatBehaviorTreeNode*) const;
    virtual const BSFixedString& GetType() const = 0;

    uint8_t unknown008[0x20];
};


template <class T>
class CombatFlagsT
{
public:
    bool Check(int aFlags) const { return (Flags & aFlags) != 0; }

    T Flags;  
};



class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;   
        unsigned int uiStackIndex;       
    };

    enum STATUS
    {
        NORMAL = 0,
        FAILED = 1,
        ABORTED = 2,
        STATUS_COUNT = 3
    };

    enum STATE
    {
        ASCENDING = 0,
        UPDATING = 1,
        DESCENDING = 2,
        RESTARTING = 3
    };

    enum FLAGS
    {
        PAUSED = 1,
        SUSPENDED = 2,
        CONTEXT_UPDATED = 4,
        CONTEXT_ABORTED = 8
    };

    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }

    bool Update() throw();
    void Ascend();
    void Resume();

    CombatBehaviorStack Stack;                                                     
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16> StackFrameArray;  
    unsigned int uiStackPosition;                                                  
    uint32_t unknown124;                                                           
    ObjectPtr ContextPtr;                                                          
    const CombatBehaviorTreeNode* pCurrentNode;                                    
    const CombatBehaviorTreeNode* pPreviousNode;                                   
    STATUS eStatus;                                                                
    STATE eState;                                                                  
    CombatFlagsT<int> Flags;                                                       
    unsigned int uiThreadID;                                                       
    CombatBehaviorController* pController;                                         
    CombatBehaviorThread* pParentThread;                                           
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                      
};


// src: PC_PDB_2019 0x1410c79f0
bool CombatBehaviorThread::Update() throw()
{
    AutoMemContext memContext(MC_AI_COMBAT, false, __FILE__, __LINE__);

    if (eState == DESCENDING && eStatus != ABORTED)
    {
        uiStackPosition = Stack.uiSize;
        StackFrameArray.Add(pCurrentNode, uiStackPosition);
        eState = UPDATING;
        pCurrentNode->Enter(this);
    }

    if (eState == UPDATING && !QFlag(PAUSED | SUSPENDED))
    {
        if (eStatus != ABORTED)
            pCurrentNode->Update(this);
        else
            pCurrentNode->Abort(this);
    }

    bool bRestarting = eState == RESTARTING;

    if (eState == ASCENDING || bRestarting)
    {
        eState = UPDATING;
        pPreviousNode->Exit(this);

        StackFrameArray.RemoveLast();
        uiStackPosition = !StackFrameArray.QEmpty() ? StackFrameArray.QLast().Second : 0;

        if (bRestarting)
        {
            const CombatBehaviorTreeNode* pRestartNode = pPreviousNode;
            eState = DESCENDING;
            pPreviousNode = pCurrentNode;
            pCurrentNode = pRestartNode;
        }
    }
    else if (eState == DESCENDING && eStatus == ABORTED)
    {
        Ascend();
        eState = UPDATING;
    }
    else if (eState == UPDATING)
    {
        pPreviousNode = pCurrentNode;
    }

    if (StackFrameArray.QSize() == 0 && !bRestarting)
    {
        pCurrentNode = 0;
        if (pParentThread)
            pParentThread->Resume();
    }

    return pCurrentNode == pPreviousNode || pCurrentNode == 0 || bRestarting;
}
}   // namespace f4m_1410c79f0

// @f4 0x1410c7bd0
// CombatBehaviorThread::Ascend   combatbehaviorthread.cpp:133
namespace f4m_1410c7be0 {
void CombatBehaviorThread_Ascend(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x138);
    if (!(value1 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x140) = value1;
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
        *reinterpret_cast<uint32_t*>(arg1 + 0x14c) = 0;
        *reinterpret_cast<uint64_t*>(arg1 + 0x138) = value3;
    }
}
}   // namespace f4m_1410c7be0

// @f4 0x1410c7c00
// CombatBehaviorThread::Ascend   combatbehaviorthread.cpp:145
namespace f4m_1410c7c10 {
struct Object;

struct Object
{
	char pad00[0x138];
	unsigned __int64 u138;
	unsigned __int64 u140;
	char pad148[0x4];
	unsigned int u14c;
};



void CombatBehaviorThread_Ascend_2(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u138;
	apThis->u14c = 0;
	apThis->u138 = auiArg1;
	apThis->u140 = v0;
}
}   // namespace f4m_1410c7c10

// @f4 0x1410c7c30
// CombatBehaviorThread::Descend   combatbehaviorthread.cpp:154
namespace f4m_1410c7c40 {
struct FUN_1410c7c40_Struct {
    uint8_t unk00[0x138];
    void* unk138;
    void* unk140;
    uint32_t unk148;
    uint32_t unk14c;
};

extern "C" void CombatBehaviorThread_Descend(FUN_1410c7c40_Struct* self, uint32_t index)
{
    void* p = self->unk138;

    if (p != nullptr)
    {
        self->unk140 = p;
        void** array = *reinterpret_cast<void***>(reinterpret_cast<uintptr_t>(p) + 0x18);
        self->unk138 = array[index];
        self->unk14c = 2;
    }
}
}   // namespace f4m_1410c7c40

// @f4 0x1410c7c70
// CombatBehaviorThread::Descend   combatbehaviorthread.cpp:166
namespace f4m_1410c7c80 {
struct Object;

struct Object
{
	char pad00[0x138];
	unsigned __int64 u138;
	unsigned __int64 u140;
	char pad148[0x4];
	unsigned int u14c;
};



void CombatBehaviorThread_Descend_2(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u138;
	apThis->u14c = 2;
	apThis->u138 = auiArg1;
	apThis->u140 = v0;
}
}   // namespace f4m_1410c7c80

// @f4 0x1410c7ca0
// CombatBehaviorThread::Restart   combatbehaviorthread.cpp:174
namespace f4m_1410c7cb0 {
struct FUN_1410c7cb0_Struct {
    uint8_t unk000[0x138];
    void* unk138;
    void* unk140;
    uint8_t unk148[0x4];
    uint32_t unk14c;
};

extern "C" void CombatBehaviorThread_Restart(FUN_1410c7cb0_Struct* self)
{
    void* p = self->unk138;
    if (p != nullptr) {
        self->unk140 = p;
        void* next = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x10);
        self->unk14c = 0;
        self->unk138 = next;
    }
    self->unk14c = 3;
}
}   // namespace f4m_1410c7cb0

// @f4 0x1410c7ce0
// CombatBehaviorThread::GetInitialUpdate   combatbehaviorthread.cpp:182
namespace f4m_1410c7cf0 {
struct TargetStruct
{
    uint8_t unk00[0x138];
    void* unk138;
    uint64_t unk140;
};

struct CompareStruct
{
    uint8_t unk00[0x10];
    uint64_t unk10;
};

extern "C" bool CombatBehaviorThread_GetInitialUpdate(TargetStruct* self)
{
    CompareStruct* comp = (CompareStruct*)self->unk138;
    if (comp != nullptr)
    {
        if (comp->unk10 == self->unk140)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_1410c7cf0

// @f4 0x1410c7d10
// CombatBehaviorThread::GetAscendingUpdate   combatbehaviorthread.cpp:189
namespace f4m_1410c7d20 {
struct Object;
struct Type1_140;

struct Object
{
	char pad00[0x138];
	unsigned __int64 u138;
	Type1_140* p140;
};

struct Type1_140
{
	char pad00[0x10];
	unsigned __int64 u10;
};



unsigned char CombatBehaviorThread_GetAscendingUpdate(Object* apThis)
{
	unsigned __int64 v0 = apThis->u138;
	if (v0)
	{
	Type1_140* v1 = apThis->p140;
	if (v1)
	{
	if (v0 == v1->u10)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_1410c7d20

// @f4 0x1410c7d40
// CombatBehaviorThread::CheckParent   combatbehaviorthread.cpp:197
namespace f4m_1410c7d50 {
struct Node
{
    uint8_t unknown000[0x160];
    Node* unknown160;
};

bool CombatBehaviorThread_CheckParent(Node* object, Node* target)
{
    Node* current = object->unknown160;
    if (current != 0)
    {
        do
        {
            if (current == target)
                break;
            current = current->unknown160;
        } while (current != 0);
    }
    return current == target;
}
}   // namespace f4m_1410c7d50

// @f4 0x1410c7d70
// CombatBehaviorThread::CheckRelated   combatbehaviorthread.cpp:209
namespace f4m_1410c7d80 {
inline bool HasBehaviorAncestor(const void *node, const void *ancestor) {
  const uint8_t *current = *reinterpret_cast<const uint8_t *const *>(
      static_cast<const uint8_t *>(node) + 0x160);
  while (current && current != ancestor)
    current = *reinterpret_cast<const uint8_t *const *>(current + 0x160);
  return current == ancestor;
}

// src: reasoned relation between behavior nodes and their ancestor chains.
bool AreBehaviorNodesRelated(const void *first, const void *second) {
  if (second == first || HasBehaviorAncestor(first, second) ||
      HasBehaviorAncestor(second, first))
    return true;
  return false;
}
}   // namespace f4m_1410c7d80

// @f4 0x1410c7dd0
// CombatBehaviorThread::Resume   combatbehaviorthread.cpp:217
namespace f4m_1410c7de0 {
// src: PC_PDB_2019 (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    void BGSLoadGameBuffer_LoadStringA(BSFixedString& string);     // loads a pooled string

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormData)
class BGSLoadFormData
{
public:
    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// src: symbol map (SaveGameWarning)
void SaveGameWarning(const char* format, ...);

// src: symbol map (BSTSmallArrayHeapAllocator<N>); the local buffer is used while bit 31 of the capacity word is set
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t m_capacity;        // 00
    union {
        void* m_heap;
        uint8_t m_local[N];
    };                          // 08
};

// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class A, class B>
    uint32_t Add(A a, B b);
};

// src: symbol map (BSTSmallArray<T, N>)
template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: symbol map (CombatFlagsT<T>)
template <class T>
class CombatFlagsT
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (bit index test)
    bool IsFlagSet(uint32_t bit) const { return (m_flags & (1 << bit)) != 0; }
    // src: reasoned name
    void ClearFlag(uint32_t bit) { m_flags &= ~(1 << bit); }

    T m_flags;
};

class CombatBehaviorThread;

// src: RTTI (CombatBehaviorTreeNode)
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    // src: reasoned name (slot 7, loads the node's state for the thread)
    virtual void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer) const;

    CombatBehaviorTreeNode* FindChild(const BSFixedString& name) const;

    BSFixedString Name;                 // 08
    CombatBehaviorTreeNode* pParent;    // 10
};

// src: symbol map (CombatBehaviorTreeManager)
class CombatBehaviorTreeManager
{
public:
    CombatBehaviorTreeNode* FindRootNode(const BSFixedString& name) const;
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: symbol map (CombatBehaviorController)
class CombatBehaviorController
{
public:
    void QueueThread(CombatBehaviorThread* thread);
    void RemoveThread(CombatBehaviorThread* thread);
};

// the TLS slot that holds the behavior thread being loaded or run (real name unknown)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 (CombatBehaviorStack)
class CombatBehaviorStack
{
public:
    uint8_t pad00[0x0c];
    // src: reasoned name (used size of the stack)
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    void Resume();

    CombatBehaviorStack Stack;                                                  // 00
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, uint32_t>, 16> StackFrameArray; // 10
    uint32_t uiStackPosition;                                                   // 120
    uint8_t ContextPtr[0x10];                                                   // 128
    const CombatBehaviorTreeNode* pCurrentNode;                                 // 138
    const CombatBehaviorTreeNode* pPreviousNode;                                // 140
    uint32_t eStatus;                                                           // 148
    uint32_t eState;                                                            // 14c
    CombatFlagsT<int> Flags;                                                    // 150
    uint32_t uiThreadID;                                                        // 154
    CombatBehaviorController* pController;                                      // 158
    CombatBehaviorThread* pParentThread;                                        // 160
    uint8_t ChildThreadArray[0x198 - 0x168];                                    // 168
};

// src: PC_PDB_2019 0x1410c7de0
void CombatBehaviorThread::Resume()
{
    if (Flags.IsFlagSet(0) || CombatBehaviorController_pCurrentThread != this) {
        Flags.ClearFlag(0);
        if (!Flags.IsFlagSet(1))
            pController->QueueThread(this);
    }
}
}   // namespace f4m_1410c7de0

// @f4 0x1410c7e30
// CombatBehaviorThread::Abort   combatbehaviorthread.cpp:229
namespace f4m_1410c7e40 {
uint64_t CombatBehaviorController_QueueThread(uint64_t, uint64_t);
uint64_t CombatBehaviorThread_SetAborted();

extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Abort(uint64_t arg1)
{
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x148);
    if (!(value61 == 2)) {
        CombatBehaviorThread_SetAborted();
    }
    const uint8_t value231 = *reinterpret_cast<const uint8_t*>(arg1 + 0x150);
    if (!((value231 & 1) != 0)) {
        const uint64_t value561 = CombatBehaviorController_pCurrentThread;
        if (!(value561 == arg1)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x150) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x150) & 0xfffffffeu);
            const uint32_t value691 = *reinterpret_cast<const uint32_t*>(arg1 + 0x150);
            if (!((static_cast<uint8_t>((value691 >> 1)) & 1) != 0)) {
                const uint64_t value811 = *reinterpret_cast<const uint64_t*>(arg1 + 0x158);
                CombatBehaviorController_QueueThread(value811, arg1);
            }
        }
    } else {
        *reinterpret_cast<uint32_t*>(arg1 + 0x150) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x150) & 0xfffffffeu);
        const uint32_t value691 = *reinterpret_cast<const uint32_t*>(arg1 + 0x150);
        if (!((static_cast<uint8_t>((value691 >> 1)) & 1) != 0)) {
            const uint64_t value811 = *reinterpret_cast<const uint64_t*>(arg1 + 0x158);
            CombatBehaviorController_QueueThread(value811, arg1);
        }
    }
}
}   // namespace f4m_1410c7e40

// @f4 0x1410c7eb0
// CombatBehaviorThread::Suspend   combatbehaviorthread.cpp:247
namespace f4m_1410c7ec0 {
struct Node {
    char pad[0x150]; unsigned int flags; char pad2[0x14];
    unsigned int childFlags; char pad3[4]; union { Node** heap; Node* local[4]; }; unsigned int childCount;
    void CombatBehaviorThread_Suspend();
};
void Node::CombatBehaviorThread_Suspend() {
    flags |= 2;
    for (unsigned int i = 0; i < childCount; ++i) {
        Node** d = (childFlags & 0x80000000) ? local : heap;
        d[i]->CombatBehaviorThread_Suspend();
    }
}
}   // namespace f4m_1410c7ec0

// @f4 0x1410c7f20
// CombatBehaviorThread::Unsuspend   combatbehaviorthread.cpp:256
namespace f4m_1410c7f30 {
// src: PC_PDB_2019 (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    void BGSLoadGameBuffer_LoadStringA(BSFixedString& string);     // loads a pooled string

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormData)
class BGSLoadFormData
{
public:
    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// src: symbol map (SaveGameWarning)
void SaveGameWarning(const char* format, ...);

// src: symbol map (BSTSmallArrayHeapAllocator<N>); the local buffer is used while bit 31 of the capacity word is set
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t m_capacity;        // 00
    union {
        void* m_heap;
        uint8_t m_local[N];
    };                          // 08
};

// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class A, class B>
    uint32_t Add(A a, B b);
};

// src: symbol map (BSTSmallArray<T, N>)
template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
public:
    T* GetData() const { return (this->m_capacity & 0x80000000) != 0 ? (T*)this->m_local : (T*)this->m_heap; }
    T& operator[](uint32_t index) const { return GetData()[index]; }
};

// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: symbol map (CombatFlagsT<T>)
template <class T>
class CombatFlagsT
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (bit index test)
    bool IsFlagSet(uint32_t bit) const { return (m_flags & (1 << bit)) != 0; }
    // src: reasoned name
    void ClearFlag(uint32_t bit) { m_flags &= ~(1 << bit); }

    T m_flags;
};

class CombatBehaviorThread;

// src: RTTI (CombatBehaviorTreeNode)
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    // src: reasoned name (slot 7, loads the node's state for the thread)
    virtual void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer) const;

    CombatBehaviorTreeNode* FindChild(const BSFixedString& name) const;

    BSFixedString Name;                 // 08
    CombatBehaviorTreeNode* pParent;    // 10
};

// src: symbol map (CombatBehaviorTreeManager)
class CombatBehaviorTreeManager
{
public:
    CombatBehaviorTreeNode* FindRootNode(const BSFixedString& name) const;
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: symbol map (CombatBehaviorController)
class CombatBehaviorController
{
public:
    void QueueThread(CombatBehaviorThread* thread);
    void RemoveThread(CombatBehaviorThread* thread);
};

// the TLS slot that holds the behavior thread being loaded or run (real name unknown)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 (CombatBehaviorStack)
class CombatBehaviorStack
{
public:
    uint8_t pad00[0x0c];
    // src: reasoned name (used size of the stack)
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    void Resume();
    void Unsuspend();

    CombatBehaviorStack Stack;                                                  // 00
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, uint32_t>, 16> StackFrameArray; // 10
    uint32_t uiStackPosition;                                                   // 120
    uint8_t ContextPtr[0x10];                                                   // 128
    const CombatBehaviorTreeNode* pCurrentNode;                                 // 138
    const CombatBehaviorTreeNode* pPreviousNode;                                // 140
    uint32_t eStatus;                                                           // 148
    uint32_t eState;                                                            // 14c
    CombatFlagsT<int> Flags;                                                    // 150
    uint32_t uiThreadID;                                                        // 154
    CombatBehaviorController* pController;                                      // 158
    CombatBehaviorThread* pParentThread;                                        // 160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                   // 168
};

// src: PC_PDB_2019 0x1410c7f30
void CombatBehaviorThread::Unsuspend()
{
    if (pParentThread && pParentThread->Flags.IsFlagSet(1))
        return;
    Flags.ClearFlag(1);
    for (uint32_t i = 0; i < ChildThreadArray.size; ++i)
        ChildThreadArray[i]->Unsuspend();
    if (!Flags.IsFlagSet(0))
        pController->QueueThread(this);
}
}   // namespace f4m_1410c7f30

// @f4 0x1410c7fc0
// CombatBehaviorThread::SetFailed   combatbehaviorthread.cpp:273
namespace f4m_1410c7fd0 {
// The object carries a small tri-state counter at offset 0x148; values above 1 are terminal.
struct FlagOwner {
    char padding[0x148];
    uint32_t state;
};

// CombatBehaviorThread_SetFailed: while the state counter is still 0 or 1, replace it with the boolean argument.
// src: reasoned name from the two-state guard on the field at 0x148
void CombatBehaviorThread_SetFailed(FlagOwner* owner, bool value) {
    if (owner->state <= 1) {
        owner->state = value ? 1u : 0u;
    }
}
}   // namespace f4m_1410c7fd0

// @f4 0x1410c7fe0
// CombatBehaviorThread::ContainsNode   combatbehaviorthread.cpp:282
namespace f4m_1410c7ff0 {
struct Entry_1410c7ff0 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Container_1410c7ff0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t flags;                  
    uint32_t unk14;
    Entry_1410c7ff0* inlineEntries;  
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint32_t count;                  
};

bool CombatBehaviorThread_ContainsNode(Container_1410c7ff0* container, void* value)
{
    uint32_t count = container->count;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        Entry_1410c7ff0* entries;
        if (container->flags & 0x80000000u)
            entries = (Entry_1410c7ff0*)&container->inlineEntries;
        else
            entries = container->inlineEntries;
        if ((uint64_t)value == entries[i].unk00)
            index = i;
    }
    return index != ~0u;
}
}   // namespace f4m_1410c7ff0

// @f4 0x1410c8040
// CombatBehaviorThread::Save   combatbehaviorthread.cpp:303
namespace f4m_1410c8050 {
extern "C" int BGSSaveGameBuffer_StartVariableSizedValue(void* self);
extern "C" void CombatBehaviorThread_SaveGame(void* self, void* arg);
extern "C" void BGSSaveGameBuffer_SaveVariableSizedValue(void* self, uint32_t count, int value);

struct Cls_1410c8050 {
    uint8_t unk00[0x14];
    uint32_t count;
};

extern "C" void CombatBehaviorThread_Save(Cls_1410c8050* self, void* arg)
{
    int value = BGSSaveGameBuffer_StartVariableSizedValue(self);
    uint32_t before = self->count;
    CombatBehaviorThread_SaveGame(arg, self);
    uint32_t delta = self->count - before;
    BGSSaveGameBuffer_SaveVariableSizedValue(self, delta, value);
}
}   // namespace f4m_1410c8050

// @f4 0x1410c80a0
// CombatBehaviorThread::Load   combatbehaviorthread.cpp:310
namespace f4m_1410c80b0 {
extern "C" int BGSLoadGameBuffer_LoadVariableSizedValue(void* self);
extern "C" void CombatBehaviorThread_LoadGame(void* self, void* other);

struct Cls_1410c80b0 {
    uint8_t unk00[0x24];
    uint32_t count;
};

extern "C" void CombatBehaviorThread_Load(Cls_1410c80b0* self, void* other)
{
    int n = BGSLoadGameBuffer_LoadVariableSizedValue(self);
    uint32_t old = self->count;
    CombatBehaviorThread_LoadGame(other, self);
    uint32_t total = old + static_cast<uint32_t>(n);
    if (self->count < total) {
        self->count = total;
    }
}
}   // namespace f4m_1410c80b0

// @f4 0x1410c8180
// CombatBehaviorThread::SetAborted   combatbehaviorthread.cpp:238
namespace f4m_1410c8190 {
template <uint32_t BUFFER_SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetBuffer() { return local ? data.buffer : data.heap; }

    uint32_t capacity : 31;  // 00
    uint32_t local : 1;      // 00
    union {
        void* heap;
        char buffer[BUFFER_SIZE];
    } data;  // 08
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->GetBuffer())[index]; }
};

class CombatBehaviorThread
{
public:
    enum THREAD_STATE
    {
        THREAD_STATE_ACTIVE,
        THREAD_STATE_PAUSED,
        THREAD_STATE_ABORTED,
    };

protected:
    void SetAborted();

    char pad000[0x148];
    THREAD_STATE state;  // 148
    char pad14C[0x168 - 0x14C];
    BSTSmallArray<CombatBehaviorThread*, 4> childThreads;  // 168
};

// src: PC_PDB_2019 0x1410c8190
void CombatBehaviorThread::SetAborted()
{
    state = THREAD_STATE_ABORTED;
    for (uint32_t i = 0; i < childThreads.size; ++i) {
        childThreads[i]->SetAborted();
    }
}
}   // namespace f4m_1410c8190

// @f4 0x1410c81f0
// CombatBehaviorThread::SaveGame   combatbehaviorthread.cpp:317
namespace f4m_1410c8200 {
class BGSSaveFormBuffer;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);    // slot 17

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveFormID(uint32_t formID, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


#pragma pack(push, 1)
// src: PC_PDB_2019 (BGSSaveLoadFormHeader)
struct BGSSaveLoadFormHeader
{
    uint8_t cFormID[3];         // 00
    uint32_t uiChangeFlags;     // 03
    uint8_t pad07[0x10 - 0x07];
};
#pragma pack(pop)

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    // src: reasoned name (bit of the change flags saved with the form)
    bool GetChangeFlag(uint32_t bit) const { return (Header.uiChangeFlags >> bit) & 1; }

    BGSSaveLoadFormHeader Header;   // 18
    TESForm* pForm;                 // 28
};

// src: symbol map (BSTSmallArray<T, N>); the local buffer is used while bit 31 of the capacity word is set
template <class T, uint32_t N>
class BSTSmallArray
{
public:
    T* GetData() const { return (m_capacity & 0x80000000) != 0 ? (T*)&m_local : m_heap; }
    T& operator[](uint32_t index) const { return GetData()[index]; }

    uint32_t m_capacity;        // 00
    union {
        T* m_heap;
        uint8_t m_local[N * sizeof(T)];
    };                          // 08
    uint32_t size;              // 08 + N * sizeof(T)
};

// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: symbol map (CombatFlagsT<T>)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T m_flags;
};

class CombatBehaviorThread;
class CombatBehaviorController;

// src: RTTI (CombatBehaviorTreeNode)
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    // src: reasoned name (slot 6, saves the node's state for the thread)
    virtual void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer) const;

    BSFixedString Name;         // 08
};

// the TLS slot that holds the behavior thread being saved or run (real name unknown)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t Stack[0x10];                                                        // 00
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, uint32_t>, 16> StackFrameArray; // 10
    uint32_t uiStackPosition;                                                   // 120
    uint8_t ContextPtr[0x10];                                                   // 128
    const CombatBehaviorTreeNode* pCurrentNode;                                 // 138
    const CombatBehaviorTreeNode* pPreviousNode;                                // 140
    uint32_t eStatus;                                                           // 148
    uint32_t eState;                                                            // 14c
    CombatFlagsT<int> Flags;                                                    // 150
    uint32_t uiThreadID;                                                        // 154
    CombatBehaviorController* pController;                                      // 158
    CombatBehaviorThread* pParentThread;                                        // 160
    uint8_t ChildThreadArray[0x198 - 0x168];                                    // 168
};

// src: PC_PDB_2019 0x1410c8200
void CombatBehaviorThread::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(uiThreadID);
    apSaveGameBuffer->SaveDataEndian(&eStatus, 4, 4, 0);
    apSaveGameBuffer->SaveDataEndian(&eState, 4, 4, 0);
    Flags.SaveGame(apSaveGameBuffer);
    CombatBehaviorThread* savedThread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_pCurrentThread = this;
    const uint32_t savedPosition = uiStackPosition;
    const CombatBehaviorTreeNode* savedNode = pCurrentNode;
    apSaveGameBuffer->SaveVariableSizedValue(StackFrameArray.size);
    for (uint32_t i = 0; i < StackFrameArray.size; ++i) {
        pCurrentNode = StackFrameArray[i].first;
        apSaveGameBuffer->SaveString(pCurrentNode->Name.QString(), 0);
        uiStackPosition = StackFrameArray[i].second;
        pCurrentNode->SaveGame(this, apSaveGameBuffer);
    }
    pCurrentNode = savedNode;
    uiStackPosition = savedPosition;
    CombatBehaviorController_pCurrentThread = savedThread;
    if (eState == 2)
        apSaveGameBuffer->SaveString(pCurrentNode->Name.QString(), 0);
}
}   // namespace f4m_1410c8200

// @f4 0x1410c83b0
// CombatBehaviorThread::LoadGame   combatbehaviorthread.cpp:351
namespace f4m_1410c83c0 {
// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    void BSFixedString_ctor();       // constructor (empty string)
    void BSFixedString_dtor();       // destructor
    const char* QString() const;

    const char* m_data;
};

// src: PC_PDB_2019 (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    void BGSLoadGameBuffer_LoadStringA(BSFixedString& string);     // loads a pooled string

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormData)
class BGSLoadFormData
{
public:
    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// src: symbol map (SaveGameWarning)
void SaveGameWarning(const char* format, ...);

// src: symbol map (BSTSmallArrayHeapAllocator<N>); the local buffer is used while bit 31 of the capacity word is set
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t m_capacity;        // 00
    union {
        void* m_heap;
        uint8_t m_local[N];
    };                          // 08
};

// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class A, class B>
    uint32_t Add(A a, B b);
};

// src: symbol map (BSTSmallArray<T, N>)
template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: symbol map (CombatFlagsT<T>)
template <class T>
class CombatFlagsT
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (bit index test)
    bool IsFlagSet(uint32_t bit) const { return (m_flags & (1 << bit)) != 0; }
    // src: reasoned name
    void ClearFlag(uint32_t bit) { m_flags &= ~(1 << bit); }

    T m_flags;
};

class CombatBehaviorThread;

// src: RTTI (CombatBehaviorTreeNode)
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    // src: reasoned name (slot 7, loads the node's state for the thread)
    virtual void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer) const;

    CombatBehaviorTreeNode* FindChild(const BSFixedString& name) const;

    BSFixedString Name;                 // 08
    CombatBehaviorTreeNode* pParent;    // 10
};

// src: symbol map (CombatBehaviorTreeManager)
class CombatBehaviorTreeManager
{
public:
    CombatBehaviorTreeNode* FindRootNode(const BSFixedString& name) const;
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: symbol map (CombatBehaviorController)
class CombatBehaviorController
{
public:
    void QueueThread(CombatBehaviorThread* thread);
    void RemoveThread(CombatBehaviorThread* thread);
};

// the TLS slot that holds the behavior thread being loaded or run (real name unknown)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 (CombatBehaviorStack)
class CombatBehaviorStack
{
public:
    uint8_t pad00[0x0c];
    // src: reasoned name (used size of the stack)
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    // src: symbol map (CombatBehaviorThread::Resume); inlined here as in the original
    void Resume()
    {
        if (Flags.IsFlagSet(0) || CombatBehaviorController_pCurrentThread != this) {
            Flags.ClearFlag(0);
            if (!Flags.IsFlagSet(1))
                pController->QueueThread(this);
        }
    }

    CombatBehaviorStack Stack;                                                  // 00
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, uint32_t>, 16> StackFrameArray; // 10
    uint32_t uiStackPosition;                                                   // 120
    uint8_t ContextPtr[0x10];                                                   // 128
    const CombatBehaviorTreeNode* pCurrentNode;                                 // 138
    const CombatBehaviorTreeNode* pPreviousNode;                                // 140
    uint32_t eStatus;                                                           // 148
    uint32_t eState;                                                            // 14c
    CombatFlagsT<int> Flags;                                                    // 150
    uint32_t uiThreadID;                                                        // 154
    CombatBehaviorController* pController;                                      // 158
    CombatBehaviorThread* pParentThread;                                        // 160
    uint8_t ChildThreadArray[0x198 - 0x168];                                    // 168
};

// src: PC_PDB_2019 0x1410c83c0
void CombatBehaviorThread::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    apLoadGameBuffer->LoadDataEndian(&uiThreadID, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&eStatus, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&eState, 4, 4);
    Flags.LoadGame(apLoadGameBuffer);
    const uint32_t state = eState;
    const uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    CombatBehaviorThread* savedThread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_pCurrentThread = this;
    for (uint32_t i = 0; i < count; ++i) {
        pPreviousNode = pCurrentNode;
        BSFixedString nodeID;
        nodeID.BSFixedString_ctor();
        apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(nodeID);
        const CombatBehaviorTreeNode* node = 0;
        if (pPreviousNode)
            node = pPreviousNode->FindChild(nodeID);
        if (!node)
            node = BSTSingletonImplicit<CombatBehaviorTreeManager>::QInstance().FindRootNode(nodeID);
        if (!node) {
            pCurrentNode = i ? pPreviousNode : 0;
            SaveGameWarning("Could not find child node '%s' of node '%s'", nodeID.QString(),
                            pPreviousNode ? pPreviousNode->Name.QString() : "Unknown");
            nodeID.BSFixedString_dtor();
            break;
        }
        uiStackPosition = Stack.uiSize;
        pCurrentNode = node;
        StackFrameArray.Add(node, uiStackPosition);
        pCurrentNode->LoadGame(this, apLoadGameBuffer);
        nodeID.BSFixedString_dtor();
    }
    pPreviousNode = pCurrentNode;
    CombatBehaviorController_pCurrentThread = savedThread;
    if (state == 2) {
        BSFixedString nodeID;
        nodeID.BSFixedString_ctor();
        apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(nodeID);
        if (StackFrameArray.size == count) {
            pPreviousNode = pCurrentNode;
            const CombatBehaviorTreeNode* node = 0;
            if (pPreviousNode)
                node = pPreviousNode->FindChild(nodeID);
            pCurrentNode = node;
            if (!node)
                pCurrentNode = BSTSingletonImplicit<CombatBehaviorTreeManager>::QInstance().FindRootNode(nodeID);
        }
        nodeID.BSFixedString_dtor();
    } else if (eState == 0 || eState == 3) {
        pCurrentNode = pCurrentNode->pParent;
    }
    if (StackFrameArray.size != count) {
        if (eStatus <= 1)
            eStatus = 1;
        if (Flags.IsFlagSet(0)) {
            Flags.ClearFlag(0);
            if (!Flags.IsFlagSet(1))
                pController->QueueThread(this);
        }
        if (StackFrameArray.size == 0) {
            pController->RemoveThread(this);
            if (pParentThread)
                pParentThread->Resume();
        }
    }
}
}   // namespace f4m_1410c83c0

// @f4 0x1410c86e0
// Indent   combatbehaviorthread.cpp:49
namespace f4m_1410c86f0 {
extern "C" void* memset(void* dest, int value, size_t count);
extern "C" uint8_t pstring[];

extern "C" uint8_t* Indent_f(uint32_t index)
{
    uint8_t* base = pstring;
    memset(base, 0x20, index);
    base[index] = 0;
    return base;
}
}   // namespace f4m_1410c86f0

// @f4 0x1410c8730
// <lambda_4e9883181204d4532d102cac82a64368>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410c8740 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_4e988318_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410c8740

// @f4 0x1410c87b0
// <lambda_7709865194990209fa32747f4208ac27>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410c87c0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_77098651_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410c87c0

// @f4 0x1410c8840
// <lambda_647756bce24bd2334ac7ac8d926e8906>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410c8850 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_647756bc_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410c8850

// @f4 0x1410c8860
// <lambda_647756bce24bd2334ac7ac8d926e8906>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410c8870 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_647756bc(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410c8870

// @f4 0x1410c88b0
// <lambda_024da037868303790732873e9568b927>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410c88c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_024da037_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410c88c0

// @f4 0x1410c8900
// <lambda_024da037868303790732873e9568b927>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410c8910 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_024da037(ManagedObject* const& object)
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
}   // namespace f4m_1410c8910

// @f4 0x1410c8960
// BSTArray<BSTTuple<CombatBehaviorTreeNode const *,unsigned int>,BSTSmallArrayHeapAllocator<256> >::Add<CombatBehaviorTreeNode const *,unsigned int>   bstarray.inl:641
namespace f4m_1410c8970 {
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

struct Entry_1410c8970
{
    Entry_1410c8970(void* object, uint32_t value) throw() : object(object), value(value) {}

    void* object;
    uint32_t value;
};

struct EntryArray_1410c8970 : public BSTSmallArrayHeapAllocator<0x100>
{
    BSTArrayBase base;          // 0x108
};

// Appends an entry; returns its index, or -1 if the array could not grow.
uint32_t BSTArray_Add(EntryArray_1410c8970* array, void* object, uint32_t value)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x100> > functor(array);
    uint32_t index = array->base.AddUninitialized(functor, array->GetCapacity(), sizeof(Entry_1410c8970));
    if (index != 0xFFFFFFFF)
    {
        Entry_1410c8970* entry = &((Entry_1410c8970*)array->GetData())[index];
        if (entry)
        {
            entry->object = object;
            entry->value = value;
        }
    }
    return index;
}
}   // namespace f4m_1410c8970

// @f4 0x1410c8a70
// Find<CombatBehaviorThread *,ArrayEqualFunctor<CombatBehaviorThread *,CombatBehaviorThread const *>,BSTSmallArrayHeapAllocator<32>,CombatBehaviorThread const *>   bstarrayalg.h:197
namespace f4m_1410c8a80 {
uint32_t Find_f(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 40);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_1410c8a80

// @f4 0x1410c8ad0
// Find<CombatBehaviorThread *,BSTSmallArrayHeapAllocator<32>,CombatBehaviorThread const *>   bstarrayalg.h:220
namespace f4m_1410c8ae0 {
struct SmallArray {
    unsigned int flags; char pad[4]; union { void** heap; void* local[4]; }; unsigned int size;
    void** Data() { return (flags & 0x80000000) ? local : heap; }
    int Find_2(void* const& item);
};
int SmallArray::Find_2(void* const& item) {
    int found = -1;
    for (unsigned int i = 0; i < size && found == -1; ++i) {
        void** d = (flags & 0x80000000) ? local : heap;
        if (d[i] == item) found = i;
    }
    return found;
}
}   // namespace f4m_1410c8ae0

// @f4 0x1410c8bc0
// IsInArray<BSTTuple<CombatBehaviorTreeNode const *,unsigned int>,TupleUtils::FirstObjectComparisonFunctor<CombatBehaviorTreeNode const *,unsigned int>,BSTSmallArrayHeapAllocator<256>,CombatBehaviorTree   bstarrayalg.h:305
namespace f4m_1410c8bd0 {
struct KeyEntry {
    void* key;
    uint64_t value;
};

struct KeySmallArray {
    __forceinline KeyEntry* GetData() { return (flags & 0x80000000) ? reinterpret_cast<KeyEntry*>(&heapData) : heapData; }

    bool IsInArray_f(void* const* key);

    uint32_t flags;
    uint32_t unk04;
    KeyEntry* heapData;
    uint8_t unk10[0xf8];
    uint32_t count;
};

// True when key is in the array.
bool KeySmallArray::IsInArray_f(void* const* key) {
    int32_t found = -1;
    for (uint32_t i = 0; i < count; ++i) {
        if (found != -1) {
            break;
        }
        if (*key == GetData()[i].key) {
            found = i;
        }
    }
    return found != -1;
}
}   // namespace f4m_1410c8bd0

// @f4 0x1410c8c20
// BSTArray<CombatBehaviorThread *,BSTSmallArrayHeapAllocator<32> >::BSTArray<CombatBehaviorThread *,BSTSmallArrayHeapAllocator<32> >   bstarray.inl:43
namespace f4m_1410c8c30 {
// BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::BSTArray  // src: PDB 1.10.155
// Initializes the small-array allocator base and the array-state base.
void BSTArrayBase_ctor(BSTArrayBase* arrayBase);

struct CombatThreadArray {
    uint32_t capacityAndFlags;
    unsigned char reserved[0x24];
    BSTArrayBase base;
};

CombatThreadArray* BSTArray_ctor(CombatThreadArray* self)
{
    self->capacityAndFlags = 0x80000000;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1410c8c30

// @f4 0x1410c8c50
// BSTArray<BSTTuple<CombatBehaviorTreeNode const *,unsigned int>,BSTSmallArrayHeapAllocator<256> >::BSTArray<BSTTuple<CombatBehaviorTreeNode const *,unsigned int>,BSTSmallArrayHeapAllocator<256> >   bstarray.inl:43
namespace f4m_1410c8c60 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_2(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace f4m_1410c8c60

// @f4 0x1410c8c80
// BSTSmallArray<CombatBehaviorThread *,4>::BSTSmallArray<CombatBehaviorThread *,4>   bstsmallarray.inl:129
namespace f4m_1410c8c90 {
struct LockedMember
{
    uint8_t data[0x8];
};

void BSTArrayBase_ctor(LockedMember* member);

// Object whose first field starts at the sign-bit sentinel; the member at 0x28 is set up separately.
struct SentinelObject
{
    uint32_t value;
    uint8_t pad04[0x24];
    LockedMember member;  // 0x28

    SentinelObject* BSTSmallArray_ctor();
};

// Initialises the value to 0x80000000 and constructs the member at 0x28.
SentinelObject* SentinelObject::BSTSmallArray_ctor()
{
    value = 0x80000000;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace f4m_1410c8c90

// @f4 0x1410c8cb0
// BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *,unsigned int>,16>::BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *,unsigned int>,16>   bstsmallarray.inl:129
namespace f4m_1410c8cc0 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor_2(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace f4m_1410c8cc0

// @f4 0x1410c8d00
// BSTArray<CombatBehaviorThread *,BSTSmallArrayHeapAllocator<32> >::~BSTArray<CombatBehaviorThread *,BSTSmallArrayHeapAllocator<32> >   bstarray.inl:155
namespace f4m_1410c8d10 {
// BSTArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1410c8d10 {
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
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1410c8d10 {
    void BSTArray_dtor();

    SmallArrayAllocator_1410c8d10 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_1410c8d10::BSTArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1410c8d10

// @f4 0x1410c8d40
// BSTArray<BSTTuple<CombatBehaviorTreeNode const *,unsigned int>,BSTSmallArrayHeapAllocator<256> >::~BSTArray<BSTTuple<CombatBehaviorTreeNode const *,unsigned int>,BSTSmallArrayHeapAllocator<256> >   bstarray.inl:155
namespace f4m_1410c8d50 {
// BSTArray_dtor_2: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1410c8d50 {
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
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1410c8d50 {
    void BSTArray_dtor_2();

    SmallArrayAllocator_1410c8d50 allocator;  // 00
    BSTArrayBase              base;       // 108
};

void SmallArray_1410c8d50::BSTArray_dtor_2()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1410c8d50

// @f4 0x1410c8d80
// BSTSmallArray<CombatBehaviorThread *,4>::~BSTSmallArray<CombatBehaviorThread *,4>
namespace f4m_1410c8d90 {
struct Member_FUN_141b10fc0
{
    uint32_t count;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self) throw();
void BSTArrayBase_dtor(Member_FUN_141b10fc0* self) throw();

struct Obj_1410c8d90
{
    uint32_t flags;
    uint32_t pad;
    void* data;                 // 0x8
    char pad10[0x18];
    Member_FUN_141b10fc0 member;    // 0x28

    void BSTSmallArray_dtor();
};

void Obj_1410c8d90::BSTSmallArray_dtor()
{
    void* p = (flags & 0x80000000) ? &data : data;
    if (p)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        member.count = 0;
    }
    BSTArrayBase_dtor(&member);
}
}   // namespace f4m_1410c8d90

// @f4 0x1410c8dc0
// BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *,unsigned int>,16>::~BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *,unsigned int>,16>
namespace f4m_1410c8dd0 {
// BSTSmallArray_dtor_2: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1410c8dd0 {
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
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1410c8dd0 {
    void BSTSmallArray_dtor_2();

    SmallArrayAllocator_1410c8dd0 allocator;  // 00
    BSTArrayBase              base;       // 108
};

void SmallArray_1410c8dd0::BSTSmallArray_dtor_2()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1410c8dd0

// @f4 0x1410c8e90
// BSTArray<CombatBehaviorThread *,BSTSmallArrayHeapAllocator<32> >::Add   bstarray.inl:584
namespace f4m_1410c8ea0 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage_1410c8ea0;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_1410c8ea0> SmallPointerAllocator_1410c8ea0;

// An array of up to 4 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_1410c8ea0 : public SmallPointerStorage_1410c8ea0
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_2(SmallPointerArray_1410c8ea0* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_1410c8ea0 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_1410c8ea0

// @f4 0x1410c8f10
// CombatBehaviorThread::AddChildThread   combatbehaviorthread.h:100
namespace f4m_1410c8f20 {
extern void* DAT_142c62ea8;

struct Functor_1410c8f20 {
    void* m_o00;
    void* m_o08;
};

struct SmallArray_1410c8f20 {
    uint32_t m_o00;
    uint32_t m_o04;
    union {
        void** m_o08_ptr;
        void* m_o08_buf[4];
    };
    uint32_t m_o28;
};

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, Functor_1410c8f20* a2, uint32_t a3, uint32_t a4);

void CombatBehaviorThread_AddChildThread(char* a1, void* a2) {
    SmallArray_1410c8f20* arr = reinterpret_cast<SmallArray_1410c8f20*>(a1 + 0x168);
    Functor_1410c8f20 functor;
    functor.m_o00 = &DAT_142c62ea8;
    functor.m_o08 = arr;
    uint32_t idx = BSTArrayBase_AddUninitialized(&arr->m_o28, &functor, arr->m_o00 & 0x7FFFFFFF, 8);
    if (idx != 0xFFFFFFFF) {
        void** data = (arr->m_o00 & 0x80000000) ? arr->m_o08_buf : arr->m_o08_ptr;
        void** elem = &data[idx];
        if (elem) {
            *elem = a2;
        }
    }
}
}   // namespace f4m_1410c8f20

// @f4 0x1410c8f90
// BSTArray<CombatBehaviorThread *,BSTSmallArrayHeapAllocator<32> >::AddUninitialized   bstarray.inl:731
namespace f4m_1410c8fa0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x20>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_1410c8fa0

// @f4 0x1410c8fd0
// BSTArray<BSTTuple<CombatBehaviorTreeNode const *,unsigned int>,BSTSmallArrayHeapAllocator<256> >::AddUninitialized   bstarray.inl:731
namespace f4m_1410c8fe0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x100>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_2();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_2()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x100> > functor(this);
    return AddUninitialized(functor, oldCapacity, 16);
}
}   // namespace f4m_1410c8fe0

// @f4 0x1410c9010
// BSTArray<CombatBehaviorThread *,BSTSmallArrayHeapAllocator<32> >::Clear   bstarray.inl:1188
namespace f4m_1410c9020 {
// BSTArray_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1410c9020 {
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
};

struct SmallArray_1410c9020 {
    void BSTArray_Clear(bool a_freeMemory);

    SmallArrayAllocator_1410c9020 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_1410c9020::BSTArray_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1410c9020

// @f4 0x1410c9050
// BSTArray<BSTTuple<CombatBehaviorTreeNode const *,unsigned int>,BSTSmallArrayHeapAllocator<256> >::Clear   bstarray.inl:1188
namespace f4m_1410c9060 {
// BSTArray_Clear_2: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1410c9060 {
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
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
};

struct SmallArray_1410c9060 {
    void BSTArray_Clear_2(bool a_freeMemory);

    SmallArrayAllocator_1410c9060 allocator;  // 00
    BSTArrayBase              base;       // 108
};

void SmallArray_1410c9060::BSTArray_Clear_2(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1410c9060

// @f4 0x1410c9150
// BSTArray<CombatBehaviorThread *,BSTSmallArrayHeapAllocator<32> >::MoveItems   bstarray.inl:1478
namespace f4m_1410c9160 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8_1410c9160(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x28)->MoveItems(items, dest, source, count, 0x8);
}
}   // namespace f4m_1410c9160

// @f4 0x1410c9220
// BSTArray<CombatBehaviorThread *,BSTSmallArrayHeapAllocator<32> >::Remove   bstarray.inl:1040
namespace f4m_1410c9230 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSize8_1410c9230(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x28);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0x8);
    entries->size -= count;
}
}   // namespace f4m_1410c9230

// @f4 0x142abbe80
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abbe90 {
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
}   // namespace f4m_142abbe90

// @f4 0x142abbeb0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abbec0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abbec0

// @f4 0x142abbec0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abbed0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abbed0

// @f4 0x142abbed0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abbee0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142abbee0

// @f4 0x142abbee0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abbef0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abbef0

// @f4 0x142abbef0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abbf00 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abbf00

// @f4 0x142abbf10
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abbf20 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abbf20

// @f4 0x142abbf30
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142abbf40 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142abbf40

// @f4 0x142abbf40
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abbf50 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abbf50

// @f4 0x142abbf60
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142abbf70 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142abbf70

// @f4 0x142abbf80
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142abbf90 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142abbf90

// @f4 0x142abbfa0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142abbfb0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142abbfb0

// @f4 0x142abbfc0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abbfd0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad8954;
extern float DAT_145ad8958;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad8954 = fBS2HkScaleSC_f;
	DAT_145ad8958 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abbfd0

// @f4 0x142abbff0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abc000 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad8944;
extern float DAT_145ad8948;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad8944 = fHk2BSScaleSC;
	DAT_145ad8948 = fHk2BSScaleSC;
}
}   // namespace f4m_142abc000

// @f4 0x142beb500
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142beb510 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142beb510

// @f4 0x142beb560
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142beb570 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142beb570

// @f4 0x142beb570
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142beb580 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142beb580

// @f4 0x142beb580
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142beb590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142beb590
