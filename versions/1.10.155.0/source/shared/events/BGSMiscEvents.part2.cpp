#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <string.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1407e7240
// BGSScriptEvent::BGSScriptEvent   bgsmiscevents.cpp:55
namespace f4m_1407e7250 {
struct Reference_1407e6380;

struct Reference_1407e7250
{
    uint8_t unk00[0x28];   
    uint32_t handleBits;   
};

extern uint32_t BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(uint32_t*,Reference_1407e6380*);

struct HandleInfo_1407e7250
{
    void* unk00;      
    void* unk08;      
    uint32_t first;   
    uint32_t second;  
    uint32_t unk18;   
    uint32_t unk1c;   
};

HandleInfo_1407e7250* BGSScriptEvent_ctor(HandleInfo_1407e7250* out, void* firstObject,
                                    void* secondObject, Reference_1407e7250* firstReference,
                                    Reference_1407e7250* secondReference,
                                    uint32_t firstValue, uint32_t secondValue)
{
    out->first = 0;
    out->second = 0;
    (&out->unk00)[0] = firstObject;
    out->unk08 = secondObject;

    uint32_t handle;
    if (firstReference && (firstReference->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_CreateHandle(&resolved, (Reference_1407e6380*)firstReference);
        handle = resolved;
    }
    out->first = handle;

    if (secondReference && (secondReference->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_CreateHandle(&resolved, (Reference_1407e6380*)secondReference);
        handle = resolved;
    }
    out->second = handle;
    out->unk18 = firstValue;
    out->unk1c = secondValue;
    return out;
}
}   // namespace f4m_1407e7250

// @f4 0x1407e72d0
// BGSDialogueEvent::BGSDialogueEvent   bgsmiscevents.cpp:72
namespace f4m_1407e72e0 {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows BGSDialogueEvent here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};

// BGSDialogueEvent_ctor: initialise a descriptor that carries a pointer and a pair of
// thread-owner/count values.  A source that has no index yet is resolved through
// the engine helper; otherwise the global default value is used.
extern uint32_t BSUntypedPointerHandle_hNull;

struct IndexSource {
    uint8_t     reserved[0x28];  // +0x00
    uint32_t    flags;           // +0x28
};

void BSPointerHandleManagerInterface_CreateHandle(uint32_t* out, IndexSource* source);

struct Descriptor {
    void*       object;   // +0x00
    PairOfUInt32  ids;      // +0x08
};

Descriptor* BGSDialogueEvent_ctor(Descriptor* self, void* object, IndexSource* firstSource, IndexSource* secondSource)
{
    memset(&self->ids, 0, sizeof(PairOfUInt32));
    self->object = object;

    uint32_t firstId;
    if (firstSource && !(firstSource->flags & 0x3ff))
        firstId = BSUntypedPointerHandle_hNull;
    else {
        uint32_t resolved;
        BSPointerHandleManagerInterface_CreateHandle(&resolved, firstSource);
        firstId = resolved;
    }
    self->ids.first = firstId;

    uint32_t secondId;
    if (secondSource && !(secondSource->flags & 0x3ff))
        secondId = BSUntypedPointerHandle_hNull;
    else {
        uint32_t resolved;
        BSPointerHandleManagerInterface_CreateHandle(&resolved, secondSource);
        secondId = resolved;
    }
    self->ids.second = secondId;

    return self;
}
}   // namespace f4m_1407e72e0

// @f4 0x1407e7370
// BGSHelloEvent::BGSHelloEvent   bgsmiscevents.cpp:87
namespace f4m_1407e7380 {
class BGSLocation;
class HandleManager;

template <int N, int M>
class BSUntypedPointerHandle
{
public:
    unsigned int m_handle;                  // +0x00
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() { m_handle = 0; }
    BSPointerHandle(const BSPointerHandle& rhs) : Handle(rhs) {}
};

template <class T, class HandleManagerType>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apRef);
};

extern "C" unsigned int BSUntypedPointerHandle_hNull;

class BGSHelloEvent
{
public:
    BGSHelloEvent(BGSLocation* apLocation, TESObjectREFR* apRef1, TESObjectREFR* apRef2);

    BGSLocation* pLocation;                 // +0x00
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor1; // +0x08
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor2; // +0x0c
};

// src: PC_PDB_2019 0x1407e7380
BGSHelloEvent::BGSHelloEvent(BGSLocation* apLocation, TESObjectREFR* apRef1, TESObjectREFR* apRef2)
    : hActor1()
    , hActor2()
{
    pLocation = apLocation;

    unsigned int h1;
    if (apRef1 && (apRef1->m_uiRefCount & 0x3FF) == 0)
        h1 = BSUntypedPointerHandle_hNull;
    else
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > created =
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef1);
        h1 = created.m_handle;
    }
    hActor1.m_handle = h1;

    unsigned int h2;
    if (apRef2 && (apRef2->m_uiRefCount & 0x3FF) == 0)
        h2 = BSUntypedPointerHandle_hNull;
    else
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > created =
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef2);
        h2 = created.m_handle;
    }
    hActor2.m_handle = h2;
}
}   // namespace f4m_1407e7380

