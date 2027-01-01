#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "Setting.h"
#include "BSFixedString.h"
#include <string.h>
#include <new>
#include <stdlib.h>

// @f4 0x141336900
// GameScript::MenuEventHandler::DropAllRunningData   bgsgamescriptmenueventhandler.cpp:301
namespace f4m_141336910 {
extern __declspec(thread) int etMemContextS;

extern unsigned char BSTScatterTableKernel_NoOpFunctor[];

void BSSpinLock_Lock(__int64, int);
void BSTScatterTableBase_KillTable(void*, void*, uint8_t);
void BSTArray_Clear(void*, uint8_t);

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock((__int64)lock, 0); }
    ~AutoLock() { if (lock) lock->Unlock(); }
};

struct MenuEventHandler {
    uint8_t pad0[0x28];
    BSSpinLock MenuOpenCloseLock;
    uint8_t pad30[0x30];
    BSSpinLock LooksMenuEventLock;
    uint8_t pad68[0x18];
    BSSpinLock TutorialEventLock;
    uint8_t pad88[0x30];

    void GameScript_MenuEventHandler_DropAllRunningData();
};

void MenuEventHandler::GameScript_MenuEventHandler_DropAllRunningData()
{
    ContextGuard guard(0x12);
    AutoLock lock1(&MenuOpenCloseLock);
    BSTScatterTableBase_KillTable((uint8_t*)this + 0x38, BSTScatterTableKernel_NoOpFunctor, 0);
    AutoLock lock2(&LooksMenuEventLock);
    BSTArray_Clear((uint8_t*)this + 0x68, 1);
    AutoLock lock3(&TutorialEventLock);
    BSTScatterTableBase_KillTable((uint8_t*)this + 0x90, BSTScatterTableKernel_NoOpFunctor, 0);
}
}   // namespace f4m_141336910

// @f4 0x141336a30
// GameScript::MenuEventHandler::SaveGame   bgsgamescriptmenueventhandler.cpp:321
namespace f4m_141336a40 {
// GameScript::MenuEventHandler::SaveGame: saves the menu open/close map and the tutorial map with GameScript::SaveMap
// (0x14133c370; key and value saver lambdas) and the Looks menu listener array (count, then the out-of-line listener
// lambda 0x1413389f0 per element), each under its own lock in the script memory context. No exception frame in the
// game: builds without /EHsc. BSStorage::SaveData takes its value by value; closures are named locals declared
// value saver, bResult, listener saver, key saver (the order fixes the entry store order).

enum MEM_CONTEXT { kScriptContext = 0x12 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;
// src: PC_PDB_2019 (AutoMemContext)
class AutoMemContext {
    MEM_CONTEXT previous;
public:
    AutoMemContext(MEM_CONTEXT value) {
        previous = etMemContextS;
        etMemContextS = value;
    }
    ~AutoMemContext() { etMemContextS = previous; }
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject) {
        if (pObject)
            pObject->IncRef();
    }
    ~BSTSmartPointer();
    T* pObject;
};

template<class T> class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* p) : pItem(p) {}
    bool operator!=(const BSTArrayIterator& rhs) const { return pItem != rhs.pItem; }
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    T* pItem;
};

template<class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    bool empty() const { return size == 0; }
    iterator begin() const { return iterator(empty() ? 0 : static_cast<T*>(this->data)); }
    iterator end() const { return iterator(empty() ? 0 : static_cast<T*>(this->data) + size); }
};

namespace BSContainer {
template <class Container, class Functor>
ForEachResult ForEach(Container& arContainer, Functor& arFunctor) {
    ForEachResult eResult = kContinue;
    for (typename Container::iterator it = arContainer.begin(), itEnd = arContainer.end(); it != itEnd; ++it) {
        eResult = arFunctor(*it);
        if (eResult != kContinue)
            break;
    }
    return eResult;
}
}

namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
struct StreamBuffer {
    char* pBuffer;
    unsigned __int64 uiSize;
    char* pCurrent;
};
}

// src: PC_PDB_2019 (class BSStorage, 0x20: BSIntrusiveRefCounted base at +8, upStreamBuffer +0x10, UseStreamBuffer +0x18)
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const char* apBytes) = 0;

    template <class T>
    BSStorageDefs::ErrorCode SaveData(T aData) {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && pStreamBuffer) {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pBuffer = pStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pCurrent) = aData;
                pBuffer->pCurrent += sizeof(T);
            }
        } else {
            eResult = Write(sizeof(T), reinterpret_cast<const char*>(&aData));
        }
        return eResult;
    }

    volatile unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* pStreamBuffer;
    bool UseStreamBuffer;
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);
};

// BSTHashMap<K, V, BSTDefaultScatterTable>: 8-byte head, then the scatter table (capacity +0x0c, free +0x10,
// entries +0x28; entry = key, value, pNext)
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };
    static bool IsEndOrValid(const Entry* p, const Entry* e) { return p >= e || p->pNext != 0; }
    unsigned int size() const { return uiCapacity - uiFree; }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor) const {
        const Entry* pCurrent = 0;
        const Entry* pEnd = 0;
        if (pEntries) {
            pCurrent = pEntries;
            pEnd = pEntries + uiCapacity;
            while (!IsEndOrValid(pCurrent, pEnd))
                ++pCurrent;
        }
        const Entry* pStop = pEntries ? pEntries + uiCapacity : 0;
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (pCurrent != pStop && eResult == BSContainer::kContinue) {
            eResult = arFunctor(pCurrent->key, pCurrent->value);
            do {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
        }
        return eResult;
    }

    unsigned __int64 uiHead;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const Entry* pSentinel;
    unsigned __int64 uiAllocPad;
    Entry* pEntries;
};

class BSFixedString { public: void* pData; };

namespace BSScript {
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
class IVirtualMachine;
class Object {
public:
    void IncRef();
    void DecRef();
};
}

namespace GameScript {
namespace Internal {
class EventRegistrationObjectList;
}

class MenuEventHandler {
public:
    typedef BSTHashMap<BSFixedString, BSTSmartPointer<Internal::EventRegistrationObjectList> > RegistrationMap;
    bool SaveGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) const;
private:
    uint64_t pad00[4];
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    mutable BSSpinLock MenuOpenCloseLock;
    RegistrationMap MenuOpenCloseEvents;
    mutable BSSpinLock LooksMenuEventLock;
    BSTArray<BSTSmartPointer<BSScript::Object> > LooksMenuEventListeners;
    mutable BSSpinLock TutorialEventLock;
    RegistrationMap TutorialEventListeners;
};

// SaveMap's key-saver lambda (no captures) and value-saver lambda ([&arStorage])
struct KeySaver_141336a40 {
};
struct ValueSaver_141336a40 {
    BSStorage& rStorage;
};
// GameScript::SaveMap<BSFixedString, Internal::EventRegistrationObjectList, <lambda_8714...>, <lambda_68cc...> > (0x14133c370)
bool GameScript_SaveMap(const MenuEventHandler::RegistrationMap& arMap, const KeySaver_141336a40& arKeySaver, const ValueSaver_141336a40& arValueSaver, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage);

// the Looks menu listener lambda: [&bResult, &arStorage, &aSaveLoadInterface]; operator() out of line (0x1413389f0)
struct ListenerSaver_141336a40 {
    bool& rbResult;
    BSStorage& rStorage;
    const BSScript::IVMSaveLoadInterface& rSaveLoadInterface;
    BSContainer::ForEachResult lambda_dab78333_op_call(BSTSmartPointer<BSScript::Object> aspObject) const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Object>& aspObject) const {
        return lambda_dab78333_op_call(aspObject);
    }
};
}

// src: PC_PDB_2019 0x141336a40
bool GameScript::MenuEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) const {
    AutoMemContext kContext(kScriptContext);
    ValueSaver_141336a40 kValueSaver = { arStorage };
    bool bResult = true;
    ListenerSaver_141336a40 kListenerSaver = { bResult, arStorage, aSaveLoadInterface };
    KeySaver_141336a40 kKeySaver;
    {
        BSAutoLock<BSSpinLock> kLocker(MenuOpenCloseLock);
        bResult = GameScript_SaveMap(MenuOpenCloseEvents, kKeySaver, kValueSaver, aSaveLoadInterface, aHandleReaderWriter, arStorage);
    }
    {
        BSAutoLock<BSSpinLock> kLocker(LooksMenuEventLock);
        bResult = bResult && arStorage.SaveData(LooksMenuEventListeners.size) == BSStorageDefs::kSuccess;
        if (bResult)
            BSContainer::ForEach(LooksMenuEventListeners, kListenerSaver);
    }
    {
        BSAutoLock<BSSpinLock> kLocker(TutorialEventLock);
        bResult = GameScript_SaveMap(TutorialEventListeners, kKeySaver, kValueSaver, aSaveLoadInterface, aHandleReaderWriter, arStorage);
    }
    return bResult;
}
}   // namespace f4m_141336a40

