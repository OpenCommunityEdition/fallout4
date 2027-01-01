#include "f4_common.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140f3cc60
// MovementPlannerAgentWarp::~MovementPlannerAgentWarp   movementplanneragentwarp.cpp:86
namespace f4m_140f3cc70 {
extern "C" void BSActorPathingMessageQueue_scalar_deleting_destructor(void* self, int flag);
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void IMovementInterface_dtor(void* self);
extern "C" void MovementPlannerAgent_dtor(void* self);
extern "C" uint8_t IMovementSetWarp_TypeString[];
extern "C" uint8_t DAT_142d488c8[];
extern "C" uint8_t DAT_142d48940[];
extern "C" uint8_t DAT_142d48968[];
extern "C" uint8_t DAT_142d48888[];

struct Cls_140f3cc70 {
    void* vtbl00;
    uint8_t unk08[0x10];
    void* vtbl18;
    void* vtbl20;
    uint8_t unk28[0x70];
    void* unk98;
    void* unka0;
    void* unka8;
};

struct RefCounted_140f3cc70 {
    volatile long refCount;
};

extern "C" void MovementPlannerAgentWarp_dtor(Cls_140f3cc70* self)
{
    self->vtbl00 = DAT_142d488c8;
    self->vtbl18 = DAT_142d48940;
    self->vtbl20 = DAT_142d48968;

    void* p = self->unka8;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[4])(p, IMovementSetWarp_TypeString);
        self->unka8 = nullptr;
    }

    void* pa0 = self->unka0;
    if (pa0 != nullptr) {
        RefCounted_140f3cc70* rc = reinterpret_cast<RefCounted_140f3cc70*>(pa0);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            BSActorPathingMessageQueue_scalar_deleting_destructor(pa0, 1);
        }
    }

    void* p98 = self->unk98;
    if (p98 != nullptr) {
        RefCounted_140f3cc70* rc = reinterpret_cast<RefCounted_140f3cc70*>(p98);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            BSActorPathingMessageQueue_scalar_deleting_destructor(p98, 1);
        }
    }

    BSPathingLocation_dtor(reinterpret_cast<uint8_t*>(self) + 0x58);
    BSPathingLocation_dtor(reinterpret_cast<uint8_t*>(self) + 0x28);

    self->vtbl20 = DAT_142d48888;
    IMovementInterface_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);

    MovementPlannerAgent_dtor(self);
}
}   // namespace f4m_140f3cc70

// @f4 0x140f3cda0
// MovementPlannerAgentWarp::Init   movementplanneragentwarp.cpp:151
namespace f4m_140f3cdb0 {
// MovementPlannerAgentWarp_Init: MovementPlannerAgentWarp, virtual function slot 7. Resolves the controlled
// object by form ID; when it exists, caches it as an actor (null if it is not one) and records
// whether that actor fails the movement check.

class Actor;

class TESForm
{
public:
    unsigned char pad00[0x1a];
    uint8_t formType;
};

TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);
bool Actor_CanWarpOnPathFailure(Actor* a_actor);

class MovementAgent
{
public:
    virtual void Unk_00();
    virtual uint32_t GetFormID();
};

class MovementPlannerAgentWarp
{
public:
    virtual void Unk_00();

    void MovementPlannerAgentWarp_Init();

    void* unk08;
    MovementAgent* agent;
    unsigned char pad18[0x78];
    Actor* actor;
    unsigned char pad98[0x29];
    bool cannotMove;
};

void MovementPlannerAgentWarp::MovementPlannerAgentWarp_Init()
{
    TESForm* form = TESForm_GetFormByNumericID(agent->GetFormID());
    if (form) {
        Actor* found = form->formType == 0x41 ? reinterpret_cast<Actor*>(form) : 0;
        actor = found;
        cannotMove = !Actor_CanWarpOnPathFailure(found);
    }
}
}   // namespace f4m_140f3cdb0

