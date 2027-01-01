#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "BSFixedString.h"
#include "BSTEventSink.h"

// @f4 0x141474b50
// GameScript::TrackedStatsEventHandler::LoadGame   bgsgamescripttrackedstatseventhandler.cpp:288
namespace f4m_141474b60 {
struct BSStorage {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual int vf20(size_t size, void* out);
};

struct Obj_141474b60 {
    uint64_t unk00[3];
    BSSpinLock lock_18;
    uint64_t sub_20;
};

extern bool GameScript_LoadMap(void* sub, BSStorage** pStorage, void* a2, void* a3, BSStorage* storage, void* a6);

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock(nullptr);
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

bool __fastcall GameScript_TrackedStatsEventHandler_LoadGame(Obj_141474b60* self, void* a2, void* a3, uint16_t ver, BSStorage* storage, void* a6) {
    LockGuard guard(&self->lock_18);
    if (ver <= 0xb) {
        uint32_t tmpCount;
        int err = storage->vf20(4, &tmpCount);
        uint32_t count = (err == 0) ? tmpCount : 0;
        bool ok = (err == 0);
        for (uint32_t i = 0; i < count && ok; ++i) {
            uint64_t dummy;
            ok = storage->vf20(8, &dummy) == 0;
        }
        return ok;
    }
    BSStorage* s = storage;
    return GameScript_LoadMap(&self->sub_20, &s, a2, a3, storage, a6);
}
}   // namespace f4m_141474b60