// @f4 0x141336c90
// GameScript::MenuEventHandler::LoadGame   bgsgamescriptmenueventhandler.cpp:403
namespace f4m_141336ca0 {
// Loads the three registration lists of a script event owner from a save, each under its own lock; older saves
// keep fewer lists.

class Unknown141336ca0Object;

int BSScript_Object_DecRef(Unknown141336ca0Object* object);
void BSScript_Object_dtor(Unknown141336ca0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Holds a reference to an Unknown141336ca0Object.
class Unknown141336ca0Ref {
public:
    ~Unknown141336ca0Ref()
    {
        Unknown141336ca0Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown141336ca0Object* object;
};

// A BSTArray of references.
struct Unknown141336ca0RefArray
{
    Unknown141336ca0RefArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Unknown141336ca0RefArray()
    {
        Clear();
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    void Clear()
    {
        if (allocator.data) {
            DestroyItems();
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void DestroyItems()
    {
        uint32_t count = base.size;
        Unknown141336ca0Ref* items = static_cast<Unknown141336ca0Ref*>(allocator.data);
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~Unknown141336ca0Ref();
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear(Unknown141336ca0RefArray* array, bool release);

class Unknown141336ca0HandleSource;
class Unknown141336ca0Argument;
class Unknown141336ca0Storage;
class Unknown141336ca0Extra;

// The stream the table loaders read the registration keys from.
struct Unknown141336ca0KeyReader
{
    Unknown141336ca0Storage* storage;
};

// A hash table of registrations.
struct Unknown141336ca0Table
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk18;
    uint64_t unk20;
    void* entries;
};

bool GameScript_LoadMap(Unknown141336ca0Table* table, Unknown141336ca0KeyReader* reader, Unknown141336ca0HandleSource* handles,
                   Unknown141336ca0Argument* argument, Unknown141336ca0Storage* storage, Unknown141336ca0Extra* extra);
bool GameScript_LoadGameHelper_LoadListeners(Unknown141336ca0HandleSource* handles, Unknown141336ca0Storage* storage, Unknown141336ca0RefArray* array,
                   Unknown141336ca0Extra* extra);

// Holds a spin lock for its lifetime.
struct Unknown141336ca0Locker
{
    Unknown141336ca0Locker(BSSpinLock* target) : lock(target) { lock->Lock(); }
    ~Unknown141336ca0Locker()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// Files the thread's allocations under another memory context while it lives.
struct Unknown141336ca0ContextScope
{
    Unknown141336ca0ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown141336ca0ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class Unknown141336ca0Owner
{
public:
    bool GameScript_MenuEventHandler_LoadGame(Unknown141336ca0HandleSource* handles, Unknown141336ca0Argument* argument, Unknown141336ca0Storage* storage,
                       uint16_t version, Unknown141336ca0Extra* extra);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    BSSpinLock firstLock;
    Unknown141336ca0Table firstTable;
    BSSpinLock listLock;
    Unknown141336ca0RefArray list;
    BSSpinLock secondLock;
    Unknown141336ca0Table secondTable;
};

bool Unknown141336ca0Owner::GameScript_MenuEventHandler_LoadGame(Unknown141336ca0HandleSource* handles, Unknown141336ca0Argument* argument, Unknown141336ca0Storage* storage,
                                          uint16_t version, Unknown141336ca0Extra* extra)
{
    Unknown141336ca0ContextScope context(18);
    Unknown141336ca0KeyReader reader = { storage };
    bool success;
    {
        Unknown141336ca0Locker lock(&firstLock);
        success = GameScript_LoadMap(&firstTable, &reader, handles, argument, storage, extra);
    }
    Unknown141336ca0Locker lock(&listLock);
    BSTArray_Clear(&list, true);
    if (version >= 6) {
        success = success && GameScript_LoadGameHelper_LoadListeners(handles, storage, &list, extra);
    }
    if (version >= 8) {
        if (version >= 10) {
            Unknown141336ca0Locker secondTableLock(&secondLock);
            success = GameScript_LoadMap(&secondTable, &reader, handles, argument, storage, extra);
        } else {
            Unknown141336ca0RefArray discarded;
            success = success && GameScript_LoadGameHelper_LoadListeners(handles, storage, &discarded, extra);
        }
    }
    return success;
}
}   // namespace f4m_141336ca0

// @f4 0x141337000
// GameScript::MenuEventHandler::UnregisterForMenuOpenCloseEvent   bgsgamescriptmenueventhandler.cpp:461
namespace f4m_141337010 {
extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope_141337010 {
    explicit MemoryContextScope_141337010(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope_141337010() { etMemContextS = saved; }
    uint32_t saved;
};

class BSFixedString;
namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr_141337010;

struct Table_141337010 {
    void GameScript_GetFromMapCallAndClear(const BSFixedString& a_name, void* const& a_object);
};

namespace GameScript {
class MenuEventHandler {
public:
    void UnregisterForMenuOpenCloseEvent(const ObjectPtr_141337010& apObject, const BSFixedString& arMenuName);

    uint8_t unk00[0x28];
    BSSpinLock menuLock;   // +0x28
    Table_141337010 menuOpenCloseRegs;   // +0x30
};
}

// src: PC_PDB_2019 0x141337010
// When the object is set: removes its registration for that name, under the lock, with the memory context set to 0x12.
void GameScript::MenuEventHandler::UnregisterForMenuOpenCloseEvent(const ObjectPtr_141337010& apObject, const BSFixedString& arMenuName)
{
    if (apObject.ptr) {
        MemoryContextScope_141337010 context(0x12);
        BSAutoLock<BSSpinLock> guard(menuLock);
        void* object = const_cast<ObjectPtr_141337010*>(&apObject);
        menuOpenCloseRegs.GameScript_GetFromMapCallAndClear(arMenuName, object);
    }
}
}   // namespace f4m_141337010

// @f4 0x1413371b0
// GameScript::MenuEventHandler::RegisterForLooksMenuEvent   bgsgamescriptmenueventhandler.cpp:567
namespace f4m_1413371c0 {
// src: PC_PDB_2019 0x1413371c0
// Adds a script object to the looks-menu listener array under the listener
// lock, with the thread's temporary heap selected for the allocation.

// The thread's current temporary-heap id (a thread-local word).
extern __declspec(thread) uint32_t etMemContextS;

namespace BSScript
{
    class Object;
}

// Private stand-ins until include/ has these types (Q5).

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount): the pointer policy that
// keeps the pointee's own reference count.
struct BSTSmartPointerIntrusiveRefCount
{
    static void AddRef(BSScript::Object* apObject);
    static void Release(BSScript::Object* apObject);
};

// src: PC_PDB_2019 (BSTSmartPointer): a strong pointer to a reference-counted object.
template <class T, class TRefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PC_PDB_2019 (BSTArray): the engine's dynamic array of one element type.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem);
};

namespace GameScript
{
    typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> MenuEventObjectPtr;

    // src: PC_PDB_2019 (GameScript::MenuEventHandler)
    class MenuEventHandler
    {
    public:
        void RegisterForLooksMenuEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject);

        uint8_t pad0[0x60];
        BSSpinLock LooksMenuEventLock;                                               // 0x60
        BSTArray<MenuEventObjectPtr, BSTArrayHeapAllocator> LooksMenuEventListeners; // 0x68
    };
}

// A spin-lock guard: locks the lock on construction and unlocks it on
// destruction.
class AutoLock
{
public:
    explicit AutoLock(BSSpinLock& arLock) : pLock(&arLock) { pLock->Lock(); }
    ~AutoLock()
    {
        if (pLock)
            pLock->Unlock();
    }

private:
    BSSpinLock* pLock;
};

// Selects the thread's temporary heap for the duration of a scope; the
// previous heap id is put back when the scope ends.
struct ScrapHeapScope
{
    explicit ScrapHeapScope(uint32_t aHeapID) : m_savedHeapID(etMemContextS)
    {
        etMemContextS = aHeapID;
    }
    ~ScrapHeapScope() { etMemContextS = m_savedHeapID; }

    uint32_t m_savedHeapID;
};

void GameScript::MenuEventHandler::RegisterForLooksMenuEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject)
{
    if (!apObject.pPtr)
        return;

    ScrapHeapScope heapScope(0x12);
    AutoLock lock(LooksMenuEventLock);
    LooksMenuEventListeners.Add(apObject);
}
}   // namespace f4m_1413371c0

// @f4 0x141337410
// GameScript::MenuEventHandler::UnregisterForTutorialEvent   bgsgamescriptmenueventhandler.cpp:616
namespace f4m_141337420 {
extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope_141337420 {
    explicit MemoryContextScope_141337420(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope_141337420() { etMemContextS = saved; }
    uint32_t saved;
};

class BSFixedString;
namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr_141337420;

struct Table_141337420 {
    void GameScript_GetFromMapCallAndClear_2(const BSFixedString& a_name, void* const& a_object);
};

namespace GameScript {
class MenuEventHandler {
public:
    void UnregisterForTutorialEvent(const ObjectPtr_141337420& apObject, const BSFixedString& arEventName);

    uint8_t unk00[0x80];
    BSSpinLock tutorialLock;   // +0x80
    Table_141337420 tutorialRegs;   // +0x88
};
}

// src: PC_PDB_2019 0x141337420
// When the object is set: removes its registration for that name, under the lock, with the memory context set to 0x12.
void GameScript::MenuEventHandler::UnregisterForTutorialEvent(const ObjectPtr_141337420& apObject, const BSFixedString& arEventName)
{
    if (apObject.ptr) {
        MemoryContextScope_141337420 context(0x12);
        BSAutoLock<BSSpinLock> guard(tutorialLock);
        void* object = const_cast<ObjectPtr_141337420*>(&apObject);
        tutorialRegs.GameScript_GetFromMapCallAndClear_2(arEventName, object);
    }
}
}   // namespace f4m_141337420

// @f4 0x1413375f0
// GameScript::MenuEventHandler::ProcessEvent   bgsgamescriptmenueventhandler.cpp:498
namespace f4m_141337600 {
// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under one memory context.
struct Unknown141337600ContextScope {
    explicit Unknown141337600ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown141337600ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// Sent when a menu opens or closes.  src: PC_PDB_2019 (MenuOpenCloseEvent)
class MenuOpenCloseEvent {
public:
    BSFixedString MenuName;
    bool bOpening;
};

class LooksMenuEvent;
class TutorialEvent;

// The singleton bases.  src: RTTI (BSTSingletonSDM, BSTSingletonSDMBase, BSTSDMTraits, BSTSingletonSDMOpStaticBuffer)
template <class T>
struct BSTSingletonSDMOpStaticBuffer {
};

template <class T, class Op>
struct BSTSDMTraits {
};

template <class Traits, class Op>
struct BSTSingletonSDMBase : Traits, Op {
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> >, Op<T> > {
};

namespace BSScript {
class IVirtualMachine;
}

// A BSTHashMap<BSFixedString, BSTSmartPointer<EventRegistrationObjectList> >.  src: PC_PDB_2019 (BSTScatterTable layout)
struct Unknown141337600RegistrationMap {
    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    void* sentinel;
    void* unk20;
    void* entries;
};

// A BSTArray of script object pointers on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown141337600ObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

namespace GameScript {

class MenuEventHandler;

// What the lambda handed to GetFromMapCallAndClear captures: the handler, the menu's name and whether it opens.
struct Unknown141337600Captures {
    MenuEventHandler* pHandler;
    const BSFixedString* pMenuName;
    const bool* pOpening;
};

// GameScript::GetFromMapCallAndClear<BSFixedString, Internal::EventRegistrationObjectList, lambda>.
// src: PC_PDB_2019 0x14133b600
void GameScript_GetFromMapCallAndClear_3(Unknown141337600RegistrationMap& arMap, const BSFixedString& arKeyToFind, const Unknown141337600Captures& aFunctor);

// Sends menu, looks menu and tutorial events to the scripts registered for them.  src: PC_PDB_2019 (GameScript::MenuEventHandler)
class MenuEventHandler : public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<LooksMenuEvent>,
                         public BSTEventSink<TutorialEvent>,
                         public BSTSingletonSDM<MenuEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent& arEvt, BSTEventSource<MenuOpenCloseEvent>*);

    BSScript::IVirtualMachine* pVM;
    BSSpinLock MenuOpenCloseLock;
    Unknown141337600RegistrationMap MenuOpenCloseEvents;
    BSSpinLock LooksMenuEventLock;
    Unknown141337600ObjectArray LooksMenuEventListeners;
    BSSpinLock TutorialEventLock;
    Unknown141337600RegistrationMap TutorialEventListeners;
};

static_assert(sizeof(MenuEventHandler) == 184, "MenuEventHandler");

// Sends the menu event to the scripts registered for this menu.  src: PC_PDB_2019 0x141337600
BSEventNotifyControl MenuEventHandler::ProcessEvent(const MenuOpenCloseEvent& arEvt, BSTEventSource<MenuOpenCloseEvent>*)
{
    Unknown141337600ContextScope scope(0x12);
    bool bOpening = arEvt.bOpening;
    Unknown141337600Captures captures = { this, &arEvt.MenuName, &bOpening };
    BSAutoLock<BSSpinLock> lock(MenuOpenCloseLock);
    GameScript_GetFromMapCallAndClear_3(MenuOpenCloseEvents, arEvt.MenuName, captures);
    return BSEventNotify_Continue;
}

}
}   // namespace f4m_141337600

// @f4 0x1413376b0
// GameScript::MenuEventHandler::ProcessEvent   bgsgamescriptmenueventhandler.cpp:521
namespace f4m_1413376c0 {
// Visits every registered object under the owner's lock until the visitor asks to stop.

class Unknown1413376c0Object;
class Unknown1413376c0Arg;

void BSScript_Object_IncRef(Unknown1413376c0Object* object);
int BSScript_Object_DecRef(Unknown1413376c0Object* object);
void BSScript_Object_dtor(Unknown1413376c0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413376c0Object.
class Unknown1413376c0Ref {
public:
    Unknown1413376c0Ref(const Unknown1413376c0Ref& other) : object(other.object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413376c0Ref()
    {
        Unknown1413376c0Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413376c0Object* object;
};

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock& a_lock) :
        lock(&a_lock)
    {
        lock->Lock();
    }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A position in a BSTArray of object references.
struct Unknown1413376c0Iterator
{
    explicit Unknown1413376c0Iterator(Unknown1413376c0Ref* item) : item(item) {}
    Unknown1413376c0Iterator(const Unknown1413376c0Iterator& other) : item(other.item) {}
    ~Unknown1413376c0Iterator() {}

    bool operator!=(const Unknown1413376c0Iterator& other) const { return item != other.item; }
    Unknown1413376c0Iterator& operator++() { ++item; return *this; }
    Unknown1413376c0Ref& operator*() const { return *item; }

    Unknown1413376c0Ref* item;
};

// A BSTArray of object references.
struct Unknown1413376c0RefArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Unknown1413376c0Ref* begin()
    {
        Unknown1413376c0Ref* first = 0;
        if (size) {
            first = static_cast<Unknown1413376c0Ref*>(data);
        }
        return first;
    }
    Unknown1413376c0Ref* end()
    {
        if (!size) {
            return 0;
        }
        return static_cast<Unknown1413376c0Ref*>(data) + size;
    }
};

class Unknown1413376c0Owner;

// The visitor applied to each object.
struct Unknown1413376c0Visitor
{
    int lambda_fa07bce2_op_call(Unknown1413376c0Ref object);

    Unknown1413376c0Owner* owner;
    Unknown1413376c0Arg* argument;
};

// Applies the visitor to each object from first to the end of the array until it asks to stop.
inline void VisitObjects(Unknown1413376c0Iterator first, Unknown1413376c0RefArray& objects, Unknown1413376c0Visitor& visitor)
{
    Unknown1413376c0Ref* last = objects.end();
    for (; first != Unknown1413376c0Iterator(last); ++first) {
        if (visitor.lambda_fa07bce2_op_call(*first) != 1) {
            break;
        }
    }
}

class Unknown1413376c0Base0
{
public:
    virtual ~Unknown1413376c0Base0();
};

class Unknown1413376c0Base1
{
public:
    virtual int GameScript_MenuEventHandler_ProcessEvent(Unknown1413376c0Arg* argument) = 0;
};

class Unknown1413376c0Owner : public Unknown1413376c0Base0, public Unknown1413376c0Base1
{
public:
    int GameScript_MenuEventHandler_ProcessEvent(Unknown1413376c0Arg* argument);

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    BSSpinLock lock;
    Unknown1413376c0RefArray objects;
};

int Unknown1413376c0Owner::GameScript_MenuEventHandler_ProcessEvent(Unknown1413376c0Arg* argument)
{
    BSAutoLock guard(lock);
    Unknown1413376c0Visitor visitor = { this, argument };
    VisitObjects(Unknown1413376c0Iterator(objects.begin()), objects, visitor);
    return 0;
}
}   // namespace f4m_1413376c0

// @f4 0x141337850
// GameScript::MenuEventHandler::DumpEventInformationToLog   bgsgamescriptmenueventhandler.cpp:646
namespace f4m_141337860 {
// GameScript::MenuEventHandler::DumpEventInformationToLog: builds the indented line prefix ("%s\t") and logs the
// handler line (kInfo), then under each lock dumps the menu open/close registrations, the looks-menu listeners whose
// handle is aObject (and whose type is aScriptName, if given), and the tutorial registrations.
// Port of LOSEventHandler::DumpEventInformationToLog 0x141330eb0 (same file family). No exception frame: no /EHsc.
// Q14: the two CachedErrorMessageImpl<lambda_...> vtables (0x142d90b70, 0x142d90b88) cannot bind by name (VC2012 lambda
// hashes depend on the source path), so a novtable stand-in installs extern DAT_<vtable> as the vptr (user OK 2026-12-03).
// The registration-map walks BSTScatterTableBase_ForEachImpl / BSTScatterTableBase_ForEachImpl_2 are lambda instantiations with no symbol: placeholders.

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    unsigned int QLength() const;

    BSStringPool::Entry* pData;
};

class FixedLengthMemoryManagementPol;

// src: PC_PDB_2019 (BSStringT<char,64,FixedLengthMemoryManagementPol>: 64-byte buffer, pString +0x40, length/max +0x48)
template <class T, int SIZE, class Pol>
class BSStringT {
public:
    BSStringT() : pString(0), uiLength(0), uiMaxLength(0) {}
    int SPrintF(const char* apFormat, ...);
    const T* c_str() const { return pString ? pString : ""; }

    T Buffer[SIZE];
    T* pString;
    unsigned short uiLength;
    unsigned short uiMaxLength;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* ptr;
public:
    T* operator->() const { return ptr; }
    T& operator*() const { return *ptr; }
    operator bool() const { return ptr != 0; }
};

template <class T>
class BSTArrayConstIterator {
    const T* current;
public:
    explicit BSTArrayConstIterator(const T* p) : current(p) {}
    bool operator!=(const BSTArrayConstIterator& rhs) const { return current != rhs.current; }
    const T& operator*() const { return *current; }
    BSTArrayConstIterator& operator++() { ++current; return *this; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    bool empty() const { return size == 0; }
    const_iterator begin() const {
        return const_iterator(empty() ? 0 : static_cast<const T*>(this->data));
    }
    const_iterator end() const {
        return const_iterator(empty() ? 0 : static_cast<const T*>(this->data) + size);
    }
};

namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};
}

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };

    template <class T>
    void PostError(const T& arFunctor, Severity aeSeverity) {
        PostCachedError(Internal::CachedErrorMessageImpl<T>(arFunctor), aeSeverity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& arError, Severity aeSeverity);
};

class IVirtualMachine;

class Object {
public:
    unsigned __int64 GetHandle() const;
};

bool IsTypeOrParentType(const BSFixedString& aTypeName, const Object& aObject);
}

extern const void* const DAT_142d90b70[];   // vtable of CachedErrorMessageImpl<lambda_cf9010abb7164ecb03472e086f8f8daa>
extern const void* const DAT_142d90b88[];   // vtable of CachedErrorMessageImpl<lambda_911f8ecd3382cb7f1385e89dbf10f842>

class MenuOpenCloseEvent;
class LooksMenuEvent;
class TutorialEvent;
class BSTSingletonSDMOpStaticBuffer;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T, class Buffer>
class BSTSingletonSDM {
    char cPad;
};

namespace GameScript {
class MenuEventHandler;

// the [aObject, &aScriptName, &arLogger, &indentedPrefix] closures of the two registration-map walks
struct RegistrationLogClosure_141337860 {
    unsigned __int64 aObject;
    const BSFixedString& aScriptName;
    BSScript::ErrorLogger& arLogger;
    const BSStringT<char, 64, FixedLengthMemoryManagementPol>& indentedPrefix;
};

namespace Internal {
class EventRegistrationObjectList;

// BSTHashMap<BSFixedString, BSTSmartPointer<EventRegistrationObjectList>>: an 8-byte head, then the scatter table
struct BSTScatterTableHead_141337860 {
    unsigned __int64 uiHead;
};

class RegistrationTable_141337860 {
public:
    void BSTScatterTableBase_ForEachImpl(const RegistrationLogClosure_141337860& arFunctor) const;   // ForEach with the menu open/close lambda
    void BSTScatterTableBase_ForEachImpl_2(const RegistrationLogClosure_141337860& arFunctor) const;   // ForEach with the tutorial lambda
private:
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const void* pSentinel;
    unsigned __int64 uiAllocPad;
    void* pEntries;
};

class RegistrationMap : public BSTScatterTableHead_141337860, public RegistrationTable_141337860 {
};
}

// the first log lambda's closure: [apLinePrefix]
struct DumpEventInformationClosure_141337860 {
    const char* apLinePrefix;
    static const void* const* Vtable() { return DAT_142d90b70; }
};

// the looks-menu listener lambda's closure: [&indentedPrefix, &spObject]
struct LooksMenuListenerClosure_141337860 {
    const BSStringT<char, 64, FixedLengthMemoryManagementPol>& indentedPrefix;
    const BSTSmartPointer<BSScript::Object>& spObject;
    static const void* const* Vtable() { return DAT_142d90b88; }
};

class MenuEventHandler : public BSTEventSink<MenuOpenCloseEvent>, public BSTEventSink<LooksMenuEvent>, public BSTEventSink<TutorialEvent>,
                         public BSTSingletonSDM<MenuEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    void DumpEventInformationToLog(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
private:
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;                    // 20
    mutable BSSpinLock MenuOpenCloseLock;                              // 28
    Internal::RegistrationMap MenuOpenCloseEvents;                     // 30
    mutable BSSpinLock LooksMenuEventLock;                             // 60
    BSTArray<BSTSmartPointer<BSScript::Object> > LooksMenuEventListeners;   // 68
    mutable BSSpinLock TutorialEventLock;                              // 80
    Internal::RegistrationMap TutorialEventListeners;                  // 88
};
}

// src: PC_PDB_2019 0x141337860
void GameScript::MenuEventHandler::DumpEventInformationToLog(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const {
    BSStringT<char, 64, FixedLengthMemoryManagementPol> indentedPrefix;
    indentedPrefix.SPrintF("%s\t", apLinePrefix);
    DumpEventInformationClosure_141337860 kFunctor = { apLinePrefix };
    arLogger.PostError(kFunctor, BSScript::ErrorLogger::kInfo);
    {
        BSAutoLock<BSSpinLock> kLocker(MenuOpenCloseLock);
        RegistrationLogClosure_141337860 kMenuFunctor = { aObject, aScriptName, arLogger, indentedPrefix };
        MenuOpenCloseEvents.BSTScatterTableBase_ForEachImpl(kMenuFunctor);
    }
    {
        BSAutoLock<BSSpinLock> kLocker(LooksMenuEventLock);
        for (auto& spObject : LooksMenuEventListeners) {
            if (spObject && spObject->GetHandle() == aObject && (aScriptName.QLength() == 0 || BSScript::IsTypeOrParentType(aScriptName, *spObject))) {
                LooksMenuListenerClosure_141337860 kListenerFunctor = { indentedPrefix, spObject };
                arLogger.PostError(kListenerFunctor, BSScript::ErrorLogger::kInfo);
            }
        }
    }
    {
        BSAutoLock<BSSpinLock> kLocker(TutorialEventLock);
        RegistrationLogClosure_141337860 kTutorialFunctor = { aObject, aScriptName, arLogger, indentedPrefix };
        TutorialEventListeners.BSTScatterTableBase_ForEachImpl_2(kTutorialFunctor);
    }
}
}   // namespace f4m_141337860

// @f4 0x141337c10
// GameScript::Internal::EventRegistrationObjectList::HandleEvent   bgsgamescriptmenueventhandler.cpp:150
namespace f4m_141337c20 {
// Visits every entry of a hash table with a callback, then empties the table.

// A reference-counted object; the class is not identified yet.
class Unknown141337c20Object;

int BSScript_Object_DecRef(Unknown141337c20Object* object);
void BSScript_Object_dtor(Unknown141337c20Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Files the thread's allocations under another memory context while it lives.
struct ContextScope_141337c20 {
    ContextScope_141337c20(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope_141337c20() { etMemContextS = saved; }
    uint32_t saved;
};

// One slot of the table; `next` is null while the slot is free.
struct Entry_141337c20 {
    Unknown141337c20Object* value;
    Entry_141337c20* next;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry_141337c20* entry, Entry_141337c20* key);

// Walks the used slots of the table.
struct Iterator_141337c20 {
    Iterator_141337c20(Entry_141337c20* first, uint32_t count) : current(0), end(0)
    {
        if (first) {
            current = first;
            end = first + count;
            SkipFree();
        }
    }

    bool OnFreeSlot() const { return current < end && !current->next; }
    void SkipFree()
    {
        while (OnFreeSlot()) {
            ++current;
        }
    }
    Iterator_141337c20& operator++()
    {
        do {
            ++current;
        } while (OnFreeSlot());
        return *this;
    }

    Entry_141337c20* current;
    Entry_141337c20* end;
};

class Unknown141337c20Vm;
class Unknown141337c20Arg;
class Unknown141337c20Value;

// The state the callback reads.
struct Visitor_141337c20 {
    Unknown141337c20Vm* vm;
    Unknown141337c20Arg* argument;
    Unknown141337c20Value** value;
};

// Returns 1 to keep walking.
int lambda_74e9058b_op_call(Visitor_141337c20* visitor, Entry_141337c20* entry);

class Unknown141337c20Table {
public:
    Iterator_141337c20 begin()
    {
        return Iterator_141337c20(entries, capacity);
    }
    Entry_141337c20* end() { return entries ? entries + capacity : 0; }

    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk20;
    uint64_t unk28;
    Entry_141337c20* entries;
};

void Internal_EventRegistrationObjectList_HandleEvent(Unknown141337c20Table* table, Unknown141337c20Vm* vm, Unknown141337c20Arg* argument, Unknown141337c20Value* value)
{
    ContextScope_141337c20 context(18);
    Visitor_141337c20 visitor = { vm, argument, &value };
    Iterator_141337c20 it = table->begin();
    Entry_141337c20* last = table->end();
    int result = 1;
    for (; it.current != last && result == 1; ++it) {
        result = lambda_74e9058b_op_call(&visitor, it.current);
    }
    Entry_141337c20* entry = table->entries;
    if (entry) {
        uint32_t i = table->capacity;
        while (i) {
            --i;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, entry);
                Unknown141337c20Object* held = entry->value;
                entry->next = 0;
                if (held && !BSScript_Object_DecRef(held)) {
                    BSScript_Object_dtor(held);
                    if (DAT_1438cce00 != 2) {
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    DAT_1438cc980.Deallocate(held, false);
                }
            }
            ++entry;
        }
    } else {
        table->capacity = 0;
    }
    table->free = table->capacity;
    table->lastFree = table->capacity;
}
}   // namespace f4m_141337c20

// @f4 0x1413389e0
// <lambda_dab78333c45009cba3647cd8539e2b53>::operator()   bgsgamescriptmenueventhandler.cpp:333
namespace f4m_1413389f0 {
// Writes the handle of each visited object to a storage stream while every earlier write succeeded.

class Unknown1413389f0Object;

void BSScript_Object_IncRef(Unknown1413389f0Object* object);
int BSScript_Object_DecRef(Unknown1413389f0Object* object);
void BSScript_Object_dtor(Unknown1413389f0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413389f0Object.
class Unknown1413389f0Ref {
public:
    Unknown1413389f0Ref(const Unknown1413389f0Ref& other) : object(other.object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413389f0Ref()
    {
        Unknown1413389f0Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413389f0Object* object;
};

// The memory buffer behind a storage stream.
struct Unknown1413389f0Buffer
{
    uint64_t unk00;
    uint64_t unk08;
    char* cursor;
};

// A storage stream that writes either straight into its buffer or through a virtual call.
class Unknown1413389f0Storage
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual int Write(uint32_t size, const void* data) = 0;

    int BSStorage_PrepareStreamBuffer(uint32_t size);

    template <class T>
    int WriteValue(const T& value)
    {
        if (direct && buffer) {
            int result = BSStorage_PrepareStreamBuffer(sizeof(T));
            if (result) {
                return result;
            }
            Unknown1413389f0Buffer* target = buffer;
            *reinterpret_cast<T*>(target->cursor) = value;
            target->cursor += sizeof(T);
            return 0;
        }
        return Write(sizeof(T), &value);
    }

    uint64_t unk08;
    Unknown1413389f0Buffer* buffer;
    bool direct;
};

// Turns objects into the handles that are saved.
class Unknown1413389f0HandleSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual uint64_t GetHandle(Unknown1413389f0Object* object) = 0;
};

// The visitor: saves one object's handle and records whether the write succeeded.
struct Unknown1413389f0Visitor
{
    int lambda_dab78333_op_call(Unknown1413389f0Ref object);

    bool* success;
    Unknown1413389f0Storage* storage;
    Unknown1413389f0HandleSource* handles;
};

int Unknown1413389f0Visitor::lambda_dab78333_op_call(Unknown1413389f0Ref object)
{
    *success = *success && storage->WriteValue(handles->GetHandle(object.object)) == 0;
    return *success ? 1 : 0;
}
}   // namespace f4m_1413389f0

// @f4 0x14133a200
// GameScript::AddToMapAndCall<BSFixedString,GameScript::Internal::EventRegistrationObjectList,<lambda_c69930f6b51bc825379e14b73864906a> >   bgsgamescriptutils.h:319
namespace f4m_14133a210 {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);

	// BSFixedString keys hash by their pool entry pointer.
	inline void GenerateCRC(unsigned int& aruiCRC, const BSFixedString& akString, unsigned int auiSeed)
	{
		GenerateCRC(aruiCRC, *(const unsigned __int64*)&akString, auiSeed);
	}
}

// The scatter tables' end-of-chain marker (pack data_names: deadbeef).
extern char DAT_14380b50c;

// src: PC_PDB_2019 (BSIntrusiveRefCounted: one volatile 32-bit count)
class BSIntrusiveRefCounted
{
public:
	BSIntrusiveRefCounted() : uiRefCount(0) {}
	unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
	unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

	unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apPtr) { apPtr->IncRef(); }
	template <class T>
	static __forceinline void Release(T* apPtr)
	{
		if (apPtr->DecRef() == 0)
			delete apPtr;
	}
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
	{
		if (pPtr)
			RefManager::Acquire(pPtr);
	}
	~BSTSmartPointer()
	{
		if (pPtr)
			RefManager::Release(pPtr);
	}
	BSTSmartPointer& operator=(T* apRHS)
	{
		if (pPtr != apRHS)
		{
			if (apRHS)
				RefManager::Acquire(apRHS);
			T* pOld = pPtr;
			pPtr = apRHS;
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
	{
		if (pPtr != arRHS.pPtr)
		{
			T* pNew = arRHS.pPtr;
			if (pNew)
				RefManager::Acquire(pNew);
			T* pOld = pPtr;
			pPtr = pNew;
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	T* operator->() const { return pPtr; }
	T& operator*() const { return *pPtr; }
	bool operator!() const { return pPtr == 0; }

	T* pPtr;
};

namespace BSScript
{
	class Object;
}

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

inline bool operator==(const BSFixedString& akLHS, const BSFixedString& akRHS)
{
	return akLHS.pData == akRHS.pData;
}

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	BSTScatterTableHeapAllocator() : pEntries(0) {}
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct NoOpPreviousValueFunctor
	{
		void operator()(const Value&) {}
	};

	BSTScatterTableKernel() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((const Entry*)&DAT_14380b50c) {}

	template <class Functor>
	bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, Functor& arFunctor)
	{
		if (!apEntries)
			return false;
		Entry* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
		if (!pEntry->pNext)
		{
			new (pEntry) Entry(akKey, akValue, const_cast<Entry*>(pSentinel));
			--uiFree;
			return true;
		}
		Entry* pCurrent = pEntry;
		do
		{
			if (pCurrent->key == akKey)
			{
				arFunctor(pCurrent->value);
				pCurrent->value = akValue;
				return true;
			}
			pCurrent = pCurrent->pNext;
		} while (pCurrent != pSentinel);

		Entry* pNew = GetNewEntry(apEntries);
		if (!pNew)
			return false;
		Entry* pHome = &apEntries[this->GetHash(pEntry->key) & (uiCapacity - 1)];
		if (pEntry == pHome)
		{
			new (pNew) Entry(akKey, akValue, pEntry->pNext);
			pEntry->pNext = pNew;
		}
		else
		{
			Entry* pPrev = pHome;
			while (pPrev->pNext != pEntry)
				pPrev = pPrev->pNext;
			memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
			pPrev->pNext = pNew;
			new (pEntry) Entry(akKey, akValue, const_cast<Entry*>(pSentinel));
		}
		return true;
	}

	Entry* GetNewEntry(Entry* apEntries);

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	unsigned int QSize() const { return uiCapacity - uiFree; }

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;

	__forceinline bool Insert(const Key& akKey, const Value& akValue)
	{
		return SetAt(akKey, akValue);
	}

	__forceinline bool SetAt(const Key& akKey, const Value& akValue)
	{
		return SetAtImpl(akKey, akValue);
	}

protected:
	__forceinline bool SetAtImpl(const Key& akKey, const Value& akValue)
	{
		unsigned int uiHash = this->GetHash(akKey);
		typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
		while (!BSTScatterTableKernel<Traits>::SetAt(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
			Rehash();
		return true;
	}

private:
	void Rehash();
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
	typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
		BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
	typedef typename Table<Key, Value>::Table TableType;

	unsigned __int64 uiPad;
	TableType kTable;
};

// BSTSet<BSTSmartPointer<BSScript::Object>> (BSTSetKeyValuePolicy): only SetAtImpl and KillTable are called
struct ObjectSetTable_14133a210
{
	ObjectSetTable_14133a210() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&DAT_14380b50c), pEntries(0) {}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const void* pSentinel;
	unsigned __int64 uiPad18;
	void* pEntries;
};

// BSTScatterTableBase<Object set>::SetAtImpl(const K&, const V&)
bool BSTScatterTableBase_SetAtImpl(ObjectSetTable_14133a210* apTable, const BSTSmartPointer<BSScript::Object>& akKey, const BSTSmartPointer<BSScript::Object>& akValue);
// BSTScatterTableBase<Object set>::KillTable<void (const K&, const V&)> and its no-op callback
void BSTScatterTableKernel_NoOpFunctor_2(const BSTSmartPointer<BSScript::Object>& akKey, const BSTSmartPointer<BSScript::Object>& akValue);
void BSTScatterTableBase_KillTable_2(ObjectSetTable_14133a210* apTable, void (*apfnDestroy)(const BSTSmartPointer<BSScript::Object>&, const BSTSmartPointer<BSScript::Object>&), bool abFree);

namespace GameScript
{
	namespace Internal
	{
		class EventRegistrationObjectList : public BSIntrusiveRefCounted
		{
		public:
			EventRegistrationObjectList() {}
			~EventRegistrationObjectList() { BSTScatterTableBase_KillTable_2(&Registrations.kTable, BSTScatterTableKernel_NoOpFunctor_2, true); }
			void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
			void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

			void AddRegistration(const BSTSmartPointer<BSScript::Object>& apObject) { BSTScatterTableBase_SetAtImpl(&Registrations.kTable, apObject, apObject); }

			struct
			{
				unsigned __int64 uiPad;
				ObjectSetTable_14133a210 kTable;
			} Registrations;   // +0x08
		};
	}
}

typedef BSTHashMap<BSFixedString, BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList>, BSTDefaultScatterTable> EventMap_t;

// <lambda_c69930f6b51bc825379e14b73864906a>: captures the script object by reference
struct Lambda_14133a210
{
	const BSTSmartPointer<BSScript::Object>& rObject;
	void operator()(const BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList>& apList) const
	{
		apList->AddRegistration(rObject);
	}
};

// src: PC_PDB_2019 0x14133a210
void GameScript_AddToMapAndCall(EventMap_t& arMap, const BSFixedString& arKeyToAdd, const Lambda_14133a210& aFunctor)
{
	BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList> pvalue;
	if (!arMap.kTable.GetAt(arKeyToAdd, pvalue) || !pvalue)
	{
		pvalue = new GameScript::Internal::EventRegistrationObjectList;
		arMap.kTable.Insert(arKeyToAdd, pvalue);
	}
	aFunctor(pvalue);
}
}   // namespace f4m_14133a210

// @f4 0x14133a3f0
// GameScript::AddToMapAndCall<BSFixedString,GameScript::Internal::EventRegistrationObjectList,<lambda_e1d84dfa17992f3c7a0e3197c3e984a9> >   bgsgamescriptutils.h:319
namespace f4m_14133a400 {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);

	// BSFixedString keys hash by their pool entry pointer.
	inline void GenerateCRC(unsigned int& aruiCRC, const BSFixedString& akString, unsigned int auiSeed)
	{
		GenerateCRC(aruiCRC, *(const unsigned __int64*)&akString, auiSeed);
	}
}

// The scatter tables' end-of-chain marker (pack data_names: deadbeef).
extern char DAT_14380b50c;

// src: PC_PDB_2019 (BSIntrusiveRefCounted: one volatile 32-bit count)
class BSIntrusiveRefCounted
{
public:
	BSIntrusiveRefCounted() : uiRefCount(0) {}
	unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
	unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

	unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apPtr) { apPtr->IncRef(); }
	template <class T>
	static __forceinline void Release(T* apPtr)
	{
		if (apPtr->DecRef() == 0)
			delete apPtr;
	}
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
	{
		if (pPtr)
			RefManager::Acquire(pPtr);
	}
	~BSTSmartPointer()
	{
		if (pPtr)
			RefManager::Release(pPtr);
	}
	BSTSmartPointer& operator=(T* apRHS)
	{
		if (pPtr != apRHS)
		{
			if (apRHS)
				RefManager::Acquire(apRHS);
			T* pOld = pPtr;
			pPtr = apRHS;
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
	{
		if (pPtr != arRHS.pPtr)
		{
			T* pNew = arRHS.pPtr;
			if (pNew)
				RefManager::Acquire(pNew);
			T* pOld = pPtr;
			pPtr = pNew;
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	T* operator->() const { return pPtr; }
	T& operator*() const { return *pPtr; }
	bool operator!() const { return pPtr == 0; }

	T* pPtr;
};

namespace BSScript
{
	class Object;
}

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

inline bool operator==(const BSFixedString& akLHS, const BSFixedString& akRHS)
{
	return akLHS.pData == akRHS.pData;
}

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	BSTScatterTableHeapAllocator() : pEntries(0) {}
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct NoOpPreviousValueFunctor
	{
		void operator()(const Value&) {}
	};

	BSTScatterTableKernel() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((const Entry*)&DAT_14380b50c) {}

	template <class Functor>
	bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, Functor& arFunctor)
	{
		if (!apEntries)
			return false;
		Entry* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
		if (!pEntry->pNext)
		{
			new (pEntry) Entry(akKey, akValue, const_cast<Entry*>(pSentinel));
			--uiFree;
			return true;
		}
		Entry* pCurrent = pEntry;
		do
		{
			if (pCurrent->key == akKey)
			{
				arFunctor(pCurrent->value);
				pCurrent->value = akValue;
				return true;
			}
			pCurrent = pCurrent->pNext;
		} while (pCurrent != pSentinel);

		Entry* pNew = GetNewEntry(apEntries);
		if (!pNew)
			return false;
		Entry* pHome = &apEntries[this->GetHash(pEntry->key) & (uiCapacity - 1)];
		if (pEntry == pHome)
		{
			new (pNew) Entry(akKey, akValue, pEntry->pNext);
			pEntry->pNext = pNew;
		}
		else
		{
			Entry* pPrev = pHome;
			while (pPrev->pNext != pEntry)
				pPrev = pPrev->pNext;
			memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
			pPrev->pNext = pNew;
			new (pEntry) Entry(akKey, akValue, const_cast<Entry*>(pSentinel));
		}
		return true;
	}

	Entry* GetNewEntry(Entry* apEntries);

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	unsigned int QSize() const { return uiCapacity - uiFree; }

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;

	__forceinline bool Insert(const Key& akKey, const Value& akValue)
	{
		return SetAt(akKey, akValue);
	}

	__forceinline bool SetAt(const Key& akKey, const Value& akValue)
	{
		return SetAtImpl(akKey, akValue);
	}

protected:
	__forceinline bool SetAtImpl(const Key& akKey, const Value& akValue)
	{
		unsigned int uiHash = this->GetHash(akKey);
		typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
		while (!BSTScatterTableKernel<Traits>::SetAt(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
			Rehash();
		return true;
	}

private:
	void Rehash();
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
	typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
		BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
	typedef typename Table<Key, Value>::Table TableType;

	unsigned __int64 uiPad;
	TableType kTable;
};

// BSTSet<BSTSmartPointer<BSScript::Object>> (BSTSetKeyValuePolicy): only SetAtImpl and KillTable are called
struct ObjectSetTable_14133a400
{
	ObjectSetTable_14133a400() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&DAT_14380b50c), pEntries(0) {}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const void* pSentinel;
	unsigned __int64 uiPad18;
	void* pEntries;
};

// BSTScatterTableBase<Object set>::SetAtImpl(const K&, const V&)
bool BSTScatterTableBase_SetAtImpl(ObjectSetTable_14133a400* apTable, const BSTSmartPointer<BSScript::Object>& akKey, const BSTSmartPointer<BSScript::Object>& akValue);
// BSTScatterTableBase<Object set>::KillTable<void (const K&, const V&)> and its no-op callback
void BSTScatterTableKernel_NoOpFunctor_2(const BSTSmartPointer<BSScript::Object>& akKey, const BSTSmartPointer<BSScript::Object>& akValue);
void BSTScatterTableBase_KillTable_2(ObjectSetTable_14133a400* apTable, void (*apfnDestroy)(const BSTSmartPointer<BSScript::Object>&, const BSTSmartPointer<BSScript::Object>&), bool abFree);

namespace GameScript
{
	namespace Internal
	{
		class EventRegistrationObjectList : public BSIntrusiveRefCounted
		{
		public:
			EventRegistrationObjectList() {}
			~EventRegistrationObjectList() { BSTScatterTableBase_KillTable_2(&Registrations.kTable, BSTScatterTableKernel_NoOpFunctor_2, true); }
			void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
			void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

			void AddRegistration(const BSTSmartPointer<BSScript::Object>& apObject) { BSTScatterTableBase_SetAtImpl(&Registrations.kTable, apObject, apObject); }

			struct
			{
				unsigned __int64 uiPad;
				ObjectSetTable_14133a400 kTable;
			} Registrations;   // +0x08
		};
	}
}

typedef BSTHashMap<BSFixedString, BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList>, BSTDefaultScatterTable> EventMap_t;

// <lambda_e1d84dfa17992f3c7a0e3197c3e984a9>: captures the script object by reference
struct Lambda_14133a400
{
	const BSTSmartPointer<BSScript::Object>& rObject;
	void operator()(const BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList>& apList) const
	{
		apList->AddRegistration(rObject);
	}
};

// src: PC_PDB_2019 0x14133a400
void GameScript_AddToMapAndCall_2(EventMap_t& arMap, const BSFixedString& arKeyToAdd, const Lambda_14133a400& aFunctor)
{
	BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList> pvalue;
	if (!arMap.kTable.GetAt(arKeyToAdd, pvalue) || !pvalue)
	{
		pvalue = new GameScript::Internal::EventRegistrationObjectList;
		arMap.kTable.Insert(arKeyToAdd, pvalue);
	}
	aFunctor(pvalue);
}
}   // namespace f4m_14133a400

// @f4 0x14133a6f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:1181
namespace f4m_14133a700 {
// Game/Script/EventHandlers/BGSGameScriptMenuEventHandler.cpp

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSStringPool
{
class Entry;
}

// src: PC_PDB_2019 (BSFixedString: the pooled string entry; assignment bound in the symbol map)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arRHS);

    BSStringPool::Entry* pData;
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer; assignment bound in the symbol map)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS);
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTScatterTable building blocks: an entry is the key/value storage, then the chain pointer)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    ~BSTScatterTableDefaultKVStorage();

    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTSetKeyValuePolicy
{
    Key key;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >
{
    unsigned int operator()(const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pPtr), 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct AlwaysMatchFunctor
    {
    };

    unsigned int QSize() const { return uiCapacity - uiFree; }

    // src: reasoned name (an empty slot below the end)
    static bool IsUnoccupied(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }
    // the first occupied slot at or after apEntry (kept copy e.g. 0x141735b20)
    // Q14: the condition in an inline call keeps the game's top-tested loop
    static Entry* GetOccupied(Entry* apEntry, const Entry* apEnd)
    {
        while (IsUnoccupied(apEntry, apEnd))
            ++apEntry;
        return apEntry;
    }
    static void DestructEntry(Entry* apEntry) { apEntry->~Entry(); }

    template <class Functor>
    bool ConditionalRemoveAt(Entry* apTable, unsigned int auiHashValue, const Key& akKey, Functor& aFunctor);

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    Entry* pSentinel;           // 0x10
};

// src: reasoned name (the iterators' common base with a user destructor)
// Q14: the destructor keeps the iterator in its home slot through the optimizer, as the game's code does (the remove
// path keeps its null test of the current entry)
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Key Key;
    typedef typename Kernel::Entry Entry;

    // src: PC_PDB_2019 (BSTScatterTableBase<>::Iterator: the current slot and the end of the table)
    struct Iterator : public BSTIteratorBase
    {
        Iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        // Q14: member-wise assignment (the implicit one copies the removal result through a stack temporary)
        Iterator& operator=(const Iterator& arOther)
        {
            pEntry = arOther.pEntry;
            pEnd = arOther.pEnd;
            return *this;
        }
        Iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const Iterator& arOther) const { return pEntry != arOther.pEntry; }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    unsigned int QSizeImpl() const { return this->QSize(); }

    Iterator begin()
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (pTable)
        {
            pEntry = pTable;
            pEnd = pTable + this->uiCapacity;
            pEntry = Kernel::GetOccupied(pEntry, pEnd);
        }
        return Iterator(pEntry, pEnd);
    }
    Iterator end()
    {
        Entry* pEnd = pTable ? pTable + this->uiCapacity : 0;
        return Iterator(pEnd, pEnd);
    }

    bool RemoveImpl(const Key& akKey)
    {
        typename Kernel::AlwaysMatchFunctor kMatch;
        return Kernel::ConditionalRemoveAt(pTable, (*this)(akKey), akKey, kMatch);
    }

protected:
    // kept copies e.g. 0x14131ae90
    Iterator RemoveAtImpl(const Iterator& aIter)
    {
        Entry* pEntry = aIter.pEntry;
        if (pEntry)
        {
            Entry* pNext = pEntry->pNext;
            if (pNext)
            {
                if (pNext == this->pSentinel)
                {
                    Entry* pHome = &pTable[(*this)(pEntry->key) & (this->uiCapacity - 1)];
                    if (pHome != pEntry)
                    {
                        while (pHome->pNext != pEntry)
                            pHome = pHome->pNext;
                        pHome->pNext = this->pSentinel;
                    }
                    pNext = pEntry;
                    ++pEntry;
                }
                else
                {
                    pEntry->key = pNext->key;
                    pEntry->value = pNext->value;
                    pEntry->pNext = pNext->pNext;
                    if (pNext < pEntry)
                        ++pEntry;
                }
                Kernel::DestructEntry(pNext);
                ++this->uiFree;
            }
            pEntry = Kernel::GetOccupied(pEntry, aIter.pEnd);
        }
        return Iterator(pEntry, aIter.pEnd);
    }

    template <class Functor>
    void ConditionalRemoveImpl(const Functor& aFunctor)
    {
        Iterator curr = begin();
        const Iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != last && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(curr->key, curr->value, bshouldDelete);
            if (bshouldDelete)
                curr = RemoveAtImpl(curr);
            else
                ++curr;
        }
    }

public:
    void* pAllocatorPad;        // 0x18
    Entry* pTable;              // 0x20
};

// the game's usual table
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

template <class TLookup, template <class> class THashPolicy, template <class> class TAllocator>
struct BSTSetTraits
{
    typedef TLookup KeyType;
    typedef BSTScatterTable<TLookup, TLookup, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

// a set of keys: its table sits at +8, after the empty traits base
template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    unsigned int QSize() const { return this->QSizeImpl(); }
    bool Remove(const typename TTraits::KeyType& akKey) { return this->RemoveImpl(akKey); }
};

template <class TLookup, template <class> class THashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TLookup, THashPolicy, BSTScatterTableHeapAllocator> >
{
};

namespace BSScript
{
class Object;
}
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

// objects that count the references held to them
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

namespace GameScript
{
    namespace Internal
    {
        // src: PDB 1.10.155 (EventRegistrationObjectList: base, RegistrationSet, QEmpty; size 0x38)
        class EventRegistrationObjectList : public BSIntrusiveRefCounted
        {
        public:
            bool QEmpty() const { return RegistrationSet.QSize() == 0; }

            BSTSet<ObjectPtr, BSTScatterTableDefaultHashPolicy> RegistrationSet;  // 08
        };
    }
}

typedef BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount> EventRegistrationObjectListPtr;

// The closure of the lambda that drops one object from every event's registration list (captures the object by reference).
class lambda_d8beac9d3c655f78b182d2a53c786ef5
{
public:
    BSContainer::ForEachResult operator()(const BSFixedString&, EventRegistrationObjectListPtr& aspTargets, bool& abshouldDelete) const
    {
        abshouldDelete = true;
        if (aspTargets)
        {
            aspTargets->RegistrationSet.Remove(spObject);
            abshouldDelete = aspTargets->QEmpty();
        }
        return BSContainer::kContinue;
    }

    const ObjectPtr& spObject;
};

typedef BSTScatterTableTraits<BSFixedString, EventRegistrationObjectListPtr, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, EventRegistrationObjectListPtr, BSTScatterTableDefaultKVStorage> >, 8>
    RegistrationTableTraits;

// src: PC_PDB_2019 0x14133a700
template void BSTScatterTableBase<RegistrationTableTraits>::ConditionalRemoveImpl<lambda_d8beac9d3c655f78b182d2a53c786ef5>(
    const lambda_d8beac9d3c655f78b182d2a53c786ef5& aFunctor);
}   // namespace f4m_14133a700

// @f4 0x14133b480
// GameScript::GetFromMapCallAndClear<BSFixedString,GameScript::Internal::EventRegistrationObjectList,<lambda_12aeae8bfb4f43eb2b92f4c8b8b80b1b> >   bgsgamescriptutils.h:335
namespace f4m_14133b490 {
struct RegistrationSet {
    uint32_t setState;
    uint32_t setCapacity;
    uint32_t setFree;
    uint32_t setPad;
    uint64_t setSentinel;
    uint64_t setPad2;
    void* setEntries;

