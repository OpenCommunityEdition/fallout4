#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <memory>

// @f4 0x1404341d0
// REFREventCallbacks::IEventCallback::LoadAndCreate   tesobjectrefr_events.cpp:44
namespace f4m_1404341e0 {
namespace BSStringPool { class Entry; }

class BSFixedStringCS {
public:
    BSFixedStringCS();
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& arRhs);
    BSFixedStringCS& operator<<(const char* apString);

    static const BSFixedStringCS& QEmptyString();

    BSStringPool::Entry* pData;
};

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedStringCS& arString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arRhs);
    const char* QString() const;

    BSStringPool::Entry* pData;
};

class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(uint64_t auiSize, uint64_t auiAlignment);
        ~AutoScrapBuffer();
        void* pBuffer;
    };
};

struct BSIntrusiveRefCounted {
    long uiRefCount;
};

namespace BSStorageDefs {
    enum ErrorCode { kSuccess };   // other values unknown
    enum SeekMode : int;
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t UnknownVirtual10() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t, BSStorageDefs::SeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiNumBytes, uint8_t* apBuffer) const;

    template <class T> BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        T value;
        T result = T();
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<uint8_t*>(&value));
        if (eResult == BSStorageDefs::kSuccess)
            result = value;
        arValue = result;
        return eResult;
    }

    // Body rebuilt from the game's out-of-line copy (0x1404666e0).
    BSStorageDefs::ErrorCode ReadString(BSFixedStringCS& arString, bool abShortLength) const
    {
        uint32_t uiLength;
        BSStorageDefs::ErrorCode eResult;
        if (abShortLength) {
            uint16_t usLength;
            eResult = Read(usLength);
            uiLength = usLength;
        } else {
            eResult = Read(uiLength);
        }
        if (eResult == BSStorageDefs::kSuccess) {
            if (uiLength) {
                MemoryManager::AutoScrapBuffer buffer(uiLength + 1, 8);
                char* pText = static_cast<char*>(buffer.pBuffer);
                eResult = Read(uiLength, reinterpret_cast<uint8_t*>(pText));
                pText[uiLength] = '\0';
                arString << pText;
            } else {
                arString = BSFixedStringCS::QEmptyString();
            }
        }
        return eResult;
    }

    BSStorageDefs::ErrorCode ReadString(BSFixedString& arString, bool abShortLength) const
    {
        BSFixedStringCS text;
        BSStorageDefs::ErrorCode result = ReadString(text, abShortLength);
        arString = BSFixedString(text);
        return result;
    }
};

template<class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
};

template<class T, template<class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pPtr;
        if (pOld != apObject) {
            if (apObject)
                RefManager<T>::Acquire(apObject);
            pPtr = apObject;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }
    T* pPtr;
};

namespace REFREventCallbacks {
    class IEventCallback : public BSIntrusiveRefCounted {
    public:
        virtual ~IEventCallback();
        virtual void UnknownVirtual08() = 0;
        virtual bool Save(BSStorage&) const;
        virtual void UnknownVirtual18() = 0;
        static bool LoadAndCreate(const BSStorage&, BSTSmartPointer<IEventCallback>&);
    protected:
        virtual bool Load(const BSStorage&);
    };

    class IEventCallbackFactory {
    public:
        virtual ~IEventCallbackFactory();
        virtual void Create(BSTSmartPointer<IEventCallback>&) const = 0;
        static IEventCallbackFactory* GetFactory(const char*);
    };
}

// src: PC_PDB_2019 0x1404341e0
bool REFREventCallbacks::IEventCallback::LoadAndCreate(const BSStorage& akStorage,
    BSTSmartPointer<IEventCallback>& arpNewCallback)
{
    arpNewCallback = 0;
    BSFixedString stype;
    bool success = akStorage.ReadString(stype, false) == BSStorageDefs::kSuccess;
    if (success) {
        IEventCallbackFactory* factory = IEventCallbackFactory::GetFactory(stype.QString());
        success = factory != 0;
        if (success) {
            factory->Create(arpNewCallback);
            if (arpNewCallback.pPtr)
                success = arpNewCallback.pPtr->Load(akStorage);
        }
    }
    return success && arpNewCallback.pPtr;
}
}   // namespace f4m_1404341e0