// @f4 0x1407e7410
// BGSFavorEvent::BGSFavorEvent   bgsmiscevents.cpp:102
namespace f4m_1407e7420 {
// A reference whose low ten count bits say how many holders it has.
struct CountedReference {
    uint32_t GetRefCount() const throw() { return countAndFlags & 0x3FF; }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t countAndFlags;
};

// A handle to a reference; zero-initialised until one is assigned.
struct ReferenceHandle {
    ReferenceHandle() throw() : value(0) {}

    uint32_t value;
};

ReferenceHandle BSPointerHandleManagerInterface_CreateHandle(CountedReference* reference) throw();

// The handle that refers to nothing.
extern ReferenceHandle BSUntypedPointerHandle_hNull;

// The handle for a reference: nothing for one that no longer has holders, otherwise the one the engine makes.
inline ReferenceHandle GetHandle(CountedReference* reference) throw()
{
    if (reference && reference->GetRefCount() == 0) {
        return BSUntypedPointerHandle_hNull;
    }
    return BSPointerHandleManagerInterface_CreateHandle(reference);
}

// An object together with a handle to a reference.
struct ObjectAndReference {
    ObjectAndReference(void* object, CountedReference* reference) throw();

    void* object;
    ReferenceHandle handle;
};

ObjectAndReference::ObjectAndReference(void* object, CountedReference* reference) throw()
{
    this->object = object;
    handle = GetHandle(reference);
}
}   // namespace f4m_1407e7420

// @f4 0x1407e7470
// BGSAddToPlayerInventoryEvent::BGSAddToPlayerInventoryEvent   bgsmiscevents.cpp:119
namespace f4m_1407e7480 {
class TESForm
{
public:
    uint8_t unk00[0x28];
    uint32_t iFormFlags;  // 0x28
};

class TESObjectREFR : public TESForm
{
};

class BGSLocation;

enum AQUIRE_TYPE
{
    AQUIRE_TYPE_NONE = 0
};

class ObjectHandle
{
public:
    ObjectHandle() : iBits(0) {}
    ObjectHandle(const ObjectHandle& aRhs) : iBits(aRhs.iBits) {}
    ObjectHandle& operator=(const ObjectHandle& aRhs)
    {
        iBits = aRhs.iBits;
        return *this;
    }

    uint32_t iBits;
};

extern ObjectHandle BSUntypedPointerHandle_hNull;  // the invalid (null) handle

ObjectHandle BSPointerHandleManagerInterface_CreateHandle(TESObjectREFR* apObject);  // CreateHandle

// Objects with no reference handle bits get the null handle without asking the manager.
inline ObjectHandle GetObjectHandle(TESObjectREFR* apObject)
{
    if (apObject && !(apObject->iFormFlags & 0x3ff))
        return BSUntypedPointerHandle_hNull;
    return BSPointerHandleManagerInterface_CreateHandle(apObject);
}

class BGSAddToPlayerInventoryEvent
{
public:
    BGSAddToPlayerInventoryEvent(TESObjectREFR* apOwner, BGSLocation* apLocation, TESObjectREFR* apContainer,
                                 TESForm* apBaseObject, AQUIRE_TYPE aeAquireType, unsigned int auiVal);

    ObjectHandle hOwnerRef;      // 0x00
    ObjectHandle hContainerRef;  // 0x04
    BGSLocation* pLocation;      // 0x08
    TESForm* pItemBase;          // 0x10
    AQUIRE_TYPE eAquiretype;     // 0x18
    unsigned int uiItemValue;    // 0x1C
};

// src: PC_PDB_2019 0x1407e7480
BGSAddToPlayerInventoryEvent::BGSAddToPlayerInventoryEvent(TESObjectREFR* apOwner, BGSLocation* apLocation,
                                                           TESObjectREFR* apContainer, TESForm* apBaseObject,
                                                           AQUIRE_TYPE aeAquireType, unsigned int auiVal)
    : pLocation(apLocation)
{
    hOwnerRef = GetObjectHandle(apOwner);
    hContainerRef = GetObjectHandle(apContainer);
    pItemBase = apBaseObject;
    eAquiretype = aeAquireType;
    uiItemValue = auiVal;
}
}   // namespace f4m_1407e7480