    bool IsEmpty() const { return setCapacity - setFree == 0; }
};

struct RegList {
    uint32_t refCount;
    uint32_t pad04;
    uint64_t pad08;
    RegistrationSet objects;
};

struct MapEntry {
    uint64_t key;
    RegList* value;
    MapEntry* next;
};

struct RegMap {
    uint32_t state;
    uint32_t capacity;
    uint32_t pad08;
    uint32_t pad0c;
    MapEntry* sentinel;
    uint64_t pad18;
    MapEntry* entries;
};


struct Owner {
    uint64_t pad;
    RegMap map;
};

struct AlwaysMatchFunctor {};

struct Lambda {
    const uint64_t* pKey;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& hash, uint64_t key, uint32_t seed);
}
bool BSTScatterTableKernel_ConditionalRemoveAt(void* set, void* entries, uint32_t hash, const uint64_t* key, AlwaysMatchFunctor& match);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(void* map, void* entries, uint32_t hash, const uint64_t* key, const AlwaysMatchFunctor& match);
void BSTScatterTableBase_KillTable_2(void* set, void (*handler)(), bool flag);
void BSTScatterTableKernel_NoOpFunctor_2();

struct ListRef {
    RegList* ptr;
    ListRef() : ptr(0) {}
    static void Release(RegList* ptr) {
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->refCount)) == 0) {
            BSTScatterTableBase_KillTable_2(&ptr->objects, BSTScatterTableKernel_NoOpFunctor_2, true);
            MemoryManager::Instance().Deallocate(ptr, false);
        }
    }
    ~ListRef() { Release(ptr); }
    void Assign(RegList* value) {
        if (ptr != value) {
            Release(ptr);
            ptr = value;
            if (value)
                _InterlockedIncrement(reinterpret_cast<long*>(&value->refCount));
        }
    }
};

