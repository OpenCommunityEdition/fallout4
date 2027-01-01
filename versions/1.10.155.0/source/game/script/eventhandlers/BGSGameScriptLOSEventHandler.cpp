#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <functional>
#include <new>
#include "MemoryManager.h"

// @f4 0x14132fcf0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14132fd00 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14132fd00

// @f4 0x14132fd40
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14132fd50 {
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
}   // namespace f4m_14132fd50

// @f4 0x14132fd90
// GameScript::LOSEventHandler::LOSEventHandler   bgsgamescriptloseventhandler.cpp:605
namespace f4m_14132fda0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator {
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase {
    BSTArrayBase_FUN_141b10d00() throw();
};

// The handler's lock, created unlocked.
struct HandlerLock_14132fda0 : BSSpinLock {
    HandlerLock_14132fda0() throw() { owningThread = 0; lockCount = 0; }
};

struct EventArray : BSTArrayHeapAllocator_FUN_141b10fd0, BSTArrayBase_FUN_141b10d00 {};

class RefObject {
public:
    virtual ~RefObject() throw();
    long references;
};

struct EventSource {
    char prefix[0xb0];
    RefObject* object;
};
extern EventSource* DAT_1458d3308;

// Intrusive smart pointer to a RefObject.
struct RefObjectPtr_14132fda0 {
    RefObjectPtr_14132fda0() throw() : object(0) {}

    RefObjectPtr_14132fda0& operator=(RefObject* other)
    {
        RefObject* previous = object;
        if (other != previous) {
            if (other)
                _InterlockedIncrement(&other->references);
            object = other;
            if (previous && _InterlockedDecrement(&previous->references) == 0)
                delete previous;
        }
        return *this;
    }

    RefObject* object;
};

namespace GameScript {

class LOSEventHandler; // src: RTTI

class __declspec(novtable) EventSink {
public:
    virtual ~EventSink() throw();
};

template<class T>
struct SingletonRegistration {
    SingletonRegistration(T*& target) throw() { target = static_cast<T*>(this); }
    char unused;
};

extern LOSEventHandler* DAT_1459da228;

class LOSEventHandler : public EventSink, public SingletonRegistration<LOSEventHandler> {
public:
    LOSEventHandler() throw();
    virtual ~LOSEventHandler() throw();

private:
    RefObjectPtr_14132fda0 source;
    HandlerLock_14132fda0 lock;
    EventArray events;
};

LOSEventHandler::LOSEventHandler() throw()
    : SingletonRegistration<LOSEventHandler>(DAT_1459da228)
{
    source = DAT_1458d3308->object;
}

}
}   // namespace f4m_14132fda0

// @f4 0x14132fe40
// GameScript::LOSEventHandler::~LOSEventHandler   bgsgamescriptloseventhandler.cpp:611
namespace f4m_14132fe50 {
void BSTArray_dtor(char*);
extern char DAT_142d90448[];
extern char* DAT_1459da228;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_LOSEventHandler_dtor(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x20) - 0x20)) = DAT_142d90448;
    BSTArray_dtor((arg0 + 0x20));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value2 != 0) {
        long value3 = _InterlockedDecrement(reinterpret_cast<long*>((value2 + 0x8)));
        if (value3 == 0) {
            char* value4 = *reinterpret_cast<char**>(value2);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value2))[0](value2, 1);
        }
    }
    DAT_1459da228 = 0;
}
}   // namespace f4m_14132fe50

// @f4 0x141330800
// GameScript::LOSEventHandler::RegisterForDirectGainLOSEvent   bgsgamescriptloseventhandler.cpp:778
namespace f4m_141330810 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_141330810
{
    explicit ScopedMemoryContext_141330810(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141330810() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_141330810
{
    explicit BSAutoLock_141330810(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_141330810() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Owner_141330810
{
    void GameScript_LOSEventHandler_RegisterForDirectGainLOSEvent(void* a, void* b, void* c, void* d, void* e);
    void GameScript_LOSEventHandler_RegisterForDirectLOSEventsImpl(void* a, void* b, void* c, void* d, void* e, bool flag) throw();

    char pad00[0x18];
    BSSpinLock lock;            // 0x18
};

void Owner_141330810::GameScript_LOSEventHandler_RegisterForDirectGainLOSEvent(void* a, void* b, void* c, void* d, void* e)
{
    ScopedMemoryContext_141330810 memoryContext(0x12);
    BSAutoLock_141330810 guard(&lock);
    GameScript_LOSEventHandler_RegisterForDirectLOSEventsImpl(a, b, c, d, e, false);
}
}   // namespace f4m_141330810

// @f4 0x1413309c0
// GameScript::LOSEventHandler::UnregisterForLOSEvents   bgsgamescriptloseventhandler.cpp:802
namespace f4m_1413309d0 {
extern __declspec(thread) uint32_t etMemContextS;
void BSSpinLock_Lock(BSSpinLock* lock, const char* owner);

struct Entry;

struct EntryVisitor
{
    Entry* const& entry;
    void*& first;
    void*& second;
};

struct EntryArray
{
    Entry** data;      // 00
    uint32_t capacity;  // 08
    uint32_t pad0C;     // 0C
    uint32_t size;      // 10

    void BSTArray_ConditionalRemove(const EntryVisitor& visitor, bool arg2);
};

struct SavedContext
{
    uint32_t value;
};

struct SpinLockScope
{
    BSSpinLock* lock;
};

struct EntryOwner
{
    uint8_t unk00[0x18];
    BSSpinLock lock;     // 18
    EntryArray entries;  // 20

    void GameScript_LOSEventHandler_UnregisterForLOSEvents(Entry* const& entry, void* first, void* second);
};

// Visits the entry list under the owner's spin lock with the memory context set to 0x12.
void EntryOwner::GameScript_LOSEventHandler_UnregisterForLOSEvents(Entry* const& entry, void* first, void* second)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x12;
    SpinLockScope scope = { &lock };
    BSSpinLock_Lock(scope.lock, 0);
    EntryVisitor visitor = { entry, first, second };
    entries.BSTArray_ConditionalRemove(visitor, true);
    if (scope.lock)
    {
        scope.lock->Unlock();
    }
    etMemContextS = saved.value;
}
}   // namespace f4m_1413309d0

// @f4 0x1413311c0
// GameScript::LOSEventHandler::RegisterForDirectLOSEventsImpl   bgsgamescriptloseventhandler.cpp:949
namespace f4m_1413311d0 {
namespace BSScript {
struct Object;
}

namespace GameScript {

// BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>.  // src: PDB 1.10.155
struct ObjectSmartPointer {
    BSScript::Object* pPtr;
};

// GameScript::Internal::LOSEventData: the intrusive count follows the vftable.  // src: PDB 1.10.155
struct LOSEventData {
    void** __vftable;  // 0x00
    long uiRefCount;   // 0x08
};

// GameScript::Internal::LOSDirectEventData  // src: PDB 1.10.155
struct LOSDirectEventData : LOSEventData {
};

// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>
// src: PDB 1.10.155
struct LOSEventArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// The match arguments of the conditional remove.  // src: PDB 1.10.155
struct LOSEventMatch {
    const ObjectSmartPointer* apObject;     // 0x00
    const unsigned __int64* aViewer;        // 0x08
    const unsigned __int64* aTarget;        // 0x10
    unsigned __int8* aeType;                // 0x18
    const BSFixedString* asSourceNode;      // 0x20
    const BSFixedString* asTargetNode;      // 0x28
    bool* bfound;                           // 0x30
};

// BSTArray<...>::ConditionalRemove<...>  // src: PDB 1.10.155
extern "C" void BSTArray_ConditionalRemove_2(LOSEventArray* array, const LOSEventMatch* predicate, bool bRemoveAll);
// GameScript::Internal::LOSDirectEventData::LOSDirectEventData  // src: PDB 1.10.155
extern "C" LOSDirectEventData* Internal_LOSDirectEventData_ctor(void* memory, const ObjectSmartPointer* apObject,
                                              unsigned __int64 aViewer, unsigned __int64 aTarget, int eType,
                                              const BSFixedString* asSourceNode, const BSFixedString* asTargetNode);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern "C" void* MemoryManager_Allocate(void* buffer, unsigned int size, unsigned int align, bool zeroed);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned int* fence);
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142c4a948[];
// MemoryManager singleton buffer and init fence  // src: PDB 1.10.155
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

// GameScript::LOSEventHandler  // src: PDB 1.10.155
struct LOSEventHandler {
    void** __vftable;         // 0x00
    char pad_08[0x08];        // 0x08 (singleton base)
    void* pVM;                // 0x10
    BSSpinLock LOSLock;       // 0x18
    LOSEventArray LOSEventA;  // 0x20

    void RegisterForDirectLOSEventsImpl(const ObjectSmartPointer* apObject, unsigned __int64 aViewer,
                                        const BSFixedString* asSourceNode, unsigned __int64 aTarget,
                                        const BSFixedString* asTargetNode, unsigned __int8 aeType);
};

void LOSEventHandler::RegisterForDirectLOSEventsImpl(const ObjectSmartPointer* apObject, unsigned __int64 aViewer,
                                                     const BSFixedString* asSourceNode, unsigned __int64 aTarget,
                                                     const BSFixedString* asTargetNode, unsigned __int8 aeType)
{
    if (aeType < 2u) {
        LOSEventArray* pArray = &LOSEventA;
        bool bfound = false;
        LOSEventMatch predicate;
        predicate.apObject = apObject;
        predicate.aViewer = &aViewer;
        predicate.aTarget = &aTarget;
        predicate.aeType = &aeType;
        predicate.asSourceNode = asSourceNode;
        predicate.asTargetNode = asTargetNode;
        predicate.bfound = &bfound;

        BSTArray_ConditionalRemove_2(pArray, &predicate, true);
        if (!bfound) {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

            LOSDirectEventData* pNew = (LOSDirectEventData*)MemoryManager_Allocate(DAT_1438cc980, 0x40, 0, false);
            LOSEventData* pEvent =
                pNew != nullptr
                    ? (LOSEventData*)Internal_LOSDirectEventData_ctor(pNew, apObject, aViewer, aTarget, aeType, asSourceNode, asTargetNode)
                    : nullptr;

            if (pEvent != nullptr)
                _InterlockedIncrement(&pEvent->uiRefCount);

            unsigned int capacity = pArray->allocator.capacity;
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&pArray->allocator);
            unsigned int index = pArray->base.AddUninitialized(functor, capacity, 8u);
            if (index != 0xFFFFFFFFu) {
                LOSEventData** buffer = (LOSEventData**)pArray->allocator.data;
                LOSEventData** slot = &buffer[index];
                if (slot != nullptr) {
                    *slot = pEvent;
                    if (pEvent == nullptr)
                        return;
                    _InterlockedIncrement(&pEvent->uiRefCount);
                }
            }

            if (pEvent != nullptr && _InterlockedDecrement(&pEvent->uiRefCount) == 0)
                ((void(__fastcall*)(LOSEventData*, int))pEvent->__vftable[0])(pEvent, 1);
        }
    }
}

}  // namespace GameScript
}   // namespace f4m_1413311d0

// @f4 0x141331350
// GameScript::Internal::LOSEventData::PreSave   bgsgamescriptloseventhandler.cpp:260
namespace f4m_141331360 {
// Does nothing (an empty override or callback).
void Internal_LOSEventData_PreSave()
{
}
}   // namespace f4m_141331360