// @f4 0x1407e7620
// BGSPickLockEvent::BGSPickLockEvent   bgsmiscevents.cpp:172
namespace f4m_1407e7630 {
struct Reference_1407e6380;

struct Reference_1407e7630;

extern uint32_t BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(uint32_t*,Reference_1407e6380*);

struct Reference_1407e7630
{
    uint8_t unk00[0x28];
    uint32_t handleBits;  
};

struct HandlePair_1407e7630
{
    uint32_t first;   
    uint32_t second;  
    uint32_t flag;    
};

HandlePair_1407e7630* BGSPickLockEvent_ctor(HandlePair_1407e7630* out, Reference_1407e7630* first,
                                    Reference_1407e7630* second, uint8_t flag)
{
    uint64_t zero = 0;
    *(uint64_t*)out = zero;
    uint32_t handle;
    if (first && (first->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_CreateHandle(&resolved, (Reference_1407e6380*)first);
        handle = resolved;
    }
    out->first = handle;
    if (second && (second->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_CreateHandle(&resolved, (Reference_1407e6380*)second);
        handle = resolved;
    }
    (&out->second)[0] = handle;
    out->flag = flag != 0 ? 1 : 0;
    return out;
}
}   // namespace f4m_1407e7630

// @f4 0x1407e7830
// BGSRelationshipChangeRankEvent::BGSRelationshipChangeRankEvent   bgsmiscevents.cpp:246
namespace f4m_1407e7840 {
class TESObjectREFR
{
public:
    uint32_t GetRefCount() const { return refCountAndFlags & 0x3ff; }

    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* handleVtable;
    uint32_t refCountAndFlags;
};

struct ObjectRefHandle
{
    uint32_t handle;
};

extern ObjectRefHandle BSUntypedPointerHandle_hNull;

ObjectRefHandle* BSPointerHandleManagerInterface_CreateHandle(ObjectRefHandle* handle, TESObjectREFR* ref);

inline ObjectRefHandle GetHandle(TESObjectREFR* ref)
{
    if (ref && ref->GetRefCount() == 0)
        return BSUntypedPointerHandle_hNull;
    ObjectRefHandle handle;
    BSPointerHandleManagerInterface_CreateHandle(&handle, ref);
    return handle;
}

struct HandlePair
{
    ObjectRefHandle first;
    ObjectRefHandle second;
    uint32_t unk08;
    uint32_t unk0C;

    HandlePair* BGSRelationshipChangeRankEvent_ctor(TESObjectREFR* a, TESObjectREFR* b, uint32_t value08, uint32_t value0C);
};

HandlePair* HandlePair::BGSRelationshipChangeRankEvent_ctor(TESObjectREFR* a, TESObjectREFR* b, uint32_t value08, uint32_t value0C)
{
    first.handle = 0;
    second.handle = 0;
    first = GetHandle(a);
    second = GetHandle(b);
    unk08 = value08;
    unk0C = value0C;
    return this;
}
}   // namespace f4m_1407e7840

// @f4 0x1407e7a20
// BGSPayFine::BGSPayFine   bgsmiscevents.cpp:306
namespace f4m_1407e7a30 {
struct HandleRef {
    uint8_t unk00[0x28];
    uint32_t refCount;
};

struct ObjectHandle {
    __forceinline ObjectHandle() : value(0) {}

    uint32_t value;
};

extern const ObjectHandle BSUntypedPointerHandle_hNull;
ObjectHandle BSPointerHandleManagerInterface_CreateHandle(HandleRef* ref);

__forceinline ObjectHandle GetHandle(HandleRef* ref) {
    if (ref && (ref->refCount & 0x3ff) == 0) {
        return BSUntypedPointerHandle_hNull;
    }
    return BSPointerHandleManagerInterface_CreateHandle(ref);
}

struct HandlePairData {
    __forceinline HandlePairData(HandleRef* first, HandleRef* second, void* data, uint32_t flags) {
        this->first = GetHandle(first);
        this->second = GetHandle(second);
        this->data = data;
        this->flags = flags;
    }

    ObjectHandle first;
    ObjectHandle second;
    void* data;
    uint32_t flags;
};

HandlePairData BGSPayFine_ctor(HandleRef* first, HandleRef* second, void* data, uint32_t flags) {
    return HandlePairData(first, second, data, flags);
}
}   // namespace f4m_1407e7a30

// @f4 0x1407e7f70
// BGSHackTerminal::BGSHackTerminal   bgsmiscevents.cpp:497
namespace f4m_1407e7f80 {
struct ObjectRefHandle;
ObjectRefHandle BSPointerHandleManagerInterface_CreateHandle(TESObjectREFR* ref);
extern uint32_t BSUntypedPointerHandle_hNull;

struct ObjectRefHandle
{
    uint32_t handle;
    ObjectRefHandle() : handle(0) {}
    ObjectRefHandle(TESObjectREFR* ref) : handle(0)
    {
        if (ref && (ref->m_uiRefCount & 0x3FF) == 0)
            handle = BSUntypedPointerHandle_hNull;
        else
        {
            ObjectRefHandle created = BSPointerHandleManagerInterface_CreateHandle(ref);
            handle = created.handle;
        }
    }
};

struct HandleAndValue
{
    HandleAndValue(TESObjectREFR* ref, uint32_t value);
    ObjectRefHandle handle;
    uint32_t value;
};

// src: reasoned name (constructor of a reference-handle plus value pair)
HandleAndValue::HandleAndValue(TESObjectREFR* ref, uint32_t initialValue) :
    handle(ref),
    value(initialValue)
{
}
}   // namespace f4m_1407e7f80

// @f4 0x1407e7fe0
// BGSPickPocket::BGSPickPocket   bgsmiscevents.cpp:509
namespace f4m_1407e7ff0 {
struct ObjectRefHandle;
ObjectRefHandle BSPointerHandleManagerInterface_CreateHandle(TESObjectREFR* ref);
extern uint32_t BSUntypedPointerHandle_hNull;

struct ObjectRefHandle
{
    uint32_t handle;
    ObjectRefHandle() : handle(0) {}
    ObjectRefHandle(TESObjectREFR* ref) : handle(0)
    {
        if (ref && (ref->m_uiRefCount & 0x3FF) == 0)
            handle = BSUntypedPointerHandle_hNull;
        else
        {
            ObjectRefHandle created = BSPointerHandleManagerInterface_CreateHandle(ref);
            handle = created.handle;
        }
    }
};

struct HandleAndValue_1407e7ff0
{
    HandleAndValue_1407e7ff0(TESObjectREFR* ref, uint32_t value);
    ObjectRefHandle handle;
    uint32_t value;
};

// src: reasoned name (constructor of a reference-handle plus value pair)
HandleAndValue_1407e7ff0::HandleAndValue_1407e7ff0(TESObjectREFR* ref, uint32_t initialValue) :
    handle(ref),
    value(initialValue)
{
}
}   // namespace f4m_1407e7ff0

// @f4 0x142a69f60
// `dynamic initializer for 'RegisterBGSAddToPlayerInventoryEvent''   bgsmiscevents.cpp:109
namespace f4m_142a69f70 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSAddToPlayerInventoryEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSAddToPlayerInventoryEvent_uiIndex;

void BGSAddToPlayerInventoryEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Player Add Item", id "AIPL"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPlayerAddItemEvent()
{
    MemoryContextScope scope(0x6c);
    BGSAddToPlayerInventoryEvent_CreateMembers();
    BGSAddToPlayerInventoryEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Player Add Item", "AIPL", BGSAddToPlayerInventoryEvent_MemberArray, false);
}
}   // namespace f4m_142a69f70

// @f4 0x142a69fd0
// `dynamic initializer for 'RegisterBGSArrestEvent''   bgsmiscevents.cpp:393
namespace f4m_142a69fe0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSArrestEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSArrestEvent_uiIndex;

void BGSArrestEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Arrest Event", id "ARRT"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterArrestEvent()
{
    MemoryContextScope scope(0x6c);
    BGSArrestEvent_CreateMembers();
    BGSArrestEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Arrest Event", "ARRT", BGSArrestEvent_MemberArray, false);
}
}   // namespace f4m_142a69fe0