static inline bool GetFromMap(RegMap* map, const uint64_t* arKey, ListRef& out, uint32_t& hash)
{
    BSCRC32::GenerateCRC(hash, *arKey, 0);
    MapEntry* found = 0;
    if (map->entries) {
        MapEntry* e = &map->entries[hash & (map->capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == *arKey) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != map->sentinel);
        }
    }
    bool result = (found != 0);
    if (result) {
        out.Assign(found->value);
    }
    return result;
}

static inline void RemoveObject(RegistrationSet& objects, const uint64_t& key, uint32_t& hash)
{
    BSCRC32::GenerateCRC(hash, key, 0);
    AlwaysMatchFunctor match;
    BSTScatterTableKernel_ConditionalRemoveAt(&objects, objects.setEntries, hash, &key, match);
}

// GameScript::GetFromMapCallAndClear, specialized for the menu event handler lambda.
// src: PC_PDB_2019 0x14133b490
void GameScript_GetFromMapCallAndClear_2(Owner* owner, const uint64_t* arKeyToFind, const Lambda* aFunctor)
{
    RegMap* map = &owner->map;
    ListRef list;
    uint32_t h[3];
    if (GetFromMap(map, arKeyToFind, list, h[0])) {
        bool empty = (list.ptr == 0);
        if (!empty) {
            RemoveObject(list.ptr->objects, *aFunctor->pKey, h[1]);
            empty = list.ptr->objects.IsEmpty();
        }
        if (empty) {
            BSCRC32::GenerateCRC(h[2], *arKeyToFind, 0);
            AlwaysMatchFunctor match;
            BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, h[2], arKeyToFind, match);
        }
    }
}
}   // namespace f4m_14133b490

