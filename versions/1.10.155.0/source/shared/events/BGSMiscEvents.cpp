#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <string.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1407e71c0
// BGSChangeLocationEvent::BGSChangeLocationEvent   bgsmiscevents.cpp:24
namespace f4m_1407e71d0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

extern uint32_t BSUntypedPointerHandle_hNull;
extern void BSPointerHandleManagerInterface_CreateHandle(uint64_t);

uint32_t * BGSChangeLocationEvent_ctor(uint32_t * __restrict argument1,int64_t argument2,uint64_t argument3,uint64_t argument4)
{
  uint32_t handleStorage [2];

  *argument1 = 0;
  if ((argument2 == 0) || ((*(uint32_t *)(argument2 + 0x28) & 0x3ff) != 0)) {
    BSPointerHandleManagerInterface_CreateHandle((uint64_t)(handleStorage));
  } else {
    handleStorage[0] = BSUntypedPointerHandle_hNull;
  }
  *argument1 = handleStorage[0];
  *(uint64_t *)((uint8_t *)argument1 + 8) = argument3;
  *(uint64_t *)(&argument1[4]) = argument4;
  return (uint32_t *)((uint64_t)argument1);
}
}   // namespace f4m_1407e71d0

// @f4 0x1407e7230
// BGSClearLocationEvent::BGSClearLocationEvent   bgsmiscevents.cpp:39
namespace f4m_1407e7240 {
void* BGSClearLocationEvent_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1407e7240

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

// @f4 0x1407e7510
// BGSRemoveFromPlayerEvent::BGSRemoveFromPlayerEvent   bgsmiscevents.cpp:140
namespace f4m_1407e7520 {
struct Reference_1407e6380;

struct Reference_1407e7520;

extern uint32_t BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(uint32_t*,Reference_1407e6380*);

struct Reference_1407e7520
{
    uint8_t unk00[0x28];              
    uint32_t handleBits;              
};

struct HandleRecord_1407e7520
{
    uint32_t first;                   
    uint32_t second;                  
    void* context;                    
    uint64_t unk10;                   
    uint32_t unk18;                   
    uint32_t unk1c;                   
};

HandleRecord_1407e7520* BGSRemoveFromPlayerEvent_ctor(HandleRecord_1407e7520* out,
                                      Reference_1407e7520* first,
                                      Reference_1407e7520* second,
                                      void* context,
                                      uint64_t unk10,
                                      uint32_t unk18,
                                      uint32_t unk1c)
{
    out->first = 0;
    out->second = 0;
    (&out->context)[0] = context;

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
    out->second = handle;

    out->unk10 = unk10;
    out->unk18 = unk18;
    out->unk1c = unk1c;

    return out;
}
}   // namespace f4m_1407e7520

// @f4 0x1407e75b0
// BGSCraftItemEvent::BGSCraftItemEvent   bgsmiscevents.cpp:157
namespace f4m_1407e75c0 {
struct Object {
    char pad00[0x28];
    unsigned int flags;        // 0x28
};

struct Result {
    int value;                 // 0x00
    void* fields[2];           // 0x08, 0x10
};

extern int BSUntypedPointerHandle_hNull;

extern "C" void BSPointerHandleManagerInterface_CreateHandle(int* out, Object* object);

Result* BGSCraftItemEvent_ctor(Result* result, Object* object, void* arg3, void* arg4)
{
    int value;
    result->value = 0;
    if (object != nullptr && (object->flags & 0x3ff) == 0) {
        value = BSUntypedPointerHandle_hNull;
    } else {
        BSPointerHandleManagerInterface_CreateHandle(&value, object);
    }
    result->value = value;
    result->fields[0] = arg3;
    result->fields[1] = arg4;
    return result;
}
}   // namespace f4m_1407e75c0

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

// @f4 0x1407e76c0
// BGSInfectionEvent::BGSInfectionEvent   bgsmiscevents.cpp:185
namespace f4m_1407e76d0 {
struct Source
{
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0x4];
    void* unknown008;
};

extern uint32_t BSUntypedPointerHandle_hNull;

uint32_t BSPointerHandleManagerInterface_CreateHandle(uint32_t* result);

Object* BGSInfectionEvent_ctor(Object* object, const Source* source, void* value)
{
    object->unknown000 = 0;
    uint32_t field;
    if (source && (source->unknown028 & 0x3ff) == 0)
        field = BSUntypedPointerHandle_hNull;
    else
        BSPointerHandleManagerInterface_CreateHandle(&field);
    object->unknown000 = field;
    object->unknown008 = value;
    return object;
}
}   // namespace f4m_1407e76d0

// @f4 0x1407e7720
// BGSCureEvent::BGSCureEvent   bgsmiscevents.cpp:196
namespace f4m_1407e7730 {
void* BGSCureEvent_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1407e7730

// @f4 0x1407e7730
// BGSNewVoicePowerEvent::BGSNewVoicePowerEvent   bgsmiscevents.cpp:207
namespace f4m_1407e7740 {
extern uint32_t BSUntypedPointerHandle_hNull;  // the null handle

void BSPointerHandleManagerInterface_CreateHandle(uint32_t* handle, TESObjectREFR* ref);   // gets/creates the reference's handle

// The handle for a reference: the null handle for an unreferenced object.
inline uint32_t GetHandle_1407e7740(TESObjectREFR* ref)
{
    if (ref && (ref->m_uiRefCount & 0x3FF) == 0)
        return BSUntypedPointerHandle_hNull;
    uint32_t handle;
    BSPointerHandleManagerInterface_CreateHandle(&handle, ref);
    return handle;
}

// A reference handle paired with a data pointer.
class RefHandlePair_FUN_1407e7740
{
public:
    RefHandlePair_FUN_1407e7740(TESObjectREFR* ref, void* data);

    uint32_t handle;    // 0x00
    void* data;         // 0x08
};

RefHandlePair_FUN_1407e7740::RefHandlePair_FUN_1407e7740(TESObjectREFR* ref, void* data) : handle(0)
{
    handle = GetHandle_1407e7740(ref);
    this->data = data;
}
}   // namespace f4m_1407e7740

// @f4 0x1407e7790
// BGSDiscoverDeadBodyEvent::BGSDiscoverDeadBodyEvent   bgsmiscevents.cpp:221
namespace f4m_1407e77a0 {
// The input object.
struct Input
{
    unsigned char pad28[0x28];
    uint32_t flags;           // 0x28
};

// The result written to the caller.
struct Result
{
    int32_t field0;           // 0x00
    int32_t field4;           // 0x04
    void* field8;             // 0x08
};

// The lookup output.
struct Temp
{
    int32_t value;            // 0x00
};

extern "C" int32_t BSUntypedPointerHandle_hNull;
extern "C" void BSPointerHandleManagerInterface_CreateHandle(Temp* temp, Input* input);

// Resolves the two inputs into the result.
extern "C" Result* BGSDiscoverDeadBodyEvent_ctor(Result* out, Input* first, Input* second, void* extra)
{
    out->field0 = 0;
    out->field4 = 0;

    int32_t value0;
    if (first != 0 && (first->flags & 0x3ff) == 0)
    {
        value0 = BSUntypedPointerHandle_hNull;
    }
    else
    {
        Temp temp;
        BSPointerHandleManagerInterface_CreateHandle(&temp, first);
        value0 = temp.value;
    }
    out->field0 = value0;

    int32_t value1;
    if (second != 0 && (second->flags & 0x3ff) == 0)
    {
        value1 = BSUntypedPointerHandle_hNull;
    }
    else
    {
        Temp temp;
        BSPointerHandleManagerInterface_CreateHandle(&temp, second);
        value1 = temp.value;
    }
    out->field4 = value1;
    out->field8 = extra;
    return out;
}
}   // namespace f4m_1407e77a0

// @f4 0x1407e7820
// BGSIncreaseLevelEvent::BGSIncreaseLevelEvent   bgsmiscevents.cpp:233
namespace f4m_1407e7830 {
struct Self1407e7830 {
    int value;
};

// src: reasoned — stores a dword and returns the object
Self1407e7830* BGSIncreaseLevelEvent_ctor(Self1407e7830* self, int value)
{
    self->value = value;
    return self;
}
}   // namespace f4m_1407e7830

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

// @f4 0x1407e78c0
// BGSIntimidateNPCEvent::BGSIntimidateNPCEvent   bgsmiscevents.cpp:259
namespace f4m_1407e78d0 {
extern uint32_t BSUntypedPointerHandle_hNull;

// Stand-ins (Q5 flagged until include/ has the classes).
struct P2_1407e78d0 {
    char pad[0x28];        // Q4 debt
    uint32_t f28;          // +0x28
};

class Cls1407e78d0 {
public:
    uint32_t f00;          // +0x00

    Cls1407e78d0* BGSIntimidateNPCEvent_ctor(P2_1407e78d0* p2);
};

extern void BSPointerHandleManagerInterface_CreateHandle(uint32_t*);

Cls1407e78d0* Cls1407e78d0::BGSIntimidateNPCEvent_ctor(P2_1407e78d0* p2)
{
    f00 = 0;
    if (p2 != 0 && (p2->f28 & 0x3ff) == 0) {
        f00 = BSUntypedPointerHandle_hNull;
        return this;
    }
    uint32_t out;
    BSPointerHandleManagerInterface_CreateHandle(&out);
    f00 = out;
    return this;
}
}   // namespace f4m_1407e78d0

// @f4 0x1407e7910
// BGSBribeNPCEvent::BGSBribeNPCEvent   bgsmiscevents.cpp:270
namespace f4m_1407e7920 {
// A reference handle and the mask that goes with it.  src: reasoned name
struct RefHandlePair {
    uint32_t handle;                 // 0x00
    volatile uint32_t mask;          // 0x04
};

// The part of a handle-bearing object this helper inspects.  src: reasoned
// name (BSHandleRefObject and its handle word)
struct HandleRefObject {
    unsigned char pad00[0x28];
    uint32_t handleBits;             // 0x28
};

// The handle value that means "no object".  src: modded community
extern "C" int BSUntypedPointerHandle_hNull;

// Resolves the object's handle, creating one when it does not have it yet.
// src: reasoned name (BSHandleRefObject handle helper)
extern "C" void BSPointerHandleManagerInterface_CreateHandle(uint32_t* apHandle, HandleRefObject* apObject);

// Fills the handle/mask pair for the object.  src: reasoned name
RefHandlePair* BGSBribeNPCEvent_ctor(RefHandlePair* result, HandleRefObject* object, uint32_t mask)
{
    result->handle = 0;

    if (object && (object->handleBits & 0x3ff) == 0) {
        result->handle = BSUntypedPointerHandle_hNull;
    } else {
        uint32_t handle;
        BSPointerHandleManagerInterface_CreateHandle(&handle, object);
        result->handle = handle;
    }

    result->mask = mask;
    return result;
}
}   // namespace f4m_1407e7920

// @f4 0x1407e7980
// BGSFlatterNPCEvent::BGSFlatterNPCEvent   bgsmiscevents.cpp:282
namespace f4m_1407e7990 {
extern uint32_t BSUntypedPointerHandle_hNull;

// Stand-ins (Q5 flagged until include/ has the classes).
struct P2_1407e7990 {
    char pad[0x28];        // Q4 debt
    uint32_t f28;          // +0x28
};

class Cls1407e7990 {
public:
    uint32_t f00;          // +0x00

    Cls1407e7990* BGSFlatterNPCEvent_ctor(P2_1407e7990* p2);
};

extern void BSPointerHandleManagerInterface_CreateHandle(uint32_t*);

Cls1407e7990* Cls1407e7990::BGSFlatterNPCEvent_ctor(P2_1407e7990* p2)
{
    f00 = 0;
    if (p2 != 0 && (p2->f28 & 0x3ff) == 0) {
        f00 = BSUntypedPointerHandle_hNull;
        return this;
    }
    uint32_t out;
    BSPointerHandleManagerInterface_CreateHandle(&out);
    f00 = out;
    return this;
}
}   // namespace f4m_1407e7990

// @f4 0x1407e79d0
// BGSPlayerGetsFavorEvent::BGSPlayerGetsFavorEvent   bgsmiscevents.cpp:293
namespace f4m_1407e79e0 {
extern uint32_t BSUntypedPointerHandle_hNull;

// Stand-ins (Q5 flagged until include/ has the classes).
struct P2_1407e79e0 {
    char pad[0x28];        // Q4 debt
    uint32_t f28;          // +0x28
};

class Cls1407e79e0 {
public:
    uint32_t f00;          // +0x00

    Cls1407e79e0* BGSPlayerGetsFavorEvent_ctor(P2_1407e79e0* p2);
};

extern void BSPointerHandleManagerInterface_CreateHandle(uint32_t*);

Cls1407e79e0* Cls1407e79e0::BGSPlayerGetsFavorEvent_ctor(P2_1407e79e0* p2)
{
    f00 = 0;
    if (p2 != 0 && (p2->f28 & 0x3ff) == 0) {
        f00 = BSUntypedPointerHandle_hNull;
        return this;
    }
    uint32_t out;
    BSPointerHandleManagerInterface_CreateHandle(&out);
    f00 = out;
    return this;
}
}   // namespace f4m_1407e79e0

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

// @f4 0x1407e7ac0
// BGSJailEvent::BGSJailEvent   bgsmiscevents.cpp:321
namespace f4m_1407e7ad0 {
extern uint32_t BSUntypedPointerHandle_hNull; // the invalid handle

// src: reasoned (a reference: handle reference count in the low 10 bits of 0x28)
struct Reference_1407e7ad0
{
    uint8_t  unk00[0x28];
    uint32_t handleRefCount; // 0x28
};

void BSPointerHandleManagerInterface_CreateHandle(uint32_t* handle, Reference_1407e7ad0* reference); // creates the reference's handle

// src: reasoned
struct Entry_1407e7ad0
{
    Entry_1407e7ad0(Reference_1407e7ad0* reference, uint32_t kind, void* data, void* extra);