// @f4 0x140434640
// TESHitEvent::GetSourceFormID   tesobjectrefr_events.cpp:2127
namespace f4m_140434650 {
// A reference-counted object.  src: PC_PDB_2019 NiRefObject
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t uiRefCount;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 BSHandleRefObject
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor;

class TESObjectWEAP : public TESForm {
};

// src: PC_PDB_2019 TBO_InstanceData
class TBO_InstanceData : public BSHandleRefObject {
};

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* pOld = pObj;
        if (pOld) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0) {
                delete pOld;
            }
        }
    }

    T* pObj;
};

// An object paired with its instance data.  src: PC_PDB_2019 BGSObjectInstanceT<T>
template <class T>
class BGSObjectInstanceT {
public:
    T* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
public:
    // src: PC_PDB_2019 0x140dffd80
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 NiPointer<T>
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 BSUntypedPointerHandle<21,5>
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 BSPointerHandle<T,BSUntypedPointerHandle<21,5> >
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& aHandle) { this->iBits = aHandle.iBits; }
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<T,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// The body of this header template is written out here because the caller's code depends on seeing it.
// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// src: PC_PDB_2019 (HitData layout, fields used here)
class HitData {
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSPointerHandle<TESObjectREFR> hAggressor;  // +0x40
    BSPointerHandle<TESObjectREFR> hTarget;     // +0x44
    BSPointerHandle<TESObjectREFR> hSource;     // +0x48
    void* pAttackData;                          // +0x50
    BGSObjectInstanceT<TESObjectWEAP> SourceWeapon;  // +0x58
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
};

// src: PC_PDB_2019 TESHitEvent
class TESHitEvent {
public:
    unsigned int GetSourceFormID() const;

    HitData HitData;                       // +0x0
    NiPointer<TESObjectREFR> spTarget;     // +0xe0
    NiPointer<TESObjectREFR> spCause;      // +0xe8
    void* Material;                        // +0xf0
    // Filled in lazily on first request.
    mutable unsigned int uiSourceFormID;   // +0xf8
    unsigned int uiProjectileFormID;       // +0xfc
    bool bUsesHitData;                     // +0x100
};

// src: PC_PDB_2019 0x140434650
unsigned int TESHitEvent::GetSourceFormID() const
{
    if (bUsesHitData && uiSourceFormID == 0) {
        if (HitData.SourceWeapon.pObject) {
            uiSourceFormID = HitData.SourceWeapon.pObject->iFormID;
        } else {
            NiPointer<Actor> spaggressor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(HitData.hAggressor, spaggressor);
            if (spaggressor) {
                BGSObjectInstanceT<TESObjectWEAP> UnArmedWeapInst = spaggressor->GetUnarmedWeapon();
                if (UnArmedWeapInst.pObject) {
                    uiSourceFormID = UnArmedWeapInst.pObject->iFormID;
                }
            }
        }
    }
    return uiSourceFormID;
}
}   // namespace f4m_140434650

// @f4 0x140434d30
// TESObjectREFR_Events::SendBookRead   tesobjectrefr_events.cpp:327
namespace f4m_140434d40 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) { Attach(o.m_pObject); }
    void Attach(T* p)
    {
        if (p)
            p->IncRefCount();
        m_pObject = p;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

struct TESBookReadEvent {
    TESBookReadEvent(const NiPointer<TESObjectREFR>& ref, uint32_t baseID, uint16_t uniqueID) : hRef(ref), uiBaseID(baseID), usUniqueID(uniqueID) {}

    NiPointer<TESObjectREFR> hRef;
    uint32_t uiBaseID;
    uint16_t usUniqueID;
};

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
};

BSTEventSource<TESBookReadEvent>* QSource_f();

namespace TESObjectREFR_Events {

    void SendBookRead(const NiPointer<TESObjectREFR>& ahRef, uint16_t ausUniqueID, uint32_t auiBaseID);

    // src: PC_PDB_2019 0x140434d40
    void SendBookRead(const NiPointer<TESObjectREFR>& ahRef, uint16_t ausUniqueID, uint32_t auiBaseID)
    {
        TESBookReadEvent event(ahRef, auiBaseID, ausUniqueID);
        QSource_f()->Notify(event);
    }

}  // namespace TESObjectREFR_Events
}   // namespace f4m_140434d40

