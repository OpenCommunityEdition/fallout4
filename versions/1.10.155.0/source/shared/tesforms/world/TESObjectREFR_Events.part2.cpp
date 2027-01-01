#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <memory>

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