// @f4 0x142a6a040
// `dynamic initializer for 'RegisterBGSAttractionObject''   bgsmiscevents.cpp:460
namespace f4m_142a6a050 {
// Thread-local event dispatch guard: save the depth, mark it, dispatch, restore.
// src: reasoned name (TLS slot at .tls+0x9c0 holds the event-dispatch guard value).
extern __declspec(thread) int etMemContextS;
extern int BGSAttractionObject_uiIndex;
extern const char BGSAttractionObject_MemberArray[];

void BGSAttractionObject_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* pListener, const char* pEvent, const char* pTag, const void* pData, bool bImmediate);

void init_RegisterBGSAttractionObject()
{
    int previousGuard = etMemContextS;
    etMemContextS = 0x6c;
    BGSAttractionObject_CreateMembers();
    void* pListener = BSTSingletonImplicit_QInstance();
    int status = BGSStoryEventManager_RegisterEvent(pListener, "Attraction Object Event", "AOBJ", BGSAttractionObject_MemberArray, false);
    etMemContextS = previousGuard;
    BGSAttractionObject_uiIndex = status;
}
}   // namespace f4m_142a6a050

// @f4 0x142a6a0b0
// `dynamic initializer for 'RegisterBGSBribeNPCEvent''   bgsmiscevents.cpp:264
namespace f4m_142a6a0c0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSBribeNPCEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSBribeNPCEvent_uiIndex;

void BGSBribeNPCEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Bribe", id "BRIB"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterBribeEvent()
{
    MemoryContextScope scope(0x6c);
    BGSBribeNPCEvent_CreateMembers();
    BGSBribeNPCEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Bribe", "BRIB", BGSBribeNPCEvent_MemberArray, false);
}
}   // namespace f4m_142a6a0c0

// @f4 0x142a6a120
// `dynamic initializer for 'RegisterBGSCastMagicEvent''   bgsmiscevents.cpp:409
namespace f4m_142a6a130 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSCastMagicEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSCastMagicEvent_uiIndex;

void BGSCastMagicEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Cast Magic Event", id "CAST"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterCastMagicEvent()
{
    MemoryContextScope scope(0x6c);
    BGSCastMagicEvent_CreateMembers();
    BGSCastMagicEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Cast Magic Event", "CAST", BGSCastMagicEvent_MemberArray, false);
}
}   // namespace f4m_142a6a130