// @f4 0x140f3da40
// MovementPlannerAgentWarp::OnNewPath   movementplanneragentwarp.cpp:585
namespace f4m_140f3da50 {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

// PathingRequestStopMoving::GetClassType  // src: PDB 1.10.155
extern unsigned int PathingRequestStopMoving_GetClassType(void);

// BSPathingRequest  // src: PDB 1.10.155
struct BSPathingRequest
{
    virtual void slot0() = 0;
    virtual unsigned int GetType() const = 0;
};

// BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct PathingRequestPtr
{
    BSPathingRequest* pPtr; // 0x00
};

// MovementPlannerAgentWarp  // src: PDB 1.10.155
class MovementPlannerAgentWarp
{
public:
    char pad0[0x90];
    int eState;                      // 0x90
    unsigned int uiPathFailureCount; // 0x94
    BSSpinLock Lock;                 // 0x98

    // OnNewPath  // src: PDB 1.10.155
    void OnNewPath(const PathingRequestPtr* aspRequest);
};

// Holds the warp agent's spin lock for the duration of the call.
struct LockHolder
{
    BSSpinLock* lock;
    LockHolder(MovementPlannerAgentWarp* self) : lock(&self->Lock) {}
};

// MovementPlannerAgentWarp::OnNewPath  // src: PDB 1.10.155
void MovementPlannerAgentWarp::OnNewPath(const PathingRequestPtr* aspRequest)
{
    LockHolder holder(this);
    BSSpinLock_Lock(holder.lock, nullptr);

    unsigned int requestType = aspRequest->pPtr->GetType();
    if (requestType != PathingRequestStopMoving_GetClassType() && this->eState == 3)
        this->eState = 4;

    if (holder.lock != nullptr)
    {
        long lockCount = (long)holder.lock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            holder.lock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&holder.lock->lockCount, last, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&holder.lock->lockCount);
        }
    }
}
}   // namespace f4m_140f3da50

