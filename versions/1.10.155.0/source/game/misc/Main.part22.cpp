#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <windows.h>
#include <string.h>
#include <intrin.h>
#include "Setting.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <stdlib.h>

// @f4 0x140d43a40
// BSTSingletonSDM<PlayerRegionState,BSTSingletonSDMOpStaticBuffer>::InitSDM<NiPointer<PlayerCharacter> >   bstsingleton.h:186
namespace f4m_140d43a50 {
// src: PC_PDB_2019 0x140d43a50

class NiRefObject
{
public:
    void IncRefCount()
    {
        _InterlockedIncrement(&m_refCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    virtual void Unused();
    virtual void DeleteThis();

    volatile long m_refCount;
};

class PlayerCharacter
{
public:
    unsigned char m_reserved[0x20];
    NiRefObject m_refObject;
};

template <class T>
class NiPointer
{
public:
    NiPointer(NiPointer const& aCopy)
    {
        T* pObject = aCopy.mpObject;
        if (pObject)
            pObject->m_refObject.IncRefCount();

        mpObject = pObject;
    }

    ~NiPointer()
    {
        if (mpObject)
            mpObject->m_refObject.DecRefCount();
    }

    T* mpObject;
};

class PlayerRegionState;

template <class T>
class BSTSingletonSDMOpStaticBuffer
{
public:
    template <class Arg>
    static T* Create(Arg aArg);
};

template <class T, template <class> class Op>
class BSTSingletonSDM
{
public:
    template <class Arg>
    static void InitSDM(Arg aArg);
};

extern PlayerRegionState* DAT_1458d3300;

template <class T, template <class> class Op>
template <class Arg>
void BSTSingletonSDM<T, Op>::InitSDM(Arg aArg)
{
    Arg pArg = aArg;

    if (!DAT_1458d3300)
        DAT_1458d3300 = Op<T>::Create(pArg);
}

template void BSTSingletonSDM<PlayerRegionState, BSTSingletonSDMOpStaticBuffer>::InitSDM<NiPointer<PlayerCharacter> >(
    NiPointer<PlayerCharacter>);
}   // namespace f4m_140d43a50

// @f4 0x140d451b0
// BGSImpactManager::BGSImpactManager
namespace f4m_140d451c0 {
struct BGSFootstepEvent;
struct BGSCombatImpactEvent;
struct BGSCollisionSoundEvent;
template<class Event> class BSTEventSink { public: BSTEventSink() {} virtual ~BSTEventSink(); };
class BGSImpactManager;
extern BGSImpactManager* DAT_1459da120;
struct ImpactSingletonStorage { unsigned char storage; };
class ImpactSingletonBase : public ImpactSingletonStorage {};
class ImpactManagerSingleton : public ImpactSingletonBase
{
public:
    ImpactManagerSingleton();
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
struct ConstructedHeapAllocator : BSTArrayHeapAllocator { ConstructedHeapAllocator() { BSTArrayHeapAllocator_ctor(this); } };
struct ConstructedArrayBase : BSTArrayBase { ConstructedArrayBase() { BSTArrayBase_ctor(this); } };
struct ImpactDebugArray : ConstructedHeapAllocator, ConstructedArrayBase {};
struct ConstructedSpinLock : BSSpinLock { ConstructedSpinLock() {owningThread=0;lockCount=0;} };
class BGSImpactManager : public BSTEventSink<BGSFootstepEvent>, public BSTEventSink<BGSCombatImpactEvent>, public BSTEventSink<BGSCollisionSoundEvent>, public ImpactManagerSingleton
{
    struct CollisionSoundHistoryItem;
    struct CollisionHistory { CollisionSoundHistoryItem* head; CollisionHistory() : head(0) {} };
    struct ImpactDebugDataManager
    {
        ImpactDebugArray DebugData;
        ConstructedSpinLock DebugDataLock;
        unsigned int uiTrackerIndex;
        int eCurrentLogLevel;
        bool bDebugEnabled, bDataChanged;
        ImpactDebugDataManager() : DebugDataLock(ConstructedSpinLock()), uiTrackerIndex(0), eCurrentLogLevel(1), bDebugEnabled(false), bDataChanged(false) {}
    };
    CollisionHistory CollisionSoundHistory;
    ImpactDebugDataManager DebugManager;
public:
    BGSImpactManager();
    virtual ~BGSImpactManager();
};
inline ImpactManagerSingleton::ImpactManagerSingleton() { DAT_1459da120 = static_cast<BGSImpactManager*>(this); }
// src: PC_PDB_2019 0x140d451c0
BGSImpactManager::BGSImpactManager() {}


}   // namespace f4m_140d451c0

// @f4 0x140d462a0
// BSTArray<MovementControllerActiveSetDescription::Description,BSTSmallArrayHeapAllocator<256> >::~BSTArray<MovementControllerActiveSetDescription::Description,BSTSmallArrayHeapAllocator<256> >   bstarray.inl:155
namespace f4m_140d462b0 {
// src: PC_PDB_2019 0x140d462b0
// BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256> >::~BSTArray()
// (Game/Misc/Main.cpp): destroys the elements, frees the storage and the BSTArrayBase part.

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

class MovementControllerActiveSetDescription
{
public:
    // src: PC_PDB_2019 (MovementControllerActiveSetDescription::Description, 32 bytes, reduced)
    struct Description
    {
        BSFixedString kFirst;    // 00
        BSFixedString kSecond;   // 08
        char unk10[0x10];
    };
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256> >;
}   // namespace f4m_140d462b0

// @f4 0x140d46330
// BSTArray<MovementControllerActiveSetDescription::Description,BSTSmallArrayHeapAllocator<1024> >::~BSTArray<MovementControllerActiveSetDescription::Description,BSTSmallArrayHeapAllocator<1024> >   bstarray.inl:155
namespace f4m_140d46340 {
// src: PC_PDB_2019 0x140d46340
// BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024> >::~BSTArray()
// (Game/Misc/Main.cpp): destroys the elements, frees the storage and the BSTArrayBase part.

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

class MovementControllerActiveSetDescription
{
public:
    // src: PC_PDB_2019 (MovementControllerActiveSetDescription::Description, 32 bytes, reduced)
    struct Description
    {
        BSFixedString kFirst;    // 00
        BSFixedString kSecond;   // 08
        char unk10[0x10];
    };
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024> >;
}   // namespace f4m_140d46340

// @f4 0x140d478a0
// BSTValueEventSource<HUDSubtitleDisplayEvent>::~BSTValueEventSource<HUDSubtitleDisplayEvent>   bstvalueevent.h:343
namespace f4m_140d478b0 {
void BSFixedStringCS_dtor(void* a_string);

// The other one-pointer string kind the value holds; its destructor is the routine at 0x141b427e0.
struct PooledStringB
{
	~PooledStringB() { BSFixedStringCS_dtor(this); }