// @f4 0x1414752d0
// GameScript::Internal::StatsEventList::Register   bgsgamescripttrackedstatseventhandler.cpp:79
namespace f4m_1414752e0 {
// Sets the value stored for an object in a keyed list, adding a new entry when the object is not listed yet.

// A reference-counted object; the class is not identified yet.
class Unknown1414752e0Object;

void BSScript_Object_IncRef(Unknown1414752e0Object* object);
int BSScript_Object_DecRef(Unknown1414752e0Object* object);
void BSScript_Object_dtor(Unknown1414752e0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1414752e0Object.
class Unknown1414752e0Ref {
public:
    explicit Unknown1414752e0Ref(Unknown1414752e0Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    Unknown1414752e0Ref(Unknown1414752e0Ref&& other) : object(other.object)
    {
        other.object = 0;
    }
    ~Unknown1414752e0Ref()
    {
        Unknown1414752e0Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1414752e0Object* object;
};

struct Unknown1414752e0Entry
{
    Unknown1414752e0Entry(Unknown1414752e0Ref&& key, uint32_t value) : key(static_cast<Unknown1414752e0Ref&&>(key)), value(value) {}

    Unknown1414752e0Ref key;
    uint32_t value;
};

struct Unknown1414752e0EntryArray
{
    uint32_t Find(const Unknown1414752e0Ref& key) const
    {
        uint32_t count = base.size;
        uint32_t found = 0xFFFFFFFF;
        for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
            if (static_cast<Unknown1414752e0Entry*>(allocator.data)[i].key.object == key.object) {
                found = i;
            }
        }
        return found;
    }

    void Add(Unknown1414752e0Entry&& entry)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(Unknown1414752e0Entry));
        new (static_cast<Unknown1414752e0Entry*>(allocator.data) + index) Unknown1414752e0Entry(static_cast<Unknown1414752e0Ref&&>(entry.key), entry.value);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class Unknown1414752e0List
{
public:
    void SetValue(const Unknown1414752e0Ref& key, uint32_t value);

    uint64_t unk00;
    Unknown1414752e0EntryArray entries;
};

void Unknown1414752e0List::SetValue(const Unknown1414752e0Ref& key, uint32_t value)
{
    uint32_t index = entries.Find(key);
    if (index != 0xFFFFFFFF) {
        static_cast<Unknown1414752e0Entry*>(entries.allocator.data)[index].value = value;
    } else {
        entries.Add(Unknown1414752e0Entry(Unknown1414752e0Ref(key.object), value));
    }
}
}   // namespace f4m_1414752e0

// @f4 0x1414755c0
// GameScript::Internal::StatsEventList::Load   bgsgamescripttrackedstatseventhandler.cpp:161
namespace f4m_1414755d0 {
extern const void* const DAT_142c496c8[];
extern const void* const DAT_142c4a948[];
extern const void* const DAT_142db5c78[];

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(char* apBuffer, uint32_t* apFence);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* pData;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

namespace BSScript
{
    class Object
    {
    public:
        ~Object();
        void IncRef();
        uint32_t DecRef();

        static void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(); }
        ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(); }

        void BSScript_ICachedErrorMessage_ctor();
        void BSScript_ICachedErrorMessage_dtor();

        const void* const* pVTable;
    };

    namespace Internal
    {
        struct CachedErrorMessageBase : ICachedErrorMessage
        {
            CachedErrorMessageBase(const void* const* apVTable) { pVTable = apVTable; }
        };

        template <class F>
        struct CachedErrorMessageImpl : CachedErrorMessageBase
        {
            CachedErrorMessageImpl(const void* const* apVTable, const F& arFunctor) : CachedErrorMessageBase(apVTable), rFunctor(arFunctor) {}

            const F& rFunctor;
            BSFixedString sMessage;
        };
    }

    namespace ErrorLogger
    {
        enum Severity { kInfo = 0, kWarning = 1, kError = 2, kFatal = 3 };
    }

    class IVirtualMachine
    {
    public:
        virtual void DeleteThis(uint32_t auiFlags);
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void VirtualSlot10();
        virtual void VirtualSlot11();
        virtual void VirtualSlot12();
        virtual void VirtualSlot13();
        virtual void VirtualSlot14();
        virtual void VirtualSlot15();
        virtual void VirtualSlot16();
        virtual void VirtualSlot17();
        virtual void VirtualSlot18();
        virtual void VirtualSlot19();
        virtual void VirtualSlot20();
        virtual void VirtualSlot21();
        virtual void VirtualSlot22();
        virtual void VirtualSlot23();
        virtual void VirtualSlot24();
        virtual void VirtualSlot25();
        virtual void VirtualSlot26();
        virtual void VirtualSlot27();
        virtual void VirtualSlot28();
        virtual void VirtualSlot29();
        virtual void VirtualSlot30();
        virtual void VirtualSlot31();
        virtual void VirtualSlot32();
        virtual void VirtualSlot33();
        virtual void VirtualSlot34();
        virtual void VirtualSlot35();
        virtual void VirtualSlot36();
        virtual void VirtualSlot37();
        virtual void VirtualSlot38();
        virtual void VirtualSlot39();
        virtual void VirtualSlot40();
        virtual void VirtualSlot41();
        virtual void VirtualSlot42();
        virtual void VirtualSlot43();
        virtual void VirtualSlot44();
        virtual void VirtualSlot45();
        virtual void VirtualSlot46();
        virtual void VirtualSlot47();
        virtual void VirtualSlot48();
        virtual void VirtualSlot49();
        virtual void VirtualSlot50();
        virtual void VirtualSlot51();
        virtual void VirtualSlot52();
        virtual void VirtualSlot53();
        virtual void VirtualSlot54();
        virtual void VirtualSlot55();
        virtual void VirtualSlot56();
        virtual void VirtualSlot57();
        virtual void VirtualSlot58();
        virtual void VirtualSlot59();
        virtual void VirtualSlot60();
        virtual void TraceStack(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity);

        void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
        void DecRef()
        {
            if (_InterlockedDecrement((long*)&uiRefCount) == 0)
                DeleteThis(1);
        }

        volatile uint32_t uiRefCount;
    };

    class IVMSaveLoadInterface
    {
    public:
        virtual void VirtualSlot00();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void VirtualSlot10();
        virtual bool GetObjectFromHandle(uint64_t auiHandle, BSTSmartPointer<Object>& arspObject) const;
    };

    struct IHandleReaderWriter;
}

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObject) : pObject(0) { if (apObject) { pObject = apObject; apObject->IncRef(); } }
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pObject(arPointer.pObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    BSTSmartPointer(BSTSmartPointer&& arPointer) : pObject(arPointer.pObject) { arPointer.pObject = 0; }
    ~BSTSmartPointer()
    {
        if (pObject)
            pObject->DecRef();
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

template <>
inline BSTSmartPointer<BSScript::Object>::~BSTSmartPointer()
{
    BSScript::Object* p = pObject;
    if (p && p->DecRef() == 0)
        delete p;
}

template <class A, class B>
struct BSTTuple
{
    BSTTuple(const A& arFirst, const B& arSecond) : first(arFirst), second(arSecond) {}
    BSTTuple(BSTTuple&& arOther) : first(static_cast<A&&>(arOther.first)), second(arOther.second) {}

    A first;
    B second;
};

struct HeapAllocatorFunctorBase
{
    HeapAllocatorFunctorBase(BSTArrayHeapAllocator* apAllocator) : pVTable(DAT_142c4a948), allocator(apAllocator) {}

    operator BSTArrayBase::IAllocatorFunctor&() { return *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(this); }

    const void* pVTable;
    BSTArrayHeapAllocator* allocator;
};

struct HeapAllocatorFunctor : HeapAllocatorFunctorBase
{
    HeapAllocatorFunctor(BSTArrayHeapAllocator* apAllocator) : HeapAllocatorFunctorBase(apAllocator) {}
    ~HeapAllocatorFunctor() { pVTable = DAT_142c496c8; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void push_back(T&& arItem)
    {
        uint32_t uiIndex;
        {
            HeapAllocatorFunctor functor(this);
            uiIndex = BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
        }
        new (&static_cast<T*>(data)[uiIndex]) T(static_cast<T&&>(arItem));
    }
};

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual int Read(uint64_t auiNumBytes, uint8_t* apBuffer) const;

    template <class T>
    int Read(T& arValue) const
    {
        T value;
        int error = Read(sizeof(T), (uint8_t*)&value);
        if (error == 0)
            arValue = value;
        return error;
    }

    uint64_t unk08;
    void* upStreamBuffer;
    bool UseStreamBuffer;
};

class GameVM
{
public:
    uint8_t unk00[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
};

extern GameVM* DAT_1458d3308;

class BSIntrusiveRefCounted
{
public:
    volatile uint32_t uiRefCount;
};

namespace GameScript
{
    namespace Internal
    {
        struct ObjectHandleArgs
        {
            const uint64_t& robjectHandle;
        };

        class StatsEventList : public BSIntrusiveRefCounted
        {
        public:
            bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter&, const BSStorage& aStorage, bool& arDataValid);

            BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object>, int>, BSTArrayHeapAllocator> Objects;
        };

        // src: PC_PDB_2019 0x1414755d0
        bool StatsEventList::Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter&, const BSStorage& aStorage, bool& arDataValid)
        {
            uint32_t uiCount = 0;
            bool bResult = aStorage.Read(uiCount) == 0;
            for (uint32_t i = 0; bResult && i < uiCount; ++i) {
                uint64_t objectHandle = 0;
                int iValue;
                bResult = aStorage.Read(objectHandle) == 0 && aStorage.Read(iValue) == 0;
                if (bResult) {
                    BSTSmartPointer<BSScript::Object> spobject;
                    if (aSaveLoadInterface.GetObjectFromHandle(objectHandle, spobject)) {
                        Objects.push_back(BSTTuple<BSTSmartPointer<BSScript::Object>, int>(spobject, iValue));
                    } else {
                        arDataValid = false;
                        BSTSmartPointer<BSScript::IVirtualMachine> spVM(DAT_1458d3308->spVM.pObject);
                        const ObjectHandleArgs args = { objectHandle };
                        spVM->TraceStack(BSScript::Internal::CachedErrorMessageImpl<ObjectHandleArgs>(DAT_142db5c78, args), BSScript::ErrorLogger::kError);
                    }
                }
            }
            return bResult;
        }
    }
}
}   // namespace f4m_1414755d0