// @f4 0x140f3dad0
// MovementPlannerAgentWarp::OnPathComplete   movementplanneragentwarp.cpp:599
namespace f4m_140f3dae0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// The spin lock released by hand; the last release of the owning thread clears the owner first.
inline void ReleaseWarpLock(BSSpinLock* lock) throw()
{
    if (lock) {
        uint32_t count = lock->lockCount;
        uint32_t remaining = count - 1;
        if (remaining == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}

// src: reasoned layout from this function: an object whose slot 1 gives a 32-bit kind
class WarpEventSource {
public:
    virtual void v00();
    virtual uint32_t GetKind();
};

// src: reasoned layout from this function: the event, its source first
struct WarpEvent {
    WarpEventSource* source;
};

uint32_t PathingRequestStopMoving_GetClassType();  // the kind this agent waits for

// src: RTTI (.?AVMovementPlannerAgentWarp@@); fields from this function
class MovementPlannerAgentWarpLockView {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();

    uint8_t unk08[0x90];
    BSSpinLock lock;   // 98
};

// src: reasoned (the lock held for the function, released by hand)
struct WarpLockHolder {
    BSSpinLock* lock;
};

// src: RTTI (slot 3 of MovementPlannerAgentWarp's vtable); the function's name is not known. Under the lock at
// +0x98, calls slot 6 when the event's source kind differs from PathingRequestStopMoving_GetClassType's.
void MovementPlannerAgentWarp_OnPathComplete(MovementPlannerAgentWarpLockView* agent, WarpEvent* event)
{
    WarpLockHolder holder;
    holder.lock = &agent->lock;
    BSSpinLock_Lock(holder.lock, 0);
    if (event->source->GetKind() != PathingRequestStopMoving_GetClassType()) {
        agent->v06();
    }
    ReleaseWarpLock(holder.lock);
}
}   // namespace f4m_140f3dae0

// @f4 0x140f3db60
// MovementPlannerAgentWarp::OnCommandModeTravel   movementplanneragentwarp.cpp:612
namespace f4m_140f3db70 {
void MovementPlannerAgentWarp_OnCommandModeTravel(void* self)
{
    *reinterpret_cast<uint32_t*>(static_cast<unsigned char*>(self) + 0x94) = 0;
}
}   // namespace f4m_140f3db70

// @f4 0x140f3db80
// MovementPlannerAgentWarp::SaveGame   movementplanneragentwarp.cpp:621
namespace f4m_140f3db90 {
// src: reasoned layout from this function: the save stream's virtual writers (slot 1 a float, 4 and 11 a 32-bit value)
class WarpSaveStream {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void WriteID(uint32_t value);
};

// src: reasoned layout from this function: the warp target, its ID at +0x14
struct WarpTarget {
    uint8_t unk00[0x14];
    uint32_t id;   // 14
};

// src: RTTI (.?AVMovementPlannerAgentWarp@@); fields from this function
struct MovementPlannerAgentWarpView {
    uint8_t unk00[0x28];
    uint8_t unk28[0x30];    // 28 (a saved location)
    uint8_t unk58[0x30];    // 58 (a saved location)
    float unk88;            // 88
    uint32_t unk8C;
    WarpTarget* target;     // 90
    uint8_t unk98[0x18];
    uint32_t unkB0;         // B0
    uint32_t unkB4;         // B4
};

void BSPathingLocation_Write(void* location, WarpSaveStream* stream);  // saves a location

// src: RTTI (slot 11 of MovementPlannerAgentWarp's vtable); the function's name is not known. Saves the locations at
// +0x28 and +0x58, the float at +0x88, the target's ID (0 without one) and the values at +0xB0 and +0xB4.
void MovementPlannerAgentWarp_SaveGame(MovementPlannerAgentWarpView* agent, WarpSaveStream* stream)
{
    BSPathingLocation_Write(agent->unk28, stream);
    BSPathingLocation_Write(agent->unk58, stream);
    stream->WriteFloat(agent->unk88);
    stream->WriteID(agent->target ? agent->target->id : 0);
    stream->WriteUInt32(agent->unkB0);
    stream->WriteUInt32(agent->unkB4);
}
}   // namespace f4m_140f3db90

// @f4 0x140f3dc10
// MovementPlannerAgentWarp::LoadGame   movementplanneragentwarp.cpp:634
namespace f4m_140f3dc20 {
struct EffectTransform;

struct LoadBuffer
{
    const void* const* dispatch;

    void ReadFloat(float& value)
    {
        typedef void (*Read)(LoadBuffer*, float*);
        reinterpret_cast<Read>(dispatch[1])(this, &value);
    }

    void ReadWord(uint32_t& value)
    {
        typedef void (*Read)(LoadBuffer*, uint32_t*);
        reinterpret_cast<Read>(dispatch[4])(this, &value);
    }

    void ReadFormId(uint32_t& id)
    {
        typedef void (*Read)(LoadBuffer*, uint32_t*);
        reinterpret_cast<Read>(dispatch[12])(this, &id);
    }
};

struct Form
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t loadState;
    uint8_t type;
};

Form* TESForm_GetFormByNumericID(uint32_t id);
bool Actor_CanWarpOnPathFailure(Form* actor);
void BSPathingLocation_Read(EffectTransform* transform, LoadBuffer* buffer);

struct EffectState
{
    template <class T>
    T& FieldAt(size_t offset)
    {
        return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset);
    }

    void LoadBase(LoadBuffer* buffer)
    {
        struct BaseState
        {
            const void* const* dispatch;
        };
        BaseState& base = FieldAt<BaseState>(0x20);
        typedef void (*Load)(BaseState*, LoadBuffer*);
        reinterpret_cast<Load>(base.dispatch[6])(&base, buffer);
    }
};

void MovementPlannerAgentWarp_LoadGame(EffectState* state, LoadBuffer* buffer)
{
    state->LoadBase(buffer);
    BSPathingLocation_Read(&state->FieldAt<EffectTransform>(0x28), buffer);
    BSPathingLocation_Read(&state->FieldAt<EffectTransform>(0x58), buffer);
    buffer->ReadFloat(state->FieldAt<float>(0x88));

    uint32_t actorId;
    buffer->ReadFormId(actorId);
    Form* actor = TESForm_GetFormByNumericID(actorId);
    state->FieldAt<Form*>(0x90) = actor ? (actor->type == 0x41 ? actor : 0) : 0;

    uint32_t mode;
    buffer->ReadWord(mode);
    state->FieldAt<uint32_t>(0xb0) = mode;
    buffer->ReadWord(state->FieldAt<uint32_t>(0xb4));

    Form* owner = state->FieldAt<Form*>(0x90);
    if (owner)
        state->FieldAt<bool>(0xc1) = !Actor_CanWarpOnPathFailure(owner);
    if (state->FieldAt<uint32_t>(0xb0) == 2)
        state->FieldAt<uint32_t>(0xb0) = 1;
}
}   // namespace f4m_140f3dc20