// @f4 0x14133b5f0
// GameScript::GetFromMapCallAndClear<BSFixedString,GameScript::Internal::EventRegistrationObjectList,<lambda_9ea54222b2e7715c51dbb24732c83411> >   bgsgamescriptutils.h:335
namespace f4m_14133b600 {
// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<BSFixedString, GameScript::Internal::EventRegistrationObjectList, <lambda_9ea54222b2e7715c51dbb24732c83411> >, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (BSFixedString equality comparison; the PDB does not list this operator)
inline bool operator==(const BSFixedString& arLHS, const BSFixedString& arRHS)
{
    return arLHS.pData == arRHS.pData;
}

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: member, IncRef, DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount: Acquire, Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            pPtr = RefCountPolicy<T>::Acquire(apPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arOther.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: Item, destructor, QKey, QValue)
template <class TLookup, class TStored>
struct BSTSetKeyValuePolicy
{
    ~BSTSetKeyValuePolicy() {}

    const TLookup& QKey() const { return Item; }
    const TStored& QValue() const { return Item; }

    TLookup Item;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: Key, Value, QKey, QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: base, pNext, QKey, QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct AlwaysMatchFunctor
    {
    };

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor for BSScript::Object* set; no map name)
    static void BSTScatterTableKernel_NoOpFunctor_2(const KeyType&, const ValueType&);
    static void NoOpFunctor(const KeyType&, const ValueType&);