// @f4 0x141476870
// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_1c5c8b85905ee524e7d7e4692efa3706> >   bstarray.h:614
namespace f4m_141476880 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        const uint32_t uiTail = size - uiIndex - 1;
        const uint32_t uiMove = uiTail < 1 ? uiTail : 1;
        static_cast<T*>(Allocator::data)[uiIndex].~T();
        MoveItems(Allocator::data, uiIndex, size - uiMove, uiMove, sizeof(T));
        --size;
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::Object: intrusively counted, freed through the memory manager)
    class Object
    {
    public:
        ~Object();
        unsigned int DecRef();

        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }

    T* pPtr;
};

typedef BSTTuple<BSTSmartPointer<BSScript::Object>, int> TrackedStatTarget;   // a script object and the stat value it waits for

// `anonymous namespace'::DispatchTrackedStatsEvent
void DispatchTrackedStatsEvent_f(const TrackedStatTarget& arTarget, void* apStatData, int aiStatValue, void* apDispatchData);

// The lambda in BGSGameScriptTrackedStatsEventHandler.cpp that sends the event to the targets the stat value has
// reached and drops them (names of the captures assumed).
class lambda_1c5c8b85905ee524e7d7e4692efa3706
{
public:
    BSContainer::ForEachResult operator()(const TrackedStatTarget& arTarget, bool& rbRemove) const
    {
        rbRemove = iStatValue >= arTarget.second;
        if (rbRemove)
            DispatchTrackedStatsEvent_f(arTarget, pStatData, iStatValue, pDispatchData);
        return BSContainer::Continue;
    }