// @f4 0x141331360
// GameScript::Internal::LOSEventData::Save   bgsgamescriptloseventhandler.cpp:270
namespace f4m_141331370 {
struct StorageBuf;
struct Storage;
struct SaveLoadIface;
struct HandleRW;
struct LOSEventData;

struct StorageBuf
{
    uint8_t pad0[0x10];
    unsigned char* m10;
};

struct Storage
{
    void** vtbl;
    uint8_t pad8[0x8];
    StorageBuf* m10;
    unsigned char m18;
};

struct SaveLoadIface
{
    void** vtbl;
};

struct HandleRW
{
    void** vtbl;
};

struct LOSEventData
{
    void** vtbl;
    uint8_t pad8[0x8];
    StorageBuf* pObject;
    unsigned __int64 ViewerHandle;
    unsigned __int64 TargetHandle;
    unsigned char eEventType;
};

extern "C" int BSStorage_PrepareStreamBuffer(void*, unsigned __int64);

bool Internal_LOSEventData_Save(LOSEventData* apThis, Storage* arStorage, SaveLoadIface* aSaveLoadInterface, HandleRW* aHandleReaderWriter)
{
    union
    {
        unsigned char b;
        unsigned __int64 q;
    } tmp;
    bool ok;
    tmp.b = ((unsigned char(*)(LOSEventData*))apThis->vtbl[2])(apThis);
    if (arStorage->m18 != 0 && arStorage->m10 != 0)
    {
        if (BSStorage_PrepareStreamBuffer(arStorage, 1) != 0)
        {
            goto fail;
        }
        StorageBuf* buf = arStorage->m10;
        *buf->m10 = tmp.b;
        buf->m10 = buf->m10 + 1;
    }
    else
    {
        if (((int(*)(Storage*, unsigned __int64, unsigned char*))arStorage->vtbl[5])(arStorage, 1, &tmp.b) != 0)
        {
            goto fail;
        }
    }
    tmp.q = ((unsigned __int64(*)(SaveLoadIface*, StorageBuf*))aSaveLoadInterface->vtbl[8])(aSaveLoadInterface, apThis->pObject);
    if (arStorage->m18 != 0 && arStorage->m10 != 0)
    {
        if (BSStorage_PrepareStreamBuffer(arStorage, 8) != 0)
        {
            goto fail;
        }
        StorageBuf* buf = arStorage->m10;
        *(unsigned __int64*)buf->m10 = tmp.q;
        buf->m10 = buf->m10 + 8;
    }
    else
    {
        if (((int(*)(Storage*, unsigned __int64, unsigned __int64*))arStorage->vtbl[5])(arStorage, 8, &tmp.q) != 0)
        {
            goto fail;
        }
    }
    if (((bool(*)(HandleRW*, Storage*, void*))aHandleReaderWriter->vtbl[2])(aHandleReaderWriter, arStorage, (void*)apThis->ViewerHandle) == false)
    {
        goto fail;
    }
    if (((bool(*)(HandleRW*, Storage*, void*))aHandleReaderWriter->vtbl[2])(aHandleReaderWriter, arStorage, (void*)apThis->TargetHandle) == false)
    {
        goto fail;
    }
    tmp.b = apThis->eEventType;
    if (arStorage->m18 != 0 && arStorage->m10 != 0)
    {
        if (BSStorage_PrepareStreamBuffer(arStorage, 1) != 0)
        {
            goto fail;
        }
        StorageBuf* buf = arStorage->m10;
        *buf->m10 = tmp.b;
        buf->m10 = buf->m10 + 1;
        ok = true;
    }
    else
    {
        if (((int(*)(Storage*, unsigned __int64, unsigned char*))arStorage->vtbl[5])(arStorage, 1, &tmp.b) != 0)
        {
            goto fail;
        }
        ok = true;
    }
    return ok;
fail:
    return false;
}
}   // namespace f4m_141331370

// @f4 0x141331940
// GameScript::Internal::LOSDetectionEventData::Update   bgsgamescriptloseventhandler.cpp:399
namespace f4m_141331950 {
class Actor;
class TESObjectREFR;

// Only the form type byte is needed here.
class TESForm {
public:
    uint8_t pad[0x1a];
    uint8_t formType;
};

namespace BSScript {
// src: RTTI (class); slot order from the modding community
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t type, uint64_t handle) const = 0;
    virtual bool GetHandleType(uint64_t handle, uint32_t& type) const = 0;
    virtual bool IsHandleLoaded(uint64_t handle) const = 0;
    virtual bool IsHandleObjectAvailable(uint64_t handle) const = 0;
    virtual bool ShouldAttemptToCleanHandle(uint64_t handle) const = 0;
    virtual uint64_t EmptyHandle() const = 0;
    virtual uint64_t GetHandleForObject(uint32_t type, const void* object) const = 0;
    virtual bool HasParent(uint64_t childHandle) const = 0;
    virtual uint64_t GetParentHandle(uint64_t childHandle) const = 0;
    virtual uint64_t GetHandleScriptsMovedFrom(uint64_t newHandle) const = 0;
    virtual uint64_t GetSaveLoadHandle(uint64_t handle) const = 0;
    virtual TESForm* GetObjectForHandle(uint32_t type, uint64_t handle) const = 0;
};
}

bool GameScript_DetectionLOSToTarget(Actor* viewer, TESForm* target, void* context);

namespace GameScript {
namespace Internal {

struct LOSEventKey {
    uint64_t value;
};

// src: RTTI (class name); fields from this function
class LOSDetectionEventData {
public:
    typedef std::function<void(const LOSEventKey&, bool, Actor*, TESForm*)> Callback;

    virtual ~LOSDetectionEventData();
    virtual bool Process(void* context, BSScript::IObjectHandlePolicy* policy, const Callback& callback);

    uint64_t unk08;
    LOSEventKey key;
    uint64_t viewerHandle;
    uint64_t targetHandle;
    uint32_t losType;
};

// src: reasoned name (resolves the viewer actor and target, tests line of sight, fires the callback when the
// result is the one this registration waits for: 0 = gained, 1 = lost)
bool LOSDetectionEventData::Process(void* context, BSScript::IObjectHandlePolicy* policy, const Callback& callback)
{
    TESForm* viewerForm = policy->GetObjectForHandle(0x40, viewerHandle);
    TESForm* target = policy->GetObjectForHandle(0x40, targetHandle);
    Actor* viewer = 0;
    if (viewerForm && viewerForm->formType == 0x41)
        viewer = (Actor*)viewerForm;
    bool handled = false;
    if (viewer && target) {
        bool hasLOS = GameScript_DetectionLOSToTarget(viewer, target, context);
        if ((hasLOS && losType == 0) || (!hasLOS && losType == 1)) {
            callback(key, hasLOS, viewer, target);
            handled = true;
        }
    }
    return handled;
}

}
}
}   // namespace f4m_141331950

// @f4 0x141331ba0
// GameScript::Internal::LOSDetectionEventData::DumpToLogIfMatches   bgsgamescriptloseventhandler.cpp:450
namespace f4m_141331bb0 {
// src: PC_PDB_2019 0x141331bb0
// GameScript::Internal::LOSDetectionEventData::DumpToLogIfMatches (Game/Script/EventHandlers/BGSGameScriptLOSEventHandler.cpp):
// when the event's script object has the handle (and, if given, the script type) being dumped, posts a log line.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    unsigned int QLength() const;

    const char* data;
};

extern const void* DAT_142d907a8;   // vtable of CachedErrorMessageImpl<lambda> used below

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::Object, reduced)
    class Object
    {
    public:
        unsigned __int64 GetHandle() const;
    };

    struct IObjectHandlePolicy;

    class ICachedErrorMessage;
    void BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage* apMessage) throw();   // ICachedErrorMessage::ICachedErrorMessage
    void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* apMessage) throw();   // ICachedErrorMessage::~ICachedErrorMessage

    // src: PC_PDB_2019 (BSScript::ICachedErrorMessage; its constructor and destructor are out of line)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
        ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }
    };

    namespace Internal
    {
        // src: PC_PDB_2019 (BSScript::Internal::CachedErrorMessageImpl<F> for the lambda below; its vtable is
        // DAT_142d907a8, the lambda type cannot be named)
        template <class F>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(const F& aFunctor) : vftable(&DAT_142d907a8), Functor(aFunctor) {}

            const void* vftable;        // 00
            const F& Functor;           // 08
            BSFixedString sMessage;     // 10
        };
    }

    // src: PC_PDB_2019 (BSScript::ErrorLogger, reduced)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };

        template <class F>
        void PostError(Severity aeSeverity, const F& aFunctor)
        {
            PostCachedError(Internal::CachedErrorMessageImpl<F>(aFunctor), aeSeverity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
    };
}

// BSScript::IsTypeOrParentType (src: PC_PDB_2019; the address is bound under another name)
bool BSScript_IsTypeOrParentType(const BSFixedString& aTypeName, BSScript::Object* apObject);

// src: PC_PDB_2019 (BSTSmartPointer<T>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (GameScript::Internal::LOSEventData, reduced)
        class LOSEventData
        {
        public:
            virtual ~LOSEventData();
            virtual bool Unk01();
            virtual bool Unk02();
            virtual bool Unk03();
            virtual void ConvertToLogMessage(BSFixedString& arMessage, const BSScript::IObjectHandlePolicy& aHandlePolicy) const = 0;
            virtual bool Unk05();
            virtual void DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
                const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const = 0;

            unsigned int uiRefCount;                    // 08
            BSTSmartPointer<BSScript::Object> spObject; // 10
        };

        class LOSDetectionEventData : public LOSEventData
        {
        public:
            virtual void ConvertToLogMessage(BSFixedString& arMessage, const BSScript::IObjectHandlePolicy& aHandlePolicy) const;
            virtual void DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
                const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const;
        };
    }
}

void GameScript::Internal::LOSDetectionEventData::DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject,
    const BSFixedString& aScriptName, const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const throw()
{
    const BSTSmartPointer<BSScript::Object>& rspObject = spObject;
    if (rspObject && rspObject->GetHandle() == aObject && (!aScriptName.QLength() || BSScript_IsTypeOrParentType(aScriptName, rspObject))) {
        arLogger.PostError(BSScript::ErrorLogger::kInfo, [apLinePrefix, &rspObject, &aHandlePolicy, this](BSFixedString& arMessage) {
            ConvertToLogMessage(arMessage, aHandlePolicy);
        });
    }
}
}   // namespace f4m_141331bb0

// @f4 0x141331c90
// GameScript::Internal::LOSDirectEventData::Update   bgsgamescriptloseventhandler.cpp:482
namespace f4m_141331ca0 {
class TESObjectREFR;
template<class Signature>
class BSTThreadScrapFunction : public std::function<Signature> {};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefCount>
class BSTSmartPointer { T* ptr; };

namespace BSScript {
class Object;
struct IObjectHandlePolicy {
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int, uint64_t) const = 0;
    virtual bool GetHandleType(uint64_t, unsigned int&) const = 0;
    virtual bool IsHandleLoaded(uint64_t) const = 0;
    virtual bool IsHandleObjectAvailable(uint64_t) const = 0;
    virtual bool ShouldAttemptToCleanHandle(uint64_t) const = 0;
    virtual uint64_t EmptyHandle() const = 0;
    virtual uint64_t GetHandleForObject(unsigned int, const void*) const = 0;
    virtual bool HasParent(uint64_t) const = 0;
    virtual uint64_t GetParentHandle(uint64_t) const = 0;
    virtual uint64_t GetHandleScriptsMovedFrom(uint64_t) const = 0;
    virtual uint64_t GetSaveRemappedHandle(uint64_t) const = 0;
    virtual void* GetObjectForHandle(unsigned int, uint64_t) const = 0;
};
}

namespace GameScript {
bool DirectLOSToTarget(const TESObjectREFR*, const BSFixedString&, TESObjectREFR*, const BSFixedString&, bool&);

namespace Internal {
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ScriptObjectPtr;
typedef BSTThreadScrapFunction<void(const ScriptObjectPtr&, bool, TESObjectREFR*, TESObjectREFR*)> SendLOSEvent;

class LOSEventData {
public:
    virtual ~LOSEventData();
    virtual bool Update(bool&, const BSScript::IObjectHandlePolicy&, const SendLOSEvent&) = 0;
protected:
    enum EventType { kGainLOS, kLoseLOS };
    uint32_t refCount;
    ScriptObjectPtr receiver;
    uint64_t viewerHandle;
    uint64_t targetHandle;
    EventType eventType;
};

class LOSDirectEventData : public LOSEventData {
public:
    virtual bool Update(bool&, const BSScript::IObjectHandlePolicy&, const SendLOSEvent&);
    BSFixedString sViewerNode;
    BSFixedString sTargetNode;
};

// src: PC_PDB_2019 0x141331ca0
bool LOSDirectEventData::Update(bool& arPerformedLOSCheck, const BSScript::IObjectHandlePolicy& aHandlePolicy,
                                const SendLOSEvent& aSendEventFunctor)
{
    const unsigned int referenceType = 0x40;
    TESObjectREFR* viewer = static_cast<TESObjectREFR*>(aHandlePolicy.GetObjectForHandle(referenceType, viewerHandle));
    TESObjectREFR* target = static_cast<TESObjectREFR*>(aHandlePolicy.GetObjectForHandle(referenceType, targetHandle));
    bool sent = false;
    if (viewer && target) {
        bool hasLOS = DirectLOSToTarget(viewer, sViewerNode, target, sTargetNode, arPerformedLOSCheck);
        if ((hasLOS && eventType == kGainLOS) || (!hasLOS && eventType == kLoseLOS)) {
            aSendEventFunctor(receiver, hasLOS, viewer, target);
            sent = true;
        }
    }
    return sent;
}
}
}
}   // namespace f4m_141331ca0

// @f4 0x141331d70
// GameScript::Internal::LOSDirectEventData::PreSave   bgsgamescriptloseventhandler.cpp:563
namespace f4m_141331d80 {
// The save string table.  src: PC_PDB_2019
class WritableStringTable
{
public:
    void AddToStringTable(BSFixedString const& str);
};

// The save/load interface.  src: PC_PDB_2019
class IVMSaveLoadInterface
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual WritableStringTable* V20();
};