    unsigned int HashToIndex(unsigned int aHash) const { return aHash & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int aHash) const { return &apTable[HashToIndex(aHash)]; }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, aHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    // src: PC_PDB_2019 0x14133a600
    template <class TFunctor>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHash, const KeyType& aKey, TFunctor& aFunctor);

    unsigned int QSize() const { return uiSize - uiFree; }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    ~BSTScatterTableBase() { ClearImpl(true); }

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    bool RemoveImpl(const KeyType& aKey)
    {
        typename BSTScatterTableKernel<TTraits>::AlwaysMatchFunctor functor;
        return this->ConditionalRemoveAt(pTable, this->Hash(aKey), aKey, functor);
    }

    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

    unsigned int QSizeImpl() const { return this->QSize(); }

private:
    // src: PC_PDB_2019 0x1412f9a60
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory);

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    bool Remove(const typename TTraits::KeyType& aKey) { return this->RemoveImpl(aKey); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (struct template BSTSetTraits; typedef name is ours)
template <class TLookup, template <class> class THashPolicy, template <class> class TAllocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<TLookup, TLookup, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase)
template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    unsigned int QSize() const { return this->QSizeImpl(); }
};

// src: PDB 1.10.155 (class template BSTSet: base)
template <class TLookup, template <class> class THashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TLookup, THashPolicy, BSTScatterTableHeapAllocator> >
{
};

namespace BSScript
{
    class Object;
    class IVirtualMachine;
}

// The registration object set's NoOpFunctor has no shared-map name, so this instance's ClearImpl names its placeholder BSTScatterTableKernel_NoOpFunctor_2 (src: PDB 1.10.155).
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                                                      BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                                                      BSTSetKeyValuePolicy,
                                                      BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >,
                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSetKeyValuePolicy> >,
                                                      8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                                                          BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                                                          BSTSetKeyValuePolicy,
                                                          BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >,
                                                          BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSetKeyValuePolicy> >,
                                                          8> >::BSTScatterTableKernel_NoOpFunctor_2,
              abFreeMemory);
}

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 0x141337b30 (HandleEvent); src: PDB 1.10.155 (base, RegistrationSet, QEmpty; size 0x38)
        class EventRegistrationObjectList : public BSIntrusiveRefCounted
        {
        public:
            bool QEmpty() const { return RegistrationSet.QSize() == 0; }
            void HandleEvent(BSScript::IVirtualMachine& arVM, const BSFixedString& arEventName, bool abOpening);

            BSTSet<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultHashPolicy> RegistrationSet;  // 08
        };
    }

    // src: PDB 1.10.155 (MenuEventHandler: pVM at +0x20)
    class MenuEventHandler
    {
    public:
        uint8_t unknown000[0x20];
        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 20
    };
}

// The lambda of GameScript::MenuEventHandler::ProcessEvent, written out as the closure the compiler generates (its captures and
// its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (captures of <lambda_9ea54222b2e7715c51dbb24732c83411>)
struct MenuOpenCloseEventVisit
{
    void operator()(const BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount>& aspList) const
    {
        aspList->HandleEvent(*__this->pVM, rmenuName, bisOpening);
    }

    GameScript::MenuEventHandler* __this;
    const BSFixedString& rmenuName;
    const bool& bisOpening;
};

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<BSFixedString, GameScript::Internal::EventRegistrationObjectList, <lambda_9ea54222b2e7715c51dbb24732c83411> >)
void GameScript_GetFromMapCallAndClear_3(BSTHashMap<BSFixedString, BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& arMap,
                   const BSFixedString& arKeyToFind,
                   const MenuOpenCloseEventVisit& aFunctor)
{
    BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount> spObject;
    if (arMap.GetAt(arKeyToFind, spObject))
    {
        // Q14: whether the registration list is null or has no registered object left, kept for the bytes (the PDB lists no such local)
        bool bEmpty = !spObject;
        if (!bEmpty)
        {
            aFunctor(spObject);
            bEmpty = spObject->QEmpty();
        }
        if (bEmpty)
            arMap.Remove(arKeyToFind);
    }
}
}   // namespace f4m_14133b600

// @f4 0x14133b740
// GameScript::GetFromMapCallAndClear<BSFixedString,GameScript::Internal::EventRegistrationObjectList,<lambda_b84938bdc5c6f837fb149d39053b3a91> >   bgsgamescriptutils.h:335
namespace f4m_14133b750 {
// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<BSFixedString, GameScript::Internal::EventRegistrationObjectList, <lambda_b84938bdc5c6f837fb149d39053b3a91> >, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (BSFixedString equality comparison; the PDB does not list this operator)
inline bool operator==(const BSFixedString& arLHS, const BSFixedString& arRHS)
{
    return arLHS.pData == arRHS.pData;
}

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: member, IncRef, DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount: Acquire, Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            pPtr = RefCountPolicy<T>::Acquire(apPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arOther.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: Item, destructor, QKey, QValue)
template <class TLookup, class TStored>
struct BSTSetKeyValuePolicy
{
    ~BSTSetKeyValuePolicy() {}