	const char* m_data;
};

// The value this source holds: two one-pointer strings (layout from this destructor).
class HUDSubtitleDisplayEvent
{
public:
	PooledStringB m_first;
	PooledStringB m_second;
};

template <class T>
class BSTValueRequestEvent
{
};

template <class Event>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}
	virtual int ProcessEvent(const Event* a_event, void* a_source);
};

// An optional value: storage for one T and a flag saying whether it holds one.
template <class T>
class BSTOptional
{
public:
	~BSTOptional() { Reset(); }

	void Reset()
	{
		if (m_hasValue)
		{
			reinterpret_cast<T*>(m_storage)->~T();
			m_hasValue = false;
		}
	}

	__declspec(align(8)) char m_storage[sizeof(T)];
	bool m_hasValue;
};

// The global source of value requests; value event sources register with its sink list at +0x10.
struct ValueRequestEventSourceLayout
{
	void* m_unk00;
	void* m_unk08;
	void* m_sinks;
};

extern ValueRequestEventSourceLayout* DAT_145a66960;

void BSTEventSource_UnregisterSink(void* a_sinks, void* a_sink);
void BSTValueEventSource_ClearValue(void* a_source);

// A value event source: answers value requests for T with the value it holds (the lock after the value).
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
	virtual ~BSTValueEventSource();