// @f4 0x142a6a190
// `dynamic initializer for 'RegisterBGSChangeLocationEvent''   bgsmiscevents.cpp:17
namespace f4m_142a6a1a0 {
struct StoryEventRegistry;
struct StoryEventFields;

extern __declspec(thread) int32_t etMemContextS;
extern StoryEventFields BGSChangeLocationEvent_MemberArray;
extern uint32_t BGSChangeLocationEvent_uiIndex;

void BGSChangeLocationEvent_CreateMembers();
StoryEventRegistry* BSTSingletonImplicit_QInstance();
uint32_t BGSStoryEventManager_RegisterEvent(StoryEventRegistry*, const char* name, const char* code,
                       StoryEventFields* fields, bool hidden);

void init_RegisterBGSChangeLocationEvent()
{
    int32_t* context = &etMemContextS;
    const int32_t previous = etMemContextS;
    etMemContextS = 0x6c;

    BGSChangeLocationEvent_CreateMembers();
    StoryEventRegistry* registry = BSTSingletonImplicit_QInstance();
    const uint32_t eventId = BGSStoryEventManager_RegisterEvent(registry, "Change Location Event", "CLOC",
                                          &BGSChangeLocationEvent_MemberArray, false);

    *context = previous;
    BGSChangeLocationEvent_uiIndex = eventId;
}
}   // namespace f4m_142a6a1a0

// @f4 0x142a6a200
// `dynamic initializer for 'RegisterBGSClearLocationEvent''   bgsmiscevents.cpp:34
namespace f4m_142a6a210 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSClearLocationEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSClearLocationEvent_uiIndex;

void BGSClearLocationEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Clear Location Event", id "CLRL"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterClearLocationEvent()
{
    MemoryContextScope scope(0x6c);
    BGSClearLocationEvent_CreateMembers();
    BGSClearLocationEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Clear Location Event", "CLRL", BGSClearLocationEvent_MemberArray, false);
}
}   // namespace f4m_142a6a210

// @f4 0x142a6a270
// `dynamic initializer for 'RegisterBGSCraftItemEvent''   bgsmiscevents.cpp:150
namespace f4m_142a6a280 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSCraftItemEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSCraftItemEvent_uiIndex;

void BGSCraftItemEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Craft Item", id "CRFT"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterCraftItemEvent()
{
    MemoryContextScope scope(0x6c);
    BGSCraftItemEvent_CreateMembers();
    BGSCraftItemEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Craft Item", "CRFT", BGSCraftItemEvent_MemberArray, false);
}
}   // namespace f4m_142a6a280

// @f4 0x142a6a2e0
// `dynamic initializer for 'RegisterBGSCrimeGoldEvent''   bgsmiscevents.cpp:374
namespace f4m_142a6a2f0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSCrimeGoldEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSCrimeGoldEvent_uiIndex;

void BGSCrimeGoldEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Crime Gold Event", id "ADCR"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterCrimeGoldEvent()
{
    MemoryContextScope scope(0x6c);
    BGSCrimeGoldEvent_CreateMembers();
    BGSCrimeGoldEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Crime Gold Event", "ADCR", BGSCrimeGoldEvent_MemberArray, false);
}
}   // namespace f4m_142a6a2f0

// @f4 0x142a6a350
// `dynamic initializer for 'RegisterBGSCureEvent''   bgsmiscevents.cpp:191
namespace f4m_142a6a360 {
extern __declspec(thread) uint32_t etMemContextS; // per-thread memory context id
extern uint32_t BGSCureEvent_uiIndex;
extern char BGSCureEvent_MemberArray[];

void BGSCureEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
uint32_t BGSStoryEventManager_RegisterEvent(void* manager, const char* name, const char* code, void* owner, bool flag);

// src: STRING "Player Cured" (registers the player-cured event under memory context 0x6c)
void RegisterPlayerCuredEvent()
{
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x6c;
    BGSCureEvent_CreateMembers();
    BGSCureEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Player Cured", "CURE", BGSCureEvent_MemberArray, false);
    etMemContextS = savedContext;
}
}   // namespace f4m_142a6a360

// @f4 0x142a6a3c0
// `dynamic initializer for 'RegisterBGSDialogueEvent''   bgsmiscevents.cpp:65
namespace f4m_142a6a3d0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSDialogueEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSDialogueEvent_uiIndex;

void BGSDialogueEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Actor Dialogue Event", id "ADIA"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterActorDialogueEvent()
{
    MemoryContextScope scope(0x6c);
    BGSDialogueEvent_CreateMembers();
    BGSDialogueEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Actor Dialogue Event", "ADIA", BGSDialogueEvent_MemberArray, false);
}
}   // namespace f4m_142a6a3d0

// @f4 0x142a6a430
// `dynamic initializer for 'RegisterBGSDiscoverDeadBodyEvent''   bgsmiscevents.cpp:214
namespace f4m_142a6a440 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSDiscoverDeadBodyEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSDiscoverDeadBodyEvent_uiIndex;

void BGSDiscoverDeadBodyEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Dead Body", id "DEAD"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterDeadBodyEvent()
{
    MemoryContextScope scope(0x6c);
    BGSDiscoverDeadBodyEvent_CreateMembers();
    BGSDiscoverDeadBodyEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Dead Body", "DEAD", BGSDiscoverDeadBodyEvent_MemberArray, false);
}
}   // namespace f4m_142a6a440