// @f4 0x140f3e2f0
// MovementPlannerAgentWarp::BuildForwardRequest   movementplanneragentwarp.cpp:480
namespace f4m_140f3e300 {
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(&apPtr->uiRefCount);
        T* pOld = pPtr;
        if (pOld != apPtr)
        {
            pPtr = apPtr;
            apPtr = pOld;
        }
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
        return *this;
    }
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};

class BSPathingAvoidNode;
class BSTArrayHeapAllocator;

template <class T, class Allocator>
class BSTArrayRefCounted
{
public:
    void DecRefCount();
};

struct BSPathingRestrictions
{
    BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>* pAvoidNodes;   // +00
};

struct BSPathingSearchParameters
{
    char pad00[0x10];
};

struct BSPathingActorAttributes
{
    float fUnk00;                     // +00
    char pad04[0x1c - 0x04];
    char cUnk1C;                      // +1C
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyInto(BSPathingRequest* apRequest) const;   // name is a guess

    char pad10[0x98 - 0x10];
    BSPathingRestrictions Restrictions;            // +98
    char padA0[0xb0 - 0xa0];
    BSPathingSearchParameters SearchParameters;    // +B0
    BSPathingActorAttributes ActorAttributes;      // +C0
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    struct Entry
    {
        Key Key;
        Creator* pValue;
        Entry* pNext;
    };

    __forceinline Entry* Find(Key aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        Entry* pResult = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    char pad00[0xc];
    unsigned int uiCapacity;          // +0C
    char pad10[0x18 - 0x10];
    Entry* pSentinel;                 // +18
    char pad20[0x620 - 0x20];
    Entry* pEntries;                  // +620
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSPathingRequest>, 64, BSTSingletonImplicit> PathingRequestFactory;

extern "C" const float DAT_143799ed0;

class MovementPlannerAgentWarp
{
private:
    bool BuildForwardRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspOutRequest, const BSPathingRequest& arPreviousRequest);
};

// src: PC_PDB_2019 0x140f3e300
bool MovementPlannerAgentWarp::BuildForwardRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspOutRequest, const BSPathingRequest& arPreviousRequest)
{
    const unsigned int uiType = arPreviousRequest.GetType();
    BSPathingRequest* pRequest = 0;
    const PathingRequestFactory::Entry* pEntry = BSTSingletonImplicit<PathingRequestFactory>::QInstance().Find(uiType);
    if (pEntry)
    {
        const IBSTCreator<BSPathingRequest>* pCreator = pEntry->pValue;
        if (pCreator)
            pRequest = pCreator->Create();
    }
    aspOutRequest = pRequest;

    const bool bResult = aspOutRequest.get() != 0;
    if (bResult)
    {
        arPreviousRequest.CopyInto(aspOutRequest.get());
        BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>*& rpAvoidNodes = aspOutRequest->Restrictions.pAvoidNodes;
        if (rpAvoidNodes)
        {
            BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>* pAvoidNodes = rpAvoidNodes;
            rpAvoidNodes = 0;
            pAvoidNodes->DecRefCount();
        }
        aspOutRequest->ActorAttributes.fUnk00 = DAT_143799ed0;
        aspOutRequest->ActorAttributes.cUnk1C = 11;
    }
    return bResult;
}
}   // namespace f4m_140f3e300

// @f4 0x140f3ec50
// MovementPlannerAgentWarp::`scalar deleting destructor'
namespace f4m_140f3ec60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementPlannerAgentWarp;

void MovementPlannerAgentWarp_dtor(MovementPlannerAgentWarp* object);  // MovementPlannerAgentWarp's destructor