// @f4 0x140434da0
// TESObjectREFR_Events::RegisterForCellAttachDetach   tesobjectrefr_events.cpp:334
namespace f4m_140434db0 {
// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink;

// Sends events of one type to its sinks.  src: RTTI
template <class Event>
class BSTEventSource;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class TESCellAttachDetachEvent;

// src: RTTI
template <>
class BSTEventSource<TESCellAttachDetachEvent> {
public:
    // BSTEventSource<TESCellAttachDetachEvent>::RegisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_RegisterSink(BSTEventSink<TESCellAttachDetachEvent>* sink);
};

// `anonymous namespace'::QSource<TESCellAttachDetachEvent>: the event source.  src: modding community (Buffout 4 PDB)
BSTEventSource<TESCellAttachDetachEvent>* QSource_2();

namespace TESObjectREFR_Events {

// Adds a sink to the event source.  src: modding community (Buffout 4 PDB)
void RegisterForCellAttachDetach(BSTEventSink<TESCellAttachDetachEvent>* sink)
{
    MemoryContextScope context(103);
    QSource_2()->BSTEventSource_RegisterSink(sink);
}

}
}   // namespace f4m_140434db0

// @f4 0x140434e90
// TESObjectREFR_Events::RegisterForCellFullyLoaded   tesobjectrefr_events.cpp:357
namespace f4m_140434ea0 {
// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink;

// Sends events of one type to its sinks.  src: RTTI
template <class Event>
class BSTEventSource;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class TESCellFullyLoadedEvent;

// src: RTTI
template <>
class BSTEventSource<TESCellFullyLoadedEvent> {
public:
    // BSTEventSource<TESCellFullyLoadedEvent>::RegisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_RegisterSink_2(BSTEventSink<TESCellFullyLoadedEvent>* sink);
};

// `anonymous namespace'::QSource<TESCellFullyLoadedEvent>: the event source.  src: modding community (Buffout 4 PDB)
BSTEventSource<TESCellFullyLoadedEvent>* QSource_3();

namespace TESObjectREFR_Events {

// Adds a sink to the event source.  src: modding community (Buffout 4 PDB)
void RegisterForCellFullyLoaded(BSTEventSink<TESCellFullyLoadedEvent>* sink)
{
    MemoryContextScope context(103);
    QSource_3()->BSTEventSource_RegisterSink_2(sink);
}

}
}   // namespace f4m_140434ea0

// @f4 0x140434f50
// TESObjectREFR_Events::RegisterForCellReadyToApplyDecals   tesobjectrefr_events.cpp:379
namespace f4m_140434f60 {
// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink;

// Sends events of one type to its sinks.  src: RTTI
template <class Event>
class BSTEventSource;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class TESCellReadyToApplyDecalsEvent;

// src: RTTI
template <>
class BSTEventSource<TESCellReadyToApplyDecalsEvent> {
public:
    // BSTEventSource<TESCellReadyToApplyDecalsEvent>::RegisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_RegisterSink_3(BSTEventSink<TESCellReadyToApplyDecalsEvent>* sink);
};

// `anonymous namespace'::QSource<TESCellReadyToApplyDecalsEvent>: the event source.  src: modding community (Buffout 4 PDB)
BSTEventSource<TESCellReadyToApplyDecalsEvent>* QSource_4();

namespace TESObjectREFR_Events {

// Adds a sink to the event source.  src: modding community (Buffout 4 PDB)
void RegisterForCellReadyToApplyDecals(BSTEventSink<TESCellReadyToApplyDecalsEvent>* sink)
{
    MemoryContextScope context(103);
    QSource_4()->BSTEventSource_RegisterSink_3(sink);
}

}
}   // namespace f4m_140434f60

// @f4 0x140435270
// TESObjectREFR_Events::SendCommandModeEnter   tesobjectrefr_events.cpp:672
namespace f4m_140435280 {
struct RefCounted
{
    virtual void field_00();
    virtual void DeleteThis();
    long refCount;

