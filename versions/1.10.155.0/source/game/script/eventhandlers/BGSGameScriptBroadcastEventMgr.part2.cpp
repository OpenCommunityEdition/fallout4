#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1412e8970
// GameScript::Internal::BroadcastEventManager::DropAllRunningData   bgsgamescriptbroadcasteventmgr.cpp:34
namespace f4m_1412e8980 {
class BSTArrayHeapAllocator;
namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* ptr;
};

template <class T, class Allocator>
class BSTArray {
public:
    void Clear(bool a_freeMemory);

    void* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

namespace GameScript { namespace Internal {
class BroadcastEventManager {
public:
    void DropAllRunningData();

    BSSpinLock lock;
    BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> objects;   // +0x08
};
} }

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope_1412e8980 {
    explicit MemoryContextScope_1412e8980(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope_1412e8980() { etMemContextS = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 0x1412e8980
// Clears the running-data list under its lock, with the thread's memory context set to 0x12 meanwhile.
void GameScript::Internal::BroadcastEventManager::DropAllRunningData()
{
    MemoryContextScope_1412e8980 context(0x12);
    BSAutoLock<BSSpinLock> guard(lock);
    objects.Clear(true);
}
}   // namespace f4m_1412e8980

// @f4 0x1412e8d70
// GameScript::Internal::BroadcastEventManager::Register   bgsgamescriptbroadcasteventmgr.cpp:111
namespace f4m_1412e8d80 {
// src: PC_PDB_2019 0x1412e8d80
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
    uint32_t previous;
};

namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    bool operator==(const BSTSmartPointer& rhs) const { return pPtr == rhs.pPtr; }
    T* pPtr;
};

template <class T> class ObjectArray_1412e8d80
{
public:
    unsigned int Find(const T& arItem) const
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (pData[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
    unsigned int BSTArray_Add(const T& arItem); // Add, BSTArray<BSTSmartPointer<BSScript::Object>,BSTArrayHeapAllocator>::Add
    T* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
};

namespace GameScript { namespace Internal {

class BroadcastEventManager
{
public:
    void Register(const BSTSmartPointer<BSScript::Object>& apObject);
    BSSpinLock kLock;                                              // +0x00
    ObjectArray_1412e8d80<BSTSmartPointer<BSScript::Object> > kObjects; // +0x08
};

void BroadcastEventManager::Register(const BSTSmartPointer<BSScript::Object>& apObject)
{
    MemoryContextScope kContext(0x12);
    BSAutoLock<BSSpinLock> kLocker(kLock);
    if (kObjects.Find(apObject) == 0xFFFFFFFF)
        kObjects.BSTArray_Add(apObject);
}

} }
}   // namespace f4m_1412e8d80

// @f4 0x1412e8e50
// GameScript::Internal::BroadcastEventManager::Unregister   bgsgamescriptbroadcasteventmgr.cpp:120
namespace f4m_1412e8e60 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Saves the thread's memory context for the scope.
struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() throw() { etMemContextS = saved; }

    uint32_t saved;
};

namespace BSScript { class Object; }

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
};

void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);

namespace GameScript {
namespace Internal {

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

class BroadcastEventManager
{
public:
    void Unregister(const ObjectPtr& apObject);

    BSSpinLock EventLock;                                   // 0x00
    BSTArray<ObjectPtr, BSTArrayHeapAllocator> WantsEvents; // 0x08
};

// src: PC_PDB_2019 0x1412e8e60
void BroadcastEventManager::Unregister(const ObjectPtr& apObject)
{
    MemoryContextScope context(0x12);
    BSAutoLock<BSSpinLock> guard(EventLock);

    uint32_t i = 0;
    BSTArray<ObjectPtr, BSTArrayHeapAllocator>* pWantsEvents = &WantsEvents;
    uint32_t index = (uint32_t)-1;
    unsigned __int64 byteOffset;
    const uint32_t count = pWantsEvents->GetSize();
    if (count != 0)
    {
        byteOffset = 0;
        for (; i < count && index == (uint32_t)-1; ++i)
        {
            BSScript::Object* candidate = *(BSScript::Object**)((char*)pWantsEvents->data + byteOffset);
            if (candidate == apObject.pPtr)
                index = i;
            byteOffset += sizeof(ObjectPtr);
        }
        if (index != (uint32_t)-1)
            BSTArray_RemoveFast(pWantsEvents, index, 1);
    }
    (void)guard;
}

} // namespace Internal
} // namespace GameScript
}   // namespace f4m_1412e8e60