// src: RTTI (slot 0 of MovementPlannerAgentWarp's vtable, .?AVMovementPlannerAgentWarp@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MovementPlannerAgentWarp* object, unsigned int flags)
{
    MovementPlannerAgentWarp_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3ec60

// @f4 0x140f3ed30
// BSPathingSolution::GetFirstLoadedVirtualNode   bspathingsolution.h:548
namespace f4m_140f3ed40 {
// src: PC_PDB_2019 BSVirtualPathingNode
class BSVirtualPathingNode
{
public:
    unsigned __int64 data[7];
};

struct NodeArray_140f3ed40
{
    unsigned int capacity;
    union
    {
        BSVirtualPathingNode* heap;
        char local[2 * sizeof(BSVirtualPathingNode)];
    } storage;
    unsigned int size;

    const BSVirtualPathingNode* QBuffer() const
    {
        return (capacity & 0x80000000) ? reinterpret_cast<const BSVirtualPathingNode*>(storage.local) : storage.heap;
    }

    const BSVirtualPathingNode& operator[](unsigned int index) const { return QBuffer()[index]; }
};

// src: RTTI
class BSPathingSolution
{
public:
    unsigned int refCount;
    NodeArray_140f3ed40 VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;

    const BSVirtualPathingNode* GetLastLoadedVirtualNode() const;
};

// src: PC_PDB_2019 0x140f3ed40
const BSVirtualPathingNode* BSPathingSolution::GetLastLoadedVirtualNode() const
{
    if (iFirstLoadedVirtualNodeIndex >= 0)
        return &VirtualPathingNodes[iFirstLoadedVirtualNodeIndex];
    return 0;
}
}   // namespace f4m_140f3ed40

// @f4 0x140f3ed60
// BSPathingSolution::GetLastLoadedVirtualNode   bspathingsolution.h:555
namespace f4m_140f3ed70 {
struct Elem_140f3ed70 {
    char data[0x38];
};

#pragma pack(push, 4)
struct Holder_140f3ed70 {
    char pad0[8];
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    uint32_t pad1;
    union {
        char inlineData[0x7c];
        Elem_140f3ed70* external;
    };
    uint32_t index;

    Elem_140f3ed70* Current()
    {
        Elem_140f3ed70* result = 0;
        if ((int32_t)index >= 0) {
            Elem_140f3ed70* base;
            if (isLocal) {
                base = (Elem_140f3ed70*)inlineData;
            } else {
                base = external;
            }
            result = &base[index];
        }
        return result;
    }
};

#pragma pack(pop)

Elem_140f3ed70* BSPathingSolution_GetLastLoadedVirtualNode(Holder_140f3ed70* self)
{
    return self->Current();
}
}   // namespace f4m_140f3ed70

// @f4 0x140f3ed90
// BSVirtualPathingNode::GetLocation   bsvirtualpathingnode.h:114
namespace f4m_140f3eda0 {
void* BSVirtualPathingNode_GetLocation(void* value)
{
    return value;
}
}   // namespace f4m_140f3eda0

// @f4 0x142aaf870
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aaf880 {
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
}   // namespace f4m_142aaf880

// @f4 0x142aaf8a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aaf8b0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aaf8b0

// @f4 0x142aaf8e0
// `dynamic initializer for 'IMovementSetWarp::TypeString''   movementplanneragentwarp.cpp:44
namespace f4m_142aaf8f0 {
class BSFixedString;

extern BSFixedString IMovementSetWarp_TypeString;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementSetWarpFixedString()
{
    BSFixedString_ctor(&IMovementSetWarp_TypeString, "IMovementSetWarp");
    atexit_f(destroy_TypeString);
}
}   // namespace f4m_142aaf8f0

// @f4 0x142be54d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be54e0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142be54e0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142be54e0

// @f4 0x142be5560
// `dynamic atexit destructor for 'IMovementSetWarp::TypeString''
namespace f4m_142be5570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementSetWarp_TypeString;
void BSFixedString_dtor(void *object);

void destroy_TypeString() { BSFixedString_dtor(&IMovementSetWarp_TypeString); }
}   // namespace f4m_142be5570

// @f4 0x142be5570
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementPathManagerAgentFailSafeWarp''
namespace f4m_142be5580 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_145ad3b68;

void destroy_autoRegisterMovementPathManagerAgentFailSafeWarp()
{
    DAT_145ad3b68 = &DAT_142c69048;
}
}   // namespace f4m_142be5580
