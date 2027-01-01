#include "f4_common.h"
#include <intrin.h>
#include "havok_base.h"
#include <stdint.h>
#include <new>

// @f4 0x141d7e920
// bhkNPCollisionObject::LoadBinary   bhknpcollisionobject.cpp:170
namespace f4m_141d7e930 {
// The part of the writer's vtable this function uses.  src: reasoned name
struct ChunkWriter;

struct ChunkWriterVtable
{
    void* m_pUnused[0x28 / 8];
    unsigned long long (*m_pWrite)(ChunkWriter* aSelf, const void* aData, unsigned int aSize);
};

// The writer the chunks are handed to.  src: reasoned name
struct ChunkWriter
{
    ChunkWriterVtable* m_pVtable;  // +0x00
    unsigned long long m_uiOffset; // +0x08
};

// The record that carries the writer.  src: reasoned name
struct ChunkRecord
{
    char pad0[8];
    unsigned int m_uiField08;   // +0x08
    char pad0C[0x38C];
    ChunkWriter* m_pWriter;     // +0x398
};

// The chunk data being written.  src: reasoned name
struct Chunk
{
    char pad0[0x18];
    unsigned short m_usFlags18;  // +0x18
    char pad1A[0x0E];
    unsigned int m_uiField28;    // +0x28
};

void NiCollisionObject_LoadBinary(void* aChunk, ChunkRecord* aRecord);
void NiStream_ReadLinkID(ChunkRecord* aRecord);

// Writes the chunk's two blocks into the record's writer.
// src: reasoned name
void bhkNPCollisionObject_LoadBinary(Chunk* aChunk, ChunkRecord* aRecord)
{
    NiCollisionObject_LoadBinary(aChunk, aRecord);

    ChunkWriter* writer = aRecord->m_pWriter;
    writer->m_uiOffset += writer->m_pVtable->m_pWrite(writer, (char*)aChunk + 0x18, 2);

    if (aRecord->m_uiField08 < 0x78)
        NiStream_ReadLinkID(aRecord);
    aChunk->m_usFlags18 |= 0x80;
    NiStream_ReadLinkID(aRecord);

    writer = aRecord->m_pWriter;
    writer->m_uiOffset += writer->m_pVtable->m_pWrite(writer, (char*)aChunk + 0x28, 4);
}
}   // namespace f4m_141d7e930

// @f4 0x141d7e9c0
// bhkNPCollisionObject::LinkObject   bhknpcollisionobject.cpp:191
namespace f4m_141d7e9d0 {
// An object whose flags live at offset 0x108.
struct FlagValue {
    uint64_t reserved[33];   // 0x00 .. 0x107
    volatile uint64_t flags; // 0x108
};

// Reference-counted object: vtable at 0, count at 8.
struct RefObject {
    virtual void First();
    virtual void DeleteThis();
    volatile long refCount;  // 0x08
};

// First argument: owns a flags object at 0x10 and a reference at 0x20.
struct FlagOwner {
    uint64_t reserved0;      // 0x00
    uint64_t reserved1;      // 0x08
    FlagValue* flagValue;    // 0x10
    uint64_t reserved2;      // 0x18
    RefObject* refPtr;       // 0x20
};

// Second argument: has a 32-bit count at offset 8.
struct Counted {
    uint64_t reserved0;      // 0x00
    uint32_t count;          // 0x08
};

void NiCollisionObject_LinkObject(void* obj);
RefObject* NiStream_GetObjectFromLinkID(void* obj);

// Refreshes the owner: updates its flags object (clears bit 4, sets bits 1 and 2), then replaces its held reference
// with the one looked up from the counted object.
void bhkNPCollisionObject_LinkObject(FlagOwner* owner, Counted* counted) {
    NiCollisionObject_LinkObject(owner);

    FlagValue* fv = owner->flagValue;
    if (fv) {
        uint64_t flags = fv->flags;
        fv->flags = (flags & ~0x10ull) | 6ull;
    }

    if (counted->count < 0x78u) {
        NiStream_GetObjectFromLinkID(counted);
    }
    RefObject* newValue = NiStream_GetObjectFromLinkID(counted);

    RefObject* oldValue = owner->refPtr;
    if (oldValue != newValue) {
        if (newValue) {
            _InterlockedIncrement(&newValue->refCount);
        }
        owner->refPtr = newValue;
        if (oldValue) {
            long remaining = _InterlockedDecrement(&oldValue->refCount);
            if (remaining == 0) {
                oldValue->DeleteThis();
            }
        }
    }
}
}   // namespace f4m_141d7e9d0