	BSTOptional<T> m_value;
	void* m_lock;
};

// src: RTTI (the vtable ??_7?$BSTValueEventSource@VHUDSubtitleDisplayEvent@@@@6B@ this destructor installs)
// Unregisters from the global source of value requests, clears the held value through BSTValueEventSource_ClearValue, then the
// members and the base are destroyed.
template <>
BSTValueEventSource<HUDSubtitleDisplayEvent>::~BSTValueEventSource()
{
	if (DAT_145a66960)
		BSTEventSource_UnregisterSink(&DAT_145a66960->m_sinks, this);
	BSTValueEventSource_ClearValue(this);
}
}   // namespace f4m_140d478b0

// @f4 0x140d4b460
// BSTArray<MovementControllerActiveSetDescription::Description,BSTSmallArrayHeapAllocator<1024> >::Clear   bstarray.inl:1188
namespace f4m_140d4b470 {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct NamePairEntry
{
    BSFixedString name;
    BSFixedString value;
    uint64_t unk10;
    uint64_t unk18;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void BSTSmallArrayHeapAllocatorCore_Deallocate();

    uint32_t IsLocal() const { return capacity >> 31; }

    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

struct NamePairArray : BSTSmallArrayHeapAllocator<0x400>
{
    NamePairEntry* GetData() { return static_cast<NamePairEntry*>(IsLocal() ? static_cast<void*>(local) : heap); }

    void BSTArray_Clear(bool freeMemory);

    uint32_t size;
};

void NamePairArray::BSTArray_Clear(bool freeMemory)
{
    if (GetData())
    {
        uint32_t count = size;
        NamePairEntry* item = GetData();
        for (uint32_t i = 0; i < count; ++i)
        {
            item->~NamePairEntry();
            ++item;
        }
        if (freeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate();
        size = 0;
    }
}
}   // namespace f4m_140d4b470

// @f4 0x140d4bde0
// BSTValueEventSource<HUDSubtitleDisplayEvent>::ClearValue   bstvalueevent.h:392
namespace f4m_140d4bdf0 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDSubtitleDisplayEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return BSFixedString_op_assign(other); }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_op_assign(const BSFixedString& other);

    void* data;
};
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_op_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_op_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// The value of HUDSubtitleDisplayEvent: two strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a
// BSFixedStringCS, then a BSFixedStringCS)
struct HUDSubtitleDisplayData {
    BSFixedStringCS first;
    BSFixedStringCS second;
};
template <>
struct BSTValueEventValue<HUDSubtitleDisplayEvent> {
    typedef HUDSubtitleDisplayData Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void ClearValue();
    // BSTValueEventSource<HUDSubtitleDisplayEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BSTValueEventSource_BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Drops the held value and announces that there is none.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<HUDSubtitleDisplayEvent>::ClearValue()
{
    BSAutoLock locker(dataLock);
    optionalValue.Reset();
    BSTValueEventSource_BroadcastEvent();
}
}   // namespace f4m_140d4bdf0

// @f4 0x140d515d0
// BSTValueEventSource<HUDSubtitleDisplayEvent>::ProcessEvent   bstvalueevent.h:437
namespace f4m_140d515e0 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDSubtitleDisplayEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_op_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_op_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// The value of HUDSubtitleDisplayEvent: two strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a
// BSFixedStringCS, then a BSFixedStringCS)
struct HUDSubtitleDisplayData {
    BSFixedStringCS first;
    BSFixedStringCS second;
};
template <>
struct BSTValueEventValue<HUDSubtitleDisplayEvent> {
    typedef HUDSubtitleDisplayData Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    // BSTValueEventSource<HUDSubtitleDisplayEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BSTValueEventSource_BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Sends the held value (or none) to the sink that asked.  src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTValueEventSource<HUDSubtitleDisplayEvent>::ProcessEvent(const BSTValueRequestEvent<HUDSubtitleDisplayEvent>& event, BSTEventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<HUDSubtitleDisplayEvent> >* requester = event.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<HUDSubtitleDisplayEvent>(optionalValue.GetValue()), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<HUDSubtitleDisplayEvent>(), 0);
    }
    return kContinue;
}
}   // namespace f4m_140d515e0