// @f4 0x142a6a4a0
// `dynamic initializer for 'RegisterBGSEscapeJailEvent''   bgsmiscevents.cpp:345
namespace f4m_142a6a4b0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSEscapeJailEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSEscapeJailEvent_uiIndex;

void BGSEscapeJailEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Escape Jail", id "ESJA"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterEscapeJailEvent()
{
    MemoryContextScope scope(0x6c);
    BGSEscapeJailEvent_CreateMembers();
    BGSEscapeJailEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Escape Jail", "ESJA", BGSEscapeJailEvent_MemberArray, false);
}
}   // namespace f4m_142a6a4b0

// @f4 0x142a6a510
// `dynamic initializer for 'RegisterBGSFavorEvent''   bgsmiscevents.cpp:96
namespace f4m_142a6a520 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSFavorEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSFavorEvent_uiIndex;

void BGSFavorEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Player Activate Actor", id "AFAV"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPlayerActivateActorEvent()
{
    MemoryContextScope scope(0x6c);
    BGSFavorEvent_CreateMembers();
    BGSFavorEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Player Activate Actor", "AFAV", BGSFavorEvent_MemberArray, true);
}
}   // namespace f4m_142a6a520

// @f4 0x142a6a580
// `dynamic initializer for 'RegisterBGSFlatterNPCEvent''   bgsmiscevents.cpp:277
namespace f4m_142a6a590 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSFlatterNPCEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSFlatterNPCEvent_uiIndex;

void BGSFlatterNPCEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Flatter", id "FLAT"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterFlatterEvent()
{
    MemoryContextScope scope(0x6c);
    BGSFlatterNPCEvent_CreateMembers();
    BGSFlatterNPCEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Flatter", "FLAT", BGSFlatterNPCEvent_MemberArray, false);
}
}   // namespace f4m_142a6a590

// @f4 0x142a6a5f0
// `dynamic initializer for 'RegisterBGSHackTerminal''   bgsmiscevents.cpp:491
namespace f4m_142a6a600 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSHackTerminal_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSHackTerminal_uiIndex;

void BGSHackTerminal_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Hack Computer", id "HACK"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterHackComputerEvent()
{
    MemoryContextScope scope(0x6c);
    BGSHackTerminal_CreateMembers();
    BGSHackTerminal_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Hack Computer", "HACK", BGSHackTerminal_MemberArray, false);
}
}   // namespace f4m_142a6a600

// @f4 0x142a6a660
// `dynamic initializer for 'RegisterBGSHelloEvent''   bgsmiscevents.cpp:80
namespace f4m_142a6a670 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSHelloEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSHelloEvent_uiIndex;

void BGSHelloEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Actor Hello Event", id "AHEL"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterActorHelloEvent()
{
    MemoryContextScope scope(0x6c);
    BGSHelloEvent_CreateMembers();
    BGSHelloEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Actor Hello Event", "AHEL", BGSHelloEvent_MemberArray, false);
}
}   // namespace f4m_142a6a670

// @f4 0x142a6a6d0
// `dynamic initializer for 'RegisterBGSIncreaseLevelEvent''   bgsmiscevents.cpp:228
namespace f4m_142a6a6e0 {
// src: reasoned name -- sets a thread-local context before reporting a scripted level change
extern "C" void BGSIncreaseLevelEvent_CreateMembers();
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" int BGSStoryEventManager_RegisterEvent(void* a1, const char* a2, const char* a3, const void* a4, bool a5);

extern "C" __declspec(thread) int etMemContextS;
extern "C" int BGSIncreaseLevelEvent_uiIndex;
extern "C" char BGSIncreaseLevelEvent_MemberArray;

int init_RegisterBGSIncreaseLevelEvent()
{
    int old = etMemContextS;
    etMemContextS = 0x6c;
    BGSIncreaseLevelEvent_CreateMembers();
    void* ctx = BSTSingletonImplicit_QInstance();
    int result = BGSStoryEventManager_RegisterEvent(ctx, "Increase Level", "LEVL", &BGSIncreaseLevelEvent_MemberArray, false);
    etMemContextS = old;
    BGSIncreaseLevelEvent_uiIndex = result;
    return result;
}
}   // namespace f4m_142a6a6e0

// @f4 0x142a6a740
// `dynamic initializer for 'RegisterBGSInfectionEvent''   bgsmiscevents.cpp:179
namespace f4m_142a6a750 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSInfectionEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSInfectionEvent_uiIndex;

void BGSInfectionEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Player Infected", id "INFC"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPlayerInfectedEvent()
{
    MemoryContextScope scope(0x6c);
    BGSInfectionEvent_CreateMembers();
    BGSInfectionEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Player Infected", "INFC", BGSInfectionEvent_MemberArray, false);
}
}   // namespace f4m_142a6a750

// @f4 0x142a6a7b0
// `dynamic initializer for 'RegisterBGSIntimidateNPCEvent''   bgsmiscevents.cpp:254
namespace f4m_142a6a7c0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSIntimidateNPCEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSIntimidateNPCEvent_uiIndex;

void BGSIntimidateNPCEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Intimidate", id "INTM"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterIntimidateEvent()
{
    MemoryContextScope scope(0x6c);
    BGSIntimidateNPCEvent_CreateMembers();
    BGSIntimidateNPCEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Intimidate", "INTM", BGSIntimidateNPCEvent_MemberArray, false);
}
}   // namespace f4m_142a6a7c0

// @f4 0x142a6a820
// `dynamic initializer for 'RegisterBGSIronSights''   bgsmiscevents.cpp:478
namespace f4m_142a6a830 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSIronSights_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSIronSights_uiIndex;

void BGSIronSights_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Iron Sights", id "IRON"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterIronSightsEvent()
{
    MemoryContextScope scope(0x6c);
    BGSIronSights_CreateMembers();
    BGSIronSights_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Iron Sights", "IRON", BGSIronSights_MemberArray, false);
}
}   // namespace f4m_142a6a830

// @f4 0x142a6a890
// `dynamic initializer for 'RegisterBGSJailEvent''   bgsmiscevents.cpp:315
namespace f4m_142a6a8a0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSJailEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSJailEvent_uiIndex;

void BGSJailEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Jail Event", id "JAIL"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterJailEvent()
{
    MemoryContextScope scope(0x6c);
    BGSJailEvent_CreateMembers();
    BGSJailEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Jail Event", "JAIL", BGSJailEvent_MemberArray, false);
}
}   // namespace f4m_142a6a8a0

// @f4 0x142a6a900
// `dynamic initializer for 'RegisterBGSLocationLoadedStoryEvent''   bgsmiscevents.cpp:438
namespace f4m_142a6a910 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSLocationLoadedStoryEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSLocationLoadedStoryEvent_uiIndex;

void BGSLocationLoadedStoryEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Location Loaded", id "LCLD"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterLocationLoadedEvent()
{
    MemoryContextScope scope(0x6c);
    BGSLocationLoadedStoryEvent_CreateMembers();
    BGSLocationLoadedStoryEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Location Loaded", "LCLD", BGSLocationLoadedStoryEvent_MemberArray, false);
}
}   // namespace f4m_142a6a910

// @f4 0x142a6a970
// `dynamic initializer for 'RegisterBGSNewVoicePowerEvent''   bgsmiscevents.cpp:201
namespace f4m_142a6a980 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSNewVoicePowerEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSNewVoicePowerEvent_uiIndex;

void BGSNewVoicePowerEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("New Voice Power", id "NVPE"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterNewVoicePowerEvent()
{
    MemoryContextScope scope(0x6c);
    BGSNewVoicePowerEvent_CreateMembers();
    BGSNewVoicePowerEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "New Voice Power", "NVPE", BGSNewVoicePowerEvent_MemberArray, false);
}
}   // namespace f4m_142a6a980

// @f4 0x142a6a9e0
// `dynamic initializer for 'RegisterBGSOnActorAttachEvent''   bgsmiscevents.cpp:425
namespace f4m_142a6a9f0 {
class StoryEventRegistry;
class StoryEventDescription;

extern __declspec(thread) uint32_t etMemContextS;
extern StoryEventDescription BGSOnActorAttachEvent_MemberArray;
extern uint32_t BGSOnActorAttachEvent_uiIndex;

void BGSOnActorAttachEvent_CreateMembers();
StoryEventRegistry* BSTSingletonImplicit_QInstance();
uint32_t BGSStoryEventManager_RegisterEvent(StoryEventRegistry* registry, const char* name, const char* tag,
                      StoryEventDescription* description, bool option);

// src: string "On Actor Attach" and its OAAT event tag.
void RegisterOnActorAttachStoryEvent()
{
    const uint32_t previousMemoryContext = etMemContextS;
    etMemContextS = 0x6c;

    BGSOnActorAttachEvent_CreateMembers();
    StoryEventRegistry* registry = BSTSingletonImplicit_QInstance();
    const uint32_t eventId = BGSStoryEventManager_RegisterEvent(registry, "On Actor Attach", "OAAT", &BGSOnActorAttachEvent_MemberArray, false);

    etMemContextS = previousMemoryContext;
    BGSOnActorAttachEvent_uiIndex = eventId;
}
}   // namespace f4m_142a6a9f0

// @f4 0x142a6aa50
// `dynamic initializer for 'RegisterBGSPayFine''   bgsmiscevents.cpp:298
namespace f4m_142a6aa60 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSPayFine_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSPayFine_uiIndex;

void BGSPayFine_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Pay Fine Event", id "PFIN"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPayFineEvent()
{
    MemoryContextScope scope(0x6c);
    BGSPayFine_CreateMembers();
    BGSPayFine_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Pay Fine Event", "PFIN", BGSPayFine_MemberArray, false);
}
}   // namespace f4m_142a6aa60

// @f4 0x142a6aac0
// `dynamic initializer for 'RegisterBGSPickLockEvent''   bgsmiscevents.cpp:165
namespace f4m_142a6aad0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSPickLockEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSPickLockEvent_uiIndex;

void BGSPickLockEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Lock Pick", id "LOCK"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterLockPickEvent()
{
    MemoryContextScope scope(0x6c);
    BGSPickLockEvent_CreateMembers();
    BGSPickLockEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Lock Pick", "LOCK", BGSPickLockEvent_MemberArray, false);
}
}   // namespace f4m_142a6aad0