// @f4 0x141d7ea50
// bhkNPCollisionObject::RegisterStreamables   bhknpcollisionobject.cpp:229
namespace f4m_141d7ea60 {
struct Event;
struct EventTarget;

struct EventDispatch {
    void (*otherMethods[29])();
    void (*onEvent)(EventTarget*, const Event*);
};

struct EventTarget {
    const EventDispatch* dispatch;
};

struct EventForwarder {
    const void* dispatch;
    void* context;
    EventTarget* primaryTarget;
    void* handlerState;
    EventTarget* secondaryTarget;

    bool NiCollisionObject_RegisterStreamables(const Event*);
    void bhkNPCollisionObject_RegisterStreamables(const Event*);
};

void EventForwarder::bhkNPCollisionObject_RegisterStreamables(const Event* event)
{
    if (NiCollisionObject_RegisterStreamables(event)) {
        EventTarget* target = secondaryTarget;
        if (target) {
            target->dispatch->onEvent(target, event);
        }
    }
}
}   // namespace f4m_141d7ea60

// @f4 0x141d7ea90
// bhkNPCollisionObject::SaveBinary   bhknpcollisionobject.cpp:238
namespace f4m_141d7eaa0 {
uint64_t NiCollisionObject_SaveBinary();
class DispatchInterface141d7eaa0_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141d7eaa0_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141d7eaa0_5c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t bhkNPCollisionObject_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    NiCollisionObject_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141d7eaa0_31*>(value2)->Invoke(arg1 + 0x18, 2);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    reinterpret_cast<DispatchInterface141d7eaa0_42*>(arg2)->Invoke(value7);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141d7eaa0_5c*>(value9)->Invoke(arg1 + 0x28, 4);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult4);
    return callResult4;
}
}   // namespace f4m_141d7eaa0

// @f4 0x141d7eb10
// bhkNPCollisionObject::CreateObject   bhknpcollisionobject.cpp:137
namespace f4m_141d7eb20 {
extern __declspec(thread) uint32_t etMemContextS; // per-thread memory context id

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* pool, int* initState) throw();
void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();

class bhkNPCollisionObjectBase
{
public:
    bhkNPCollisionObjectBase() : flags(0) {}
    virtual ~bhkNPCollisionObjectBase() {}

    uint8_t unknown08[0x10];
    uint16_t flags;
};

// Reference-counted pointer to the physics system the body lives in.
struct bhkPhysicsSystemPtr {
    bhkPhysicsSystemPtr() : system(0) {}
    void* system;
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    bhkNPCollisionObject() : bodyId(0xffffffff) {}
    virtual ~bhkNPCollisionObject() {}

    bhkPhysicsSystemPtr physicsSystem;
    uint32_t bodyId;
};

void NiCollisionObject_ctor(bhkNPCollisionObject* object) throw();

// Switches the per-thread memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI bhkNPCollisionObject (NiRTTI CreateObject: allocates and default-constructs one under memory context 0x41)
bhkNPCollisionObject* bhkNPCollisionObject_CreateObject()
{
    ScopedMemoryContext context(0x41);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(DAT_1438cc980, 0x30, 0, false);
    if (memory) {
        NiCollisionObject_ctor(static_cast<bhkNPCollisionObject*>(memory));
        return new (memory) bhkNPCollisionObject;
    }
    return 0;
}
}   // namespace f4m_141d7eb20

// @f4 0x141d7efe0
// bhkNPCollisionObject::bhkNPCollisionObject   bhknpcollisionobject.cpp:29
namespace f4m_141d7eff0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned short m18; // +0x18
    uint8_t pad1a[0x6];
    void* m20; // +0x20
    int m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


extern unsigned char DAT_142e3dfd8[];
void NiCollisionObject_ctor(void*, int, void*);

void* bhkNPCollisionObject_ctor(Object* apArg1, int apArg2, Object2* apArg3)
{
    NiCollisionObject_ctor(apArg1, apArg2, apArg3);
    apArg1->m18 = 0;
    apArg1->m0 = DAT_142e3dfd8;
    (&apArg1->m20)[0] = apArg3;
    if (apArg3 != 0)
    {
        _InterlockedIncrement((long*)&apArg3->m8);
    }
    (&apArg1->m28)[0] = apArg2;
    apArg1->m18 &= 0xffbf;
    apArg1->m18 |= 0x80;
    return apArg1;
}
}   // namespace f4m_141d7eff0