// @f4 0x1412e8f30
// GameScript::Internal::BroadcastEventManager::Broadcast   bgsgamescriptbroadcasteventmgr.cpp:133
namespace f4m_1412e8f40 {
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T** appPtr) { _InterlockedIncrement(&(*appPtr)->uiRefCount); }
    template <class T>
    static void Release(T** appPtr)
    {
        if (_InterlockedDecrement(&(*appPtr)->uiRefCount) == 0)
            delete *appPtr;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager::Acquire(&pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(&pPtr);
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

template <class T>
class BSScrapArray;

template <class F>
class BSTThreadScrapFunction;

namespace BSScript {
class Variable;
class IVirtualMachine;

class IStackCallbackFunctor {
public:
    virtual ~IStackCallbackFunctor();
    virtual void CallQueued();
    virtual void CallCanceled();
    virtual void StartMultiDispatch();  // +0x18
    virtual void EndMultiDispatch();    // +0x20

    volatile long uiRefCount;  // +0x08
};
}

namespace GameScript {
namespace Internal {
class BroadcastEventManager {
public:
    struct BroadcastFunctor {
        BSScript::IVirtualMachine* pVM;
        const BSFixedString* pEventName;
        const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>* pArgs;
        const BSTSmartPointer<BSScript::IStackCallbackFunctor>* pCallback;
    };

    void Broadcast(BSScript::IVirtualMachine& arVM, const BSFixedString& aEventName,
                   const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArguments,
                   const BSTSmartPointer<BSScript::IStackCallbackFunctor>& aspCallback) const;

    mutable BSSpinLock EventLock;  // +0x00
    uint64_t WantsEvents;
};
}
}

void BSTArray_ForEach(const uint64_t* apMap, GameScript::Internal::BroadcastEventManager::BroadcastFunctor& arFunctor);

// src: PC_PDB_2019 0x1412e8f40
void GameScript::Internal::BroadcastEventManager::Broadcast(BSScript::IVirtualMachine& arVM, const BSFixedString& aEventName,
                                                            const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArguments,
                                                            const BSTSmartPointer<BSScript::IStackCallbackFunctor>& aspCallback) const
{
    BSTSmartPointer<BSScript::IStackCallbackFunctor> autoCallback(aspCallback);
    if (autoCallback)
        autoCallback->StartMultiDispatch();
    {
        BSAutoLock<BSSpinLock> kAutoLock(EventLock);
        BroadcastFunctor kFunctor = { &arVM, &aEventName, &aArguments, &aspCallback };
        BSTArray_ForEach(&WantsEvents, kFunctor);
    }
    if (autoCallback)
        autoCallback->EndMultiDispatch();
}
}   // namespace f4m_1412e8f40

// @f4 0x1412e9700
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_0f4e478a348f945e1a786b15920c7811> >   bstarray.h:712
namespace f4m_1412e9710 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_1412e9710
{
    explicit ScopedMemoryContext_1412e9710(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1412e9710() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Element_1412e9710
{
    void* value;
};

class Handler_1412e9710
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Process(Element_1412e9710* element, void* a, void* b, void* c);   // 0x168
};

struct Context_1412e9710
{
    Handler_1412e9710* handler;     // 0x00
    void* a;                        // 0x08
    void* b;                        // 0x10
    void* c;                        // 0x18
};

struct List_1412e9710
{
    Element_1412e9710* data;        // 0x00
    char pad08[8];
    uint32_t size;                  // 0x10

    Element_1412e9710* begin() { return size == 0 ? 0 : data; }
    Element_1412e9710* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach(Context_1412e9710* ctx);
};

int List_1412e9710::BSTArray_ForEach(Context_1412e9710* ctx)
{
    for (Element_1412e9710* it = begin(), *last = end(); it != last; ++it)
    {
        ScopedMemoryContext_1412e9710 scope(0x12);
        ctx->handler->Process(it, ctx->a, ctx->b, ctx->c);
    }
    return 1;
}
}   // namespace f4m_1412e9710