// The LOS event data base.  src: PC_PDB_2019
class LOSEventData
{
public:
    virtual void Unknown00();
    char pad008[0x28];   // 0x08..0x2f
};

// The direct LOS event data.  src: PC_PDB_2019
class LOSDirectEventData : public LOSEventData
{
public:
    BSFixedString sViewerNode;   // 0x30
    BSFixedString sTargetNode;   // 0x38

    virtual void PreSave(IVMSaveLoadInterface& arSaveLoadInterface) const;
};

// The save string table append.  src: PC_PDB_2019
extern "C" void Internal_WritableStringTable_AddToStringTable(WritableStringTable* self, BSFixedString const& str);

// src: PC_PDB_2019 0x141331d80
void LOSDirectEventData::PreSave(IVMSaveLoadInterface& arSaveLoadInterface) const
{
    Internal_WritableStringTable_AddToStringTable(arSaveLoadInterface.V20(), sViewerNode);
    Internal_WritableStringTable_AddToStringTable(arSaveLoadInterface.V20(), sTargetNode);
}
}   // namespace f4m_141331d80

// @f4 0x141331dd0
// GameScript::Internal::LOSDirectEventData::Save   bgsgamescriptloseventhandler.cpp:575
namespace f4m_141331de0 {
struct Context_141331de0
{
    uint64_t unk00;      
};

struct Target_141331de0
{
    uint64_t unk00;      
};

struct Source_141331de0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual Target_141331de0* unk98();
};

struct Holder_141331de0
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    uint64_t unk28;      
    uint64_t first;      
    uint64_t second;     
};

bool Internal_LOSEventData_Save(Holder_141331de0* holder, Context_141331de0* context, Source_141331de0* source);
bool Internal_WritableStringTable_WriteString(Target_141331de0* target, Context_141331de0* context, void* out);

bool Internal_LOSDirectEventData_Save(Holder_141331de0* holder, Context_141331de0* context, Source_141331de0* source)
{
    if (Internal_LOSEventData_Save(holder, context, source))
    {
        if (Internal_WritableStringTable_WriteString(source->unk98(), context, &holder->first))
        {
            if (Internal_WritableStringTable_WriteString(source->unk98(), context, &holder->second))
                return true;
        }
    }
    return false;
}
}   // namespace f4m_141331de0

// @f4 0x141332000
// GameScript::Internal::LOSDirectEventData::DumpToLogIfMatches   bgsgamescriptloseventhandler.cpp:533
namespace f4m_141332010 {
// src: PC_PDB_2019 0x141331bb0
// GameScript::Internal::LOSDirectEventData::DumpToLogIfMatches (Game/Script/EventHandlers/BGSGameScriptLOSEventHandler.cpp):
// when the event's script object has the handle (and, if given, the script type) being dumped, posts a log line.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    unsigned int QLength() const;

    const char* data;
};

extern const void* DAT_142d907c0;   // vtable of CachedErrorMessageImpl<lambda> used below

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::Object, reduced)
    class Object
    {
    public:
        unsigned __int64 GetHandle() const;
    };

    struct IObjectHandlePolicy;

    class ICachedErrorMessage;
    void BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage* apMessage) throw();   // ICachedErrorMessage::ICachedErrorMessage
    void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* apMessage) throw();   // ICachedErrorMessage::~ICachedErrorMessage

    // src: PC_PDB_2019 (BSScript::ICachedErrorMessage; its constructor and destructor are out of line)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
        ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }
    };

    namespace Internal
    {
        // src: PC_PDB_2019 (BSScript::Internal::CachedErrorMessageImpl<F> for the lambda below; its vtable is
        // DAT_142d907c0, the lambda type cannot be named)
        template <class F>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(const F& aFunctor) : vftable(&DAT_142d907c0), Functor(aFunctor) {}

            const void* vftable;        // 00
            const F& Functor;           // 08
            BSFixedString sMessage;     // 10
        };
    }

    // src: PC_PDB_2019 (BSScript::ErrorLogger, reduced)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };

        template <class F>
        void PostError(Severity aeSeverity, const F& aFunctor)
        {
            PostCachedError(Internal::CachedErrorMessageImpl<F>(aFunctor), aeSeverity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
    };
}

// BSScript::IsTypeOrParentType (src: PC_PDB_2019; the address is bound under another name)
bool BSScript_IsTypeOrParentType(const BSFixedString& aTypeName, BSScript::Object* apObject);

// src: PC_PDB_2019 (BSTSmartPointer<T>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (GameScript::Internal::LOSEventData, reduced)
        class LOSEventData
        {
        public:
            virtual ~LOSEventData();
            virtual bool Unk01();
            virtual bool Unk02();
            virtual bool Unk03();
            virtual void ConvertToLogMessage(BSFixedString& arMessage, const BSScript::IObjectHandlePolicy& aHandlePolicy) const = 0;
            virtual bool Unk05();
            virtual void DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
                const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const = 0;

            unsigned int uiRefCount;                    // 08
            BSTSmartPointer<BSScript::Object> spObject; // 10
        };

        class LOSDirectEventData : public LOSEventData
        {
        public:
            virtual void ConvertToLogMessage(BSFixedString& arMessage, const BSScript::IObjectHandlePolicy& aHandlePolicy) const;
            virtual void DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
                const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const;
        };
    }
}

void GameScript::Internal::LOSDirectEventData::DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject,
    const BSFixedString& aScriptName, const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const throw()
{
    const BSTSmartPointer<BSScript::Object>& rspObject = spObject;
    if (rspObject && rspObject->GetHandle() == aObject && (!aScriptName.QLength() || BSScript_IsTypeOrParentType(aScriptName, rspObject))) {
        arLogger.PostError(BSScript::ErrorLogger::kInfo, [apLinePrefix, &rspObject, &aHandlePolicy, this](BSFixedString& arMessage) {
            ConvertToLogMessage(arMessage, aHandlePolicy);
        });
    }
}
}   // namespace f4m_141332010

// @f4 0x1413320f0
// GameScript::Internal::LOSDirectEventData::Load   bgsgamescriptloseventhandler.cpp:593
namespace f4m_141332100 {
// Serialization context that hands out the underlying storage interface.  src: reasoned name
class StackFrameSaveContext {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual void* GetStorage();
};

// Object that saves two handles after its base class data.  src: reasoned name
struct TwoHandleSavedObject {
    char base[0x30];
    uint64_t first;
    uint64_t second;
};

bool Internal_LOSEventData_Load(TwoHandleSavedObject* object, void* stream, StackFrameSaveContext* context, void* extra,
    uint16_t version, void* owner);
bool Internal_ReadableStringTable_ReadString(void* storage, void* stream, uint64_t* value);

// Saves the base class data, then both handles; fails as soon as one write fails.  src: reasoned name
bool Internal_LOSDirectEventData_Load(TwoHandleSavedObject* object, void* stream, StackFrameSaveContext* context, void* extra,
    uint16_t version, void* owner)
{
    return Internal_LOSEventData_Load(object, stream, context, extra, version, owner)
        && Internal_ReadableStringTable_ReadString(context->GetStorage(), stream, &object->first)
        && Internal_ReadableStringTable_ReadString(context->GetStorage(), stream, &object->second);
}
}   // namespace f4m_141332100

// @f4 0x1413321a0
// <lambda_4713f5071ef5fa03b9016e3009a1cda2>::operator()   bgsgamescriptloseventhandler.cpp:297
namespace f4m_1413321b0 {
extern uint8_t DAT_142d90558[];
void BSsprintf(uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_op_shift_left(uint64_t, uint64_t);

void lambda_4713f507_op_call(uint64_t *argument1,uint64_t argument2)

{
  uint8_t value1 [1024];
  
  BSsprintf((uint64_t)(value1),(uint64_t)(0x400),(uint64_t)(DAT_142d90558),(uint64_t)(*(uint8_t *)*argument1));
  BSFixedString_op_shift_left((uint64_t)(argument2),(uint64_t)(value1));
  return;
}
}   // namespace f4m_1413321b0

// @f4 0x141332200
// <lambda_896355432e47a86f66d44793c898b2fe>::operator()   bgsgamescriptloseventhandler.cpp:367
namespace f4m_141332210 {
extern char DAT_142d90580[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_op_shift_left(void*, const char*);

void lambda_89635543_op_call(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_142d90580, v2);
    BSFixedString_op_shift_left(apArg2, buffer);
}
}   // namespace f4m_141332210

// @f4 0x1413322c0
// <lambda_30da130d6d128b27909b9e97e0c6bf55>::operator()   bgsgamescriptloseventhandler.cpp:457
namespace f4m_1413322d0 {
// Formats a cached line-of-sight detection error message.  // src: PDB 1.10.155
// <lambda_30da130d6d128b27909b9e97e0c6bf55>::operator()

// Inline 1024-byte character buffer followed by its string header.  // src: PDB 1.10.155
struct BSStringBuffer
{
    char text[1024];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// A script-side argument holder; the object at +0x18 supplies the string arguments.  // src: PDB 1.10.155
struct MessageEntry
{
    char reserved[0x18];
    void* viewerValue;
    void* targetValue;
    unsigned int detectionFlags;
};

// Script object whose virtual slot 15 takes a string argument.  // src: PDB 1.10.155
struct ScriptObject
{
    virtual void unused00() = 0;
    virtual void unused01() = 0;
    virtual void unused02() = 0;
    virtual void unused03() = 0;
    virtual void unused04() = 0;
    virtual void unused05() = 0;
    virtual void unused06() = 0;
    virtual void unused07() = 0;
    virtual void unused08() = 0;
    virtual void unused09() = 0;
    virtual void unused10() = 0;
    virtual void unused11() = 0;
    virtual void unused12() = 0;
    virtual void unused13() = 0;
    virtual void unused14() = 0;
    virtual void SetStringArgument(void* value, BSFixedString* text) = 0;
};

struct ObjectHolder
{
    void* object;
};

// Captured script arguments of the message handler.  // src: PDB 1.10.155
struct MessageArgs
{
    const char* firstName;
    ObjectHolder* castHolder;
    ScriptObject* scriptObject;
    MessageEntry* targetEntry;
};

extern const char DAT_142c4bb83[];
extern const char DAT_142d905dc[];  // "gained"
extern const char DAT_142d905e4[];  // "lost"
extern const char DAT_142d90620[];  // format string

void BSScript_Object_CastToString(void* scriptObject, char* buffer, unsigned int size, bool flag);
void BSFixedString_ctor(BSFixedString* self);
void BSFixedString_dtor(BSFixedString* self);
const char* BSFixedString_QString(BSFixedString* self);
void BSFixedString_op_shift_left(BSFixedString* self, const char* text);
void BSStringT_SPrintF(BSStringBuffer* buffer, const char* format, const char* arg1,
                   const char* arg2, const char* arg3, const char* arg4, const char* arg5);

// The lambda that builds a cached line-of-sight detection error message.  // src: PDB 1.10.155
void FormatLOSDetectionMessage(MessageArgs* args, BSFixedString* out)
{
    BSStringBuffer buffer;
    char objectName[1024];
    BSFixedString targetString;
    BSFixedString viewerString;

    BSScript_Object_CastToString(args->castHolder->object, objectName, 0x400, false);
    BSFixedString_ctor(&viewerString);
    BSFixedString_ctor(&targetString);

    args->scriptObject->SetStringArgument(args->targetEntry->viewerValue, &viewerString);
    args->scriptObject->SetStringArgument(args->targetEntry->targetValue, &targetString);

    buffer.pString = nullptr;
    buffer.sLen = 0;
    buffer.sMaxLen = 0;

    const char* targetText = BSFixedString_QString(&targetString);
    const char* viewerText = BSFixedString_QString(&viewerString);

    const char* detection = args->targetEntry->detectionFlags == 0 ? DAT_142d905dc : DAT_142d905e4;

    BSStringT_SPrintF(&buffer, DAT_142d90620, args->firstName, objectName, detection, viewerText, targetText);

    const char* text = DAT_142c4bb83;
    if (buffer.pString != nullptr)
        text = buffer.pString;
    BSFixedString_op_shift_left(out, text);

    buffer.pString = nullptr;
    BSFixedString_dtor(&targetString);
    BSFixedString_dtor(&viewerString);
}
}   // namespace f4m_1413322d0

// @f4 0x141332440
// <lambda_148b56cf9e51025f0478c68d2ed2b907>::operator()   bgsgamescriptloseventhandler.cpp:540
namespace f4m_141332450 {
class BSFixedString {
public:
    const char* data;
    __declspec(nothrow) BSFixedString();
    __declspec(nothrow) ~BSFixedString();
    __declspec(nothrow) BSFixedString& operator=(const char* str);
    __declspec(nothrow) const char* QString() const;
};

template <typename T, unsigned N, typename P>
struct BSStringT {
    char buffer[N];
    char* heapData;
    unsigned short length;
    unsigned short maxLength;
    BSStringT() : heapData(nullptr), length(0), maxLength(0) {}
    ~BSStringT() { heapData = nullptr; }
    __declspec(nothrow) int SPrintF(const char* fmt, ...);
};
class FixedLengthMemoryManagementPol {};

namespace BSScript {
struct Object {
    __declspec(nothrow) void CastToString(char* out, unsigned size, bool flag) const;
};
}

struct VMVirtual {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    __declspec(nothrow) virtual void GetName(void* handle, BSFixedString* out);
};

struct LOSHandle {
    char pad0[1];
};

struct LOSEvent {
    void* pad0;
    void* pad1;
    void* pad2;
    void* handleA;
    void* handleB;
    int lost;
    BSFixedString targetString;
    BSFixedString viewerString;
};

struct LOSMessageLambda {
    const char* formatArg;
    BSScript::Object** object;
    VMVirtual* vm;
    LOSEvent* event;
    void operator()(BSFixedString& arMessage) const throw();
};

extern const char DAT_142d906b0[];
extern const char DAT_142c4bb83[];
extern const char DAT_142d905e4[];  // "lost"
extern const char DAT_142d905dc[];  // "gained"

// src: PC_PDB_2019 0x141332450
void LOSMessageLambda::operator()(BSFixedString& arMessage) const throw()
{
    char objectName[0x400];
    (*object)->CastToString(objectName, 0x400, false);
    BSFixedString viewerString;
    BSFixedString targetString;
    vm->GetName(event->handleA, &viewerString);
    vm->GetName(event->handleB, &targetString);
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> buffer;
    buffer.SPrintF(DAT_142d906b0, formatArg, objectName, event->lost == 0 ? DAT_142d905dc : DAT_142d905e4,
                 viewerString.QString(), event->targetString.QString(), targetString.QString(),
                 event->viewerString.QString());
    const char* result = buffer.heapData;
    arMessage = result ? result : DAT_142c4bb83;
}
}   // namespace f4m_141332450

// @f4 0x141332930
// <lambda_5ae089e4d31f02bcafef0c614602203a>::operator()   bgsgamescriptloseventhandler.cpp:862
namespace f4m_141332940 {
class Result;

class ObjectA
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual Result* unknown198();
};

class ObjectB
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual Result* unknown028(void* source, Result* result);
};

struct SubA
{
    uint8_t unknown000[0x10];
    ObjectA* unknown010;
};

struct SubB
{
    ObjectB* unknown000;
};

struct Wrapper
{
    SubB* unknown000;
    SubA* unknown008;
};

Result* lambda_5ae089e4_op_call(Wrapper* object, void* source)
{
    ObjectA* objectA = object->unknown008->unknown010;
    ObjectB* objectB = object->unknown000->unknown000;
    return objectB->unknown028(source, objectA->unknown198());
}
}   // namespace f4m_141332940