    void AddRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Object
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounted base;
};

struct ObjectRef
{
    Object* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(Object* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_5();
extern void BSTEventSource_Notify(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendCommandModeEnter(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_Notify(QSource_5(), &copy);
}
}   // namespace f4m_140435280

// @f4 0x140435330
// TESObjectREFR_Events::SendCommandModeExit   tesobjectrefr_events.cpp:693
namespace f4m_140435340 {

struct RefCounted
{
    virtual void field_00();
    virtual void DeleteThis();
    long refCount;

    void AddRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Object
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounted base;
};

struct ObjectRef
{
    Object* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(Object* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_6();
extern void BSTEventSource_Notify_2(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendCommandModeExit(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_Notify_2(QSource_6(), &copy);
}



}   // namespace f4m_140435340

// @f4 0x1404359a0
// TESObjectREFR_Events::SendEnterBleedout   tesobjectrefr_events.cpp:563
namespace f4m_1404359b0 {

struct RefCounted
{
    virtual void field_00();
    virtual void DeleteThis();
    long refCount;

    void AddRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Object
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounted base;
};

struct ObjectRef
{
    Object* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(Object* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_7();
extern void BSTEventSource_Notify_3(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendEnterBleedout(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_Notify_3(QSource_7(), &copy);
}



}   // namespace f4m_1404359b0

// @f4 0x140435a60
// TESObjectREFR_Events::SendEnterSneaking   tesobjectrefr_events.cpp:585
namespace f4m_140435a70 {

struct RefCounted
{
    virtual void field_00();
    virtual void DeleteThis();
    long refCount;

    void AddRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Object
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounted base;
};

struct ObjectRef
{
    Object* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(Object* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_8();
extern void BSTEventSource_Notify_4(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendEnterSneaking(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_Notify_4(QSource_8(), &copy);
}



}   // namespace f4m_140435a70

// @f4 0x140435b20
// TESObjectREFR_Events::SendEscortWaitStart   tesobjectrefr_events.cpp:607
namespace f4m_140435b30 {

struct RefCounted
{
    virtual void field_00();
    virtual void DeleteThis();
    long refCount;

    void AddRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Object
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounted base;
};

struct ObjectRef
{
    Object* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(Object* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_9();
extern void BSTEventSource_Notify_5(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendEscortWaitStart(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_Notify_5(QSource_9(), &copy);
}



}   // namespace f4m_140435b30

// @f4 0x140435be0
// TESObjectREFR_Events::SendEscortWaitStop   tesobjectrefr_events.cpp:628
namespace f4m_140435bf0 {

struct RefCounted
{
    virtual void field_00();
    virtual void DeleteThis();
    long refCount;

    void AddRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Object
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounted base;
};

struct ObjectRef
{
    Object* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(Object* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_10();
extern void BSTEventSource_Notify_6(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendEscortWaitStop(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_Notify_6(QSource_10(), &copy);
}



}   // namespace f4m_140435bf0

// @f4 0x140436190
// TESObjectREFR_Events::SendHit   tesobjectrefr_events.cpp:862
namespace f4m_1404361a0 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* pString;
};

class BSHandleRefObject
{
public:
    virtual void slot0();
    virtual void DeleteThis();
    long refCount;
};

class TESObjectREFR
{
public:
    char pad[0x20];
    BSHandleRefObject handleRefObject;   // 0x20
};

class TESObjectREFRPtr
{
public:
    TESObjectREFRPtr() : pObject(0) {}
    ~TESObjectREFRPtr()
    {
        if (pObject)
        {
            BSHandleRefObject* h = &pObject->handleRefObject;
            long count = _InterlockedExchangeAdd(&h->refCount, -1) - 1;
            if ((count & 0x3ff) == 0)
                h->DeleteThis();
        }
    }
    TESObjectREFR* pObject;
};

class HitData
{
public:
    HitData(const HitData& akOther);
    ~HitData();
    char data[0xE0];
};

class TESHitEvent
{
public:
    TESHitEvent(const HitData& d) : Data(d), spTarget(), spCause(), Material(), iSourceFormID(0), iProjectileFormID(0), bUsesHitData(true) {}
    HitData Data;                   // 0x00
    TESObjectREFRPtr spTarget;      // 0xE0
    TESObjectREFRPtr spCause;       // 0xE8
    BSFixedString Material;         // 0xF0
    uint32_t iSourceFormID;         // 0xF8
    uint32_t iProjectileFormID;     // 0xFC
    bool bUsesHitData;              // 0x100
};

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& akEvent);
};

BSTEventSource<TESHitEvent>& QSource_11();

namespace TESObjectREFR_Events
{
    // src: PC_PDB_2019 0x1404361a0
    void SendHit(const HitData& arHitData);
}

// src: PC_PDB_2019 0x1404361a0
void TESObjectREFR_Events::SendHit(const HitData& arHitData)
{
    TESHitEvent kEvent(arHitData);
    QSource_11().Notify(kEvent);
}
}   // namespace f4m_1404361a0

// @f4 0x1404365e0
// TESObjectREFR_Events::SendInitScript   tesobjectrefr_events.cpp:957
namespace f4m_1404365f0 {
struct RefCounted
{
    virtual void field_00();
    virtual void DeleteThis();
    long refCount;

    void AddRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Object
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounted base;
};

struct ObjectRef
{
    Object* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(Object* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_12();
extern void BSTEventSource_Notify_7(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendInitScript(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_Notify_7(QSource_12(), &copy);
}
}   // namespace f4m_1404365f0

// @f4 0x140436e00
// TESObjectREFR_Events::SendPickpocketFailed   tesobjectrefr_events.cpp:1177
namespace f4m_140436e10 {
struct RefCounted
{
    virtual void field_00();
    virtual void DeleteThis();
    long refCount;

    void AddRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Object
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounted base;
};

struct ObjectRef
{
    Object* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(Object* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_13();
extern void BSTEventSource_Notify_8(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendPickpocketFailed(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_Notify_8(QSource_13(), &copy);
}
}   // namespace f4m_140436e10

// @f4 0x140437130
// TESObjectREFR_Events::SendReset   tesobjectrefr_events.cpp:1290
namespace f4m_140437140 {

struct RefCounted
{
    virtual void field_00();
    virtual void DeleteThis();
    long refCount;

    void AddRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Object
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounted base;
};

struct ObjectRef
{
    Object* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(Object* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_14();
extern void BSTEventSource_Notify_9(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendReset(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_Notify_9(QSource_14(), &copy);
}



}   // namespace f4m_140437140

// @f4 0x1404380d0
// TESObjectREFR_Events::SendSwitchRaceCompleteEvent   tesobjectrefr_events.cpp:1739
namespace f4m_1404380e0 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;  // 08
};


class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& rhs) : object(rhs.object)
    {
        T* obj = rhs.object;
        if (obj)
            obj->IncRef();
        object = obj;
    }
    ~NiPointer()
    {
        if (object)
            object->DecRef();
    }

    T* object;
};

void* QSource_15();
void BSTEventSource_Notify_10(void* manager, const NiPointer<TESObjectREFR>& ref);

void TESObjectREFR_Events_SendSwitchRaceCompleteEvent(const NiPointer<TESObjectREFR>& ref)
{
    NiPointer<TESObjectREFR> copy(ref);
    BSTEventSource_Notify_10(QSource_15(), copy);
}
}   // namespace f4m_1404380e0

// @f4 0x140438450
// TESObjectREFR_Events::SendActorForOnPCDialogueTarget   tesobjectrefr_events.cpp:1826
namespace f4m_140438460 {
struct RefCounted
{
    virtual void field_00();
    virtual void DeleteThis();
    long refCount;

    void AddRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Object
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounted base;
};

struct ObjectRef
{
    Object* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(Object* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_16();
extern void BSTEventSource_Notify_11(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendActorForOnPCDialogueTarget(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_Notify_11(QSource_16(), &copy);
}
}   // namespace f4m_140438460

// @f4 0x1404385d0
// TESObjectREFR_Events::SendOnPlayerHealTeammate   tesobjectrefr_events.cpp:1870
namespace f4m_1404385e0 {
struct RefCounted
{
    virtual void field_00();
    virtual void DeleteThis();
    long refCount;

    void AddRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Object
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounted base;
};

struct ObjectRef
{
    Object* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(Object* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_17();
extern void BSTEventSource_Notify_12(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendOnPlayerHealTeammate(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_Notify_12(QSource_17(), &copy);
}
}   // namespace f4m_1404385e0

// @f4 0x140438690
// TESObjectREFR_Events::SendOnPlayerCompanionDismiss   tesobjectrefr_events.cpp:1891
namespace f4m_1404386a0 {
struct RefCounted
{
    virtual void field_00();
    virtual void DeleteThis();
    long refCount;

    void AddRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Object
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounted base;
};

struct ObjectRef
{
    Object* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(Object* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_18();
extern void BSTEventSource_Notify_13(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendOnPlayerCompanionDismiss(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_Notify_13(QSource_18(), &copy);
}
}   // namespace f4m_1404386a0

// @f4 0x140438870
// TESObjectREFR_Events::SendOnPlayerCreateRobot   tesobjectrefr_events.cpp:1954
namespace f4m_140438880 {
struct RefCounted
{
    virtual void field_00();
    virtual void DeleteThis();
    long refCount;

    void AddRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Object
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounted base;
};

struct ObjectRef
{
    Object* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(Object* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_19();
extern void BSTEventSource_Notify_14(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendOnPlayerCreateRobot(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_Notify_14(QSource_19(), &copy);
}
}   // namespace f4m_140438880

// @f4 0x140438b20
// TESObjectREFR_Events::SendOnPlayerEnterVertibird   tesobjectrefr_events.cpp:2040
namespace f4m_140438b30 {
struct RefCounted
{
    virtual void field_00();
    virtual void DeleteThis();
    long refCount;

    void AddRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Object
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounted base;
};

struct ObjectRef
{
    Object* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(Object* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_20();
extern void BSTEventSource_Notify_15(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendOnPlayerEnterVertibird(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_Notify_15(QSource_20(), &copy);
}
}   // namespace f4m_140438b30

// @f4 0x140438be0
// TESObjectREFR_Events::SendOnPlayerUseWorkBench   tesobjectrefr_events.cpp:2061
namespace f4m_140438bf0 {
struct RefCounted
{
    virtual void field_00();
    virtual void DeleteThis();
    long refCount;

    void AddRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Object
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounted base;
};

struct ObjectRef
{
    Object* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(Object* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_21();
extern void BSTEventSource_Notify_16(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendOnPlayerUseWorkBench(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_Notify_16(QSource_21(), &copy);
}
}   // namespace f4m_140438bf0

// @f4 0x140438ca0
// TESObjectREFR_Events::SendOnSpeechChallengeAvailable   tesobjectrefr_events.cpp:2082
namespace f4m_140438cb0 {
struct RefCounted
{
    virtual void field_00();
    virtual void DeleteThis();
    long refCount;

    void AddRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Object
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounted base;
};

struct ObjectRef
{
    Object* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(Object* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_22();
extern void BSTEventSource_Notify_17(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendOnSpeechChallengeAvailable(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_Notify_17(QSource_22(), &copy);
}
}   // namespace f4m_140438cb0

// @f4 0x1404666d0
// BSStorage::ReadString   bsstorage.h:197
namespace f4m_1404666e0 {
struct BSIntrusiveRefCounted
{
    mutable unsigned int refCount;
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();

        void* GetBuffer() const { return pBuffer; }

    private:
        void* pBuffer;
    };
};

namespace BSStringPool
{
    struct Entry;
}

class BSFixedStringCS
{
public:
    static const BSFixedStringCS& QEmptyString();
    BSFixedStringCS& operator=(const BSFixedStringCS& other);
    BSFixedStringCS& operator<<(const char* value);

private:
    BSStringPool::Entry* pData;
};

namespace BSStorageDefs
{
    enum ErrorCode { kSuccess };
    enum SeekMode { kBegin, kCurrent, kEnd };
    class StreamBuffer;
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const = 0;
    virtual size_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode origin) const = 0;
    virtual BSStorageDefs::ErrorCode Read(size_t size, unsigned char* data) const = 0;
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* data) = 0;

    template <class T>
    BSStorageDefs::ErrorCode ReadValue(T& value) const
    {
        T stored;
        BSStorageDefs::ErrorCode result = Read(sizeof(stored), reinterpret_cast<unsigned char*>(&stored));
        if (result == BSStorageDefs::kSuccess)
            value = stored;
        return result;
    }

    BSStorageDefs::ErrorCode ReadString(BSFixedStringCS& arkValue, bool abUseShortStrLen) const;

private:
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

// src: PC_PDB_2019 0x1404666e0
BSStorageDefs::ErrorCode BSStorage::ReadString(BSFixedStringCS& arkValue, bool abUseShortStrLen) const
{
    unsigned int length = 0;
    BSStorageDefs::ErrorCode result;
    if (abUseShortStrLen) {
        unsigned short shortLength = 0;
        result = ReadValue(shortLength);
        length = shortLength;
    } else {
        result = ReadValue(length);
    }

    if (result == BSStorageDefs::kSuccess) {
        if (length) {
            MemoryManager::AutoScrapBuffer buffer(length + 1, 8);
            char* pbuffer = static_cast<char*>(buffer.GetBuffer());
            result = Read(length, reinterpret_cast<unsigned char*>(pbuffer));
            pbuffer[length] = '\0';
            arkValue << pbuffer;
        } else {
            arkValue = BSFixedStringCS::QEmptyString();
        }
    }
    return result;
}
}   // namespace f4m_1404666e0