// @f4 0x142a6ab30
// `dynamic initializer for 'RegisterBGSPickPocket''   bgsmiscevents.cpp:503
namespace f4m_142a6ab40 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSPickPocket_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSPickPocket_uiIndex;

void BGSPickPocket_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("PickPocket", id "PICK"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPickPocketEvent()
{
    MemoryContextScope scope(0x6c);
    BGSPickPocket_CreateMembers();
    BGSPickPocket_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "PickPocket", "PICK", BGSPickPocket_MemberArray, false);
}
}   // namespace f4m_142a6ab40

// @f4 0x142a6aba0
// `dynamic initializer for 'RegisterBGSPlayerGetsFavorEvent''   bgsmiscevents.cpp:288
namespace f4m_142a6abb0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSPlayerGetsFavorEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSPlayerGetsFavorEvent_uiIndex;

void BGSPlayerGetsFavorEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Player Recieves Favor", id "PRFV"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPlayerRecievesFavorEvent()
{
    MemoryContextScope scope(0x6c);
    BGSPlayerGetsFavorEvent_CreateMembers();
    BGSPlayerGetsFavorEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Player Recieves Favor", "PRFV", BGSPlayerGetsFavorEvent_MemberArray, false);
}
}   // namespace f4m_142a6abb0

// @f4 0x142a6ac10
// `dynamic initializer for 'RegisterBGSRelationshipChangeRankEvent''   bgsmiscevents.cpp:238
namespace f4m_142a6ac20 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSRelationshipChangeRankEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSRelationshipChangeRankEvent_uiIndex;

void BGSRelationshipChangeRankEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Change Relationship Rank", id "CHRR"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterChangeRelationshipRankEvent()
{
    MemoryContextScope scope(0x6c);
    BGSRelationshipChangeRankEvent_CreateMembers();
    BGSRelationshipChangeRankEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Change Relationship Rank", "CHRR", BGSRelationshipChangeRankEvent_MemberArray, false);
}
}   // namespace f4m_142a6ac20

// @f4 0x142a6ac80
// `dynamic initializer for 'RegisterBGSRemoveFromPlayerEvent''   bgsmiscevents.cpp:130
namespace f4m_142a6ac90 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSRemoveFromPlayerEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSRemoveFromPlayerEvent_uiIndex;

void BGSRemoveFromPlayerEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Player Remove Item", id "REMP"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPlayerRemoveItemEvent()
{
    MemoryContextScope scope(0x6c);
    BGSRemoveFromPlayerEvent_CreateMembers();
    BGSRemoveFromPlayerEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Player Remove Item", "REMP", BGSRemoveFromPlayerEvent_MemberArray, false);
}
}   // namespace f4m_142a6ac90

// @f4 0x142a6acf0
// `dynamic initializer for 'RegisterBGSScriptEvent''   bgsmiscevents.cpp:45
namespace f4m_142a6ad00 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSScriptEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSScriptEvent_uiIndex;

void BGSScriptEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Script Event", id "SCPT"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterScriptEvent()
{
    MemoryContextScope scope(0x6c);
    BGSScriptEvent_CreateMembers();
    BGSScriptEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Script Event", "SCPT", BGSScriptEvent_MemberArray, false);
}
}   // namespace f4m_142a6ad00

// @f4 0x142a6ad60
// `dynamic initializer for 'RegisterBGSServedTime''   bgsmiscevents.cpp:330
namespace f4m_142a6ad70 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSServedTime_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSServedTime_uiIndex;

void BGSServedTime_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Served Time", id "STIJ"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterServedTimeEvent()
{
    MemoryContextScope scope(0x6c);
    BGSServedTime_CreateMembers();
    BGSServedTime_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Served Time", "STIJ", BGSServedTime_MemberArray, false);
}
}   // namespace f4m_142a6ad70

// @f4 0x142a6add0
// `dynamic initializer for 'RegisterBGSStartQuestEvent''   bgsmiscevents.cpp:448
namespace f4m_142a6ade0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSStartQuestEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSStartQuestEvent_uiIndex;

void BGSStartQuestEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Quest Start", id "QSTR"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterQuestStartEvent()
{
    MemoryContextScope scope(0x6c);
    BGSStartQuestEvent_CreateMembers();
    BGSStartQuestEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Quest Start", "QSTR", BGSStartQuestEvent_MemberArray, true);
}
}   // namespace f4m_142a6ade0

// @f4 0x142a6ae40
// `dynamic initializer for 'RegisterBGSTrespassEvent''   bgsmiscevents.cpp:356
namespace f4m_142a6ae50 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSTrespassEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSTrespassEvent_uiIndex;

void BGSTrespassEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Trespass Actor Event", id "TRES"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterTrespassActorEvent()
{
    MemoryContextScope scope(0x6c);
    BGSTrespassEvent_CreateMembers();
    BGSTrespassEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Trespass Actor Event", "TRES", BGSTrespassEvent_MemberArray, false);
}
}   // namespace f4m_142a6ae50
