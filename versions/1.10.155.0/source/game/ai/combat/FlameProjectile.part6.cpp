#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x140fb6df0
// FlameProjectile::FlameProjectile   flameprojectile.cpp:52
namespace f4m_140fb6e00 {
// addr: 0x140fb6e00
// src: public symbol name, PC_PDB_2019 0x140fb6e00
// FlameProjectile::FlameProjectile()
extern void* DAT_142d55368;
extern void* DAT_142d55ac0;
extern void* DAT_142d55ad8;
extern void* DAT_142d55af0;
extern void* DAT_142d55b08;
extern void* DAT_142d55b28;
extern void* DAT_142d55c00;
extern void* DAT_142d55c28;
void Projectile_ctor(void* self);

struct FlameProjectile_140fb6e00
{
    void* vtblTESForm;
    char pad08[0x12];
    unsigned char formType;
    char pad1b[5];
    void* vtblHandleRefObject;
    char pad28[8];
    void* vtblActiveGraphSink;
    void* vtblAnimationGraphSink;
    void* vtblInventoryListSink;
    void* vtblAnimationGraphManagerHolder;
    void* vtblKeywordFormBase;
    void* vtblActorValueOwner;
    char pad60[0x210];
    float fExpirationTimer;
    float fConeAngle;
};

FlameProjectile_140fb6e00* FlameProjectile_ctor(FlameProjectile_140fb6e00* self)
{
    Projectile_ctor(self);
    self->vtblTESForm = &DAT_142d55368;
    self->vtblHandleRefObject = &DAT_142d55ac0;
    self->vtblActiveGraphSink = &DAT_142d55ad8;
    self->vtblAnimationGraphSink = &DAT_142d55af0;
    self->vtblInventoryListSink = &DAT_142d55b08;
    self->vtblAnimationGraphManagerHolder = &DAT_142d55b28;
    self->vtblKeywordFormBase = &DAT_142d55c00;
    self->vtblActorValueOwner = &DAT_142d55c28;
    self->formType = 0x46;
    self->fExpirationTimer = 0.0f;
    self->fConeAngle = 0.0f;
    return self;
}
}   // namespace f4m_140fb6e00

// @f4 0x140fb6e80
// FlameProjectile::FlameProjectile   flameprojectile.cpp:58
namespace f4m_140fb6e90 {
// src: RTTI (FlameProjectile vtables: TESForm, BSHandleRefObject, event sinks, IAnimationGraphManagerHolder,
// IKeywordFormBase, ActorValueOwner)
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BGSInventoryListEvent { struct Event; };

class TESForm
{
public:
    virtual void FormSlot0() = 0;
    char pad08[0x1a - 8];
    uint8_t formType;                   // 0x1a
    char pad1b[0x20 - 0x1b];
};

class BSHandleRefObject
{
public:
    virtual void RefSlot0() = 0;
    uint32_t refCount;                  // 0x28
    uint32_t pad2c;
};

template <class Event>
class BSTEventSink
{
public:
    virtual void SinkSlot0() = 0;
};

class IAnimationGraphManagerHolder
{
public:
    virtual void HolderSlot0() = 0;
};

class IKeywordFormBase
{
public:
    virtual void KeywordSlot0() = 0;
};

class ActorValueOwner
{
public:
    virtual void ValueSlot0() = 0;
};

class Projectile_FUN_140fc9bc0 : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner
{
public:
    Projectile_FUN_140fc9bc0() throw();
    char pad60[0x270 - 0x60];
    uint32_t field270[2];               // 0x270
};

class FlameProjectile : public Projectile_FUN_140fc9bc0
{
public:
    FlameProjectile() throw();
};

FlameProjectile::FlameProjectile() throw()
{
    formType = 0x46;
    field270[0] = field270[1] = 0;
}
}   // namespace f4m_140fb6e90

// @f4 0x140fb6f10
// FlameProjectile::ResetExpirationTimer   flameprojectile.cpp:105
namespace f4m_140fb6f20 {
// src: PC_PDB_2019 0x140fb6f20
class FlameProjectile {
public:
    void ResetExpirationTimer();
    char pad00[0x260];
    unsigned __int64 flags260;
    char pad268[0x8];
    unsigned int field270;
};
void FlameProjectile::ResetExpirationTimer()
{
    unsigned __int64 mask = 0x8000000000ull;
    unsigned __int64 v = flags260;
    field270 = 0;
    v ^= (v ^ 0) & (1ull << 22);
    flags260 = v | mask;
}
}   // namespace f4m_140fb6f20

// @f4 0x140fb80b0
// FlameProjectile::Handle3DLoaded   flameprojectile.cpp:69
namespace f4m_140fb80c0 {
// Reasoned: sets mode 8 in the flags at 0x260 (clearing bits 0, 1, 4 and 5).
struct FUN_140fb80c0_Object
{
    void FlameProjectile_Handle3DLoaded();

