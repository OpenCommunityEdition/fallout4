#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x140fb6d50
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fb6d60 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fb6d60

// @f4 0x140fb6da0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fb6db0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fb6db0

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

// @f4 0x140fb70a0
// FlameProjectile::IsFlameProjectile   flameprojectile.cpp:65
namespace f4m_140fb70b0 {
class FlameProjectile;

bool FlameProjectile_IsFlameProjectile(const FlameProjectile*)
{
    return true;
}
}   // namespace f4m_140fb70b0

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

// @f4 0x140fb8200
// FlameProjectile::LoadGame   flameprojectile.cpp:382
namespace f4m_140fb8210 {
// Loads a flame projectile from a save: the projectile's own state, then its expiration timer and cone angle.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class BGSLoadFormBuffer
{
public:
    void BGSLoadGameBuffer_LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
};

// src: RTTI (Projectile)
class Projectile
{
public:
    void Projectile_LoadGame(BGSLoadFormBuffer* buffer);   // Projectile::LoadGame, the base class's own

    unsigned char unknown000[0x270];
};

// src: RTTI (FlameProjectile); fields after CommonLibF4 Projectiles.h.
class FlameProjectile : public Projectile
{
public:
    void FlameProjectile_LoadGame(BGSLoadFormBuffer* buffer);

    float expirationTimer;
    float coneAngle;
};

void FlameProjectile::FlameProjectile_LoadGame(BGSLoadFormBuffer* buffer)
{
    Projectile::Projectile_LoadGame(buffer);
    buffer->BGSLoadGameBuffer_LoadDataEndian(&expirationTimer, sizeof(expirationTimer), sizeof(expirationTimer));
    buffer->BGSLoadGameBuffer_LoadDataEndian(&coneAngle, sizeof(coneAngle), sizeof(coneAngle));
}
}   // namespace f4m_140fb8210

// @f4 0x140fb8260
// FlameProjectile::InitLoadGame   flameprojectile.cpp:392
namespace f4m_140fb8270 {
void Projectile_InitLoadGame();

void FlameProjectile_InitLoadGame(void)
{
    Projectile_InitLoadGame();
    return;
}
}   // namespace f4m_140fb8270

// @f4 0x140fb8270
// FlameProjectile::FinishLoadGame   flameprojectile.cpp:399
namespace f4m_140fb8280 {
void Projectile_FinishLoadGame();

void FlameProjectile_FinishLoadGame(void)
{
    Projectile_FinishLoadGame();
    return;
}
}   // namespace f4m_140fb8280

// @f4 0x140fb8280
// FlameProjectile::Revert   flameprojectile.cpp:406
namespace f4m_140fb8290 {
// Reverts a flame projectile: the projectile's own revert, then its expiration timer and cone angle go back to
// zero.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class BGSLoadFormBuffer;

// Private stand-ins until include/ has the types.
// src: RTTI (Projectile)
class Projectile
{
public:
    void Projectile_Revert(BGSLoadFormBuffer* buffer);   // Projectile::Revert, the base class's own

    unsigned char unknown000[0x270];
};

// src: RTTI (FlameProjectile); fields after CommonLibF4 Projectiles.h.
class FlameProjectile : public Projectile
{
public:
    void FlameProjectile_Revert(BGSLoadFormBuffer* buffer);

    float expirationTimer;
    float coneAngle;
};

void FlameProjectile::FlameProjectile_Revert(BGSLoadFormBuffer* buffer)
{
    Projectile::Projectile_Revert(buffer);
    expirationTimer = 0.0f;
    coneAngle = 0.0f;
}
}   // namespace f4m_140fb8290

// @f4 0x140fb82c0
// <lambda_6516ef64900439bfaf17d7e1f575ac68>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fb82d0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_6516ef64_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fb82d0

// @f4 0x140fb8340
// <lambda_05606a4bf2b49ce22ea21483c8bf6133>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fb8350 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_05606a4b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fb8350

// @f4 0x140fb83d0
// <lambda_7da2b3968071a7f36a4977c7b175a7e0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fb83e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7da2b396_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fb83e0

// @f4 0x140fb8420
// <lambda_7da2b3968071a7f36a4977c7b175a7e0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fb8430 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7da2b396(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fb8430

// @f4 0x140fb84a0
// <lambda_74c48a2efa1889a6d321aab1954a74a9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fb84b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_74c48a2e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fb84b0

// @f4 0x140fb84c0
// <lambda_74c48a2efa1889a6d321aab1954a74a9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fb84d0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_74c48a2e(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fb84d0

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

// @f4 0x142ab5030
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab5040 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab5040

// @f4 0x142ab5040
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142ab5050 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab5050

// @f4 0x142ab5050
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab5060 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab5060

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

// @f4 0x142ab5080
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab5090 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab5090

// @f4 0x142ab50a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab50b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab50b0

// @f4 0x142ab50c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab50d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab50d0

// @f4 0x142ab50d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab50e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab50e0

// @f4 0x142ab50f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab5100 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab5100

// @f4 0x142ab5110
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab5120 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab5120

// @f4 0x142ab5130
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab5140 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab5140

// @f4 0x142ab5150
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab5160 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad6d54;
extern float DAT_145ad6d58;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad6d54 = fBS2HkScaleSC_f;
    DAT_145ad6d58 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab5160

// @f4 0x142ab5180
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab5190 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad6d44;
extern float DAT_145ad6d48;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad6d44 = fHk2BSScaleSC;
    DAT_145ad6d48 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab5190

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

// @f4 0x142be8780
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be8790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be8790

// @f4 0x142be8790
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142be87a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be87a0

// @f4 0x142be87a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be87b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be87b0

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