// @f4 0x1413329a0
// <lambda_072ca50fef522dae621eda4732773008>::operator()   bgsgamescriptloseventhandler.cpp:881
namespace f4m_1413329b0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void BSStringT_SPrintF(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void lambda_072ca50f_op_call(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    BSStringT_SPrintF(&buffer, "%sLOS Events:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_1413329b0

// @f4 0x141332a30
// <lambda_c89ef14ccbdf47225fb7e236ce6d7dc8>::operator()   bgsgamescriptloseventhandler.cpp:908
namespace f4m_141332a40 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_c89ef14c_op_call(char* arg0, char* arg1, char* arg2)
{
    *reinterpret_cast<uint8_t*>(arg2) = 0;
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    char* value3 = *reinterpret_cast<char**>(value2);
    char* value4 = *reinterpret_cast<char**>((value1 + 0x10));
    if (value4 == value3) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* value6 = *reinterpret_cast<char**>(value5);
        char* value7 = *reinterpret_cast<char**>((value1 + 0x18));
        if (value7 == value6) {
            char* value8 = *reinterpret_cast<char**>((arg0 + 0x10));
            char* value9 = *reinterpret_cast<char**>(value8);
            char* value10 = *reinterpret_cast<char**>((value1 + 0x20));
            if (value10 == value9) {
                char* value11 = *reinterpret_cast<char**>(value1);
                uint32_t result12 = (*reinterpret_cast<uint32_t (***)(char*, char*, char*, char*)>(value1))[2](value1, value9, arg2, value6);
                if (result12 == 0) {
                    char* value13 = *reinterpret_cast<char**>((arg0 + 0x18));
                    uint8_t value14 = *reinterpret_cast<uint8_t*>(value13);
                    char* value15 = *reinterpret_cast<char**>(arg1);
                    *reinterpret_cast<uint32_t*>((value15 + 0x28)) = value14;
                    char* value16 = *reinterpret_cast<char**>((arg0 + 0x20));
                    *reinterpret_cast<uint8_t*>(value16) = 1;
                    return 0;
                }
                *reinterpret_cast<uint8_t*>(arg2) = 1;
                return 0;
            }
            return 1;
        }
    }
    return 1;
}
}   // namespace f4m_141332a40

// @f4 0x141332b20
// <lambda_2dc86873b3fb0aee08a7dbf5e76b000a>::operator()   bgsgamescriptloseventhandler.cpp:954
namespace f4m_141332b30 {
class DispatchInterface141332b30_48 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t) = 0;
};
uint64_t BSFixedString_op_assign(uint64_t, uint64_t);

uint32_t lambda_2dc86873_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
    if (!(value4 != value3)) {
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
        if (!(value7 != value6)) {
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
            const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value8);
            const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value1 + 0x20);
            if (!(value10 != value9)) {
                const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value1);
                const uint64_t callResult1 = reinterpret_cast<DispatchInterface141332b30_48*>(value1)->Invoke(value9, arg3, value6);
                if (!(static_cast<uint32_t>(callResult1) != 1)) {
                    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
                    const uint8_t value14 = *reinterpret_cast<const uint8_t*>(value13);
                    const uint64_t value15 = *reinterpret_cast<const uint64_t*>(arg2);
                    *reinterpret_cast<uint32_t*>(value15 + 0x28) = static_cast<uint32_t>(value14);
                    const uint64_t value17 = *reinterpret_cast<const uint64_t*>(arg2);
                    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
                    const uint64_t value19 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
                    BSFixedString_op_assign(value17 + 0x30, value18);
                    BSFixedString_op_assign(value17 + 0x38, value19);
                    const uint64_t value22 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
                    *reinterpret_cast<uint8_t*>(value22) = 1;
                    return 0;
                }
                *reinterpret_cast<uint8_t*>(arg3) = 1;
                return 0;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_141332b30

// @f4 0x141332c00
// <lambda_5d1cd3e56e99ffa417856dbec08603aa>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141332c10 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_5d1cd3e5_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141332c10

// @f4 0x141332c80
// <lambda_8a37982f4ee82f2d30f0aea255e8f421>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141332c90 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8a37982f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141332c90

// @f4 0x141332f40
// <lambda_00a70da8c8f95ad937099e79ca48634b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141332f50 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141332f50 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141332f50 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141332f50* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry141332f50* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_00a70da8_op_call(void* context, Entry141332f50** item)
{
    EntryManager141332f50* manager = DAT_1438ccfd0;
    Entry141332f50* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141332f50

// @f4 0x141332f90
// <lambda_00a70da8c8f95ad937099e79ca48634b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141332fa0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_00a70da8(ManagedObject* const& object)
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
}   // namespace f4m_141332fa0

// @f4 0x141333010
// <lambda_eabdc631fd4151f6f009e767cf0febd3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141333020 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_eabdc631_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_141333020

// @f4 0x141333030
// <lambda_eabdc631fd4151f6f009e767cf0febd3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141333040 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_eabdc631(void* item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_141333040