    void* pStatData;
    int iStatValue;
    void* pDispatchData;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x141476880
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSTArrayIterator<T> it = begin();
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<TrackedStatTarget>::ConditionalRemove<lambda_1c5c8b85905ee524e7d7e4692efa3706>(const lambda_1c5c8b85905ee524e7d7e4692efa3706& aFunctor, bool abRemoveFast);
}   // namespace f4m_141476880

// @f4 0x141476c10
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:606
namespace f4m_141476c20 {
extern void BSTSmartPointerIntrusiveRefCount_Release(void* ptr);
extern void BSFixedString_dtor(void* str);

struct FixedStr_141476c20 {
    uint64_t data;
    __forceinline ~FixedStr_141476c20() {
        BSFixedString_dtor(this);
    }
};

struct SmartPtr_141476c20 {
    void* ptr;
    __forceinline ~SmartPtr_141476c20() {
        BSTSmartPointerIntrusiveRefCount_Release(ptr);
    }
};

struct ScatterEntry_141476c20 {
    FixedStr_141476c20 key;
    SmartPtr_141476c20 value;
    ScatterEntry_141476c20* next;

    __forceinline ~ScatterEntry_141476c20() {
        next = 0;
    }
};

struct AlwaysMatch_141476c20 {};

struct ScatterTable_141476c20 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141476c20* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_141476c20* entries, uint32_t hash, const FixedStr_141476c20* key, AlwaysMatch_141476c20* pred);
};