    uint8_t  unk000[0x260];
    volatile uint64_t flags; // 0x260, updated by other threads
};

void FUN_140fb80c0_Object::FlameProjectile_Handle3DLoaded()
{
    flags = (flags & ~(uint64_t)0x33) | 8;
}
}   // namespace f4m_140fb80c0

// @f4 0x140fb80d0
// FlameProjectile::ShouldUseDesiredTarget   flameprojectile.cpp:416
namespace f4m_140fb80e0 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class FlameHandleRefObject {
public:
    virtual ~FlameHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct FlameShooterReference {
    uint8_t unk00[0x20];
    FlameHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference: releasing it drops the handle reference count)
struct FlameShooterPointer {
    FlameShooterReference* object;

    FlameShooterPointer() : object(0) {}
    ~FlameShooterPointer()
    {
        if (object) {
            FlameHandleRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

// src: modding community (ObjectRefHandle: a 32-bit handle to a reference)
struct FlameRefHandle {
    uint32_t value;

    FlameRefHandle(const FlameRefHandle& other) : value(other.value) {}
};

extern FlameShooterReference* TESObjectREFR_pPlayerRefr;  // the player's reference

bool BSPointerHandleManagerInterface_GetSmartPointer(const FlameRefHandle& handle, FlameShooterPointer& reference) throw();  // LookupREFRByHandle

// src: reasoned layout from this function: a global holding two projectiles while its mode (+0x40) is 1
struct FlameProjectileTracker {
    uint8_t unk00[0x40];
    int mode;           // 40
    uint8_t unk44[0x14];
    void* projectileA;  // 58
    void* projectileB;  // 60
};

extern FlameProjectileTracker* DAT_1458e2a30;

// src: RTTI (.?AVFlameProjectile@@, a Projectile); fields from this function
struct FlameProjectileView {
    uint8_t unk000[0x1a8];
    FlameRefHandle shooter;  // 1A8
};

// src: RTTI (slot 233 of FlameProjectile's vtable); the function's name is not known. True when the tracker holds
// this projectile (in mode 1) and the projectile's shooter is the player.
bool FlameProjectile_ShouldUseDesiredTarget(FlameProjectileView* projectile)
{
    bool result = false;
    FlameProjectileTracker* tracker = DAT_1458e2a30;
    if (tracker->mode == 1 && (projectile == tracker->projectileA || projectile == tracker->projectileB)) {
        FlameShooterPointer shooter;
        BSPointerHandleManagerInterface_GetSmartPointer(FlameRefHandle(projectile->shooter), shooter);
        result = shooter.object && shooter.object == TESObjectREFR_pPlayerRefr;
    }
    return result;
}
}   // namespace f4m_140fb80e0

// @f4 0x140fb8170
// FlameProjectile::SaveGame   flameprojectile.cpp:372
namespace f4m_140fb8180 {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct FlameProjectileSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(FlameProjectileSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void FlameProjectileWrite(FlameProjectileSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

// src: RTTI (.?AVFlameProjectile@@, a Projectile); fields from this function
struct FlameProjectileSaveView {
    uint8_t unk000[0x270];
    float unk270;  // 270
    float unk274;  // 274
};

void Projectile_SaveGame(FlameProjectileSaveView* projectile, FlameProjectileSaveBuffer* buffer);  // the base projectile's save

// src: RTTI (slot 17 of FlameProjectile's vtable); the function's name is not known. Saves the base projectile, then
// its two floats at +0x270 and +0x274.
void FlameProjectile_SaveGame(FlameProjectileSaveView* projectile, FlameProjectileSaveBuffer* buffer)
{
    Projectile_SaveGame(projectile, buffer);
    FlameProjectileWrite(buffer, projectile->unk270);
    FlameProjectileWrite(buffer, projectile->unk274);
}
}   // namespace f4m_140fb8180

// @f4 0x140fb8590
// FlameProjectile::`scalar deleting destructor'
namespace f4m_140fb85a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class FlameProjectile;

void Projectile_dtor(FlameProjectile* object);  // FlameProjectile's destructor

// src: RTTI (slot 0 of FlameProjectile's vtable, .?AVFlameProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlameProjectile* object, unsigned int flags)
{
    Projectile_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, true);
    }
    return object;
}
}   // namespace f4m_140fb85a0

// @f4 0x142ab4ff0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab5000 {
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
}   // namespace f4m_142ab5000

// @f4 0x142ab5020
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab5030 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab5030

// @f4 0x142ab5060
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142ab5070 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab5070

// @f4 0x142ab5070
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab5080 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142ab5080

// @f4 0x142be8720
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be8730 {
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
void DestroyNiPtrArray_142be8730() {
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
}   // namespace f4m_142be8730

// @f4 0x142be87b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142be87c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be87c0

// @f4 0x142be87c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be87d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142be87d0