// @f4 0x141333060
// BSScript::Internal::BindCObject<TESObjectREFR>   bsscripttypetraitsobject.inl:21
namespace f4m_141333070 {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            BSScript_ObjectBindPolicy_BindObject(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace f4m_141333070

// @f4 0x141333650
// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_2dc86873b3fb0aee08a7dbf5e76b000a> >   bstarray.h:614
namespace f4m_141333660 {
struct EventString {
  const char *value;
  void BSFixedString_op_assign(const EventString &other);
};

struct LOSEventData {
  virtual ~LOSEventData();
  virtual void Reserved();
  virtual unsigned kind() const;
  long references;
  unsigned __int64 receiver, observer, target;
  unsigned state;
  EventString firstName, secondName;
  void setNames(const EventString &first, const EventString &second) {
    firstName.BSFixedString_op_assign(first);
    secondName.BSFixedString_op_assign(second);
  }
  void release() {
    if (!_InterlockedDecrement(&references))
      delete this;
  }
};

struct EventList;
struct EventIterator {
  LOSEventData **entry;
  EventIterator(EventList &list, unsigned index);
  EventIterator(const EventIterator &other) : entry(other.entry) {}
  ~EventIterator() {}
  EventIterator &operator=(const EventIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const EventIterator &other) const {
    return entry != other.entry;
  }
};
struct EventList {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  LOSEventData **data() { return static_cast<LOSEventData **>(allocator.data); }
  void BSTArray_Remove(unsigned index, unsigned number);
};
inline EventIterator::EventIterator(EventList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.data() + index;
}

enum VisitAction { Stop, Continue };
struct LOSVisitor {
  const unsigned __int64 &receiver, &observer, &target;
  const bool &visible;
  const EventString &firstName, &secondName;
  bool &updated;
  VisitAction operator()(LOSEventData *const &entry, bool &remove) const {
    VisitAction result = Continue;
    remove = false;
    if (entry->receiver == receiver && entry->observer == observer &&
        entry->target == target) {
      if (entry->kind() == 1) {
        entry->state = visible;
        entry->setNames(firstName, secondName);
        updated = true;
        result = Stop;
      } else {
        remove = true;
        result = Stop;
      }
    }
    return result;
  }
};

void BSTArray_ConditionalRemove_2(EventList &list, const LOSVisitor &visit, bool unordered) {
  EventIterator it(list, 0u);
  VisitAction action = Continue;
  while (it != EventIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = 1u;
        if (remaining < moved)
          moved = remaining;
        LOSEventData *event = list.data()[index];
        if (event)
          event->release();
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.data(), index, source, moved, sizeof(event));
        --list.count.size;
        it = EventIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        list.BSTArray_Remove(index, 1);
        it = EventIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_141333660

// @f4 0x141333a60
// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_c89ef14ccbdf47225fb7e236ce6d7dc8> >   bstarray.h:614
namespace f4m_141333a70 {
struct LOSEventData {
  virtual ~LOSEventData();
  virtual void Reserved();
  virtual unsigned kind() const;
  long references;
  unsigned __int64 receiver, observer, target;
  unsigned state;
  void release() {
    if (!_InterlockedDecrement(&references))
      delete this;
  }
};

struct EventList;
struct EventIterator {
  LOSEventData **entry;
  EventIterator(EventList &list, unsigned index);
  EventIterator(const EventIterator &other) : entry(other.entry) {}
  ~EventIterator() {}
  EventIterator &operator=(const EventIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const EventIterator &other) const {
    return entry != other.entry;
  }
};
struct EventList {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  LOSEventData **data() { return static_cast<LOSEventData **>(allocator.data); }
  void BSTArray_Remove(unsigned index, unsigned number);
};
inline EventIterator::EventIterator(EventList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.data() + index;
}

enum VisitAction { Stop, Continue };
struct LOSVisitor {
  const unsigned __int64 &receiver, &observer, &target;
  const bool &visible;
  bool &updated;
  VisitAction operator()(LOSEventData *const &entry, bool &remove) const {
    VisitAction result = Continue;
    remove = false;
    if (entry->receiver == receiver && entry->observer == observer &&
        entry->target == target) {
      if (entry->kind() == 0) {
        entry->state = visible;
        updated = true;
        result = Stop;
      } else {
        remove = true;
        result = Stop;
      }
    }
    return result;
  }
};

void BSTArray_ConditionalRemove_3(EventList &list, const LOSVisitor &visit, bool unordered) {
  EventIterator it(list, 0u);
  VisitAction action = Continue;
  while (it != EventIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        LOSEventData *event = list.data()[index];
        if (event)
          event->release();
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.data(), index, source, moved, sizeof(event));
        --list.count.size;
        it = EventIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        list.BSTArray_Remove(index, 1);
        it = EventIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_141333a70

// @f4 0x141333f00
// BSScript::ErrorLogger::PostError<<lambda_072ca50fef522dae621eda4732773008> >   bsscripterrorlogger.h:236
namespace f4m_141333f10 {
extern char DAT_142d907f0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d907f0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141333f10

// @f4 0x141333f80
// BSScript::ErrorLogger::PostError<<lambda_148b56cf9e51025f0478c68d2ed2b907> >   bsscripterrorlogger.h:236
namespace f4m_141333f90 {
extern char DAT_142d907c0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_2(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d907c0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141333f90

// @f4 0x141334000
// BSScript::ErrorLogger::PostError<<lambda_30da130d6d128b27909b9e97e0c6bf55> >   bsscripterrorlogger.h:236
namespace f4m_141334010 {
extern char DAT_142d907a8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_3(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d907a8;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141334010

// @f4 0x141334080
// BSScript::IVirtualMachine::PostErrorToLogger<char const [19]>   bsscriptivirtualmachine.h:537
namespace f4m_141334090 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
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
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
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
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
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
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8dce0;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141334090

// @f4 0x141334100
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_4713f5071ef5fa03b9016e3009a1cda2> >   bsscriptivirtualmachine.h:537
namespace f4m_141334110 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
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
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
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
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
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
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d90778;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_2(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d90778;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141334110

// @f4 0x141334180
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_5ae089e4d31f02bcafef0c614602203a> >   bsscriptivirtualmachine.h:537
namespace f4m_141334190 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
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
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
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
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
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
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d907d8;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_3(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d907d8;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141334190

// @f4 0x141334200
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_896355432e47a86f66d44793c898b2fe> >   bsscriptivirtualmachine.h:537
namespace f4m_141334210 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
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
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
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
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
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
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d90790;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_4(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d90790;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141334210

// @f4 0x1413342b0
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<<lambda_5016f41b4f1d50c8770fe9bb9903   functional:515
namespace f4m_1413342c0 {
// A stored callback target keeps its callable and allocator in a heap block taken
// from the engine's per-thread scrap memory.  src: RTTI (the block's vtable is
// std::_Func_impl with BSTThreadScrapSTLAllocator and a BSScrapArray argument).

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
extern char DAT_142d90848[];

extern "C" void MemoryManager_UpdateInitState(void* memory, uint32_t* state);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* memory);
extern "C" void* ScrapHeap_Allocate(void* memory, uint64_t size, uint64_t align);

// Returns this thread's scrap memory, creating the shared one on first use.
inline void* GetScrapHeap()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
}

// Allocator for the stored callback target: the block comes from the scrap heap.
template <class T>
class ScrapFunctionAllocator {
public:
    ScrapFunctionAllocator() {}
    ~ScrapFunctionAllocator() {}
    template <class U>
    ScrapFunctionAllocator(const ScrapFunctionAllocator<U>&)
    {
    }
    T* allocate(uint64_t count)
    {
        return static_cast<T*>(ScrapHeap_Allocate(GetScrapHeap(), count * sizeof(T), 8));
    }
    void deallocate(T*, uint64_t) {}
};

// The three words a callback captures.
struct ScrapFunctionTarget {
    void* first;
    void* second;
    void* third;
};

// One allocated callback target: its vtable, the captured words and its allocator.
struct ScrapFunctionImpl {
    ScrapFunctionImpl(const ScrapFunctionTarget& value, const ScrapFunctionAllocator<ScrapFunctionImpl>& alloc)
        : vtable(&DAT_142d90848), target(value), allocator(alloc)
    {
    }
    void* vtable;
    ScrapFunctionTarget target;
    ScrapFunctionAllocator<ScrapFunctionImpl> allocator;
};

// The function object: inline storage first, the allocated target at 0x18.
struct ScrapFunctionHolder {
    void* inlineStorage[3];
    ScrapFunctionImpl* impl;
};

void std_Func_class_Do_alloc(ScrapFunctionHolder* holder, const ScrapFunctionTarget* target, ScrapFunctionAllocator<void> given)
{
    void* memory = 0;
    ScrapFunctionImpl* impl = 0;
    if (sizeof(ScrapFunctionImpl) <= sizeof(holder->inlineStorage)) {
        memory = holder->inlineStorage;
        impl = ::new (memory) ScrapFunctionImpl(*target, given);
    } else {
        ScrapFunctionAllocator<ScrapFunctionImpl> allocator = given;
        memory = allocator.allocate(1);
        impl = ::new (memory) ScrapFunctionImpl(*target, allocator);
    }
    holder->impl = impl;
}
}   // namespace f4m_1413342c0

// @f4 0x141334380
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_5016f41b4f1d50c8770fe9bb9903028b> &,BSTThreadScrapSTLAllocat   functional:515
namespace f4m_141334390 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90848;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_5016f41b {
    explicit ScriptArrayCallbackImpl_5016f41b(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d90848), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_5016f41b4f1d50c8770fe9bb9903028b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_5016f41b_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_5016f41b));
    function->impl = new (block) ScriptArrayCallbackImpl_5016f41b(*lambda);
}
}   // namespace f4m_141334390

// @f4 0x1413344f0
// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusi   bstarray.inl:43
namespace f4m_141334500 {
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
}   // namespace f4m_141334500

// @f4 0x141334630
// BSScript::Internal::CachedErrorMessageImpl<<lambda_072ca50fef522dae621eda4732773008> >::CachedErrorMessageImpl<<lambda_072ca50fef522dae621eda4732773008> >   bsscripterrorlogger.h:159
namespace f4m_141334640 {
extern char DAT_142d907f0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d907f0;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141334640

// @f4 0x141334670
// BSScript::Internal::CachedErrorMessageImpl<<lambda_148b56cf9e51025f0478c68d2ed2b907> >::CachedErrorMessageImpl<<lambda_148b56cf9e51025f0478c68d2ed2b907> >   bsscripterrorlogger.h:159
namespace f4m_141334680 {
extern char DAT_142d907c0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_2(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d907c0;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141334680

// @f4 0x1413346b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_30da130d6d128b27909b9e97e0c6bf55> >::CachedErrorMessageImpl<<lambda_30da130d6d128b27909b9e97e0c6bf55> >   bsscripterrorlogger.h:159
namespace f4m_1413346c0 {
extern char DAT_142d907a8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_3(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d907a8;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1413346c0

// @f4 0x1413346f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4713f5071ef5fa03b9016e3009a1cda2> >::CachedErrorMessageImpl<<lambda_4713f5071ef5fa03b9016e3009a1cda2> >   bsscripterrorlogger.h:159
namespace f4m_141334700 {
extern char DAT_142d90778;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_4(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d90778;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141334700

// @f4 0x141334730
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5ae089e4d31f02bcafef0c614602203a> >::CachedErrorMessageImpl<<lambda_5ae089e4d31f02bcafef0c614602203a> >   bsscripterrorlogger.h:159
namespace f4m_141334740 {
extern char DAT_142d907d8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_5(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d907d8;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141334740

// @f4 0x141334770
// BSScript::Internal::CachedErrorMessageImpl<<lambda_896355432e47a86f66d44793c898b2fe> >::CachedErrorMessageImpl<<lambda_896355432e47a86f66d44793c898b2fe> >   bsscripterrorlogger.h:159
namespace f4m_141334780 {
extern char DAT_142d90790;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_6(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d90790;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141334780

// @f4 0x141334820
// GameScript::Internal::LOSDetectionEventData::LOSDetectionEventData   bgsgamescriptloseventhandler.cpp:174
namespace f4m_141334830 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142d90478[];
extern unsigned char DAT_142d904c8[];
void BSScript_Object_IncRef(void*, Object2*, void*, void*);

Object* Internal_LOSDetectionEventData_ctor(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4, int apArg5)
{
    apArg1->m8 = 0;
    (&apArg1->m0)[0] = DAT_142d90478;
    apArg1->m10 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        BSScript_Object_IncRef(apArg2->m0, apArg2, apArg3, apArg4);
    }
    apArg1->m18 = apArg3;
    apArg1->m28 = apArg5;
    apArg1->m20 = apArg4;
    apArg1->m0 = DAT_142d904c8;
    return apArg1;
}
}   // namespace f4m_141334830

// @f4 0x1413348c0
// GameScript::Internal::LOSDirectEventData::LOSDirectEventData   bgsgamescriptloseventhandler.cpp:218
namespace f4m_1413348d0 {
// src: RTTI / vtable symbols in the executable
extern void* DAT_142d90478;
extern void* DAT_142d90518;

struct BSFixedString { void* unk00; };
extern "C" void BSFixedString_ctor_2(BSFixedString* self, const BSFixedString* src);
extern "C" void BSScript_Object_IncRef(void* object);

struct EventData {
    void*    vtable;
    uint32_t unk08;
    uint8_t  unk0c[4];
    void*    source;
    void*    target;
    void*    unk20;
    uint32_t unk28;
    uint8_t  unk2c[4];
    BSFixedString name;
    BSFixedString value;
};

EventData* Internal_LOSDirectEventData_ctor(EventData* self, void** arg2, void* arg3, void* arg4,
                         uint32_t arg5, const BSFixedString* arg6, const BSFixedString* arg7)
{
    uint32_t* p = (uint32_t*)self + 2;
    *p = 0;
    self->vtable = &DAT_142d90478;
    self->source = *arg2;
    if (*arg2)
        BSScript_Object_IncRef(*arg2);
    self->unk28 = arg5;
    self->target = arg3;
    self->vtable = &DAT_142d90518;
    self->unk20 = arg4;
    BSFixedString_ctor_2(&self->name, arg6);
    BSFixedString_ctor_2(&self->value, arg7);
    return self;
}
}   // namespace f4m_1413348d0

// @f4 0x141334950
// GameScript::Internal::LOSDirectEventData::LOSDirectEventData   bgsgamescriptloseventhandler.cpp:204
namespace f4m_141334960 {
void BSFixedString_ctor(char*);
extern char DAT_142d90518[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* Internal_LOSDirectEventData_ctor_2(char* p0)
{
    *reinterpret_cast<uint32_t*>(((p0 + 0x30) - 0x28)) = 0;
    *reinterpret_cast<char**>(((p0 + 0x30) - 0x20)) = 0;
    *reinterpret_cast<char**>(((p0 + 0x30) - 0x18)) = 0;
    *reinterpret_cast<char**>(((p0 + 0x30) - 0x10)) = 0;
    *reinterpret_cast<uint32_t*>(((p0 + 0x30) - 0x8)) = 0;
    *reinterpret_cast<char**>(((p0 + 0x30) - 0x30)) = DAT_142d90518;
    BSFixedString_ctor((p0 + 0x30));
    BSFixedString_ctor((p0 + 0x38));
    return p0;
}
}   // namespace f4m_141334960

// @f4 0x1413349d0
// GameScript::Internal::LOSEventData::LOSEventData   bgsgamescriptloseventhandler.cpp:56
namespace f4m_1413349e0 {
// The event-data vtable.  src: RTTI (??_7LOSEventData@Internal@GameScript@@6B@)
extern "C" uint8_t DAT_142d90478[];

// Locks the referenced object while the event is built.  src: traced callee
extern "C" void BSScript_Object_IncRef(void* object);

// The reference holder passed by the caller.  src: reasoned name
struct ObjectRef {
    void* m_pObject00;  // +0x00
};

// The line-of-sight event data.  src: RTTI (LOSEventData)
struct LOSEventData {
    void* m_pVtable;      // 0x00
    uint32_t m_field08;   // 0x08
    uint32_t m_pad0c;     // 0x0c
    void* m_pField10;     // 0x10
    void* m_pField18;     // 0x18
    void* m_pField20;     // 0x20
    uint32_t m_field28;   // 0x28
};

// src: reasoned name — initialises a line-of-sight event from its arguments.
LOSEventData* Internal_LOSEventData_ctor(LOSEventData* self, ObjectRef* ref, void* arg3, void* arg4,
                            uint32_t arg5)
{
    uint32_t& field08 = self->m_field08;
    field08 = 0;

    self->m_pVtable = DAT_142d90478;

    self->m_pField10 = ref->m_pObject00;
    if (ref->m_pObject00 != NULL)
        BSScript_Object_IncRef(ref->m_pObject00);

    self->m_pField18 = arg3;
    self->m_pField20 = arg4;
    self->m_field28 = arg5;
    return self;
}
}   // namespace f4m_1413349e0

// @f4 0x141334a30
// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrus   bstarray.inl:155
namespace f4m_141334a40 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct RefCountedItem_141334a40 {
    virtual ~RefCountedItem_141334a40();

    long refCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray_141334a40 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArray_dtor(RefCountedItemArray_141334a40* array)
{
    RefCountedItem_141334a40** items = static_cast<RefCountedItem_141334a40**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                RefCountedItem_141334a40* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace f4m_141334a40

// @f4 0x141334b20
// BSTThreadScrapFunction<void __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,bool,TESObjectREFR *,TESObjectREFR *)>::~BSTThreadScrapFunction<void __cdecl(BSTSmartPoin   bstscrapfunction.h:95
namespace f4m_141334b30 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void BSTThreadScrapFunction_dtor();
};

void ObjectStub::BSTThreadScrapFunction_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_141334b30

// @f4 0x141334b90
// BSScript::Internal::CachedErrorMessageImpl<<lambda_072ca50fef522dae621eda4732773008> >::~CachedErrorMessageImpl<<lambda_072ca50fef522dae621eda4732773008> >
namespace f4m_141334ba0 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_141334ba0

// @f4 0x141334bb0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_148b56cf9e51025f0478c68d2ed2b907> >::~CachedErrorMessageImpl<<lambda_148b56cf9e51025f0478c68d2ed2b907> >
namespace f4m_141334bc0 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor_2(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_141334bc0

// @f4 0x141334bd0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_30da130d6d128b27909b9e97e0c6bf55> >::~CachedErrorMessageImpl<<lambda_30da130d6d128b27909b9e97e0c6bf55> >
namespace f4m_141334be0 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor_3(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_141334be0

// @f4 0x141334bf0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4713f5071ef5fa03b9016e3009a1cda2> >::~CachedErrorMessageImpl<<lambda_4713f5071ef5fa03b9016e3009a1cda2> >
namespace f4m_141334c00 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor_4(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_141334c00

// @f4 0x141334c10
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5ae089e4d31f02bcafef0c614602203a> >::~CachedErrorMessageImpl<<lambda_5ae089e4d31f02bcafef0c614602203a> >
namespace f4m_141334c20 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor_5(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_141334c20

// @f4 0x141334c30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_896355432e47a86f66d44793c898b2fe> >::~CachedErrorMessageImpl<<lambda_896355432e47a86f66d44793c898b2fe> >
namespace f4m_141334c40 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor_6(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_141334c40

// @f4 0x141334c60
// std::_Func_class<void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,bool,TESObjectREFR *,TESObjectREFR *,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,BSTSmartPointer<   functional:516
namespace f4m_141334c70 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_141334c70

// @f4 0x141334cb0
// std::function<void __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,bool,TESObjectREFR *,TESObjectREFR *)>::~function<void __cdecl(BSTSmartPointer<BSScript::Object,BS   functional:637
namespace f4m_141334cc0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor();
};

void ObjectStub::std_function_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_141334cc0

// @f4 0x141334d10
// GameScript::Internal::LOSDirectEventData::~LOSDirectEventData
namespace f4m_141334d20 {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t Internal_LOSEventData_dtor(uint64_t);

uint64_t Internal_LOSDirectEventData_dtor(uint64_t arg1)
{
    BSFixedString_dtor((arg1 + 0x38));
    BSFixedString_dtor(arg1 + 0x30);
    return Internal_LOSEventData_dtor(arg1);
}
}   // namespace f4m_141334d20

// @f4 0x141334d40
// GameScript::Internal::LOSEventData::~LOSEventData   bgsgamescriptloseventhandler.cpp:62
namespace f4m_141334d50 {
extern uint8_t DAT_142d90478[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void BSScript_Object_dtor(uint64_t);
extern uint32_t BSScript_Object_DecRef(uint64_t);

void Internal_LOSEventData_dtor(uint64_t *argument1)
{
  int64_t value1;
  int value2;

  value1 = argument1[2];
  *argument1 = reinterpret_cast<uint64_t>(DAT_142d90478);
  if (value1 != 0) {
    value2 = BSScript_Object_DecRef((uint64_t)(value1));
    if (value2 == 0) {
      BSScript_Object_dtor((uint64_t)(value1));
      if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
      }
      MemoryManager_Deallocate((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
      return;
    }
  }
  return;
}
}   // namespace f4m_141334d50

// @f4 0x141334dc0
// BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_141334dd0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_op_assign(RefCounted** apThis, RefCounted* apObject)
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
}   // namespace f4m_141334dd0

// @f4 0x141334e00
// BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_141334e10 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSScript_Object_IncRef(char*);
uint32_t BSScript_Object_DecRef(char*);
void BSScript_Object_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTSmartPointer_op_assign_2(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (arg1 != value1) {
        if (arg1 != 0) {
            BSScript_Object_IncRef(arg1);
        }
        *reinterpret_cast<char**>(arg0) = arg1;
        if (value1 != 0) {
            uint32_t result3 = BSScript_Object_DecRef(value1);
            if (result3 == 0) {
                BSScript_Object_dtor(value1);
                int value5 = DAT_1438cce00;
                if (value5 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(value1, false);
            }
        }
    }
    return arg0;
}
}   // namespace f4m_141334e10

// @f4 0x141334f20
// std::_Func_class<void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,bool,TESObjectREFR *,TESObjectREFR *,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:516
namespace f4m_141334f30 {
namespace std
{
    // The standard bad-function-call handler.  src: CRT
    __declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}

// The stored callback object.  src: reasoned name
struct Callback
{
    virtual void Slot00();  // 0x00
    virtual void Slot08();  // 0x08
    virtual void Invoke(int a2, unsigned char& a3, void*& a4, void*& a5);  // 0x10
};

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x18];
    Callback* m_p18;  // 0x18
};

// Invokes the stored callback with the forwarded arguments.
// src: reasoned name
void std_Func_class_op_call(Self* self, int a2, unsigned char a3, void* a4, void* a5)
{
    if (self->m_p18 == NULL)
        std::_Xbad_function_call();

    self->m_p18->Invoke(a2, a3, a4, a5);
}
}   // namespace f4m_141334f30

// @f4 0x141334f60
// BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_141334f70 {
struct ObjectPool;

struct RefCounted
{
    void** vtable;
    long count;
};

struct Holder
{
    uint64_t value;
};
extern int32_t DAT_1438cce00;
extern ObjectPool DAT_1438cc980;
void MemoryManager_UpdateInitState(ObjectPool*,int32_t*);
void MemoryManager_Deallocate(ObjectPool*,void*,uint32_t);

Holder* BSTSmartPointer_scalar_deleting_destructor(Holder* holder, int flags)
{
    RefCounted* object = (RefCounted*)holder->value;
    if (object != nullptr)
    {
        if (_InterlockedDecrement(&object->count) == 0)
            ((void (*)(RefCounted*, int))object->vtable[0])(object, 1);
    }

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState((ObjectPool*)&DAT_1438cc980, (int32_t*)&DAT_1438cce00);
        MemoryManager_Deallocate((ObjectPool*)&DAT_1438cc980, holder, false);
    }

    return holder;
}
}   // namespace f4m_141334f70

// @f4 0x141334fd0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_072ca50fef522dae621eda4732773008> >::`scalar deleting destructor'
namespace f4m_141334fe0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141334fe0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141334fe0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl141334fe0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141334fe0* CachedErrorMessageImpl141334fe0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141334fe0

// @f4 0x141335040
// BSScript::Internal::CachedErrorMessageImpl<<lambda_148b56cf9e51025f0478c68d2ed2b907> >::`scalar deleting destructor'
namespace f4m_141335050 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141335050 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141335050* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl141335050* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141335050* CachedErrorMessageImpl141335050::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141335050

// @f4 0x1413350b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_30da130d6d128b27909b9e97e0c6bf55> >::`scalar deleting destructor'
namespace f4m_1413350c0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1413350c0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1413350c0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1413350c0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1413350c0* CachedErrorMessageImpl1413350c0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413350c0

// @f4 0x141335120
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4713f5071ef5fa03b9016e3009a1cda2> >::`scalar deleting destructor'
namespace f4m_141335130 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct FixedString { const char* text; };
struct NamedValue
{
    const void* operations;
    void* value;
    FixedString name;
};

void BSFixedString_dtor(FixedString* name);
void BSScript_ICachedErrorMessage_dtor(NamedValue* object);

NamedValue* Internal_CachedErrorMessageImpl_scalar_deleting_destructor(NamedValue* object, uint32_t deleteFlags)
{
    BSFixedString_dtor(&object->name);
    BSScript_ICachedErrorMessage_dtor(object);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141335130

// @f4 0x141335190
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5ae089e4d31f02bcafef0c614602203a> >::`scalar deleting destructor'
namespace f4m_1413351a0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1413351a0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1413351a0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1413351a0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1413351a0* CachedErrorMessageImpl1413351a0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413351a0

// @f4 0x141335200
// BSScript::Internal::CachedErrorMessageImpl<<lambda_896355432e47a86f66d44793c898b2fe> >::`scalar deleting destructor'
namespace f4m_141335210 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141335210 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141335210* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl141335210* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141335210* CachedErrorMessageImpl141335210::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141335210

// @f4 0x141335270
// std::_Func_base<void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,bool,TESObjectREFR *,TESObjectREFR *,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_141335280 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142d90738[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink141335280 {
    const void* const* vftable;

    EventSink141335280* std_Func_base_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink141335280* EventSink141335280::std_Func_base_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_142d90738;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141335280

// @f4 0x1413352c0
// std::_Func_impl<std::_Callable_obj<<lambda_5016f41b4f1d50c8770fe9bb9903028b>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_1413352d0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142ca2068[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink1413352d0 {
    const void* const* vftable;

    EventSink1413352d0* std_Func_impl_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink1413352d0* EventSink1413352d0::std_Func_impl_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_142ca2068;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413352d0

// @f4 0x141335310
// std::_Func_impl<std::_Callable_obj<<lambda_ec6ecb629c93fc27821aca8c19ff1dfa>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,bool,TE
namespace f4m_141335320 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142d90738[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink141335320 {
    const void* const* vftable;

    EventSink141335320* std_Func_impl_scalar_deleting_destructor_2(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink141335320* EventSink141335320::std_Func_impl_scalar_deleting_destructor_2(uint32_t flags)
{
    vftable = DAT_142d90738;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141335320

// @f4 0x141335360
// GameScript::Internal::LOSDetectionEventData::`scalar deleting destructor'
namespace f4m_141335370 {
extern int DAT_1438cce00;      // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void Internal_LOSEventData_dtor(void* object);
void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

// Scalar deleting destructor: destroys the object and frees it through the game heap when asked.
void* Internal_LOSDetectionEventData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    Internal_LOSEventData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141335370

// @f4 0x1413353c0
// GameScript::Internal::LOSDirectEventData::`scalar deleting destructor'
namespace f4m_1413353d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    unsigned char m38; // +0x38
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* Internal_LOSEventData_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* Internal_LOSDirectEventData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m38);
    BSFixedString_dtor(&apArg1->m30);
    Internal_LOSEventData_dtor(apArg1);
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
}   // namespace f4m_1413353d0

// @f4 0x141335430
// GameScript::Internal::LOSEventData::`scalar deleting destructor'
namespace f4m_141335440 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void Internal_LOSEventData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Internal_LOSEventData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Internal_LOSEventData_dtor(apArg1, apArg2);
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
}   // namespace f4m_141335440

// @f4 0x141335490
// GameScript::LOSEventHandler::`scalar deleting destructor'
namespace f4m_1413354a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d90448[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_1459da228;
void* BSTArray_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* GameScript_LOSEventHandler_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d90448;
    BSTArray_dtor(&apArg1->m20, apArg2);
    if (apArg1->m10 != 0)
    {
        Object2* value2 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    DAT_1459da228 = 0;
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
}   // namespace f4m_1413354a0

// @f4 0x141335550
// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141335560 {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}
}   // namespace f4m_141335560

// @f4 0x1413355c0
// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1413355d0 {
struct BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1413355d0

// @f4 0x141335610
// GameScript::Internal::LOSDirectEventData::ChangeNodes   bgsgamescriptloseventhandler.cpp:225
namespace f4m_141335620 {
// Assigns one fixed string to another.  src: traced callee
extern "C" void BSFixedString_op_assign(void* pDestination, void* pSource);

// The object holding the two fixed strings.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x30];
    uint8_t m_kField30[8];   // +0x30
    uint8_t m_kField38[8];   // +0x38
};

// Copies the two fixed strings into the object.  src: reasoned name
//
// The second source is saved in rdi across the first assignment, and the
// second assignment becomes the tail `lea rcx,[rbx+0x38]; mov rdx,rdi; jmp`.
void Internal_LOSDirectEventData_ChangeNodes(Self* self, void* pFirst, void* pSecond)
{
    BSFixedString_op_assign(&self->m_kField30, pFirst);
    BSFixedString_op_assign(&self->m_kField38, pSecond);
}
}   // namespace f4m_141335620

// @f4 0x141335640
// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141335650 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_141335650

// @f4 0x1413356c0
// BSScript::TypeTraits<TESObjectREFR *>::CreateVarFromValue   bsscripttypetraitsobject.inl:349
namespace f4m_1413356d0 {
void BSScript_Internal_CreateVarFromValue(void* apThis);

void* BSScript_TypeTraits_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue(apThis);
	return apThis;
}
}   // namespace f4m_1413356d0

// @f4 0x1413356e0
// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1413356f0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray_1413356f0
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems(RefObjectPtrArray_1413356f0* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace f4m_1413356f0

// @f4 0x141335730
// BSScript::Internal::CachedErrorMessageImpl<<lambda_072ca50fef522dae621eda4732773008> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141335740 {
// src: PC_PDB_2019 0x141335740
// BSScript::Internal::CachedErrorMessageImpl<lambda>::GetErrorMsg, for the line-of-sight events message

void BSFixedString_dtor(void* apString) throw();  // BSFixedString destructor

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() { BSFixedString_dtor(this); }

    BSFixedString& operator=(const char* apString);
    BSFixedString& operator=(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    const char* pData;
};

class FixedLengthMemoryManagementPol
{
};

template <class T, unsigned int SIZE, class POLICY>
class BSStringT
{
public:
    BSStringT() : pString(0), uiLength(0) {}
    int SPrintF(const char* apFormat, ...);
    const char* c_str() const { return pString ? pString : ""; }

    char cBuffer[SIZE];        // 000
    char* pString;             // 400
    unsigned int uiLength;     // 408
};

typedef BSStringT<char, 1024, FixedLengthMemoryManagementPol> ErrorText;

struct LineOfSightEventsMessageFunctor
{
    static void Print(BSFixedString& arMessage, const char* apPrefix)
    {
        ErrorText message;
        message.SPrintF("%sLOS Events:", apPrefix);
        arMessage = message.c_str();
    }

    void operator()(BSFixedString& arMessage) const { Print(arMessage, *ppPrefix); }

    const char* const* ppPrefix;    // reference capture
};

class __declspec(novtable) ICachedErrorMessage
{
public:
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const;
};

class CachedLineOfSightEventsMessage : public ICachedErrorMessage
{
public:
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    LineOfSightEventsMessageFunctor functor;     // 08 lambda
    mutable BSFixedString sCachedMessage;   // 10
};

extern uint32_t DAT_1458d4178;          // guard of the shared empty string
extern BSFixedString DAT_1458d4170;     // empty BSFixedString
void QEmptyString_2_destroy_empty();                   // atexit destructor of the empty string
extern "C" int atexit(void (*apFunc)());

void CachedLineOfSightEventsMessage::GetErrorMsg(BSFixedString& arMessage) const
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString("");
        atexit(QEmptyString_2_destroy_empty);
    }
    if (sCachedMessage == DAT_1458d4170) {
        functor(sCachedMessage);
    }
    arMessage = sCachedMessage;
}
}   // namespace f4m_141335740

// @f4 0x141335800
// BSScript::Internal::CachedErrorMessageImpl<<lambda_148b56cf9e51025f0478c68d2ed2b907> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141335810 {
// Internal_CachedErrorMessageImpl_GetErrorMsg: CachedErrorMessageImpl<lambda>, virtual function slot 1. Builds the cached
// message on first use (while it still equals the shared empty string, which is created once)
// and copies it to a_out.

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;

BSFixedString* BSFixedString_ctor_3(BSFixedString* a_string, const char* a_text);
void QEmptyString_2_destroy_empty();
int atexit_f(void (*a_function)());
void lambda_148b56cf_op_call(void* a_capture, BSFixedString* a_message);
void BSFixedString_op_assign(BSFixedString* a_dst, const BSFixedString& a_src);

class CachedLambdaErrorMessage
{
public:
    virtual void Unk_00();

    void Internal_CachedErrorMessageImpl_GetErrorMsg(BSFixedString* a_out);

    void* capture;
    BSFixedString message;
};

void CachedLambdaErrorMessage::Internal_CachedErrorMessageImpl_GetErrorMsg(BSFixedString* a_out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, "");
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (message.pData == DAT_1458d4170.pData) {
        lambda_148b56cf_op_call(capture, &message);
    }
    BSFixedString_op_assign(a_out, message);
}
}   // namespace f4m_141335810

// @f4 0x141335880
// BSScript::Internal::CachedErrorMessageImpl<<lambda_30da130d6d128b27909b9e97e0c6bf55> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141335890 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_30da130d_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_2(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_30da130d_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_141335890

// @f4 0x141335900
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4713f5071ef5fa03b9016e3009a1cda2> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141335910 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    unsigned char m0; // +0x0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* BSsprintf(void*, int, const char*, int);
void* BSFixedString_ctor_3(void*, void*);
void* BSFixedString_op_shift_left(void*, void*);
void BSFixedString_op_assign(void*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void Internal_CachedErrorMessageImpl_GetErrorMsg_3(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor_3(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)DAT_1458d4170)
        {
            BSsprintf(tmp, 0x400, "Unknown LOS event type %u", apArg1->m8->m0->m0);
            BSFixedString_op_shift_left(&apArg1->m10, tmp);
        }
    }
    BSFixedString_op_assign(apArg2, &apArg1->m10);
}
}   // namespace f4m_141335910

// @f4 0x1413359b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5ae089e4d31f02bcafef0c614602203a> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1413359c0 {
// src: PC_PDB_2019 0x1413359c0

extern "C" int atexit(void (*)());
extern "C" char DAT_142c4bb83[];
extern "C" void QEmptyString_2_destroy_empty_2();
extern "C" unsigned int DAT_1458d4178;

class BSFixedString {
public:
    void* m_data;
    BSFixedString();
    BSFixedString(char const*);
    BSFixedString& operator=(BSFixedString const&);
};
extern "C" BSFixedString DAT_1458d4170;

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

struct ObjB { void** vtable; };
struct ObjD { void** vtable; };
struct A { char pad[0x10]; ObjB* p10; };
struct C { ObjD* p0; };
struct LambdaCtx { C* p0; A* p8; };
struct Result { void* value; };

struct Impl {
    void** vtable;
    LambdaCtx* m_functor;
    BSFixedString m_msg;
};

void Internal_CachedErrorMessageImpl_GetErrorMsg_4(Impl* self, BSFixedString& arMessage) throw()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(&QEmptyString_2_destroy_empty_2);
    }
    if (self->m_msg.m_data == DAT_1458d4170.m_data)
    {
        LambdaCtx* ctx = self->m_functor;
        ObjB* b = ctx->p8->p10;
        ObjD* d = ctx->p0->p0;
        void** vD = *(void***)d;
        void** vB = *(void***)b;
        Result r = ((Result (*)(ObjB*))vB[0x198 / 8])(b);
        ((void (*)(ObjD*, BSFixedString&, Result))vD[0x28 / 8])(d, self->m_msg, r);
    }
    arMessage = self->m_msg;
}
}   // namespace f4m_1413359c0

// @f4 0x141335a60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_896355432e47a86f66d44793c898b2fe> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141335a70 {
// Stand-in for the engine's interned string.  The members below are the ctor, the
// C-string assignment and the copy assignment (src: symbol map / RTTI).
struct BSFixedString {
    void BSFixedString_ctor_3(const char* text);
    void BSFixedString_op_shift_left(const char* text);
    BSFixedString& BSFixedString_op_assign(const BSFixedString& other);
    const char* data;
};

extern "C" {
extern BSFixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern char QEmptyString_2_destroy_empty_2;
extern const char DAT_142d90580[];
bool atexit_f(const void* callback);
}

int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

struct CachedErrorMessageImpl {
    void* vtable;
    uint64_t** saveIdPtr;
    BSFixedString message;
};

// Builds the cached "missing object" message on first use and copies it to the caller.
BSFixedString& Internal_CachedErrorMessageImpl_GetErrorMsg_5(CachedErrorMessageImpl* self, BSFixedString& out)
{
    uint32_t flags = DAT_1458d4178;
    if (!(flags & 1)) {
        DAT_1458d4178 = flags | 1;
        DAT_1458d4170.BSFixedString_ctor_3(DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty_2);
    }

    if (self->message.data == DAT_1458d4170.data) {
        char text[0x400];
        uint64_t saveId = **self->saveIdPtr;
        FormatTextBuffer(text, sizeof(text), DAT_142d90580, saveId);
        self->message.BSFixedString_op_shift_left(text);
    }
    return out.BSFixedString_op_assign(self->message);
}
}   // namespace f4m_141335a70

// @f4 0x141335b70
// GameScript::Internal::LOSDetectionEventData::LOSType   bgsgamescriptloseventhandler.cpp:183
namespace f4m_141335b80 {
// src: RTTI (GameScript::Internal::LOSDetectionEventData)
namespace GameScript {
namespace Internal {

class LOSDetectionEventData {
public:
    virtual int Internal_LOSDetectionEventData_LOSType();
};

}
}

// Virtual slot 2 of the event data vtable; always reports zero.
int GameScript::Internal::LOSDetectionEventData::Internal_LOSDetectionEventData_LOSType()
{
    return 0;
}
}   // namespace f4m_141335b80

// @f4 0x141335b80
// GameScript::Internal::LOSDirectEventData::LOSType   bgsgamescriptloseventhandler.cpp:232
namespace f4m_141335b90 {
// src: reasoned - constant getter
int Internal_LOSDirectEventData_LOSType()
{
    return 1;
}
}   // namespace f4m_141335b90

// @f4 0x141335b90
// GameScript::Internal::LOSEventData::Matches   bgsgamescriptloseventhandler.cpp:68
namespace f4m_141335ba0 {
// A value holder: the pointer at 0x10.  src: reasoned name
struct Holder {
    uint8_t pad000[0x10];
    void* value;  // 0x10
};

// The compared value record: its pointer first.  src: reasoned name
struct ValueRecord {
    void* value;  // 0x00
};

// Tells whether the holder holds the same pointer as the record.  src: reasoned name
bool Internal_LOSEventData_Matches(Holder* self, ValueRecord* other)
{
    return self->value == other->value;
}
}   // namespace f4m_141335ba0

// @f4 0x141335ba0
// GameScript::Internal::LOSEventData::Matches   bgsgamescriptloseventhandler.cpp:78
namespace f4m_141335bb0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};



unsigned char Internal_LOSEventData_Matches_2(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	unsigned __int64 v0 = apArg1->u0;
	if (apThis->u10 == v0)
	{
	if (apThis->u18 == auiArg2)
	{
	if (apThis->u20 == auiArg3)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_141335bb0

// @f4 0x141335bc0
// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141335bd0 {
struct BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_141335bd0

// @f4 0x141335c70
// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_141335c80 {
struct RefCounted {
    virtual void* Destroy(uint32_t flags) = 0;
    uint32_t refCount;
};

struct RefArray {
    RefCounted** data;
    uint32_t capacity;
    uint32_t pad_0c;
    BSTArrayBase base;
};

static inline void Release(RefCounted* object)
{
    if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
        object->Destroy(1);
}

// Removes a run of reference-counted elements from an array, releasing them.
void BSTArray_Remove(RefArray* array, uint32_t index, uint32_t count)
{
    if (count == array->base.size) {
        RefCounted** item = array->data;
        if (item) {
            if (array->base.size != 0) {
                for (uint64_t remaining = array->base.size; remaining != 0; ++item, --remaining)
                    Release(*item);
            }
            array->base.size = 0;
        }
    } else {
        RefCounted** item = array->data + index;
        if (count != 0) {
            for (uint64_t remaining = count; remaining != 0; ++item, --remaining)
                Release(*item);
        }
        array->base.MoveItems(array->data, index, index + count, array->base.size - index - count, 8);
        array->base.size -= count;
    }
}
}   // namespace f4m_141335c80

// @f4 0x141335d60
// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_141335d70 {
namespace GameScript {
namespace Internal {
class LOSEventData;
}
}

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
// src: PC_PDB_2019 0x141335d70
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace f4m_141335d70

// @f4 0x141335dd0
// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_141335de0 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void BSTArray_RemoveFast(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 BSTArray_RemoveFast_2(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::BSTArray_RemoveFast_2(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_141335de0

// @f4 0x141335e40
// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141335e50 {
struct _141335e50_Ref {
    void* vtbl;
    volatile long refCount;
    void Delete(int d) {
        typedef void (__fastcall *Fn)(void*, int);
        (*(Fn**)this)[0](this, d);
    }
};

struct _141335e50_Ptr {
    _141335e50_Ref* p;
    ~_141335e50_Ptr() {
        _141335e50_Ref* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Delete(1);
        }
    }
};

struct _141335e50_Arr {
    _141335e50_Ptr* data;
    uint32_t pad08;
    uint32_t cap;
    uint32_t size;

    // src: reasoned name
    void __fastcall RemoveRange(uint32_t idx, uint32_t count);
};

void __fastcall _141335e50_Arr::RemoveRange(uint32_t idx, uint32_t count) {
    uint32_t tail = size - idx - count;
    uint32_t moveCnt = count;
    if (tail < count) {
        moveCnt = tail;
    }
    _141335e50_Ptr* p = &data[idx];
    if (count) {
        uint64_t i = count;
        do {
            p->~_141335e50_Ptr();
            ++p;
            --i;
        } while (i);
    }
    ((BSTArrayBase*)&size)->MoveItems(data, idx, size - moveCnt, moveCnt, 8);
    size -= count;
}
}   // namespace f4m_141335e50

// @f4 0x141335f20
// std::_Func_impl<std::_Callable_obj<<lambda_5016f41b4f1d50c8770fe9bb9903028b>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141335f30 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90848;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_5016f41b4f1d50c8770fe9bb9903028b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_5016f41b_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90848;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_141335f30

// @f4 0x141335fb0
// std::_Func_impl<std::_Callable_obj<<lambda_ec6ecb629c93fc27821aca8c19ff1dfa>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,bool,TE   functional:239
namespace f4m_141335fc0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90808;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ec6ecb629c93fc27821aca8c19ff1dfa>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_ec6ecb62_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90808;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_141335fc0

// @f4 0x141336030
// std::_Func_impl<std::_Callable_obj<<lambda_5016f41b4f1d50c8770fe9bb9903028b>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141336040 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_5016f41b...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda5016f41bFuncImpl
{
    virtual Lambda5016f41bFuncImpl* _Copy(void* where) = 0;
    virtual Lambda5016f41bFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda5016f41bFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda5016f41bFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141336040

// @f4 0x141336090
// std::_Func_impl<std::_Callable_obj<<lambda_ec6ecb629c93fc27821aca8c19ff1dfa>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,bool,TE   functional:239
namespace f4m_1413360a0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ec6ecb62...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaec6ecb62FuncImpl
{
    virtual Lambdaec6ecb62FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaec6ecb62FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaec6ecb62FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaec6ecb62FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1413360a0

// @f4 0x1413360f0
// std::_Func_impl<std::_Callable_obj<<lambda_5016f41b4f1d50c8770fe9bb9903028b>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141336100 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_5016f41b_op_call(void*);

void std_Func_impl_Do_call(Object* apArg1)
{
    lambda_5016f41b_op_call(&apArg1->m8);
}
}   // namespace f4m_141336100

// @f4 0x141336100
// std::_Func_impl<std::_Callable_obj<<lambda_ec6ecb629c93fc27821aca8c19ff1dfa>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,bool,TE   functional:239
namespace f4m_141336110 {
void lambda_ec6ecb62_op_call(void*, void*, uint8_t, void*, void*);

void std_Func_impl_Do_call_2(void* apObj, void* apArg2, uint8_t* apFlag, void** apValue, void** apOut)
{
    lambda_ec6ecb62_op_call((uint8_t*)apObj + 8, apArg2, *apFlag, *apValue, *apOut);
}
}   // namespace f4m_141336110

// @f4 0x141336120
// std::_Callable_base<<lambda_5016f41b4f1d50c8770fe9bb9903028b>,0>::_Get   xrefwrap:326
namespace f4m_141336130 {
void* std_Callable_base_Get(void* value)
{
    return value;
}
}   // namespace f4m_141336130

// @f4 0x141336130
// std::_Callable_base<<lambda_5016f41b4f1d50c8770fe9bb9903028b>,0>::_Get   xrefwrap:321
namespace f4m_141336140 {
void* std_Callable_base_Get_2(void* value)
{
    return value;
}
}   // namespace f4m_141336140

// @f4 0x141336140
// std::_Callable_base<<lambda_ec6ecb629c93fc27821aca8c19ff1dfa>,0>::_Get   xrefwrap:326
namespace f4m_141336150 {
void* std_Callable_base_Get_3(void* value)
{
    return value;
}
}   // namespace f4m_141336150

// @f4 0x141336150
// std::_Callable_base<<lambda_ec6ecb629c93fc27821aca8c19ff1dfa>,0>::_Get   xrefwrap:321
namespace f4m_141336160 {
void* std_Callable_base_Get_4(void* value)
{
    return value;
}
}   // namespace f4m_141336160

// @f4 0x141336160
// std::_Func_impl<std::_Callable_obj<<lambda_5016f41b4f1d50c8770fe9bb9903028b>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141336170 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141336170

// @f4 0x141336170
// std::_Func_impl<std::_Callable_obj<<lambda_ec6ecb629c93fc27821aca8c19ff1dfa>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,bool,TE   functional:239
namespace f4m_141336180 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141336180

// @f4 0x141336180
// std::_Func_class<void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,bool,TESObjectREFR *,TESObjectREFR *,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:516
namespace f4m_141336190 {
class NiPointer {
public:
    bool std_Func_class_Local();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local()
{
    return pointer == this;
}
}   // namespace f4m_141336190

// @f4 0x141336190
// std::_Func_impl<std::_Callable_obj<<lambda_5016f41b4f1d50c8770fe9bb9903028b>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413361a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90848;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_5016f41b4f1d50c8770fe9bb9903028b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_5016f41b_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90848;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_1413361a0

// @f4 0x141336220
// std::_Func_impl<std::_Callable_obj<<lambda_ec6ecb629c93fc27821aca8c19ff1dfa>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,bool,TE   functional:239
namespace f4m_141336230 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90808;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ec6ecb629c93fc27821aca8c19ff1dfa>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_ec6ecb62_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90808;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_141336230

// @f4 0x1413362b0
// std::_Func_impl<std::_Callable_obj<<lambda_5016f41b4f1d50c8770fe9bb9903028b>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413362c0 {
// src: reasoned name

extern unsigned char DAT_14380f270[];

void* std_Func_impl_Target_type()
{
    return DAT_14380f270;
}
}   // namespace f4m_1413362c0

// @f4 0x1413362c0
// std::_Func_impl<std::_Callable_obj<<lambda_ec6ecb629c93fc27821aca8c19ff1dfa>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,bool,TE   functional:239
namespace f4m_1413362d0 {
// src: reasoned name

extern unsigned char DAT_14380f230[];

void* std_Func_impl_Target_type_2()
{
    return DAT_14380f230;
}
}   // namespace f4m_1413362d0

// @f4 0x1413362d0
// std::_Func_class<void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,bool,TESObjectREFR *,TESObjectREFR *,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_1413362e0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1413362e0

// @f4 0x141336300
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_5016f41b4f1d50c8770fe9bb9903028b>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_141336310 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141336310

// @f4 0x141336350
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_ec6ecb629c93fc27821aca8c19ff1dfa>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusi   bstscrapstlallocator.h:105
namespace f4m_141336360 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_2(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141336360

// @f4 0x1413363e0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_5016f41b4f1d50c8770fe9bb9903028b>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_1413363f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_1413363f0

// @f4 0x141336430
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_ec6ecb629c93fc27821aca8c19ff1dfa>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusi   bstscrapstlallocator.h:114
namespace f4m_141336440 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_2(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141336440

// @f4 0x142ad3940
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ad3950 {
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
}   // namespace f4m_142ad3950

// @f4 0x142ad3970
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ad3980 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ad3980

// @f4 0x142ad3980
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ad3990 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ad3990

// @f4 0x142ad3990
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ad39a0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ad39a0

// @f4 0x142ad39a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ad39b0 {
extern char destroy_MaxKeyValue_3;
void atexit_f(void *object);

void init_MaxKeyValue_3() { atexit_f(&destroy_MaxKeyValue_3); }
}   // namespace f4m_142ad39b0

// @f4 0x142ad39b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ad39c0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ad39c0

// @f4 0x142ad39d0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ad39e0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ad39e0

// @f4 0x142ad39f0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad3a00 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad3a00

// @f4 0x142ad3a00
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad3a10 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad3a10

// @f4 0x142ad3a20
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ad3a30 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ad3a30

// @f4 0x142ad3a40
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ad3a50 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ad3a50

// @f4 0x142ad3a60
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ad3a70 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ad3a70

// @f4 0x142ad3a80
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad3a90 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_3(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad3a90

// @f4 0x142ad3ab0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad3ac0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_3(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_3(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad3ac0

// @f4 0x142ad3ae0
// `anonymous namespace'::`dynamic initializer for 'sOnGainLOSEvent''   bgsgamescriptloseventhandler.cpp:19
namespace f4m_142ad3af0 {
class BSFixedString;
extern BSFixedString sOnGainLOSEvent_f;

void BSFixedString_ctor_3(BSFixedString* string, const char* value);
void destroy_sOnGainLOSEvent();
int atexit_f(void (*cleanup)());

void init_sOnGainLOSEvent()
{
    BSFixedString_ctor_3(&sOnGainLOSEvent_f, "OnGainLOS");
    atexit_f(destroy_sOnGainLOSEvent);
}
}   // namespace f4m_142ad3af0

// @f4 0x142ad3b10
// `anonymous namespace'::`dynamic initializer for 'sOnLostLOSEvent''   bgsgamescriptloseventhandler.cpp:20
namespace f4m_142ad3b20 {
class BSFixedString;
extern BSFixedString sOnLostLOSEvent_f;

void BSFixedString_ctor_3(BSFixedString* string, const char* value);
void destroy_sOnLostLOSEvent();
int atexit_f(void (*cleanup)());

void init_sOnLostLOSEvent()
{
    BSFixedString_ctor_3(&sOnLostLOSEvent_f, "OnLostLOS");
    atexit_f(destroy_sOnLostLOSEvent);
}
}   // namespace f4m_142ad3b20

// @f4 0x142ad3b40
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad3b50 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;

void BSFixedString_ctor_3(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_3(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad3b50

// @f4 0x142ad3b70
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad3b80 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;

void BSFixedString_ctor_3(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_3(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad3b80

// @f4 0x142ad3ba0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad3bb0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_3(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_3(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad3bb0

// @f4 0x142ad3bd0
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142ad3be0 {
class BSFixedString;
extern BSFixedString sUserFlagConditional_f;

void BSFixedString_ctor_3(BSFixedString* string, const char* value);
void ScriptShared_destroy_sUserFlagConditional();
int atexit_f(void (*cleanup)());

void ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor_3(&sUserFlagConditional_f, "conditional");
    atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142ad3be0

// @f4 0x142ad3c00
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad3c10 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adce74;
extern float DAT_145adce78;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adce74 = fBS2HkScaleSC_f;
	DAT_145adce78 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad3c10

// @f4 0x142ad3c30
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad3c40 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adce64;
extern float DAT_145adce68;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adce64 = fHk2BSScaleSC;
	DAT_145adce68 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad3c40

// @f4 0x142bf7650
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf7660 {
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
}   // namespace f4m_142bf7660

// @f4 0x142bf76b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf76c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf76c0

// @f4 0x142bf76c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf76d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf76d0

// @f4 0x142bf76d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bf76e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bf76e0

// @f4 0x142bf76e0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf76f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf76f0

// @f4 0x142bf76f0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf7700 {
void BSFixedString_dtor(void* object);
extern char sEmptyStateNameC_f;

void BSScript_Constants_destroy_sEmptyStateNameC()
{
    BSFixedString_dtor(&sEmptyStateNameC_f);
}
}   // namespace f4m_142bf7700

// @f4 0x142bf7700
// `anonymous namespace'::`dynamic atexit destructor for 'sOnGainLOSEvent''
namespace f4m_142bf7710 {
class BSFixedString;
extern BSFixedString sOnGainLOSEvent_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING destroy_sOnGainLOSEvent destroys the static string. The paired initializer constructs the "OnGainLOS" fixed string.
void DestroyOnGainLOSString()
{
    BSFixedString_dtor(&sOnGainLOSEvent_f);
}
}   // namespace f4m_142bf7710

// @f4 0x142bf7710
// `anonymous namespace'::`dynamic atexit destructor for 'sOnLostLOSEvent''
namespace f4m_142bf7720 {
class BSFixedString;
extern BSFixedString sOnLostLOSEvent_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING destroy_sOnLostLOSEvent destroys the static string. The paired initializer constructs the "OnLostLOS" fixed string.
void DestroyOnLostLOSString()
{
    BSFixedString_dtor(&sOnLostLOSEvent_f);
}
}   // namespace f4m_142bf7720

// @f4 0x142bf7720
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf7730 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by BSScript_Constants_destroy_sSelfVarNameC.
void BSScript_Constants_destroy_sSelfVarNameC()
{
    BSFixedString_dtor(&sSelfVarNameC_f);
}
}   // namespace f4m_142bf7730

// @f4 0x142bf7730
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf7740 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by BSScript_Constants_destroy_sStateVarNameC.
void BSScript_Constants_destroy_sStateVarNameC()
{
    BSFixedString_dtor(&sStateVarNameC_f);
}
}   // namespace f4m_142bf7740

// @f4 0x142bf7740
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf7750 {
void BSFixedString_dtor(void* object);
extern char sUngroupedPropertyGroupNameC_f;

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC()
{
    BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f);
}
}   // namespace f4m_142bf7750

// @f4 0x142bf7750
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bf7760 {
class BSFixedString;
extern BSFixedString sUserFlagConditional_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "conditional" is the initial value of the static released by ScriptShared_destroy_sUserFlagConditional.
void ScriptShared_destroy_sUserFlagConditional()
{
    BSFixedString_dtor(&sUserFlagConditional_f);
}
}   // namespace f4m_142bf7760