    uint32_t handle; // 0x00
    uint32_t unk04;
    void*    data;   // 0x08
    void*    extra;  // 0x10
    uint32_t kind;   // 0x18
};

// Constructor: holds a handle to the reference (invalid for a reference without handles).
Entry_1407e7ad0::Entry_1407e7ad0(Reference_1407e7ad0* reference, uint32_t k, void* d, void* e)
{
    handle = 0;
    uint32_t value;
    if (reference && !(reference->handleRefCount & 0x3FF))
    {
        value = BSUntypedPointerHandle_hNull;
    }
    else
    {
        uint32_t created;
        BSPointerHandleManagerInterface_CreateHandle(&created, reference);
        value = created;
    }
    handle = value;
    kind = k;
    extra = e;
    data = d;
}
}   // namespace f4m_1407e7ad0

// @f4 0x1407e7b30
// BGSServedTime::BGSServedTime   bgsmiscevents.cpp:336
namespace f4m_1407e7b40 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};



Object* BGSServedTime_ctor(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4)
{
	apThis->u10 = (unsigned int)auiArg1;
	apThis->u8 = auiArg2;
	apThis->u14 = (unsigned int)auiArg4;
	apThis->u0 = auiArg3;
	return apThis;
}
}   // namespace f4m_1407e7b40

// @f4 0x1407e7b50
// BGSEscapeJailEvent::BGSEscapeJailEvent   bgsmiscevents.cpp:350
namespace f4m_1407e7b60 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSEscapeJailEvent_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1407e7b60

// @f4 0x1407e7b70
// BGSTrespassEvent::BGSTrespassEvent   bgsmiscevents.cpp:364
namespace f4m_1407e7b80 {
struct Reference_1407e6380;

struct Reference_1407e7b80;

extern uint32_t BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(uint32_t*,Reference_1407e6380*);

// A reference object; only its handle bits are read here.
struct Reference_1407e7b80
{
    uint8_t unk00[0x28];
    uint32_t handleBits;  // 0x28
};

// A pair of handles with the pointer and flag that travel with them.
struct HandlePair_1407e7b80
{
    uint32_t first;       // 0x00
    uint32_t second;      // 0x04
    void* context;        // 0x08
    uint8_t flag;         // 0x10
};

HandlePair_1407e7b80* BGSTrespassEvent_ctor(HandlePair_1407e7b80* out, Reference_1407e7b80* first,
                                    Reference_1407e7b80* second, void* context, uint8_t flag)
{
    out->first = 0;
    out->second = 0;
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
    out->second = handle;
    out->context = context;
    out->flag = flag;
    return out;
}
}   // namespace f4m_1407e7b80

// @f4 0x1407e7c10
// BGSCrimeGoldEvent::BGSCrimeGoldEvent   bgsmiscevents.cpp:383
namespace f4m_1407e7c20 {
extern uint32_t BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(uint32_t* out, void* obj);

struct Obj_1407e7c20
{
    char pad[0x28];
    uint32_t flags;
};

struct Rec_1407e7c20
{
    uint32_t idA;
    uint32_t idB;
    void* ptr;
    uint32_t d;
    uint32_t e;
};

static uint32_t GetId_1407e7c20(Obj_1407e7c20* o)
{
    if (o && !(o->flags & 0x3ff))
        return BSUntypedPointerHandle_hNull;
    uint32_t id;
    BSPointerHandleManagerInterface_CreateHandle(&id, o);
    return id;
}

Rec_1407e7c20* BGSCrimeGoldEvent_ctor(Rec_1407e7c20* self, Obj_1407e7c20* a, Obj_1407e7c20* b, void* ptr, uint32_t d, uint32_t e)
{
    self->idA = 0;
    self->idB = 0;
    self->idA = GetId_1407e7c20(a);
    self->idB = GetId_1407e7c20(b);
    self->ptr = ptr;
    self->d = d;
    self->e = e;
    return self;
}
}   // namespace f4m_1407e7c20

// @f4 0x1407e7cb0
// BGSArrestEvent::BGSArrestEvent   bgsmiscevents.cpp:401
namespace f4m_1407e7cc0 {
struct Reference_1407e6380;

struct Reference_1407e7cc0;

extern uint32_t BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(uint32_t*,Reference_1407e6380*);

struct Reference_1407e7cc0
{
    uint8_t unk00[0x28];
    uint32_t handleBits;
};

struct HandlePair_1407e7cc0
{
    uint32_t first;
    uint32_t second;
    void* context;
    uint32_t flag;
};

HandlePair_1407e7cc0* BGSArrestEvent_ctor(HandlePair_1407e7cc0* out, Reference_1407e7cc0* first,
                                    Reference_1407e7cc0* second, void* context, uint32_t flag)
{
    out->first = 0;
    out->second = 0;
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
    out->second = handle;
    out->context = context;
    out->flag = flag;
    return out;
}
}   // namespace f4m_1407e7cc0

// @f4 0x1407e7d50
// BGSCastMagicEvent::BGSCastMagicEvent   bgsmiscevents.cpp:417
namespace f4m_1407e7d60 {
struct Reference_1407e6380;

struct Reference_1407e7d60;

extern uint32_t BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(uint32_t*,Reference_1407e6380*);

struct Reference_1407e7d60
{
    uint8_t unk00[0x28];
    uint32_t handleBits;  
};

struct HandlePair_1407e7d60
{
    uint32_t first;       
    uint32_t second;      
    void* context;        
    uint64_t extra;       
};

HandlePair_1407e7d60* BGSCastMagicEvent_ctor(HandlePair_1407e7d60* out, Reference_1407e7d60* first,
                                    Reference_1407e7d60* second, void* context, uint64_t extra)
{
    out->first = 0;
    out->second = 0;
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
    out->second = handle;
    out->context = context;
    out->extra = extra;
    return out;
}
}   // namespace f4m_1407e7d60