    const TLookup& QKey() const { return Item; }
    const TStored& QValue() const { return Item; }

    TLookup Item;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: Key, Value, QKey, QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: base, pNext, QKey, QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct AlwaysMatchFunctor
    {
    };

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor for BSScript::Object* set; no map name)
    static void BSTScatterTableKernel_NoOpFunctor_2(const KeyType&, const ValueType&);
    static void NoOpFunctor(const KeyType&, const ValueType&);

    unsigned int HashToIndex(unsigned int aHash) const { return aHash & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int aHash) const { return &apTable[HashToIndex(aHash)]; }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, aHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    // src: PC_PDB_2019 0x14133a600
    template <class TFunctor>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHash, const KeyType& aKey, TFunctor& aFunctor);

    unsigned int QSize() const { return uiSize - uiFree; }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    ~BSTScatterTableBase() { ClearImpl(true); }

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    bool RemoveImpl(const KeyType& aKey)
    {
        typename BSTScatterTableKernel<TTraits>::AlwaysMatchFunctor functor;
        return this->ConditionalRemoveAt(pTable, this->Hash(aKey), aKey, functor);
    }

    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

    unsigned int QSizeImpl() const { return this->QSize(); }

private:
    // src: PC_PDB_2019 0x1412f9a60
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory);

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    bool Remove(const typename TTraits::KeyType& aKey) { return this->RemoveImpl(aKey); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (struct template BSTSetTraits; typedef name is ours)
template <class TLookup, template <class> class THashPolicy, template <class> class TAllocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<TLookup, TLookup, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase)
template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    unsigned int QSize() const { return this->QSizeImpl(); }
};

// src: PDB 1.10.155 (class template BSTSet: base)
template <class TLookup, template <class> class THashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TLookup, THashPolicy, BSTScatterTableHeapAllocator> >
{
};

namespace BSScript
{
    class Object;
    class IVirtualMachine;
}

// The registration object set's NoOpFunctor has no shared-map name, so this instance's ClearImpl names its placeholder BSTScatterTableKernel_NoOpFunctor_2 (src: PDB 1.10.155).
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                                                      BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                                                      BSTSetKeyValuePolicy,
                                                      BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >,
                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSetKeyValuePolicy> >,
                                                      8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                                                          BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                                                          BSTSetKeyValuePolicy,
                                                          BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >,
                                                          BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSetKeyValuePolicy> >,
                                                          8> >::BSTScatterTableKernel_NoOpFunctor_2,
              abFreeMemory);
}

class BGSMessage;

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 0x141337c20 (HandleEvent); src: PDB 1.10.155 (base, RegistrationSet, QEmpty; size 0x38)
        class EventRegistrationObjectList : public BSIntrusiveRefCounted
        {
        public:
            bool QEmpty() const { return RegistrationSet.QSize() == 0; }
            void HandleEvent(BSScript::IVirtualMachine& arVM, const BSFixedString& arEventName, const BGSMessage* apMessage);

            BSTSet<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultHashPolicy> RegistrationSet;  // 08
        };
    }

    // src: PDB 1.10.155 (MenuEventHandler: pVM at +0x20)
    class MenuEventHandler
    {
    public:
        uint8_t unknown000[0x20];
        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 20
    };
}

// The lambda of GameScript::MenuEventHandler::ProcessEvent, written out as the closure the compiler generates (its captures and
// its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (captures of <lambda_b84938bdc5c6f837fb149d39053b3a91>)
struct MenuEventHandlerVisit
{
    void operator()(const BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount>& aspList) const
    {
        aspList->HandleEvent(*__this->pVM, reventName, passocMessage);
    }

    GameScript::MenuEventHandler* __this;
    const BSFixedString& reventName;
    const BGSMessage*& passocMessage;
};

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<BSFixedString, GameScript::Internal::EventRegistrationObjectList, <lambda_b84938bdc5c6f837fb149d39053b3a91> >)
void GameScript_GetFromMapCallAndClear_4(BSTHashMap<BSFixedString, BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& arMap,
                   const BSFixedString& arKeyToFind,
                   const MenuEventHandlerVisit& aFunctor)
{
    BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount> spObject;
    if (arMap.GetAt(arKeyToFind, spObject))
    {
        // Q14: whether the registration list is null or has no registered object left, kept for the bytes (the PDB lists no such local)
        bool bEmpty = !spObject;
        if (!bEmpty)
        {
            aFunctor(spObject);
            bEmpty = spObject->QEmpty();
        }
        if (bEmpty)
            arMap.Remove(arKeyToFind);
    }
}
}   // namespace f4m_14133b750

// @f4 0x14133b890
// GameScript::GetFromMapCallAndClear<BSFixedString,GameScript::Internal::EventRegistrationObjectList,<lambda_d1eaaa89d0c9d8fdc4a5d0b639f306a9> >   bgsgamescriptutils.h:335
namespace f4m_14133b8a0 {
// twin propagate: copied from matched 0x14133b490 (byte-identical normalised body), references renamed positionally

struct RegistrationSet {
    uint32_t setState;
    uint32_t setCapacity;
    uint32_t setFree;
    uint32_t setPad;
    uint64_t setSentinel;
    uint64_t setPad2;
    void* setEntries;

    bool IsEmpty() const { return setCapacity - setFree == 0; }
};

struct RegList {
    uint32_t refCount;
    uint32_t pad04;
    uint64_t pad08;
    RegistrationSet objects;
};

struct MapEntry {
    uint64_t key;
    RegList* value;
    MapEntry* next;
};

struct RegMap {
    uint32_t state;
    uint32_t capacity;
    uint32_t pad08;
    uint32_t pad0c;
    MapEntry* sentinel;
    uint64_t pad18;
    MapEntry* entries;
};


struct Owner {
    uint64_t pad;
    RegMap map;
};

struct AlwaysMatchFunctor {};

struct Lambda {
    const uint64_t* pKey;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& hash, uint64_t key, uint32_t seed);
}
bool BSTScatterTableKernel_ConditionalRemoveAt(void* set, void* entries, uint32_t hash, const uint64_t* key, AlwaysMatchFunctor& match);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(void* map, void* entries, uint32_t hash, const uint64_t* key, const AlwaysMatchFunctor& match);
void BSTScatterTableBase_KillTable_2(void* set, void (*handler)(), bool flag);
void BSTScatterTableKernel_NoOpFunctor_2();

struct ListRef {
    RegList* ptr;
    ListRef() : ptr(0) {}
    static void Release(RegList* ptr) {
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->refCount)) == 0) {
            BSTScatterTableBase_KillTable_2(&ptr->objects, BSTScatterTableKernel_NoOpFunctor_2, true);
            MemoryManager::Instance().Deallocate(ptr, false);
        }
    }
    ~ListRef() { Release(ptr); }
    void Assign(RegList* value) {
        if (ptr != value) {
            Release(ptr);
            ptr = value;
            if (value)
                _InterlockedIncrement(reinterpret_cast<long*>(&value->refCount));
        }
    }
};

static inline bool GetFromMap(RegMap* map, const uint64_t* arKey, ListRef& out, uint32_t& hash)
{
    BSCRC32::GenerateCRC(hash, *arKey, 0);
    MapEntry* found = 0;
    if (map->entries) {
        MapEntry* e = &map->entries[hash & (map->capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == *arKey) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != map->sentinel);
        }
    }
    bool result = (found != 0);
    if (result) {
        out.Assign(found->value);
    }
    return result;
}

static inline void RemoveObject(RegistrationSet& objects, const uint64_t& key, uint32_t& hash)
{
    BSCRC32::GenerateCRC(hash, key, 0);
    AlwaysMatchFunctor match;
    BSTScatterTableKernel_ConditionalRemoveAt(&objects, objects.setEntries, hash, &key, match);
}

// GameScript::GetFromMapCallAndClear, specialized for the menu event handler lambda.
// src: PC_PDB_2019 0x14133b490
void GameScript_GetFromMapCallAndClear(Owner* owner, const uint64_t* arKeyToFind, const Lambda* aFunctor)
{
    RegMap* map = &owner->map;
    ListRef list;
    uint32_t h[3];
    if (GetFromMap(map, arKeyToFind, list, h[0])) {
        bool empty = (list.ptr == 0);
        if (!empty) {
            RemoveObject(list.ptr->objects, *aFunctor->pKey, h[1]);
            empty = list.ptr->objects.IsEmpty();
        }
        if (empty) {
            BSCRC32::GenerateCRC(h[2], *arKeyToFind, 0);
            AlwaysMatchFunctor match;
            BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, h[2], arKeyToFind, match);
        }
    }
}
}   // namespace f4m_14133b8a0

// @f4 0x14133bb30
// GameScript::LoadMap<BSFixedString,GameScript::Internal::EventRegistrationObjectList,<lambda_7acb2a147d32b680edb952cc4104571e> >   bgsgamescriptutils.h:221
namespace f4m_14133bb40 {
void** AssignStringHandle(void** appHandle, const char* apString);

class BSFixedStringCS {
public:
    BSFixedStringCS();
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& arOther);
    BSFixedStringCS& operator=(const char* apString)
    {
        AssignStringHandle(&pData, apString);
        return *this;
    }

    void* pData;
};

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arOther);
    BSFixedString(const BSFixedStringCS& arOther);
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    BSFixedString& operator=(BSFixedString&& arOther);

    void* pData;
};

// the empty string literal "" the static below is built from (the terminator of another literal in the image)
extern const char DAT_142c4bb83[];
extern uint32_t DAT_1458d0688;
extern BSFixedStringCS DAT_1458d0680;
void QEmptyString_2_destroy_empty();

// Q14: the function-local static "empty" of the engine's empty-string accessor written out by hand, because the
// shared symbol map has no name for its guard yet
inline const BSFixedStringCS& EmptyStringCS()
{
    if (!(DAT_1458d0688 & 1)) {
        DAT_1458d0688 |= 1;
        new (&DAT_1458d0680) BSFixedStringCS(DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty);
    }
    return DAT_1458d0680;
}

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }
    ~MemoryContextScope() { etMemContextS = iPrevious; }

    int32_t iPrevious;
};

namespace BSStorageDefs {
enum ErrorCode {
    kErrorNone = 0
};
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, void* apBuffer) const;

    template <class T>
    BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        // Q14: align(8) is shaping: the game keeps each of these 2- and 4-byte temporaries in its own 8-byte stack unit
        __declspec(align(8)) T temp;
        BSStorageDefs::ErrorCode eError = Read(sizeof(T), &temp);
        if (eError == BSStorageDefs::kErrorNone)
            arValue = temp;
        return eError;
    }

    BSStorageDefs::ErrorCode ReadString(BSFixedStringCS& arString, bool abShortLength) const
    {
        uint32_t uiLength = 0;
        BSStorageDefs::ErrorCode eError;
        if (abShortLength) {
            uint16_t usLength = 0;
            eError = Read(usLength);
            uiLength = usLength;
        } else {
            eError = Read(uiLength);
        }
        if (eError == BSStorageDefs::kErrorNone) {
            if (uiLength) {
                MemoryManager::AutoScrapBuffer buffer(uiLength + 1, 8);
                char* pBuffer = static_cast<char*>(buffer.pPtr);
                eError = Read(uiLength, pBuffer);
                pBuffer[uiLength] = 0;
                arString = pBuffer;
            } else {
                arString = EmptyStringCS();
            }
        }
        return eError;
    }

    BSStorageDefs::ErrorCode ReadString(BSFixedString& arString, bool abShortLength) const
    {
        BSFixedStringCS string;
        BSStorageDefs::ErrorCode eError = ReadString(string, abShortLength);
        arString = BSFixedString(string);
        return eError;
    }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    ~BSTSmartPointer()
    {
        if (pPtr) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pPtr->uiRefCount)) == 0)
                delete pPtr;
        }
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// @f4-second-body 0x14133d640
template <class T, class RefManager>
const BSTSmartPointer<T, RefManager>& BSTSmartPointer<T, RefManager>::operator=(const BSTSmartPointer& arOther)
{
    T* pOld = pPtr;
    if (arOther.pPtr != pOld) {
        if (arOther.pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&arOther.pPtr->uiRefCount));
        pPtr = arOther.pPtr;
        if (pOld) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
    }
    return *this;
}

