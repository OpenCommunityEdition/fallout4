#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x140c62780
// LockEffect::LockEffect   lockeffect.cpp:49
namespace f4m_140c62790 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d2fed8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* LockEffect_ctor();
};
// Base class constructor.
void ActiveEffect_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::LockEffect_ctor()
{
    ActiveEffect_ctor(this);
    vftable = DAT_142d2fed8;
    return this;
}
}   // namespace f4m_140c62790

// @f4 0x140c627b0
// LockEffect::Instantiate   lockeffect.cpp:84
namespace f4m_140c627c0 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d2fed8[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ActiveEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct _140c627c0_Tls {
    uint32_t prev;
    _140c627c0_Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~_140c627c0_Tls() { etMemContextS = prev; }
};

struct _140c627c0_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c627c0(void* a, void* b, void* c) {
    _140c627c0_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c627c0_Obj* obj = (_140c627c0_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x98, 0, false);
    if (obj) {
        ActiveEffect_ctor(obj, a, b, c);
        obj->vtbl = DAT_142d2fed8;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c627c0

// @f4 0x140c62870
// LockEffect::Start   lockeffect.cpp:55
namespace f4m_140c62880 {
struct Lock{char level;unsigned char field01;unsigned short field02;unsigned field04;void* field08;unsigned char flags;void REFR_LOCK_SetLocked(bool);};struct Parent{Lock* TESObjectREFR_GetLock();Lock* TESObjectREFR_AddLock();void TESObjectREFR_AddLockChange();};struct Target{virtual void v0();virtual void v1();virtual Parent* GetParent();virtual bool IsActor();};struct Effect{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Target* target;void ActiveEffect_Dispel(bool);float ActiveEffect_GetMagnitude();void LockEffect_Start();};void Effect::LockEffect_Start(){Parent* parent=target->GetParent();if(!parent || target->IsActor())return;Lock* lock=parent->TESObjectREFR_GetLock();if(lock && (!(lock->flags&2)||(lock->flags&1))){ActiveEffect_Dispel(false);return;}lock=parent->TESObjectREFR_AddLock();lock->level=(char)ActiveEffect_GetMagnitude();lock->field08=0;lock->flags=2;lock->REFR_LOCK_SetLocked(true);parent->TESObjectREFR_AddLockChange();}
}   // namespace f4m_140c62880

// @f4 0x140c62920
// `anonymous namespace'::CheckLockEffectTarget   lockeffect.cpp:35
namespace f4m_140c62930 {
class MagicTarget
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void* Unknown02();
    virtual bool Unknown03();
};

struct CheckTargetArgs
{
    MagicTarget* pTarget;   // 0x00
    char pad008[0x28];
};

extern "C" bool TESObjectREFR_IsReferenceFormType(int a1);

// src: PC_PDB_2019 0x140c62930
bool CheckLockEffectTarget_f(CheckTargetArgs& arArgs)
{
    if (arArgs.pTarget->Unknown02() != NULL && !arArgs.pTarget->Unknown03())
    {
        if (TESObjectREFR_IsReferenceFormType(0x20) || TESObjectREFR_IsReferenceFormType(0x1f))
            return true;
    }
    return false;
}
}   // namespace f4m_140c62930

// @f4 0x140c62990
// <lambda_74a8fd3a645f80cd3da36aa0539ca2d4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c629a0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_74a8fd3a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c629a0

// @f4 0x140c62a10
// <lambda_b467c4de0eaeb9e6e7dca45f7c370a55>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c62a20 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b467c4de_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c62a20

// @f4 0x140c62aa0
// <lambda_ff45460a7b1244b90fd0c8478b2569cd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c62ab0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c62ab0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c62ab0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c62ab0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c62ab0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_ff45460a_op_call(void* context, Entry140c62ab0** item)
{
    EntryManager140c62ab0* manager = DAT_1438ccfd0;
    Entry140c62ab0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c62ab0

// @f4 0x140c62af0
// <lambda_ff45460a7b1244b90fd0c8478b2569cd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c62b00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ff45460a(ManagedObject* const& object)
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
}   // namespace f4m_140c62b00

// @f4 0x140c62b70
// <lambda_5dabd6a3d580907a8252d25e6721fab1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c62b80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5dabd6a3_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c62b80

// @f4 0x140c62b90
// <lambda_5dabd6a3d580907a8252d25e6721fab1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c62ba0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_5dabd6a3(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c62ba0

// @f4 0x140c62bf0
// LockEffect::`scalar deleting destructor'
namespace f4m_140c62c00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class LockEffect;

void ActiveEffect_dtor(LockEffect* object);  // LockEffect's destructor

// src: RTTI (slot 0 of LockEffect's vtable, .?AVLockEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LockEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c62c00

// @f4 0x142a968f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a96900 {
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
}   // namespace f4m_142a96900

// @f4 0x142a96920
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a96930 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a96930

// @f4 0x142a96930
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a96940 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a96940

// @f4 0x142a96940
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a96950 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a96950

// @f4 0x142a96950
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a96960 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a96960

// @f4 0x142a96960
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a96970 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a96970

// @f4 0x142a96970
// `anonymous namespace'::`dynamic initializer for 'lockRegistrar''   lockeffect.cpp:41
namespace f4m_142a96980 {
extern unsigned char DAT_145a6a4e8[];

void LockEffect_Instantiate();
void CheckLockEffectTarget_f();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_lockRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a4e8, 15, LockEffect_Instantiate, 0, CheckLockEffectTarget_f);
}
}   // namespace f4m_142a96980

// @f4 0x142bd53d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd53e0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd53e0

// @f4 0x142bd5430
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd5440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd5440

// @f4 0x142bd5440
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd5450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd5450

// @f4 0x142bd5450
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd5460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd5460