// @f4 0x1407e7df0
// BGSStartQuestEvent::BGSStartQuestEvent   bgsmiscevents.cpp:453
namespace f4m_1407e7e00 {
void* BGSStartQuestEvent_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1407e7e00

// @f4 0x1407e7e00
// BGSLocationLoadedStoryEvent::BGSLocationLoadedStoryEvent   bgsmiscevents.cpp:443
namespace f4m_1407e7e10 {
void* BGSLocationLoadedStoryEvent_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1407e7e10

// @f4 0x1407e7e10
// BGSOnActorAttachEvent::BGSOnActorAttachEvent   bgsmiscevents.cpp:431
namespace f4m_1407e7e20 {
extern "C" void BSPointerHandleManagerInterface_CreateHandle(void* out, void* in);
extern "C" uint32_t BSUntypedPointerHandle_hNull;

struct Cls_1407e7e20 {
    void* unk00;
    uint32_t unk08;
};

struct Param_1407e7e20 {
    uint8_t unk00[0x28];
    uint32_t flags;
};

extern "C" Cls_1407e7e20* BGSOnActorAttachEvent_ctor(Cls_1407e7e20* self, void* a2, Param_1407e7e20* a3)
{
    self->unk08 = 0;
    uint32_t val;
    if (a3 != nullptr && (a3->flags & 0x3ff) == 0) {
        val = BSUntypedPointerHandle_hNull;
    } else {
        BSPointerHandleManagerInterface_CreateHandle(&val, a3);
    }
    self->unk08 = val;
    self->unk00 = a2;
    return self;
}
}   // namespace f4m_1407e7e20

// @f4 0x1407e7e70
// BGSAttractionObject::BGSAttractionObject   bgsmiscevents.cpp:468
namespace f4m_1407e7e80 {
// Four-byte typed reference handle: an opaque bit pattern until resolved.
// src: PDB 1.10.155 BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
struct RefHandle {
    unsigned int iBits;
};

struct TESObjectREFR;  // src: PDB 1.10.155
struct BGSLocation;    // src: PDB 1.10.155

// Reference at offset 0x28 is the count whose low ten bits mark a valid handle.
// src: PDB 1.10.155 TESForm
struct TESObjectREFR {
    unsigned char reserved[0x28];
    unsigned int m_uiRefCount;
};

// Null handle bits shared by all typed reference handles.
// src: PDB 1.10.155 BSUntypedPointerHandle<21, 5>::hNull
extern unsigned BSUntypedPointerHandle_hNull;

// Turns a live reference into a typed handle, written through the first argument.
// src: PDB 1.10.155 BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle
void __fastcall BSPointerHandleManagerInterface_CreateHandle(RefHandle* apHandleOut, TESObjectREFR* apRef);

// src: PDB 1.10.155 BGSAttractionObject
struct BGSAttractionObject {
    RefHandle hActor;
    RefHandle hObject;
    BGSLocation* pLocation;
    unsigned int iCommanded;
};

// BGSAttractionObject::BGSAttractionObject // src: PDB 1.10.155
BGSAttractionObject* __fastcall BGSAttractionObject_ctor(BGSAttractionObject* apThis,
                                              TESObjectREFR* apActor,
                                              TESObjectREFR* apObject,
                                              BGSLocation* apLocation,
                                              unsigned int aiCommanded)
{
    apThis->hActor.iBits = 0;
    apThis->hObject.iBits = 0;

    RefHandle handle;

    unsigned int actorBits;
    if (apActor == nullptr || (apActor->m_uiRefCount & 0x3ff) != 0)
    {
        BSPointerHandleManagerInterface_CreateHandle(&handle, apActor);
        actorBits = handle.iBits;
    }
    else
    {
        actorBits = BSUntypedPointerHandle_hNull;
    }
    apThis->hActor.iBits = actorBits;

    unsigned int objectBits;
    if (apObject == nullptr || (apObject->m_uiRefCount & 0x3ff) != 0)
    {
        BSPointerHandleManagerInterface_CreateHandle(&handle, apObject);
        objectBits = handle.iBits;
    }
    else
    {
        objectBits = BSUntypedPointerHandle_hNull;
    }
    apThis->hObject.iBits = objectBits;

    apThis->pLocation = apLocation;
    apThis->iCommanded = aiCommanded;
    return apThis;
}
}   // namespace f4m_1407e7e80

// @f4 0x1407e7f10
// BGSIronSights::BGSIronSights   bgsmiscevents.cpp:484
namespace f4m_1407e7f20 {
struct Source
{
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0x4];
    void* unknown008;
};

extern uint32_t BSUntypedPointerHandle_hNull;

uint32_t BSPointerHandleManagerInterface_CreateHandle(uint32_t* result);

Object* BGSIronSights_ctor(Object* object, const Source* source, void* value)
{
    object->unknown000 = 0;
    uint32_t field;
    if (source && (source->unknown028 & 0x3ff) == 0)
        field = BSUntypedPointerHandle_hNull;
    else
        BSPointerHandleManagerInterface_CreateHandle(&field);
    object->unknown000 = field;
    object->unknown008 = value;
    return object;
}
}   // namespace f4m_1407e7f20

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

// @f4 0x1407e8060
// <lambda_1e95a345534cd6dbc1de6600ef0d5693>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407e8070 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_1e95a345_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407e8070

// @f4 0x1407e80e0
// <lambda_8d088edbada73fa916ac69d4923b0159>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407e80f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_8d088edb_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407e80f0

// @f4 0x1407e8170
// <lambda_a86265c2045df0e75617318e48b275e2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407e8180 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a86265c2_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407e8180

// @f4 0x1407e81c0
// <lambda_a86265c2045df0e75617318e48b275e2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407e81d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a86265c2(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407e81d0

// @f4 0x1407e8240
// <lambda_10fc3520e01bad210c488f04da96e0d7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407e8250 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_10fc3520_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407e8250

// @f4 0x1407e8260
// <lambda_10fc3520e01bad210c488f04da96e0d7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407e8270 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_10fc3520(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407e8270

// @f4 0x1407e8290
// BGSStoryEventAutoRegister<BGSAddToPlayerInventoryEvent>::BGSStoryEventAutoRegister<BGSAddToPlayerInventoryEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e82a0 {
extern __declspec(thread) int etMemContextS;
extern int BGSAddToPlayerInventoryEvent_uiIndex;
extern char BGSAddToPlayerInventoryEvent_MemberArray;

void BGSAddToPlayerInventoryEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSAddToPlayerInventoryEvent_CreateMembers();
    BGSAddToPlayerInventoryEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSAddToPlayerInventoryEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e82a0

// @f4 0x1407e8330
// BGSStoryEventAutoRegister<BGSArrestEvent>::BGSStoryEventAutoRegister<BGSArrestEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e8340 {
extern __declspec(thread) int etMemContextS;
extern int BGSArrestEvent_uiIndex;
extern char BGSArrestEvent_MemberArray;

void BGSArrestEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_2(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSArrestEvent_CreateMembers();
    BGSArrestEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSArrestEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e8340

// @f4 0x1407e83d0
// BGSStoryEventAutoRegister<BGSAttractionObject>::BGSStoryEventAutoRegister<BGSAttractionObject>   bgsstoryeventautoregister.h:26
namespace f4m_1407e83e0 {
extern __declspec(thread) int etMemContextS;
extern int BGSAttractionObject_uiIndex;
extern char BGSAttractionObject_MemberArray;

void BGSAttractionObject_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_3(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSAttractionObject_CreateMembers();
    BGSAttractionObject_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSAttractionObject_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e83e0

// @f4 0x1407e8470
// BGSStoryEventAutoRegister<BGSBribeNPCEvent>::BGSStoryEventAutoRegister<BGSBribeNPCEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e8480 {
extern __declspec(thread) int etMemContextS;
extern int BGSBribeNPCEvent_uiIndex;
extern char BGSBribeNPCEvent_MemberArray;

void BGSBribeNPCEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_4(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSBribeNPCEvent_CreateMembers();
    BGSBribeNPCEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSBribeNPCEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e8480

// @f4 0x1407e8510
// BGSStoryEventAutoRegister<BGSCastMagicEvent>::BGSStoryEventAutoRegister<BGSCastMagicEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e8520 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern uint32_t BGSCastMagicEvent_uiIndex;
extern char BGSCastMagicEvent_MemberArray;

void BGSCastMagicEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
uint32_t BGSStoryEventManager_RegisterEvent(void* manager, void* first, void* second, void* table, bool flag);

struct Registrar_1407e8520
{
    Registrar_1407e8520* BGSStoryEventAutoRegister_ctor_5(void* first, void* second, bool flag);
};

// With the thread memory context set to 0x6C, prepares via BGSCastMagicEvent_CreateMembers and stores the id BGSStoryEventManager_RegisterEvent
// assigns for the arguments in BGSCastMagicEvent_uiIndex.
Registrar_1407e8520* Registrar_1407e8520::BGSStoryEventAutoRegister_ctor_5(void* first, void* second, bool flag)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x6c;
    BGSCastMagicEvent_CreateMembers();
    BGSCastMagicEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSCastMagicEvent_MemberArray, flag);
    etMemContextS = saved;
    return this;
}
}   // namespace f4m_1407e8520

// @f4 0x1407e85b0
// BGSStoryEventAutoRegister<BGSChangeLocationEvent>::BGSStoryEventAutoRegister<BGSChangeLocationEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e85c0 {
extern __declspec(thread) int etMemContextS;
extern int BGSChangeLocationEvent_uiIndex;
extern char BGSChangeLocationEvent_MemberArray;

void BGSChangeLocationEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_6(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSChangeLocationEvent_CreateMembers();
    BGSChangeLocationEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSChangeLocationEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e85c0

// @f4 0x1407e8650
// BGSStoryEventAutoRegister<BGSClearLocationEvent>::BGSStoryEventAutoRegister<BGSClearLocationEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e8660 {
extern __declspec(thread) int etMemContextS;
extern int BGSClearLocationEvent_uiIndex;
extern char BGSClearLocationEvent_MemberArray;

void BGSClearLocationEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_7(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSClearLocationEvent_CreateMembers();
    BGSClearLocationEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSClearLocationEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e8660

// @f4 0x1407e86f0
// BGSStoryEventAutoRegister<BGSCraftItemEvent>::BGSStoryEventAutoRegister<BGSCraftItemEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e8700 {
extern __declspec(thread) int etMemContextS;
extern int BGSCraftItemEvent_uiIndex;
extern char BGSCraftItemEvent_MemberArray;

void BGSCraftItemEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_8(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSCraftItemEvent_CreateMembers();
    BGSCraftItemEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSCraftItemEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e8700

// @f4 0x1407e8790
// BGSStoryEventAutoRegister<BGSCrimeGoldEvent>::BGSStoryEventAutoRegister<BGSCrimeGoldEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e87a0 {
extern __declspec(thread) int etMemContextS;
extern int BGSCrimeGoldEvent_uiIndex;
extern char BGSCrimeGoldEvent_MemberArray;

void BGSCrimeGoldEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_9(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSCrimeGoldEvent_CreateMembers();
    BGSCrimeGoldEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSCrimeGoldEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e87a0

// @f4 0x1407e8830
// BGSStoryEventAutoRegister<BGSCureEvent>::BGSStoryEventAutoRegister<BGSCureEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e8840 {
extern __declspec(thread) int etMemContextS;
extern int BGSCureEvent_uiIndex;
extern char BGSCureEvent_MemberArray;

void BGSCureEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_10(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSCureEvent_CreateMembers();
    BGSCureEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSCureEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e8840

// @f4 0x1407e88d0
// BGSStoryEventAutoRegister<BGSDialogueEvent>::BGSStoryEventAutoRegister<BGSDialogueEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e88e0 {
extern __declspec(thread) int etMemContextS;
extern int BGSDialogueEvent_uiIndex;
extern char BGSDialogueEvent_MemberArray;

void BGSDialogueEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_11(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSDialogueEvent_CreateMembers();
    BGSDialogueEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSDialogueEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e88e0

// @f4 0x1407e8970
// BGSStoryEventAutoRegister<BGSDiscoverDeadBodyEvent>::BGSStoryEventAutoRegister<BGSDiscoverDeadBodyEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e8980 {
extern __declspec(thread) int etMemContextS;
extern int BGSDiscoverDeadBodyEvent_uiIndex;
extern char BGSDiscoverDeadBodyEvent_MemberArray;

void BGSDiscoverDeadBodyEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_12(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSDiscoverDeadBodyEvent_CreateMembers();
    BGSDiscoverDeadBodyEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSDiscoverDeadBodyEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e8980

// @f4 0x1407e8a10
// BGSStoryEventAutoRegister<BGSEscapeJailEvent>::BGSStoryEventAutoRegister<BGSEscapeJailEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e8a20 {
extern __declspec(thread) int etMemContextS;
extern int BGSEscapeJailEvent_uiIndex;
extern char BGSEscapeJailEvent_MemberArray;

void BGSEscapeJailEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_13(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSEscapeJailEvent_CreateMembers();
    BGSEscapeJailEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSEscapeJailEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e8a20

// @f4 0x1407e8ab0
// BGSStoryEventAutoRegister<BGSFavorEvent>::BGSStoryEventAutoRegister<BGSFavorEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e8ac0 {
extern __declspec(thread) int etMemContextS;
extern int BGSFavorEvent_uiIndex;
extern char BGSFavorEvent_MemberArray;

void BGSFavorEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_14(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSFavorEvent_CreateMembers();
    BGSFavorEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSFavorEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e8ac0

// @f4 0x1407e8b50
// BGSStoryEventAutoRegister<BGSFlatterNPCEvent>::BGSStoryEventAutoRegister<BGSFlatterNPCEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e8b60 {
extern __declspec(thread) int etMemContextS;
extern int BGSFlatterNPCEvent_uiIndex;
extern char BGSFlatterNPCEvent_MemberArray;

void BGSFlatterNPCEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_15(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSFlatterNPCEvent_CreateMembers();
    BGSFlatterNPCEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSFlatterNPCEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e8b60

// @f4 0x1407e8bf0
// BGSStoryEventAutoRegister<BGSHackTerminal>::BGSStoryEventAutoRegister<BGSHackTerminal>   bgsstoryeventautoregister.h:26
namespace f4m_1407e8c00 {
extern __declspec(thread) int etMemContextS;
extern int BGSHackTerminal_uiIndex;
extern char BGSHackTerminal_MemberArray;

void BGSHackTerminal_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_16(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSHackTerminal_CreateMembers();
    BGSHackTerminal_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSHackTerminal_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e8c00

// @f4 0x1407e8c90
// BGSStoryEventAutoRegister<BGSHelloEvent>::BGSStoryEventAutoRegister<BGSHelloEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e8ca0 {
extern __declspec(thread) int etMemContextS;
extern int BGSHelloEvent_uiIndex;
extern char BGSHelloEvent_MemberArray;

void BGSHelloEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_17(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSHelloEvent_CreateMembers();
    BGSHelloEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSHelloEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e8ca0

// @f4 0x1407e8d30
// BGSStoryEventAutoRegister<BGSIncreaseLevelEvent>::BGSStoryEventAutoRegister<BGSIncreaseLevelEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e8d40 {
extern __declspec(thread) int etMemContextS;
extern int BGSIncreaseLevelEvent_uiIndex;
extern char BGSIncreaseLevelEvent_MemberArray;

void BGSIncreaseLevelEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_18(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSIncreaseLevelEvent_CreateMembers();
    BGSIncreaseLevelEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSIncreaseLevelEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e8d40

// @f4 0x1407e8dd0
// BGSStoryEventAutoRegister<BGSInfectionEvent>::BGSStoryEventAutoRegister<BGSInfectionEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e8de0 {
extern __declspec(thread) int etMemContextS;
extern int BGSInfectionEvent_uiIndex;
extern char BGSInfectionEvent_MemberArray;

void BGSInfectionEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_19(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSInfectionEvent_CreateMembers();
    BGSInfectionEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSInfectionEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e8de0

// @f4 0x1407e8e70
// BGSStoryEventAutoRegister<BGSIntimidateNPCEvent>::BGSStoryEventAutoRegister<BGSIntimidateNPCEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e8e80 {
struct Manager;
struct EntryArray;

extern __declspec(thread) uint32_t etMemContextS;
extern EntryArray BGSIntimidateNPCEvent_MemberArray;
extern int32_t BGSIntimidateNPCEvent_uiIndex;

void BGSIntimidateNPCEvent_CreateMembers();
Manager* BSTSingletonImplicit_QInstance();
int32_t BGSStoryEventManager_RegisterEvent(Manager* manager, const void* name, const char* signature, EntryArray* table,
                      bool flag);

// Under memory context 0x6c: adds an entry to the array, then registers the name and four-character
// signature with the manager and keeps the returned id.
void** BGSStoryEventAutoRegister_ctor_20(void** result, const void* name, const char* signature, bool flag)
{
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x6c;
    BGSIntimidateNPCEvent_CreateMembers();
    BGSIntimidateNPCEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), name, signature, &BGSIntimidateNPCEvent_MemberArray, flag);
    etMemContextS = savedContext;
    return result;
}
}   // namespace f4m_1407e8e80

// @f4 0x1407e8f10
// BGSStoryEventAutoRegister<BGSIronSights>::BGSStoryEventAutoRegister<BGSIronSights>   bgsstoryeventautoregister.h:26
namespace f4m_1407e8f20 {
extern __declspec(thread) int etMemContextS;
extern int BGSIronSights_uiIndex;
extern char BGSIronSights_MemberArray;

void BGSIronSights_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_21(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSIronSights_CreateMembers();
    BGSIronSights_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSIronSights_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e8f20

// @f4 0x1407e8fb0
// BGSStoryEventAutoRegister<BGSJailEvent>::BGSStoryEventAutoRegister<BGSJailEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e8fc0 {

extern __declspec(thread) int etMemContextS;
extern int BGSJailEvent_uiIndex;
extern char BGSJailEvent_MemberArray;

void BGSJailEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_22(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSJailEvent_CreateMembers();
    BGSJailEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSJailEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e8fc0

// @f4 0x1407e9050
// BGSStoryEventAutoRegister<BGSLocationLoadedStoryEvent>::BGSStoryEventAutoRegister<BGSLocationLoadedStoryEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e9060 {
extern __declspec(thread) int etMemContextS;
extern int BGSLocationLoadedStoryEvent_uiIndex;
extern char BGSLocationLoadedStoryEvent_MemberArray;

void BGSLocationLoadedStoryEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_23(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSLocationLoadedStoryEvent_CreateMembers();
    BGSLocationLoadedStoryEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSLocationLoadedStoryEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e9060

// @f4 0x1407e90f0
// BGSStoryEventAutoRegister<BGSNewVoicePowerEvent>::BGSStoryEventAutoRegister<BGSNewVoicePowerEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e9100 {
extern __declspec(thread) int etMemContextS;
extern int BGSNewVoicePowerEvent_uiIndex;
extern char BGSNewVoicePowerEvent_MemberArray;

void BGSNewVoicePowerEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_24(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSNewVoicePowerEvent_CreateMembers();
    BGSNewVoicePowerEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSNewVoicePowerEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e9100

// @f4 0x1407e9190
// BGSStoryEventAutoRegister<BGSOnActorAttachEvent>::BGSStoryEventAutoRegister<BGSOnActorAttachEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e91a0 {
extern __declspec(thread) int etMemContextS;
extern int BGSOnActorAttachEvent_uiIndex;
extern char BGSOnActorAttachEvent_MemberArray;

void BGSOnActorAttachEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_25(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSOnActorAttachEvent_CreateMembers();
    BGSOnActorAttachEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSOnActorAttachEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e91a0

// @f4 0x1407e9230
// BGSStoryEventAutoRegister<BGSPayFine>::BGSStoryEventAutoRegister<BGSPayFine>   bgsstoryeventautoregister.h:26
namespace f4m_1407e9240 {
extern __declspec(thread) int etMemContextS;
extern int BGSPayFine_uiIndex;
extern char BGSPayFine_MemberArray;

void BGSPayFine_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_26(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSPayFine_CreateMembers();
    BGSPayFine_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSPayFine_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e9240

// @f4 0x1407e92d0
// BGSStoryEventAutoRegister<BGSPickLockEvent>::BGSStoryEventAutoRegister<BGSPickLockEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e92e0 {
extern __declspec(thread) int etMemContextS;
extern int BGSPickLockEvent_uiIndex;
extern char BGSPickLockEvent_MemberArray;

void BGSPickLockEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_27(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSPickLockEvent_CreateMembers();
    BGSPickLockEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSPickLockEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e92e0

// @f4 0x1407e9370
// BGSStoryEventAutoRegister<BGSPickPocket>::BGSStoryEventAutoRegister<BGSPickPocket>   bgsstoryeventautoregister.h:26
namespace f4m_1407e9380 {
extern __declspec(thread) int etMemContextS;
extern int BGSPickPocket_uiIndex;
extern char BGSPickPocket_MemberArray;

void BGSPickPocket_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_28(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSPickPocket_CreateMembers();
    BGSPickPocket_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSPickPocket_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e9380

// @f4 0x1407e9410
// BGSStoryEventAutoRegister<BGSPlayerGetsFavorEvent>::BGSStoryEventAutoRegister<BGSPlayerGetsFavorEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e9420 {
extern __declspec(thread) int etMemContextS;
extern int BGSPlayerGetsFavorEvent_uiIndex;
extern char BGSPlayerGetsFavorEvent_MemberArray;

void BGSPlayerGetsFavorEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_29(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSPlayerGetsFavorEvent_CreateMembers();
    BGSPlayerGetsFavorEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSPlayerGetsFavorEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e9420

// @f4 0x1407e94b0
// BGSStoryEventAutoRegister<BGSRelationshipChangeRankEvent>::BGSStoryEventAutoRegister<BGSRelationshipChangeRankEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e94c0 {
extern __declspec(thread) int etMemContextS;
extern int BGSRelationshipChangeRankEvent_uiIndex;
extern char BGSRelationshipChangeRankEvent_MemberArray;

void BGSRelationshipChangeRankEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_30(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSRelationshipChangeRankEvent_CreateMembers();
    BGSRelationshipChangeRankEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSRelationshipChangeRankEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e94c0

// @f4 0x1407e9550
// BGSStoryEventAutoRegister<BGSRemoveFromPlayerEvent>::BGSStoryEventAutoRegister<BGSRemoveFromPlayerEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e9560 {
extern __declspec(thread) int etMemContextS;
extern int BGSRemoveFromPlayerEvent_uiIndex;
extern char BGSRemoveFromPlayerEvent_MemberArray;

void BGSRemoveFromPlayerEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_31(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSRemoveFromPlayerEvent_CreateMembers();
    BGSRemoveFromPlayerEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSRemoveFromPlayerEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e9560

// @f4 0x1407e95f0
// BGSStoryEventAutoRegister<BGSScriptEvent>::BGSStoryEventAutoRegister<BGSScriptEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e9600 {
extern __declspec(thread) int etMemContextS;
extern int BGSScriptEvent_uiIndex;
extern char BGSScriptEvent_MemberArray;

void BGSScriptEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_32(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSScriptEvent_CreateMembers();
    BGSScriptEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSScriptEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e9600

// @f4 0x1407e9690
// BGSStoryEventAutoRegister<BGSServedTime>::BGSStoryEventAutoRegister<BGSServedTime>   bgsstoryeventautoregister.h:26
namespace f4m_1407e96a0 {
extern __declspec(thread) int etMemContextS;
extern int BGSServedTime_uiIndex;
extern char BGSServedTime_MemberArray;

void BGSServedTime_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_33(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSServedTime_CreateMembers();
    BGSServedTime_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSServedTime_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e96a0

// @f4 0x1407e9730
// BGSStoryEventAutoRegister<BGSStartQuestEvent>::BGSStoryEventAutoRegister<BGSStartQuestEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e9740 {
extern __declspec(thread) int etMemContextS;
extern int BGSStartQuestEvent_uiIndex;
extern char BGSStartQuestEvent_MemberArray;

void BGSStartQuestEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_34(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSStartQuestEvent_CreateMembers();
    BGSStartQuestEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSStartQuestEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e9740

// @f4 0x1407e97d0
// BGSStoryEventAutoRegister<BGSTrespassEvent>::BGSStoryEventAutoRegister<BGSTrespassEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e97e0 {
extern __declspec(thread) int etMemContextS;
extern int BGSTrespassEvent_uiIndex;
extern char BGSTrespassEvent_MemberArray;

void BGSTrespassEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_35(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSTrespassEvent_CreateMembers();
    BGSTrespassEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSTrespassEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e97e0

// @f4 0x1407e9ae0
// BGSArrestEvent::CreateMembers   bgsmiscevents.h:541
namespace f4m_1407e9af0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407e9af0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown1407e9af0Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown1407e9af0Entry* entry, uint32_t type, const char* name, const void* value);

extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02fec[];
extern const char DAT_142d02ff0[];

// A BSTArray of entries on the heap allocator.
struct Unknown1407e9af0Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407e9af0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407e9af0Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1407e9af0Entry* slot = static_cast<Unknown1407e9af0Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407e9af0Array BGSArrestEvent_MemberArray;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void BGSArrestEvent_CreateMembers()
{
    BGSArrestEvent_MemberArray.Add(0, "ArestingGuard", DAT_142d02fdc);
    BGSArrestEvent_MemberArray.Add(0, "Criminal", DAT_142d02fe0);
    BGSArrestEvent_MemberArray.Add(2, "Location", DAT_142d02fec);
    BGSArrestEvent_MemberArray.Add(3, "iCrimeType", DAT_142d02ff0);
}
}   // namespace f4m_1407e9af0

// @f4 0x1407e9c90
// BGSAttractionObject::CreateMembers   bgsmiscevents.h:628
namespace f4m_1407e9ca0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407e9ca0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown1407e9ca0Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown1407e9ca0Entry* entry, uint32_t type, const char* name, const void* value);

extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02fec[];
extern const char DAT_142d02ff0[];

// A BSTArray of entries on the heap allocator.
struct Unknown1407e9ca0Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407e9ca0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407e9ca0Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1407e9ca0Entry* slot = static_cast<Unknown1407e9ca0Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407e9ca0Array BGSAttractionObject_MemberArray;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void BGSAttractionObject_CreateMembers()
{
    BGSAttractionObject_MemberArray.Add(0, "ActorSeesObject", DAT_142d02fdc);
    BGSAttractionObject_MemberArray.Add(0, "Object", DAT_142d02fe0);
    BGSAttractionObject_MemberArray.Add(2, "Location", DAT_142d02fec);
    BGSAttractionObject_MemberArray.Add(3, "iCommanded", DAT_142d02ff0);
}
}   // namespace f4m_1407e9ca0

// @f4 0x1407e9e40
// BGSBribeNPCEvent::CreateMembers   bgsmiscevents.h:375
namespace f4m_1407e9e50 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407e9e50Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown1407e9e50Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown1407e9e50Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown1407e9e50Array {
    Unknown1407e9e50Entry* Data() const { return static_cast<Unknown1407e9e50Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407e9e50Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407e9e50Entry));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407e9e50Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407e9e50Array BGSBribeNPCEvent_MemberArray;
extern const char DAT_142d02fdc[];
extern const char DAT_142d02ff0[];

// Adds the "Actor" and "Gold Value" entries to the list.
void BGSBribeNPCEvent_CreateMembers()
{
    BGSBribeNPCEvent_MemberArray.Add(0, "Actor", DAT_142d02fdc);
    BGSBribeNPCEvent_MemberArray.Add(3, "Gold Value", DAT_142d02ff0);
}
}   // namespace f4m_1407e9e50

// @f4 0x1407e9f40
// BGSCastMagicEvent::CreateMembers   bgsmiscevents.h:560
namespace f4m_1407e9f50 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407e9f50Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown1407e9f50Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown1407e9f50Entry* entry, uint32_t type, const char* name, const void* value);

extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02fec[];
extern const char DAT_142d03114[];

// A BSTArray of entries on the heap allocator.
struct Unknown1407e9f50Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407e9f50Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407e9f50Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1407e9f50Entry* slot = static_cast<Unknown1407e9f50Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407e9f50Array BGSCastMagicEvent_MemberArray;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void BGSCastMagicEvent_CreateMembers()
{
    BGSCastMagicEvent_MemberArray.Add(0, "CastingActor", DAT_142d02fdc);
    BGSCastMagicEvent_MemberArray.Add(0, "SpellTarget", DAT_142d02fe0);
    BGSCastMagicEvent_MemberArray.Add(2, "Location", DAT_142d02fec);
    BGSCastMagicEvent_MemberArray.Add(1, "SpellForm", DAT_142d03114);
}
}   // namespace f4m_1407e9f50

// @f4 0x1407ea0f0
// BGSChangeLocationEvent::CreateMembers   bgsmiscevents.h:54
namespace f4m_1407ea100 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407ea100Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown1407ea100Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown1407ea100Entry* entry, uint32_t type, const char* name, const void* value);

extern const char DAT_142d02fdc[];
extern const char DAT_142d02fec[];
extern const char DAT_142d030c0[];

// A BSTArray of entries on the heap allocator.
struct Unknown1407ea100Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407ea100Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407ea100Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1407ea100Entry* slot = static_cast<Unknown1407ea100Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407ea100Array BGSChangeLocationEvent_MemberArray;

// Fills the table with the Actor, Old Location and New Location entries.
void BGSChangeLocationEvent_CreateMembers()
{
    BGSChangeLocationEvent_MemberArray.Add(0, "Actor", DAT_142d02fdc);
    BGSChangeLocationEvent_MemberArray.Add(2, "Old Location", DAT_142d02fec);
    BGSChangeLocationEvent_MemberArray.Add(2, "New Location", DAT_142d030c0);
}
}   // namespace f4m_1407ea100

// @f4 0x1407ea250
// BGSClearLocationEvent::CreateMembers   bgsmiscevents.h:68
namespace f4m_1407ea260 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407ea260Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown1407ea260Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown1407ea260Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown1407ea260Array {
    Unknown1407ea260Entry* Data() const { return static_cast<Unknown1407ea260Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407ea260Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407ea260Entry));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407ea260Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407ea260Array BGSClearLocationEvent_MemberArray;
extern const char DAT_142d02fec[];

// Adds the "Location" entry to the list.
void BGSClearLocationEvent_CreateMembers()
{
    BGSClearLocationEvent_MemberArray.Add(2, "Location", DAT_142d02fec);
}
}   // namespace f4m_1407ea260

// @f4 0x1407ea2d0
// BGSCraftItemEvent::CreateMembers   bgsmiscevents.h:219
namespace f4m_1407ea2e0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407ea2e0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown1407ea2e0Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown1407ea2e0Entry* entry, uint32_t type, const char* name, const void* value);

extern const char DAT_142d02fdc[];
extern const char DAT_142d02fec[];
extern const char DAT_142d03180[];

// A BSTArray of entries on the heap allocator.
struct Unknown1407ea2e0Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407ea2e0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407ea2e0Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1407ea2e0Entry* slot = static_cast<Unknown1407ea2e0Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407ea2e0Array BGSCraftItemEvent_MemberArray;

// Fills the table with the Actor, Old Location and New Location entries.
void BGSCraftItemEvent_CreateMembers()
{
    BGSCraftItemEvent_MemberArray.Add(0, "Workbench", DAT_142d02fdc);
    BGSCraftItemEvent_MemberArray.Add(2, "BenchLocation", DAT_142d02fec);
    BGSCraftItemEvent_MemberArray.Add(1, "CreatedObject", DAT_142d03180);
}
}   // namespace f4m_1407ea2e0

// @f4 0x1407ea640
// BGSCureEvent::CreateMembers   bgsmiscevents.h:270
namespace f4m_1407ea650 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407ea650Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown1407ea650Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown1407ea650Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown1407ea650Array {
    Unknown1407ea650Entry* Data() const { return static_cast<Unknown1407ea650Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407ea650Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407ea650Entry));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407ea650Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407ea650Array BGSCureEvent_MemberArray;
extern const char DAT_142d03114[];

// Adds the "Infection" entry to the list.
void BGSCureEvent_CreateMembers()
{
    BGSCureEvent_MemberArray.Add(1, "Infection", DAT_142d03114);
}
}   // namespace f4m_1407ea650

// @f4 0x1407ea6c0
// BGSDialogueEvent::CreateMembers   bgsmiscevents.h:112
namespace f4m_1407ea6d0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407ea6d0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A named entry of the table.
struct Unknown1407ea6d0Item {
    void* unk00;
    void* unk08;
    void* unk10;
};

void BGSStoryEventMember_ctor(Unknown1407ea6d0Item* item, uint32_t type, const char* name, const uint32_t* value);

// A BSTArray of 24-byte entries on the heap allocator.
struct Unknown1407ea6d0Array {
    void Add(uint32_t type, const char* name, const uint32_t* value)
    {
        Unknown1407ea6d0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 24);
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407ea6d0Item* item = static_cast<Unknown1407ea6d0Item*>(allocator.data) + index;
            if (item) {
                BGSStoryEventMember_ctor(item, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407ea6d0Array BGSDialogueEvent_MemberArray;
extern const uint32_t DAT_142d02fec;
extern const uint32_t DAT_142d02fdc;
extern const uint32_t DAT_142d02fe0;

// Fills the table with its three entries: the location and the two actors.
void BGSDialogueEvent_CreateMembers()
{
    BGSDialogueEvent_MemberArray.Add(2, "Location", &DAT_142d02fec);
    BGSDialogueEvent_MemberArray.Add(0, "Actor 1", &DAT_142d02fdc);
    BGSDialogueEvent_MemberArray.Add(0, "Actor 2", &DAT_142d02fe0);
}
}   // namespace f4m_1407ea6d0

// @f4 0x1407ea810
// BGSDiscoverDeadBodyEvent::CreateMembers   bgsmiscevents.h:306
namespace f4m_1407ea820 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407ea820Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A named entry: a kind, a two-character code and a name.
struct Unknown1407ea820Entry {
    uint32_t kind;
    uint32_t code;
    void* name;
    uint32_t unk10;
};

Unknown1407ea820Entry* BGSStoryEventMember_ctor(Unknown1407ea820Entry* entry, uint32_t kind, const char* name, const char* code);

// A BSTArray of entries on the heap allocator.
struct Unknown1407ea820Array {
    Unknown1407ea820Entry* Data() const { return static_cast<Unknown1407ea820Entry*>(allocator.data); }

    void Add(uint32_t kind, const char* name, const char* code)
    {
        Unknown1407ea820Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407ea820Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1407ea820Entry* entry = &Data()[index];
            if (entry) {
                BGSStoryEventMember_ctor(entry, kind, name, code);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407ea820Array BGSDiscoverDeadBodyEvent_MemberArray;
extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02fec[];

// Fills the table of entries.
void BGSDiscoverDeadBodyEvent_CreateMembers()
{
    BGSDiscoverDeadBodyEvent_MemberArray.Add(0, "Actor", DAT_142d02fdc);
    BGSDiscoverDeadBodyEvent_MemberArray.Add(0, "Dead Actor", DAT_142d02fe0);
    BGSDiscoverDeadBodyEvent_MemberArray.Add(2, "Location", DAT_142d02fec);
}
}   // namespace f4m_1407ea820

// @f4 0x1407eab60
// BGSFlatterNPCEvent::CreateMembers   bgsmiscevents.h:389
namespace f4m_1407eab70 {
extern const void* DAT_142c4a948;
extern const void* DAT_142c496c8;
extern void* BGSFlatterNPCEvent_MemberArray;
extern uint32_t DAT_145a57d78;
extern uint32_t DAT_145a57d80;

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void BGSStoryEventMember_ctor(void* a1, uint32_t a2, const char* a3, const char* a4);

struct Functor_1407eab70 {
    const void* vftable;
    void* allocator;
};

void BGSFlatterNPCEvent_CreateMembers() {
    Functor_1407eab70 functor;
    functor.vftable = &DAT_142c4a948;
    functor.allocator = &BGSFlatterNPCEvent_MemberArray;
    uint32_t idx = BSTArrayBase_AddUninitialized(&DAT_145a57d80, &functor, DAT_145a57d78, 0x18);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        char* elem = static_cast<char*>(BGSFlatterNPCEvent_MemberArray) + static_cast<uint64_t>(idx) * 0x18;
        if (elem) {
            BGSStoryEventMember_ctor(elem, 0, "Actor", "R1");
        }
    }
}
}   // namespace f4m_1407eab70

// @f4 0x1407eabe0
// BGSHackTerminal::CreateMembers   bgsmiscevents.h:661
namespace f4m_1407eabf0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eabf0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown1407eabf0Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown1407eabf0Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown1407eabf0Array {
    Unknown1407eabf0Entry* Data() const { return static_cast<Unknown1407eabf0Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407eabf0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407eabf0Entry));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407eabf0Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eabf0Array BGSHackTerminal_MemberArray;
extern const char DAT_142d02fdc[];
extern const char DAT_142d02ff0[];

// Adds the "Computer" and "Success" entries to the list.
void BGSHackTerminal_CreateMembers()
{
    BGSHackTerminal_MemberArray.Add(0, "Computer", DAT_142d02fdc);
    BGSHackTerminal_MemberArray.Add(3, "Success", DAT_142d02ff0);
}
}   // namespace f4m_1407eabf0

// @f4 0x1407eace0
// BGSHelloEvent::CreateMembers   bgsmiscevents.h:130
namespace f4m_1407eacf0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eacf0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A named entry of the table.
struct Unknown1407eacf0Item {
    void* unk00;
    void* unk08;
    void* unk10;
};

void BGSStoryEventMember_ctor(Unknown1407eacf0Item* item, uint32_t type, const char* name, const uint32_t* value);

// A BSTArray of 24-byte entries on the heap allocator.
struct Unknown1407eacf0Array {
    void Add(uint32_t type, const char* name, const uint32_t* value)
    {
        Unknown1407eacf0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 24);
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407eacf0Item* item = static_cast<Unknown1407eacf0Item*>(allocator.data) + index;
            if (item) {
                BGSStoryEventMember_ctor(item, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eacf0Array BGSHelloEvent_MemberArray;
extern const uint32_t DAT_142d02fec;
extern const uint32_t DAT_142d02fdc;
extern const uint32_t DAT_142d02fe0;

// Fills the table with its three entries: the location and the two actors.
void BGSHelloEvent_CreateMembers()
{
    BGSHelloEvent_MemberArray.Add(2, "Location", &DAT_142d02fec);
    BGSHelloEvent_MemberArray.Add(0, "Actor 1", &DAT_142d02fdc);
    BGSHelloEvent_MemberArray.Add(0, "Actor 2", &DAT_142d02fe0);
}
}   // namespace f4m_1407eacf0

// @f4 0x1407eae30
// BGSIncreaseLevelEvent::CreateMembers   bgsmiscevents.h:321
namespace f4m_1407eae40 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eae40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown1407eae40Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown1407eae40Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown1407eae40Array {
    Unknown1407eae40Entry* Data() const { return static_cast<Unknown1407eae40Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407eae40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407eae40Entry));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407eae40Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eae40Array BGSIncreaseLevelEvent_MemberArray;
extern const char DAT_142d02ff0[];

// Adds the "New Level" entry to the list.
void BGSIncreaseLevelEvent_CreateMembers()
{
    BGSIncreaseLevelEvent_MemberArray.Add(3, "New Level", DAT_142d02ff0);
}
}   // namespace f4m_1407eae40

// @f4 0x1407eaeb0
// BGSInfectionEvent::CreateMembers   bgsmiscevents.h:254
namespace f4m_1407eaec0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eaec0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown1407eaec0Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown1407eaec0Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown1407eaec0Array {
    Unknown1407eaec0Entry* Data() const { return static_cast<Unknown1407eaec0Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407eaec0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407eaec0Entry));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407eaec0Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eaec0Array BGSInfectionEvent_MemberArray;
extern const char DAT_142d02fdc[];
extern const char DAT_142d03114[];

// Adds the "Transmitting Actor" and "Infection" entries to the list.
void BGSInfectionEvent_CreateMembers()
{
    BGSInfectionEvent_MemberArray.Add(0, "Transmitting Actor", DAT_142d02fdc);
    BGSInfectionEvent_MemberArray.Add(1, "Infection", DAT_142d03114);
}
}   // namespace f4m_1407eaec0

// @f4 0x1407eafb0
// BGSIntimidateNPCEvent::CreateMembers   bgsmiscevents.h:357
namespace f4m_1407eafc0 {
extern const void* DAT_142c4a948;
extern const void* DAT_142c496c8;
extern void* BGSIntimidateNPCEvent_MemberArray;
extern uint32_t DAT_145a57d40;
extern uint32_t DAT_145a57d48;

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void BGSStoryEventMember_ctor(void* a1, uint32_t a2, const char* a3, const char* a4);

struct Functor_1407eab70 {
    const void* vftable;
    void* allocator;
};

void BGSIntimidateNPCEvent_CreateMembers() {
    Functor_1407eab70 functor;
    functor.vftable = &DAT_142c4a948;
    functor.allocator = &BGSIntimidateNPCEvent_MemberArray;
    uint32_t idx = BSTArrayBase_AddUninitialized(&DAT_145a57d48, &functor, DAT_145a57d40, 0x18);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        char* elem = static_cast<char*>(BGSIntimidateNPCEvent_MemberArray) + static_cast<uint64_t>(idx) * 0x18;
        if (elem) {
            BGSStoryEventMember_ctor(elem, 0, "Actor", "R1");
        }
    }
}
}   // namespace f4m_1407eafc0

// @f4 0x1407eb030
// BGSIronSights::CreateMembers   bgsmiscevents.h:645
namespace f4m_1407eb040 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eb040Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown1407eb040Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown1407eb040Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown1407eb040Array {
    Unknown1407eb040Entry* Data() const { return static_cast<Unknown1407eb040Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407eb040Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407eb040Entry));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407eb040Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eb040Array BGSIronSights_MemberArray;
extern const char DAT_142d02fdc[];
extern const char DAT_142d03114[];

// Adds the "Actor in IronSights" and "Weapon Aimed" entries to the list.
void BGSIronSights_CreateMembers()
{
    BGSIronSights_MemberArray.Add(0, "Actor in IronSights", DAT_142d02fdc);
    BGSIronSights_MemberArray.Add(1, "Weapon Aimed", DAT_142d03114);
}
}   // namespace f4m_1407eb040

// @f4 0x1407eb2f0
// BGSLocationLoadedStoryEvent::CreateMembers   bgsmiscevents.h:590
namespace f4m_1407eb300 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eb300Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown1407eb300Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown1407eb300Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown1407eb300Array {
    Unknown1407eb300Entry* Data() const { return static_cast<Unknown1407eb300Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407eb300Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407eb300Entry));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407eb300Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eb300Array BGSLocationLoadedStoryEvent_MemberArray;
extern const char DAT_142d02fec[];

// Adds the "Location" entry to the list.
void BGSLocationLoadedStoryEvent_CreateMembers()
{
    BGSLocationLoadedStoryEvent_MemberArray.Add(2, "Location", DAT_142d02fec);
}
}   // namespace f4m_1407eb300

// @f4 0x1407eb370
// BGSNewVoicePowerEvent::CreateMembers   bgsmiscevents.h:287
namespace f4m_1407eb380 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eb380Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown1407eb380Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown1407eb380Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown1407eb380Array {
    Unknown1407eb380Entry* Data() const { return static_cast<Unknown1407eb380Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407eb380Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407eb380Entry));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407eb380Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eb380Array BGSNewVoicePowerEvent_MemberArray;
extern const char DAT_142d02fdc[];
extern const char DAT_142d03114[];

// Adds the "Actor" and "Voice Power" entries to the list.
void BGSNewVoicePowerEvent_CreateMembers()
{
    BGSNewVoicePowerEvent_MemberArray.Add(0, "Actor", DAT_142d02fdc);
    BGSNewVoicePowerEvent_MemberArray.Add(1, "Voice Power", DAT_142d03114);
}
}   // namespace f4m_1407eb380

// @f4 0x1407eb570
// BGSPayFine::CreateMembers   bgsmiscevents.h:426
namespace f4m_1407eb580 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eb580Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown1407eb580Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown1407eb580Entry* entry, uint32_t type, const char* name, const void* value);

extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d03114[];
extern const char DAT_142d02ff0[];

// A BSTArray of entries on the heap allocator.
struct Unknown1407eb580Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407eb580Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407eb580Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1407eb580Entry* slot = static_cast<Unknown1407eb580Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eb580Array BGSPayFine_MemberArray;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void BGSPayFine_CreateMembers()
{
    BGSPayFine_MemberArray.Add(0, "hCriminal", DAT_142d02fdc);
    BGSPayFine_MemberArray.Add(0, "hGuard", DAT_142d02fe0);
    BGSPayFine_MemberArray.Add(1, "pCrimeGroup", DAT_142d03114);
    BGSPayFine_MemberArray.Add(3, "Crime Gold", DAT_142d02ff0);
}
}   // namespace f4m_1407eb580

// @f4 0x1407eb720
// BGSPickLockEvent::CreateMembers   bgsmiscevents.h:237
namespace f4m_1407eb730 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eb730Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A named entry: a kind, a two-character code and a name.
struct Unknown1407eb730Entry {
    uint32_t kind;
    uint32_t code;
    void* name;
    uint32_t unk10;
};

Unknown1407eb730Entry* BGSStoryEventMember_ctor(Unknown1407eb730Entry* entry, uint32_t kind, const char* name, const char* code);

// A BSTArray of entries on the heap allocator.
struct Unknown1407eb730Array {
    Unknown1407eb730Entry* Data() const { return static_cast<Unknown1407eb730Entry*>(allocator.data); }

    void Add(uint32_t kind, const char* name, const char* code)
    {
        Unknown1407eb730Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407eb730Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1407eb730Entry* entry = &Data()[index];
            if (entry) {
                BGSStoryEventMember_ctor(entry, kind, name, code);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eb730Array BGSPickLockEvent_MemberArray;
extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02ff0[];

// Fills the table of entries.
void BGSPickLockEvent_CreateMembers()
{
    BGSPickLockEvent_MemberArray.Add(0, "Actor", DAT_142d02fdc);
    BGSPickLockEvent_MemberArray.Add(0, "Lock Object", DAT_142d02fe0);
    BGSPickLockEvent_MemberArray.Add(3, "Is Crime", DAT_142d02ff0);
}
}   // namespace f4m_1407eb730

// @f4 0x1407eb870
// BGSPickPocket::CreateMembers   bgsmiscevents.h:676
namespace f4m_1407eb880 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eb880Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown1407eb880Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown1407eb880Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown1407eb880Array {
    Unknown1407eb880Entry* Data() const { return static_cast<Unknown1407eb880Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407eb880Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407eb880Entry));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407eb880Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eb880Array BGSPickPocket_MemberArray;
extern const char DAT_142d02fdc[];
extern const char DAT_142d02ff0[];

// Adds the "Target" and "Success" entries to the list.
void BGSPickPocket_CreateMembers()
{
    BGSPickPocket_MemberArray.Add(0, "Target", DAT_142d02fdc);
    BGSPickPocket_MemberArray.Add(3, "Success", DAT_142d02ff0);
}
}   // namespace f4m_1407eb880

// @f4 0x1407eb970
// BGSPlayerGetsFavorEvent::CreateMembers   bgsmiscevents.h:406
namespace f4m_1407eb980 {
extern const void* DAT_142c4a948;
extern const void* DAT_142c496c8;
extern void* BGSPlayerGetsFavorEvent_MemberArray;
extern uint32_t DAT_145a57d90;
extern uint32_t DAT_145a57d98;

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void BGSStoryEventMember_ctor(void* a1, uint32_t a2, const char* a3, const char* a4);

struct Functor_1407eab70 {
    const void* vftable;
    void* allocator;
};

void BGSPlayerGetsFavorEvent_CreateMembers() {
    Functor_1407eab70 functor;
    functor.vftable = &DAT_142c4a948;
    functor.allocator = &BGSPlayerGetsFavorEvent_MemberArray;
    uint32_t idx = BSTArrayBase_AddUninitialized(&DAT_145a57d98, &functor, DAT_145a57d90, 0x18);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        char* elem = static_cast<char*>(BGSPlayerGetsFavorEvent_MemberArray) + static_cast<uint64_t>(idx) * 0x18;
        if (elem) {
            BGSStoryEventMember_ctor(elem, 0, "Actor", "R1");
        }
    }
}
}   // namespace f4m_1407eb980

// @f4 0x1407eb9f0
// BGSRelationshipChangeRankEvent::CreateMembers   bgsmiscevents.h:341
namespace f4m_1407eba00 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eba00Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown1407eba00Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown1407eba00Entry* entry, uint32_t type, const char* name, const void* value);

extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02ff0[];
extern const char DAT_142d03008[];

// A BSTArray of entries on the heap allocator.
struct Unknown1407eba00Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407eba00Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407eba00Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1407eba00Entry* slot = static_cast<Unknown1407eba00Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eba00Array BGSRelationshipChangeRankEvent_MemberArray;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void BGSRelationshipChangeRankEvent_CreateMembers()
{
    BGSRelationshipChangeRankEvent_MemberArray.Add(0, "NPC 1", DAT_142d02fdc);
    BGSRelationshipChangeRankEvent_MemberArray.Add(0, "NPC 2", DAT_142d02fe0);
    BGSRelationshipChangeRankEvent_MemberArray.Add(3, "Old Relationship", DAT_142d02ff0);
    BGSRelationshipChangeRankEvent_MemberArray.Add(3, "New Relationship", DAT_142d03008);
}
}   // namespace f4m_1407eba00

// @f4 0x1407ec240
// BGSStartQuestEvent::CreateMembers   bgsmiscevents.h:575
namespace f4m_1407ec250 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407ec250Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown1407ec250Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown1407ec250Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown1407ec250Array {
    Unknown1407ec250Entry* Data() const { return static_cast<Unknown1407ec250Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407ec250Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407ec250Entry));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407ec250Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407ec250Array BGSStartQuestEvent_MemberArray;
extern const char DAT_142d03314[];

// Adds the "Quest" entry to the list.
void BGSStartQuestEvent_CreateMembers()
{
    BGSStartQuestEvent_MemberArray.Add(1, "Quest", DAT_142d03314);
}
}   // namespace f4m_1407ec250

// @f4 0x1407ec2c0
// BGSTrespassEvent::CreateMembers   bgsmiscevents.h:499
namespace f4m_1407ec2d0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407ec2d0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown1407ec2d0Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown1407ec2d0Entry* entry, uint32_t type, const char* name, const void* value);

extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02fec[];
extern const char DAT_142d02ff0[];

// A BSTArray of entries on the heap allocator.
struct Unknown1407ec2d0Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407ec2d0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407ec2d0Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1407ec2d0Entry* slot = static_cast<Unknown1407ec2d0Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407ec2d0Array BGSTrespassEvent_MemberArray;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void BGSTrespassEvent_CreateMembers()
{
    BGSTrespassEvent_MemberArray.Add(0, "Victim", DAT_142d02fdc);
    BGSTrespassEvent_MemberArray.Add(0, "Trespasser", DAT_142d02fe0);
    BGSTrespassEvent_MemberArray.Add(2, "Location", DAT_142d02fec);
    BGSTrespassEvent_MemberArray.Add(3, "Crime", DAT_142d02ff0);
}
}   // namespace f4m_1407ec2d0

// @f4 0x142a698c0
// `dynamic initializer for 'BGSAddToPlayerInventoryEvent::MemberArray''   bgsmiscevents.cpp:109
namespace f4m_142a698d0 {
extern unsigned char BGSAddToPlayerInventoryEvent_MemberArray[];
extern unsigned char DAT_145a57c50[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray();

void init_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSAddToPlayerInventoryEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57c50);
    atexit_f(destroy_MemberArray);
}
}   // namespace f4m_142a698d0

// @f4 0x142a698f0
// `dynamic initializer for 'BGSArrestEvent::MemberArray''   bgsmiscevents.cpp:393
namespace f4m_142a69900 {
extern unsigned char BGSArrestEvent_MemberArray[];
extern unsigned char DAT_145a57e48[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_2();

void init_MemberArray_2()
{
    BSTArrayHeapAllocator_ctor(BGSArrestEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57e48);
    atexit_f(destroy_MemberArray_2);
}
}   // namespace f4m_142a69900

// @f4 0x142a69920
// `dynamic initializer for 'BGSAttractionObject::MemberArray''   bgsmiscevents.cpp:460
namespace f4m_142a69930 {
extern unsigned char BGSAttractionObject_MemberArray[];
extern unsigned char DAT_145a57ec0[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_3();

void init_MemberArray_3()
{
    BSTArrayHeapAllocator_ctor(BGSAttractionObject_MemberArray);
    BSTArrayBase_ctor(DAT_145a57ec0);
    atexit_f(destroy_MemberArray_3);
}
}   // namespace f4m_142a69930

// @f4 0x142a69950
// `dynamic initializer for 'BGSBribeNPCEvent::MemberArray''   bgsmiscevents.cpp:264
namespace f4m_142a69960 {
extern unsigned char BGSBribeNPCEvent_MemberArray[];
extern unsigned char DAT_145a57d68[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_4();

void init_MemberArray_4()
{
    BSTArrayHeapAllocator_ctor(BGSBribeNPCEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57d68);
    atexit_f(destroy_MemberArray_4);
}
}   // namespace f4m_142a69960

// @f4 0x142a69980
// `dynamic initializer for 'BGSCastMagicEvent::MemberArray''   bgsmiscevents.cpp:409
namespace f4m_142a69990 {
extern unsigned char BGSCastMagicEvent_MemberArray[];
extern unsigned char DAT_145a57e60[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_5();

void init_MemberArray_5()
{
    BSTArrayHeapAllocator_ctor(BGSCastMagicEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57e60);
    atexit_f(destroy_MemberArray_5);
}
}   // namespace f4m_142a69990

// @f4 0x142a699b0
// `dynamic initializer for 'BGSChangeLocationEvent::MemberArray''   bgsmiscevents.cpp:17
namespace f4m_142a699c0 {
extern unsigned char BGSChangeLocationEvent_MemberArray[];
extern unsigned char DAT_145a57bb8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_6();

void init_MemberArray_6()
{
    BSTArrayHeapAllocator_ctor(BGSChangeLocationEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57bb8);
    atexit_f(destroy_MemberArray_6);
}
}   // namespace f4m_142a699c0

// @f4 0x142a699e0
// `dynamic initializer for 'BGSClearLocationEvent::MemberArray''   bgsmiscevents.cpp:34
namespace f4m_142a699f0 {
extern unsigned char BGSClearLocationEvent_MemberArray[];
extern unsigned char DAT_145a57bd8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_7();

void init_MemberArray_7()
{
    BSTArrayHeapAllocator_ctor(BGSClearLocationEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57bd8);
    atexit_f(destroy_MemberArray_7);
}
}   // namespace f4m_142a699f0

// @f4 0x142a69a10
// `dynamic initializer for 'BGSCraftItemEvent::MemberArray''   bgsmiscevents.cpp:150
namespace f4m_142a69a20 {
extern unsigned char BGSCraftItemEvent_MemberArray[];
extern unsigned char DAT_145a57c80[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_8();

void init_MemberArray_8()
{
    BSTArrayHeapAllocator_ctor(BGSCraftItemEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57c80);
    atexit_f(destroy_MemberArray_8);
}
}   // namespace f4m_142a69a20

// @f4 0x142a69a40
// `dynamic initializer for 'BGSCrimeGoldEvent::MemberArray''   bgsmiscevents.cpp:374
namespace f4m_142a69a50 {
extern unsigned char BGSCrimeGoldEvent_MemberArray[];
extern unsigned char DAT_145a57e30[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_9();

void init_MemberArray_9()
{
    BSTArrayHeapAllocator_ctor(BGSCrimeGoldEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57e30);
    atexit_f(destroy_MemberArray_9);
}
}   // namespace f4m_142a69a50

// @f4 0x142a69a70
// `dynamic initializer for 'BGSCureEvent::MemberArray''   bgsmiscevents.cpp:191
namespace f4m_142a69a80 {
extern unsigned char BGSCureEvent_MemberArray[];
extern unsigned char DAT_145a57cd0[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_10();

void init_MemberArray_10()
{
    BSTArrayHeapAllocator_ctor(BGSCureEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57cd0);
    atexit_f(destroy_MemberArray_10);
}
}   // namespace f4m_142a69a80

// @f4 0x142a69aa0
// `dynamic initializer for 'BGSDialogueEvent::MemberArray''   bgsmiscevents.cpp:65
namespace f4m_142a69ab0 {
extern unsigned char BGSDialogueEvent_MemberArray[];
extern unsigned char DAT_145a57c08[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_11();

void init_MemberArray_11()
{
    BSTArrayHeapAllocator_ctor(BGSDialogueEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57c08);
    atexit_f(destroy_MemberArray_11);
}
}   // namespace f4m_142a69ab0

// @f4 0x142a69ad0
// `dynamic initializer for 'BGSDiscoverDeadBodyEvent::MemberArray''   bgsmiscevents.cpp:214
namespace f4m_142a69ae0 {
extern unsigned char BGSDiscoverDeadBodyEvent_MemberArray[];
extern unsigned char DAT_145a57d00[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_12();

void init_MemberArray_12()
{
    BSTArrayHeapAllocator_ctor(BGSDiscoverDeadBodyEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57d00);
    atexit_f(destroy_MemberArray_12);
}
}   // namespace f4m_142a69ae0

// @f4 0x142a69b00
// `dynamic initializer for 'BGSEscapeJailEvent::MemberArray''   bgsmiscevents.cpp:345
namespace f4m_142a69b10 {
extern unsigned char BGSEscapeJailEvent_MemberArray[];
extern unsigned char DAT_145a57df8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_13();

void init_MemberArray_13()
{
    BSTArrayHeapAllocator_ctor(BGSEscapeJailEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57df8);
    atexit_f(destroy_MemberArray_13);
}
}   // namespace f4m_142a69b10

// @f4 0x142a69b30
// `dynamic initializer for 'BGSFavorEvent::MemberArray''   bgsmiscevents.cpp:96
namespace f4m_142a69b40 {
extern unsigned char BGSFavorEvent_MemberArray[];
extern unsigned char DAT_145a57c38[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_14();

void init_MemberArray_14()
{
    BSTArrayHeapAllocator_ctor(BGSFavorEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57c38);
    atexit_f(destroy_MemberArray_14);
}
}   // namespace f4m_142a69b40

// @f4 0x142a69b60
// `dynamic initializer for 'BGSFlatterNPCEvent::MemberArray''   bgsmiscevents.cpp:277
namespace f4m_142a69b70 {
extern unsigned char BGSFlatterNPCEvent_MemberArray[];
extern unsigned char DAT_145a57d80[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_15();

void init_MemberArray_15()
{
    BSTArrayHeapAllocator_ctor(BGSFlatterNPCEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57d80);
    atexit_f(destroy_MemberArray_15);
}
}   // namespace f4m_142a69b70

// @f4 0x142a69b90
// `dynamic initializer for 'BGSHackTerminal::MemberArray''   bgsmiscevents.cpp:491
namespace f4m_142a69ba0 {
extern unsigned char BGSHackTerminal_MemberArray[];
extern unsigned char DAT_145a57ef8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_16();

void init_MemberArray_16()
{
    BSTArrayHeapAllocator_ctor(BGSHackTerminal_MemberArray);
    BSTArrayBase_ctor(DAT_145a57ef8);
    atexit_f(destroy_MemberArray_16);
}
}   // namespace f4m_142a69ba0

// @f4 0x142a69bc0
// `dynamic initializer for 'BGSHelloEvent::MemberArray''   bgsmiscevents.cpp:80
namespace f4m_142a69bd0 {
extern unsigned char BGSHelloEvent_MemberArray[];
extern unsigned char DAT_145a57c20[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_17();

void init_MemberArray_17()
{
    BSTArrayHeapAllocator_ctor(BGSHelloEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57c20);
    atexit_f(destroy_MemberArray_17);
}
}   // namespace f4m_142a69bd0

// @f4 0x142a69bf0
// `dynamic initializer for 'BGSIncreaseLevelEvent::MemberArray''   bgsmiscevents.cpp:228
namespace f4m_142a69c00 {
extern unsigned char BGSIncreaseLevelEvent_MemberArray[];
extern unsigned char DAT_145a57d18[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_18();

void init_MemberArray_18()
{
    BSTArrayHeapAllocator_ctor(BGSIncreaseLevelEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57d18);
    atexit_f(destroy_MemberArray_18);
}
}   // namespace f4m_142a69c00

// @f4 0x142a69c20
// `dynamic initializer for 'BGSInfectionEvent::MemberArray''   bgsmiscevents.cpp:179
namespace f4m_142a69c30 {
extern unsigned char BGSInfectionEvent_MemberArray[];
extern unsigned char DAT_145a57cb8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_19();

void init_MemberArray_19()
{
    BSTArrayHeapAllocator_ctor(BGSInfectionEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57cb8);
    atexit_f(destroy_MemberArray_19);
}
}   // namespace f4m_142a69c30

// @f4 0x142a69c50
// `dynamic initializer for 'BGSIntimidateNPCEvent::MemberArray''   bgsmiscevents.cpp:254
namespace f4m_142a69c60 {
extern unsigned char BGSIntimidateNPCEvent_MemberArray[];
extern unsigned char DAT_145a57d48[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_20();

void init_MemberArray_20()
{
    BSTArrayHeapAllocator_ctor(BGSIntimidateNPCEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57d48);
    atexit_f(destroy_MemberArray_20);
}
}   // namespace f4m_142a69c60

// @f4 0x142a69c80
// `dynamic initializer for 'BGSIronSights::MemberArray''   bgsmiscevents.cpp:478
namespace f4m_142a69c90 {
extern unsigned char BGSIronSights_MemberArray[];
extern unsigned char DAT_145a57ed8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_21();

void init_MemberArray_21()
{
    BSTArrayHeapAllocator_ctor(BGSIronSights_MemberArray);
    BSTArrayBase_ctor(DAT_145a57ed8);
    atexit_f(destroy_MemberArray_21);
}
}   // namespace f4m_142a69c90

// @f4 0x142a69cb0
// `dynamic initializer for 'BGSJailEvent::MemberArray''   bgsmiscevents.cpp:315
namespace f4m_142a69cc0 {
extern unsigned char BGSJailEvent_MemberArray[];
extern unsigned char DAT_145a57dc8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_22();

void init_MemberArray_22()
{
    BSTArrayHeapAllocator_ctor(BGSJailEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57dc8);
    atexit_f(destroy_MemberArray_22);
}
}   // namespace f4m_142a69cc0

// @f4 0x142a69ce0
// `dynamic initializer for 'BGSLocationLoadedStoryEvent::MemberArray''   bgsmiscevents.cpp:438
namespace f4m_142a69cf0 {
extern unsigned char BGSLocationLoadedStoryEvent_MemberArray[];
extern unsigned char DAT_145a57e90[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_23();

void init_MemberArray_23()
{
    BSTArrayHeapAllocator_ctor(BGSLocationLoadedStoryEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57e90);
    atexit_f(destroy_MemberArray_23);
}
}   // namespace f4m_142a69cf0

// @f4 0x142a69d10
// `dynamic initializer for 'BGSNewVoicePowerEvent::MemberArray''   bgsmiscevents.cpp:201
namespace f4m_142a69d20 {
extern unsigned char BGSNewVoicePowerEvent_MemberArray[];
extern unsigned char DAT_145a57ce8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_24();

void init_MemberArray_24()
{
    BSTArrayHeapAllocator_ctor(BGSNewVoicePowerEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57ce8);
    atexit_f(destroy_MemberArray_24);
}
}   // namespace f4m_142a69d20

// @f4 0x142a69d40
// `dynamic initializer for 'BGSOnActorAttachEvent::MemberArray''   bgsmiscevents.cpp:425
namespace f4m_142a69d50 {
extern unsigned char BGSOnActorAttachEvent_MemberArray[];
extern unsigned char DAT_145a57e78[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_25();

void init_MemberArray_25()
{
    BSTArrayHeapAllocator_ctor(BGSOnActorAttachEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57e78);
    atexit_f(destroy_MemberArray_25);
}
}   // namespace f4m_142a69d50

// @f4 0x142a69d70
// `dynamic initializer for 'BGSPayFine::MemberArray''   bgsmiscevents.cpp:298
namespace f4m_142a69d80 {
extern unsigned char BGSPayFine_MemberArray[];
extern unsigned char DAT_145a57db0[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_26();

void init_MemberArray_26()
{
    BSTArrayHeapAllocator_ctor(BGSPayFine_MemberArray);
    BSTArrayBase_ctor(DAT_145a57db0);
    atexit_f(destroy_MemberArray_26);
}
}   // namespace f4m_142a69d80

// @f4 0x142a69da0
// `dynamic initializer for 'BGSPickLockEvent::MemberArray''   bgsmiscevents.cpp:165
namespace f4m_142a69db0 {
extern unsigned char BGSPickLockEvent_MemberArray[];
extern unsigned char DAT_145a57ca0[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_27();

void init_MemberArray_27()
{
    BSTArrayHeapAllocator_ctor(BGSPickLockEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57ca0);
    atexit_f(destroy_MemberArray_27);
}
}   // namespace f4m_142a69db0

// @f4 0x142a69dd0
// `dynamic initializer for 'BGSPickPocket::MemberArray''   bgsmiscevents.cpp:503
namespace f4m_142a69de0 {
extern unsigned char BGSPickPocket_MemberArray[];
extern unsigned char DAT_145a57f10[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_28();

void init_MemberArray_28()
{
    BSTArrayHeapAllocator_ctor(BGSPickPocket_MemberArray);
    BSTArrayBase_ctor(DAT_145a57f10);
    atexit_f(destroy_MemberArray_28);
}
}   // namespace f4m_142a69de0

// @f4 0x142a69e00
// `dynamic initializer for 'BGSPlayerGetsFavorEvent::MemberArray''   bgsmiscevents.cpp:288
namespace f4m_142a69e10 {
extern unsigned char BGSPlayerGetsFavorEvent_MemberArray[];
extern unsigned char DAT_145a57d98[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_29();

void init_MemberArray_29()
{
    BSTArrayHeapAllocator_ctor(BGSPlayerGetsFavorEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57d98);
    atexit_f(destroy_MemberArray_29);
}
}   // namespace f4m_142a69e10

// @f4 0x142a69e30
// `dynamic initializer for 'BGSRelationshipChangeRankEvent::MemberArray''   bgsmiscevents.cpp:238
namespace f4m_142a69e40 {
extern unsigned char BGSRelationshipChangeRankEvent_MemberArray[];
extern unsigned char DAT_145a57d30[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_30();

void init_MemberArray_30()
{
    BSTArrayHeapAllocator_ctor(BGSRelationshipChangeRankEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57d30);
    atexit_f(destroy_MemberArray_30);
}
}   // namespace f4m_142a69e40

// @f4 0x142a69e60
// `dynamic initializer for 'BGSRemoveFromPlayerEvent::MemberArray''   bgsmiscevents.cpp:130
namespace f4m_142a69e70 {
extern unsigned char BGSRemoveFromPlayerEvent_MemberArray[];
extern unsigned char DAT_145a57c68[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_31();

void init_MemberArray_31()
{
    BSTArrayHeapAllocator_ctor(BGSRemoveFromPlayerEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57c68);
    atexit_f(destroy_MemberArray_31);
}
}   // namespace f4m_142a69e70

// @f4 0x142a69e90
// `dynamic initializer for 'BGSScriptEvent::MemberArray''   bgsmiscevents.cpp:45
namespace f4m_142a69ea0 {
extern unsigned char BGSScriptEvent_MemberArray[];
extern unsigned char DAT_145a57bf0[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_32();

void init_MemberArray_32()
{
    BSTArrayHeapAllocator_ctor(BGSScriptEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57bf0);
    atexit_f(destroy_MemberArray_32);
}
}   // namespace f4m_142a69ea0

// @f4 0x142a69ec0
// `dynamic initializer for 'BGSServedTime::MemberArray''   bgsmiscevents.cpp:330
namespace f4m_142a69ed0 {
extern unsigned char BGSServedTime_MemberArray[];
extern unsigned char DAT_145a57de0[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_33();

void init_MemberArray_33()
{
    BSTArrayHeapAllocator_ctor(BGSServedTime_MemberArray);
    BSTArrayBase_ctor(DAT_145a57de0);
    atexit_f(destroy_MemberArray_33);
}
}   // namespace f4m_142a69ed0

// @f4 0x142a69ef0
// `dynamic initializer for 'BGSStartQuestEvent::MemberArray''   bgsmiscevents.cpp:448
namespace f4m_142a69f00 {
extern unsigned char BGSStartQuestEvent_MemberArray[];
extern unsigned char DAT_145a57ea8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_34();

void init_MemberArray_34()
{
    BSTArrayHeapAllocator_ctor(BGSStartQuestEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57ea8);
    atexit_f(destroy_MemberArray_34);
}
}   // namespace f4m_142a69f00

// @f4 0x142a69f20
// `dynamic initializer for 'BGSTrespassEvent::MemberArray''   bgsmiscevents.cpp:356
namespace f4m_142a69f30 {
extern unsigned char BGSTrespassEvent_MemberArray[];
extern unsigned char DAT_145a57e10[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_35();

void init_MemberArray_35()
{
    BSTArrayHeapAllocator_ctor(BGSTrespassEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57e10);
    atexit_f(destroy_MemberArray_35);
}
}   // namespace f4m_142a69f30

// @f4 0x142a69f50
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a69f60 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a69f60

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

// @f4 0x142bc0370
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc0380 {
struct HandleObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    long referenceState;
};

struct HandleEntry
{
    HandleObject* object;
    uint64_t state;
};

extern HandleEntry DAT_1458cd038;

void destroy_HandleEntries()
{

    int32_t remaining = 0x1fffff;
    HandleEntry* entry = &DAT_1458cd038;
    for (; remaining >= 0; --remaining)
    {
        HandleObject* object = (--entry)->object;
        if (object && ((_InterlockedDecrement(&object->referenceState) & 0x3ff) == 0))
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc0380

// @f4 0x142bc03f0
// `dynamic atexit destructor for 'BGSAddToPlayerInventoryEvent::MemberArray''
namespace f4m_142bc0400 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSAddToPlayerInventoryEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray() {
    if (BGSAddToPlayerInventoryEvent_MemberArray.allocator.data) {
        uint32_t size = BGSAddToPlayerInventoryEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSAddToPlayerInventoryEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSAddToPlayerInventoryEvent_MemberArray.allocator.Deallocate();
        BGSAddToPlayerInventoryEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSAddToPlayerInventoryEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSAddToPlayerInventoryEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc0400

// @f4 0x142bc04b0
// `dynamic atexit destructor for 'BGSArrestEvent::MemberArray''
namespace f4m_142bc04c0 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSArrestEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_2() {
    if (BGSArrestEvent_MemberArray.allocator.data) {
        uint32_t size = BGSArrestEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSArrestEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSArrestEvent_MemberArray.allocator.Deallocate();
        BGSArrestEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSArrestEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSArrestEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc04c0

// @f4 0x142bc0570
// `dynamic atexit destructor for 'BGSAttractionObject::MemberArray''
namespace f4m_142bc0580 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSAttractionObject_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_3() {
    if (BGSAttractionObject_MemberArray.allocator.data) {
        uint32_t size = BGSAttractionObject_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSAttractionObject_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSAttractionObject_MemberArray.allocator.Deallocate();
        BGSAttractionObject_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSAttractionObject_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSAttractionObject_MemberArray.allocator);
}
}   // namespace f4m_142bc0580

// @f4 0x142bc0630
// `dynamic atexit destructor for 'BGSBribeNPCEvent::MemberArray''
namespace f4m_142bc0640 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSBribeNPCEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_4() {
    if (BGSBribeNPCEvent_MemberArray.allocator.data) {
        uint32_t size = BGSBribeNPCEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSBribeNPCEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSBribeNPCEvent_MemberArray.allocator.Deallocate();
        BGSBribeNPCEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSBribeNPCEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSBribeNPCEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc0640

// @f4 0x142bc06f0
// `dynamic atexit destructor for 'BGSCastMagicEvent::MemberArray''
namespace f4m_142bc0700 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSCastMagicEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_5() {
    if (BGSCastMagicEvent_MemberArray.allocator.data) {
        uint32_t size = BGSCastMagicEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSCastMagicEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSCastMagicEvent_MemberArray.allocator.Deallocate();
        BGSCastMagicEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSCastMagicEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSCastMagicEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc0700

// @f4 0x142bc07b0
// `dynamic atexit destructor for 'BGSChangeLocationEvent::MemberArray''
namespace f4m_142bc07c0 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSChangeLocationEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_6() {
    if (BGSChangeLocationEvent_MemberArray.allocator.data) {
        uint32_t size = BGSChangeLocationEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSChangeLocationEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSChangeLocationEvent_MemberArray.allocator.Deallocate();
        BGSChangeLocationEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSChangeLocationEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSChangeLocationEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc07c0

// @f4 0x142bc0870
// `dynamic atexit destructor for 'BGSClearLocationEvent::MemberArray''
namespace f4m_142bc0880 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSClearLocationEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_7() {
    if (BGSClearLocationEvent_MemberArray.allocator.data) {
        uint32_t size = BGSClearLocationEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSClearLocationEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSClearLocationEvent_MemberArray.allocator.Deallocate();
        BGSClearLocationEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSClearLocationEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSClearLocationEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc0880

// @f4 0x142bc0930
// `dynamic atexit destructor for 'BGSCraftItemEvent::MemberArray''
namespace f4m_142bc0940 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSCraftItemEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_8() {
    if (BGSCraftItemEvent_MemberArray.allocator.data) {
        uint32_t size = BGSCraftItemEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSCraftItemEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSCraftItemEvent_MemberArray.allocator.Deallocate();
        BGSCraftItemEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSCraftItemEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSCraftItemEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc0940

// @f4 0x142bc09f0
// `dynamic atexit destructor for 'BGSCrimeGoldEvent::MemberArray''
namespace f4m_142bc0a00 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSCrimeGoldEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_9() {
    if (BGSCrimeGoldEvent_MemberArray.allocator.data) {
        uint32_t size = BGSCrimeGoldEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSCrimeGoldEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSCrimeGoldEvent_MemberArray.allocator.Deallocate();
        BGSCrimeGoldEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSCrimeGoldEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSCrimeGoldEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc0a00

// @f4 0x142bc0ab0
// `dynamic atexit destructor for 'BGSCureEvent::MemberArray''
namespace f4m_142bc0ac0 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSCureEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_10() {
    if (BGSCureEvent_MemberArray.allocator.data) {
        uint32_t size = BGSCureEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSCureEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSCureEvent_MemberArray.allocator.Deallocate();
        BGSCureEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSCureEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSCureEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc0ac0

// @f4 0x142bc0b70
// `dynamic atexit destructor for 'BGSDialogueEvent::MemberArray''
namespace f4m_142bc0b80 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, allocation, false);
}

struct CacheEntry
{
    uint64_t key;
    void* allocation;
    size_t length;
};

struct CacheStorage
{
    CacheEntry* entries;
    uint32_t capacity;
};

extern CacheStorage BGSDialogueEvent_MemberArray;
extern uint32_t DAT_145a57c08;
void BSTArrayHeapAllocator_Deallocate(CacheStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(CacheStorage* storage);

void destroy_MemberArray_11()
{
    CacheEntry* entry = BGSDialogueEvent_MemberArray.entries;
    if (entry)
    {
        const uint32_t count = DAT_145a57c08;
        void* emptyAllocation = 0;
        if (count != 0)
        {
            size_t remaining = count;
            do
            {
                void* allocation = entry->allocation;
                if (allocation)
                {
                    FreeAllocation(allocation);
                    entry->allocation = emptyAllocation;
                }
                ++entry;
            } while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(&BGSDialogueEvent_MemberArray);
        DAT_145a57c08 = 0;
    }
    BSTArrayBase_dtor(&DAT_145a57c08);
    BSTArrayHeapAllocator_dtor(&BGSDialogueEvent_MemberArray);
}
}   // namespace f4m_142bc0b80

// @f4 0x142bc0c30
// `dynamic atexit destructor for 'BGSDiscoverDeadBodyEvent::MemberArray''
namespace f4m_142bc0c40 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSDiscoverDeadBodyEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_12() {
    if (BGSDiscoverDeadBodyEvent_MemberArray.allocator.data) {
        uint32_t size = BGSDiscoverDeadBodyEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSDiscoverDeadBodyEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSDiscoverDeadBodyEvent_MemberArray.allocator.Deallocate();
        BGSDiscoverDeadBodyEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSDiscoverDeadBodyEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSDiscoverDeadBodyEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc0c40

// @f4 0x142bc0cf0
// `dynamic atexit destructor for 'BGSEscapeJailEvent::MemberArray''
namespace f4m_142bc0d00 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSEscapeJailEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_13() {
    if (BGSEscapeJailEvent_MemberArray.allocator.data) {
        uint32_t size = BGSEscapeJailEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSEscapeJailEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSEscapeJailEvent_MemberArray.allocator.Deallocate();
        BGSEscapeJailEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSEscapeJailEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSEscapeJailEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc0d00

// @f4 0x142bc0db0
// `dynamic atexit destructor for 'BGSFavorEvent::MemberArray''
namespace f4m_142bc0dc0 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSFavorEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_14() {
    if (BGSFavorEvent_MemberArray.allocator.data) {
        uint32_t size = BGSFavorEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSFavorEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSFavorEvent_MemberArray.allocator.Deallocate();
        BGSFavorEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSFavorEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSFavorEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc0dc0

// @f4 0x142bc0e70
// `dynamic atexit destructor for 'BGSFlatterNPCEvent::MemberArray''
namespace f4m_142bc0e80 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSFlatterNPCEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_15() {
    if (BGSFlatterNPCEvent_MemberArray.allocator.data) {
        uint32_t size = BGSFlatterNPCEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSFlatterNPCEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSFlatterNPCEvent_MemberArray.allocator.Deallocate();
        BGSFlatterNPCEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSFlatterNPCEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSFlatterNPCEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc0e80

// @f4 0x142bc0f30
// `dynamic atexit destructor for 'BGSHackTerminal::MemberArray''
namespace f4m_142bc0f40 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSHackTerminal_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_16() {
    if (BGSHackTerminal_MemberArray.allocator.data) {
        uint32_t size = BGSHackTerminal_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSHackTerminal_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSHackTerminal_MemberArray.allocator.Deallocate();
        BGSHackTerminal_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSHackTerminal_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSHackTerminal_MemberArray.allocator);
}
}   // namespace f4m_142bc0f40

// @f4 0x142bc0ff0
// `dynamic atexit destructor for 'BGSHelloEvent::MemberArray''
namespace f4m_142bc1000 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSHelloEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_17() {
    if (BGSHelloEvent_MemberArray.allocator.data) {
        uint32_t size = BGSHelloEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSHelloEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSHelloEvent_MemberArray.allocator.Deallocate();
        BGSHelloEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSHelloEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSHelloEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc1000

// @f4 0x142bc10b0
// `dynamic atexit destructor for 'BGSIncreaseLevelEvent::MemberArray''
namespace f4m_142bc10c0 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSIncreaseLevelEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_18() {
    if (BGSIncreaseLevelEvent_MemberArray.allocator.data) {
        uint32_t size = BGSIncreaseLevelEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSIncreaseLevelEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSIncreaseLevelEvent_MemberArray.allocator.Deallocate();
        BGSIncreaseLevelEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSIncreaseLevelEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSIncreaseLevelEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc10c0

// @f4 0x142bc1170
// `dynamic atexit destructor for 'BGSInfectionEvent::MemberArray''
namespace f4m_142bc1180 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSInfectionEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_19() {
    if (BGSInfectionEvent_MemberArray.allocator.data) {
        uint32_t size = BGSInfectionEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSInfectionEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSInfectionEvent_MemberArray.allocator.Deallocate();
        BGSInfectionEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSInfectionEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSInfectionEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc1180

// @f4 0x142bc1230
// `dynamic atexit destructor for 'BGSIntimidateNPCEvent::MemberArray''
namespace f4m_142bc1240 {
struct MemoryManager;
struct CacheEntry
{
    void* key;
    void* data;
    size_t length;
};

struct CacheStorage
{
    CacheEntry* entries;
    uint32_t capacity;
    uint32_t growth;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern CacheStorage BGSIntimidateNPCEvent_MemberArray;
extern uint32_t DAT_145a57d48;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSTArrayHeapAllocator_Deallocate(CacheStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(CacheStorage* storage);

inline void FreeCacheData(void* data)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, data, false);
}

void destroy_MemberArray_20()
{
    CacheEntry* entry = BGSIntimidateNPCEvent_MemberArray.entries;
    if (entry)
    {
        const uint32_t count = DAT_145a57d48;
        if (count)
        {
            size_t remaining = count;
            do
            {
                void* data = entry->data;
                if (data)
                {
                    FreeCacheData(data);
                    entry->data = 0;
                }
                ++entry;
            }
            while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(&BGSIntimidateNPCEvent_MemberArray);
        DAT_145a57d48 = 0;
    }

    BSTArrayBase_dtor(&DAT_145a57d48);
    return BSTArrayHeapAllocator_dtor(&BGSIntimidateNPCEvent_MemberArray);
}
}   // namespace f4m_142bc1240

// @f4 0x142bc12f0
// `dynamic atexit destructor for 'BGSIronSights::MemberArray''
namespace f4m_142bc1300 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSIronSights_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_21() {
    if (BGSIronSights_MemberArray.allocator.data) {
        uint32_t size = BGSIronSights_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSIronSights_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSIronSights_MemberArray.allocator.Deallocate();
        BGSIronSights_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSIronSights_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSIronSights_MemberArray.allocator);
}
}   // namespace f4m_142bc1300

// @f4 0x142bc13b0
// `dynamic atexit destructor for 'BGSJailEvent::MemberArray''
namespace f4m_142bc13c0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct BufferEntry
{
    size_t size;
    void* allocation;
    size_t capacity;
};

extern BufferEntry* BGSJailEvent_MemberArray;
extern uint32_t DAT_145a57dc8;

void BSTArrayHeapAllocator_Deallocate(BufferEntry** storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(BufferEntry** storage);

inline void ReleaseEntry(BufferEntry& entry)
{
    void* allocation = entry.allocation;
    if (allocation)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, allocation, false);
        entry.allocation = 0;
    }
}

void destroy_MemberArray_22()
{
    BufferEntry* entry = BGSJailEvent_MemberArray;
    if (entry)
    {
        const uint32_t count = DAT_145a57dc8;
        if (count)
        {
            size_t remaining = count;
            do
            {
                ReleaseEntry(*entry++);
            } while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(&BGSJailEvent_MemberArray);
        DAT_145a57dc8 = 0;
    }
    BSTArrayBase_dtor(&DAT_145a57dc8);
    BSTArrayHeapAllocator_dtor(&BGSJailEvent_MemberArray);
}
}   // namespace f4m_142bc13c0

// @f4 0x142bc1470
// `dynamic atexit destructor for 'BGSLocationLoadedStoryEvent::MemberArray''
namespace f4m_142bc1480 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSLocationLoadedStoryEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_23() {
    if (BGSLocationLoadedStoryEvent_MemberArray.allocator.data) {
        uint32_t size = BGSLocationLoadedStoryEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSLocationLoadedStoryEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSLocationLoadedStoryEvent_MemberArray.allocator.Deallocate();
        BGSLocationLoadedStoryEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSLocationLoadedStoryEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSLocationLoadedStoryEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc1480

// @f4 0x142bc1530
// `dynamic atexit destructor for 'BGSNewVoicePowerEvent::MemberArray''
namespace f4m_142bc1540 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSNewVoicePowerEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_24() {
    if (BGSNewVoicePowerEvent_MemberArray.allocator.data) {
        uint32_t size = BGSNewVoicePowerEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSNewVoicePowerEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSNewVoicePowerEvent_MemberArray.allocator.Deallocate();
        BGSNewVoicePowerEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSNewVoicePowerEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSNewVoicePowerEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc1540

// @f4 0x142bc15f0
// `dynamic atexit destructor for 'BGSOnActorAttachEvent::MemberArray''
namespace f4m_142bc1600 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSOnActorAttachEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_25() {
    if (BGSOnActorAttachEvent_MemberArray.allocator.data) {
        uint32_t size = BGSOnActorAttachEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSOnActorAttachEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSOnActorAttachEvent_MemberArray.allocator.Deallocate();
        BGSOnActorAttachEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSOnActorAttachEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSOnActorAttachEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc1600

// @f4 0x142bc16b0
// `dynamic atexit destructor for 'BGSPayFine::MemberArray''
namespace f4m_142bc16c0 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSPayFine_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_26() {
    if (BGSPayFine_MemberArray.allocator.data) {
        uint32_t size = BGSPayFine_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSPayFine_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSPayFine_MemberArray.allocator.Deallocate();
        BGSPayFine_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSPayFine_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSPayFine_MemberArray.allocator);
}
}   // namespace f4m_142bc16c0

// @f4 0x142bc1770
// `dynamic atexit destructor for 'BGSPickLockEvent::MemberArray''
namespace f4m_142bc1780 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSPickLockEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_27() {
    if (BGSPickLockEvent_MemberArray.allocator.data) {
        uint32_t size = BGSPickLockEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSPickLockEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSPickLockEvent_MemberArray.allocator.Deallocate();
        BGSPickLockEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSPickLockEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSPickLockEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc1780

// @f4 0x142bc1830
// `dynamic atexit destructor for 'BGSPickPocket::MemberArray''
namespace f4m_142bc1840 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSPickPocket_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_28() {
    if (BGSPickPocket_MemberArray.allocator.data) {
        uint32_t size = BGSPickPocket_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSPickPocket_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSPickPocket_MemberArray.allocator.Deallocate();
        BGSPickPocket_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSPickPocket_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSPickPocket_MemberArray.allocator);
}
}   // namespace f4m_142bc1840

// @f4 0x142bc18f0
// `dynamic atexit destructor for 'BGSPlayerGetsFavorEvent::MemberArray''
namespace f4m_142bc1900 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSPlayerGetsFavorEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_29() {
    if (BGSPlayerGetsFavorEvent_MemberArray.allocator.data) {
        uint32_t size = BGSPlayerGetsFavorEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSPlayerGetsFavorEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSPlayerGetsFavorEvent_MemberArray.allocator.Deallocate();
        BGSPlayerGetsFavorEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSPlayerGetsFavorEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSPlayerGetsFavorEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc1900

// @f4 0x142bc19b0
// `dynamic atexit destructor for 'BGSRelationshipChangeRankEvent::MemberArray''
namespace f4m_142bc19c0 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSRelationshipChangeRankEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_30() {
    if (BGSRelationshipChangeRankEvent_MemberArray.allocator.data) {
        uint32_t size = BGSRelationshipChangeRankEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSRelationshipChangeRankEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSRelationshipChangeRankEvent_MemberArray.allocator.Deallocate();
        BGSRelationshipChangeRankEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSRelationshipChangeRankEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSRelationshipChangeRankEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc19c0

// @f4 0x142bc1a70
// `dynamic atexit destructor for 'BGSRemoveFromPlayerEvent::MemberArray''
namespace f4m_142bc1a80 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSRemoveFromPlayerEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_31() {
    if (BGSRemoveFromPlayerEvent_MemberArray.allocator.data) {
        uint32_t size = BGSRemoveFromPlayerEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSRemoveFromPlayerEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSRemoveFromPlayerEvent_MemberArray.allocator.Deallocate();
        BGSRemoveFromPlayerEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSRemoveFromPlayerEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSRemoveFromPlayerEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc1a80

// @f4 0x142bc1b30
// `dynamic atexit destructor for 'BGSScriptEvent::MemberArray''
namespace f4m_142bc1b40 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSScriptEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_32() {
    if (BGSScriptEvent_MemberArray.allocator.data) {
        uint32_t size = BGSScriptEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSScriptEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSScriptEvent_MemberArray.allocator.Deallocate();
        BGSScriptEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSScriptEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSScriptEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc1b40

// @f4 0x142bc1bf0
// `dynamic atexit destructor for 'BGSServedTime::MemberArray''
namespace f4m_142bc1c00 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSServedTime_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_33() {
    if (BGSServedTime_MemberArray.allocator.data) {
        uint32_t size = BGSServedTime_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSServedTime_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSServedTime_MemberArray.allocator.Deallocate();
        BGSServedTime_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSServedTime_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSServedTime_MemberArray.allocator);
}
}   // namespace f4m_142bc1c00

// @f4 0x142bc1cb0
// `dynamic atexit destructor for 'BGSStartQuestEvent::MemberArray''
namespace f4m_142bc1cc0 {
struct Entry_142bc1cc0 { void* unk00; void* unk08; void* unk10; };
extern Entry_142bc1cc0* BGSStartQuestEvent_MemberArray;
extern uint32_t DAT_145a57ea8;
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_Deallocate(char* heap, void* block, uint8_t aligned);
void MemoryManager_UpdateInitState(char* heap, uint32_t* lock);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_Deallocate(Entry_142bc1cc0** array);
void BSTArrayHeapAllocator_dtor(Entry_142bc1cc0** array);
void destroy_MemberArray_34()
{
    Entry_142bc1cc0* e = BGSStartQuestEvent_MemberArray;
    if (e) {
        uint32_t n = DAT_145a57ea8;
        for (uint32_t i = 0; i < n; ++i) {
            void* block = e[i].unk08;
            if (block) {
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
                e[i].unk08 = 0;
            }
        }
        BSTArrayHeapAllocator_Deallocate(&BGSStartQuestEvent_MemberArray);
        DAT_145a57ea8 = 0;
    }
    BSTArrayBase_dtor(&DAT_145a57ea8);
    BSTArrayHeapAllocator_dtor(&BGSStartQuestEvent_MemberArray);
}
}   // namespace f4m_142bc1cc0

// @f4 0x142bc1d70
// `dynamic atexit destructor for 'BGSTrespassEvent::MemberArray''
namespace f4m_142bc1d80 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSTrespassEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_35() {
    if (BGSTrespassEvent_MemberArray.allocator.data) {
        uint32_t size = BGSTrespassEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSTrespassEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSTrespassEvent_MemberArray.allocator.Deallocate();
        BGSTrespassEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSTrespassEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSTrespassEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc1d80