struct BSTScatterTableDefaultKVStorage;
struct BSTSetKeyValuePolicy;
template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    BSTScatterTableEntry(const K& arKey, const V& arValue, BSTScatterTableEntry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

extern const uint32_t DAT_14380b50c;

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {
        void operator()(const typename Traits::mapped_type&) const {}
    };
    typedef typename Traits::entry_type entry_type;

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiGood(0), pSentinel(reinterpret_cast<const entry_type*>(&DAT_14380b50c)) {}

    template <class Functor>
    bool SetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue, Functor& arFunctor);
    entry_type* GetNewEntry(entry_type* apEntries);
    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue);

    uint32_t QSize() const { return uiSize - uiFree; }
    bool QEmpty() const { return QSize() == 0; }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

// @f4-second-body 0x14133de00
template <class Traits>
void BSTScatterTableKernel<Traits>::ConstructEntry(entry_type* apEntry, entry_type* apNext, const typename Traits::key_type& arKey,
    const typename Traits::mapped_type& arValue)
{
    new (apEntry) entry_type(arKey, arValue, apNext);
}

// @f4-second-body 0x14133c5b0
template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey,
    const typename Traits::mapped_type& arValue, Functor& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext) {
        ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
        --uiFree;
        return true;
    }
    entry_type* pFound = pEntry;
    do {
        if (pFound->kKey == arKey) {
            arFunctor(pFound->kValue);
            pFound->kValue = arValue;
            return true;
        }
        pFound = pFound->pNext;
    } while (pFound != pSentinel);
    entry_type* pNew = GetNewEntry(apEntries);
    if (!pNew)
        return false;
    uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->kKey.pData), 0);
    entry_type* pHome = &apEntries[uiHash & (uiSize - 1)];
    if (pEntry == pHome) {
        ConstructEntry(pNew, pEntry->pNext, arKey, arValue);
        pEntry->pNext = pNew;
    } else {
        while (pHome->pNext != pEntry)
            pHome = pHome->pNext;
        memcpy_s(pNew, sizeof(entry_type), pEntry, sizeof(entry_type));
        pHome->pNext = pNew;
        ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
    }
    return true;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    BSTScatterTableBase() : pEntries(0) {}

    void Reserve(uint32_t auiCount) { ReserveImpl(auiCount); }

    __forceinline void SetAt(uint32_t auiHash, const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel<Traits>::SetAt(pEntries, auiHash, arKey, arValue, functor))
            Rehash();
    }

    template <class Function>
    void Clear(Function& arFunction)
    {
        KillTable(arFunction, true);
    }

    void* unk18;
    entry_type* pEntries;

protected:
    void ReserveImpl(uint32_t auiCount);

private:
    void Rehash();
    template <class Function>
    void KillTable(Function& arFunction, bool abFree);
};

namespace BSScript {
class Object;
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
}

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
typedef BSTScatterTableBase<BSTScatterTableTraits<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ObjectPtr>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy> >, 8> >
    ObjectSetTable;

void BSTScatterTableKernel_NoOpFunctor_2(const ObjectPtr& arLeft, const ObjectPtr& arRight);

// Q14: stand-in for BSTSet<BSTSmartPointer<BSScript::Object>>
class ObjectSet {
public:
    ~ObjectSet() { kTable.Clear(BSTScatterTableKernel_NoOpFunctor_2); }
    bool QEmpty() const { return kTable.QEmpty(); }

    void* unk00;
    ObjectSetTable kTable;
};

// Q14: stand-in for the functor LoadSet is given here
struct LoadObjectFunctor {
    LoadObjectFunctor(const BSStorage& arStorage, const BSScript::IVMSaveLoadInterface& arSaveLoadInterface) :
        rStorage(arStorage), rSaveLoadInterface(arSaveLoadInterface)
    {
    }

    const BSStorage& rStorage;
    const BSScript::IVMSaveLoadInterface& rSaveLoadInterface;
};

bool GameScript_LoadSet(ObjectSet& arSet, const LoadObjectFunctor& arLoadFunctor, const BSStorage& arStorage, bool& arDataValid);

namespace GameScript {
namespace Internal {
class EventRegistrationObjectList {
public:
    EventRegistrationObjectList() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    bool Load(const BSScript::IVMSaveLoadInterface& arSaveLoadInterface, const BSScript::IHandleReaderWriter& arHandleReaderWriter,
        const BSStorage& arStorage, bool& arDataValid)
    {
        MemoryContextScope context(0x12);
        return GameScript_LoadSet(kObjects, LoadObjectFunctor(arStorage, arSaveLoadInterface), arStorage, arDataValid);
    }

    uint32_t uiRefCount;
    ObjectSet kObjects;
};
}
}

typedef BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount> ListPtr;
typedef BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, ListPtr, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, ListPtr, BSTScatterTableDefaultKVStorage> >, 8> >
    ListMapTable;

// Q14: stand-in for BSTHashMap<BSFixedString, BSTSmartPointer<EventRegistrationObjectList>>
class ListMap {
public:
    void Reserve(uint32_t auiCount) { kTable.Reserve(auiCount); }
    void SetAt(const BSFixedString& arKey, const ListPtr& arValue)
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        kTable.SetAt(uiHash, arKey, arValue);
    }

    void* unk00;
    ListMapTable kTable;
};

// Q14: stand-in for the key-loading functor
struct LoadKeyFunctor {
    bool operator()(BSFixedString& arKey) const { return rStorage.ReadString(arKey, true) == BSStorageDefs::kErrorNone; }

    const BSStorage& rStorage;
};

// src: PC_PDB_2019 0x14133bb40
bool GameScript_LoadMap(ListMap& aMapToLoad, const LoadKeyFunctor& aLoadKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
    const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool& arDataValid)
{
    uint32_t uiCount = 0;
    bool bResult = aStorage.Read(uiCount) == BSStorageDefs::kErrorNone;
    aMapToLoad.Reserve(uiCount);
    BSFixedString key;
    for (uint32_t i = 0; bResult && i < uiCount; ++i) {
        bool entryValid = true;
        bResult = aLoadKeyFunctor(key);
        if (bResult) {
            GameScript::Internal::EventRegistrationObjectList* pnewValue = new GameScript::Internal::EventRegistrationObjectList;
            ListPtr spnewValue(pnewValue);
            bResult = pnewValue->Load(aSaveLoadInterface, aHandleReaderWriter, aStorage, entryValid);
            if (bResult && entryValid && !pnewValue->kObjects.QEmpty())
                aMapToLoad.SetAt(key, spnewValue);
        }
        arDataValid = arDataValid && entryValid;
    }
    return bResult;
}
}   // namespace f4m_14133bb40

// @f4 0x14133c7b0
// GameScript::`anonymous namespace'::UnregisterForAllEvents<GameScript::Internal::EventRegistrationObjectList>   bgsgamescriptmenueventhandler.cpp:34
namespace f4m_14133c7c0 {
// src: PC_PDB_2019 (BSFixedString: the pooled string entry)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    static const BSFixedString& QEmptyString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    bool operator!=(const BSFixedString& arOther) const { return pData != arOther.pData; }

    void* pData;
};

// The engine's shared empty string. Its function-local static is mapped under BSShaderDataEmptyPath, and the kept copy
// of BSFixedString::QEmptyString (0x140158810) uses that same static, so QEmptyString returns it.
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}
inline const BSFixedString& BSFixedString::QEmptyString() { return BSShaderDataEmptyPath(); }

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pOld = pPtr;
        if (pOld != arRhs.pPtr)
        {
            pPtr = arRhs.pPtr;
            if (pPtr)
                _InterlockedIncrement(&pPtr->uiRefCount);
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTScatterTable building blocks)
struct BSTScatterTableDefaultKVStorage
{
};
struct BSTSetKeyValuePolicy
{
};
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

struct lambda_d8beac9d3c655f78b182d2a53c786ef5;

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    ~BSTScatterTableBase() { KillTable(BSTScatterTableKernel_NoOpFunctor_2, true); }

    unsigned int QSize() const { return uiCapacity - uiFree; }
    void BSTScatterTableBase_ConditionalRemoveImpl(lambda_d8beac9d3c655f78b182d2a53c786ef5& arFunctor);     // ConditionalRemoveImpl<lambda> (no map name)

private:
    static void BSTScatterTableKernel_NoOpFunctor_2(const Key& akKey, const Value& akValue);     // destroys one entry (no map name)
    template <class F>
    void KillTable(F& afnDestroy, bool abFree);

public:

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    Entry* pSentinel;           // 0x10
    void* pAllocatorPad;        // 0x18
    Entry* pEntries;            // 0x20
};

namespace BSScript
{
class Object;
}
typedef BSTSmartPointer<BSScript::Object> ObjectPtr;


namespace GameScript
{
namespace Internal
{
// src: PC_PDB_2019 (GameScript::Internal::EventRegistrationObjectList: reference count, then a set of objects)
class EventRegistrationObjectList
{
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ObjectPtr>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy> >, 8> > ObjectSet;

    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void RemoveAllRegistrations(const ObjectPtr& arObject);
    bool IsEmpty() const { return kObjects.QSize() == 0; }

    long uiRefCount;        // 0x00
    char cPad04[0xc];
    ObjectSet kObjects;     // 0x10
};
}
}

typedef BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList> ListPtr;

template <class Key, class Value>
struct BSTDefaultScatterTable
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
};

// The closure of the lambda that strips one object from every menu's list (body out of line, no map name).
struct lambda_d8beac9d3c655f78b182d2a53c786ef5
{
    const ObjectPtr& apObject;
};

// src: PC_PDB_2019 (BSTHashMapBase<Traits>: 8 bytes, then the scatter table)
template <class Traits>
class BSTHashMapBase
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
    typedef typename Table::Entry Entry;

    bool GetAt(const Key& akKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        Entry* pFound = 0;
        if (kTable.pEntries)
        {
            Entry* pEntry = &kTable.pEntries[uiHash & (kTable.uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == akKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != kTable.pSentinel);
            }
        }
        const bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->value;
        return bFound;
    }
    bool Remove(const Key& akKey);
    // Removes the entries the functor marks.
    template <class F>
    void ConditionalRemove(F& aFunctor) { kTable.BSTScatterTableBase_ConditionalRemoveImpl(aFunctor); }

    void* pPad00;
    Table kTable;   // 0x08
};

// src: PC_PDB_2019 (BSTHashMap<K, V, Table>)
template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
// src: PC_PDB_2019 0x14133c7c0
template <class List>
void UnregisterForAllEvents(const ObjectPtr& apObject, const BSFixedString& arMenuName, BSTHashMap<BSFixedString, BSTSmartPointer<List>, BSTDefaultScatterTable>& arMap)
{
    if (arMenuName != BSFixedString::QEmptyString())
    {
        BSTSmartPointer<List> spList;
        if (arMap.GetAt(arMenuName, spList))
        {
            bool bremove = !spList;
            if (!bremove)
            {
                spList->RemoveAllRegistrations(apObject);
                bremove = spList->IsEmpty();
            }
            if (bremove)
                arMap.Remove(arMenuName);
        }
    }
    else
    {
        lambda_d8beac9d3c655f78b182d2a53c786ef5 kFunctor = { apObject };
        arMap.ConditionalRemove(kFunctor);
    }
}

template void UnregisterForAllEvents<Internal::EventRegistrationObjectList>(const ObjectPtr&, const BSFixedString&,
    BSTHashMap<BSFixedString, ListPtr, BSTDefaultScatterTable>&);
}
}   // namespace f4m_14133c7c0