// src: PC_PDB_2019 0x141476c20
bool ScatterTable_141476c20::ConditionalRemoveAt(ScatterEntry_141476c20* entries, uint32_t hash, const FixedStr_141476c20* key, AlwaysMatch_141476c20* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_141476c20* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_141476c20* prev = 0;
            do {
                if (cur->key.data == key->data) {
                    ScatterEntry_141476c20* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_141476c20();
                    } else {
                        cur->~ScatterEntry_141476c20();
                        memcpy_s(cur, sizeof(ScatterEntry_141476c20), next, sizeof(ScatterEntry_141476c20));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141476c20

// @f4 0x1414772b0
// GameScript::GetFromMapCallAndClear<BSFixedString,GameScript::Internal::StatsEventList,<lambda_a46d6316c232e61a5baa923f7276f6a7> >   bgsgamescriptutils.h:335
namespace f4m_1414772c0 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<BSFixedString, GameScript::Internal::StatsEventList, <lambda_a46d6316c232e61a5baa923f7276f6a7> >, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (operator== over two BSFixedString, the free function), with the body of the game's own copy
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs)
{
    return aLhs.pData == aRhs.pData;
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

    const BSTSmartPointer& operator=(T* apRhs)
    {
        T* pOldPtr = pPtr;
        if (apRhs != pOldPtr)
        {
            pPtr = RefCountPolicy<T>::Acquire(apRhs);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(aRhs.pPtr);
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

// src: PDB 1.10.155 (class template BSTScatterTableKernel; the nested functor of the traits)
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

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const { return &apTable[HashToIndex(auiHashValue)]; }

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

    // src: PC_PDB_2019 0x141476c20
    template <class TFunctor>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, TFunctor& arFunctor);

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

// src: PDB 1.10.155 (struct template BSTTuple: First, Second)
template <class FirstType, class SecondType>
struct BSTTuple
{
    FirstType First;
    SecondType Second;
};

namespace BSScript
{
    class Object;
    class IVirtualMachine;
}

namespace BSContainer
{
    // src: PDB 1.10.155 (enumeration ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (struct TESTrackedStatsEvent: members; the size, 0x10)
struct TESTrackedStatsEvent
{
    BSFixedString sStat;  // 00
    int iValue;           // 08
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base; the array's element is BSTTuple)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 0x141476880 (ConditionalRemove over the map's lambda type)
    template <class TFunctor>
    void ConditionalRemove(const TFunctor& aFunctor, bool abRemoveFast);

    // src: PC_PDB_2019 0x141478f00 (BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, int>,
    // BSTArrayHeapAllocator>::Clear)
    void Clear(bool abFreeMemory);

    ~BSTArray() { Clear(true); }
};

// The closure of GameScript::Internal::StatsEventList::DispatchEvents's lambda, named as the shared map names the game's lambda
// type for the ConditionalRemove instance this unit calls (the PDB's lambda is local to DispatchEvents); its call operator is
// declared only: it runs only inside that called instance.
// src: PDB 1.10.155 (captures of DispatchEvents::__l6::<lambda_1c5c8b85905ee524e7d7e4692efa3706>)
class lambda_1c5c8b85905ee524e7d7e4692efa3706
{
public:
    BSContainer::ForEachResult operator()(const BSTTuple<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, int>& arEntry, bool& arbRemove) const;

    lambda_1c5c8b85905ee524e7d7e4692efa3706(const BSFixedString& aStat, const int& aValue, BSScript::IVirtualMachine& arVM)
        : aStat(aStat), aValue(aValue), arVM(arVM) {}

    const BSFixedString& aStat;
    const int aValue;
    BSScript::IVirtualMachine& arVM;
};

namespace GameScript
{
    namespace Internal
    {
        // src: PDB 1.10.155 (DispatchEvents; the shared map has no name at this address; base, Objects, QEmpty; the size, 0x20)
        class StatsEventList : public BSIntrusiveRefCounted
        {
        public:
            bool QEmpty() const { return Objects.size == 0; }

            void DispatchEvents(const BSFixedString& aStat, const int aValue, BSScript::IVirtualMachine& arVM)
            {
                Objects.ConditionalRemove(lambda_1c5c8b85905ee524e7d7e4692efa3706(aStat, aValue, arVM), true);
            }

            BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator> Objects;  // 08
        };
    }

    // src: PDB 1.10.155 (class TrackedStatsEventHandler: bases, members; the size, 0x50); the PDB's empty BSTSingletonSDM
    // base (public, at +0x8) is the gap named by offset: the stand-ins give an empty base no storage of its own
    class TrackedStatsEventHandler : private BSTEventSink<TESTrackedStatsEvent>
    {
    public:
        uint8_t unknown008[0x8];                                                                                                                          // 08
        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;                                                                // 10
        BSSpinLock TrackedStatsLock;                                                                                                                      // 18
        BSTHashMap<BSFixedString, BSTSmartPointer<Internal::StatsEventList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> RegisteredObjects;  // 20
    };
}

// The lambda of GameScript::TrackedStatsEventHandler::ProcessEvent, written out as the closure the compiler generates (its
// captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (captures of <lambda_a46d6316c232e61a5baa923f7276f6a7>)
struct ProcessEventVisit
{
    void operator()(const BSTSmartPointer<GameScript::Internal::StatsEventList, BSTSmartPointerIntrusiveRefCount>& aspList) const
    {
        aspList->DispatchEvents(aEvt.sStat, aEvt.iValue, *__this->spVM);
    }

    const TESTrackedStatsEvent& aEvt;
    GameScript::TrackedStatsEventHandler* __this;
};

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<BSFixedString, GameScript::Internal::StatsEventList, <lambda_a46d6316c232e61a5baa923f7276f6a7> >)
void GameScript_GetFromMapCallAndClear(BSTHashMap<BSFixedString, BSTSmartPointer<GameScript::Internal::StatsEventList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& arMap,
                   const BSFixedString& arKeyToFind,
                   const ProcessEventVisit& aFunctor)
{
    BSTSmartPointer<GameScript::Internal::StatsEventList, BSTSmartPointerIntrusiveRefCount> pvalue;
    if (arMap.GetAt(arKeyToFind, pvalue))
    {
        // Q14: whether the stats event list is null or empty, kept for the bytes (the PDB lists no such local)
        bool bEmpty = !pvalue;
        if (!bEmpty)
        {
            aFunctor(pvalue);
            bEmpty = pvalue->QEmpty();
        }
        if (bEmpty)
            arMap.Remove(arKeyToFind);
    }
}
}   // namespace f4m_1414772c0

// @f4 0x1414773e0
// GameScript::GetFromMapCallAndClear<BSFixedString,GameScript::Internal::StatsEventList,<lambda_f42dd06617fc23b9f4f6b11ee1a5c7d4> >   bgsgamescriptutils.h:335
namespace f4m_1414773f0 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<BSFixedString, GameScript::Internal::StatsEventList, <lambda_f42dd06617fc23b9f4f6b11ee1a5c7d4> >, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (operator== over two BSFixedString, the free function), with the body of the game's own copy
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs)
{
    return aLhs.pData == aRhs.pData;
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

    const BSTSmartPointer& operator=(T* apRhs)
    {
        T* pOldPtr = pPtr;
        if (apRhs != pOldPtr)
        {
            pPtr = RefCountPolicy<T>::Acquire(apRhs);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(aRhs.pPtr);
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

// src: PDB 1.10.155 (class template BSTScatterTableKernel; the nested functor of the traits)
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

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const { return &apTable[HashToIndex(auiHashValue)]; }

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

    // src: PC_PDB_2019 0x141476c20
    template <class TFunctor>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, TFunctor& arFunctor);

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

// src: PDB 1.10.155 (struct template BSTTuple: First, Second)
template <class FirstType, class SecondType>
struct BSTTuple
{
    FirstType First;
    SecondType Second;
};

namespace BSScript
{
    class Object;
}

namespace BSContainer
{
    // src: PDB 1.10.155 (enumeration ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// The lambda of GameScript::Internal::StatsEventList::Unregister, written out as the closure the compiler generates (its
// captures and its call operator), because the checker binds only placeholders. Its call operator is declared only: it runs
// only inside the declared-only BSTArray_ConditionalRemove instance below.
// src: PDB 1.10.155 (captures of <lambda_ef2178286cf8ea5b696cc80449437bd4>)
struct UnregisterListVisit
{
    BSContainer::ForEachResult operator()(const BSTTuple<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, int>& arEntry, bool& arbRemove) const;

    UnregisterListVisit(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& aAspObject) : aspObject(aAspObject) {}

    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& aspObject;
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base; the array's element is BSTTuple)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 0x141478f00 (BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, int>,
    // BSTArrayHeapAllocator>::Clear)
    void Clear(bool abFreeMemory);

    ~BSTArray() { Clear(true); }

    // BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator>::ConditionalRemove<<lambda_ef2178286cf8ea5b696cc80449437bd4> >
    // (src: PDB 1.10.155): the shared map has no name at this address.
    void BSTArray_ConditionalRemove(const UnregisterListVisit& aFunctor, bool abRemoveFast);
};

namespace GameScript
{
    namespace Internal
    {
        // src: PDB 1.10.155 (Unregister; the shared map has no name at this address; base, Objects, QEmpty; the size, 0x20)
        class StatsEventList : public BSIntrusiveRefCounted
        {
        public:
            bool QEmpty() const { return Objects.size == 0; }

            void Unregister(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& aspObject)
            {
                Objects.BSTArray_ConditionalRemove(UnregisterListVisit(aspObject), true);
            }

            BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator> Objects;  // 08
        };
    }
}

// The lambda of GameScript::TrackedStatsEventHandler::UnregisterObjForEvent, written out as the closure the compiler generates
// (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (captures of <lambda_f42dd06617fc23b9f4f6b11ee1a5c7d4>)
struct UnregisterObjForEventVisit
{
    void operator()(const BSTSmartPointer<GameScript::Internal::StatsEventList, BSTSmartPointerIntrusiveRefCount>& aspList) const
    {
        aspList->Unregister(aspObject);
    }

    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& aspObject;
};

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<BSFixedString, GameScript::Internal::StatsEventList, <lambda_f42dd06617fc23b9f4f6b11ee1a5c7d4> >)
void GameScript_GetFromMapCallAndClear_2(BSTHashMap<BSFixedString, BSTSmartPointer<GameScript::Internal::StatsEventList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& arMap,
                   const BSFixedString& arKeyToFind,
                   const UnregisterObjForEventVisit& aFunctor)
{
    BSTSmartPointer<GameScript::Internal::StatsEventList, BSTSmartPointerIntrusiveRefCount> pvalue;
    if (arMap.GetAt(arKeyToFind, pvalue))
    {
        // Q14: whether the stats event list is null or empty, kept for the bytes (the PDB lists no such local)
        bool bEmpty = !pvalue;
        if (!bEmpty)
        {
            aFunctor(pvalue);
            bEmpty = pvalue->QEmpty();
        }
        if (bEmpty)
            arMap.Remove(arKeyToFind);
    }
}
}   // namespace f4m_1414773f0
