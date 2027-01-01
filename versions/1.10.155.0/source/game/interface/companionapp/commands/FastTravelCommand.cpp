#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1409f8550
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409f8560 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f8560

// @f4 0x1409f85a0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409f85b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409f85b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409f85b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409f85b0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1409f85b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1409f85b0** item)
{
    EntryManager1409f85b0* manager = DAT_1458cd0a0;
    Entry1409f85b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409f85b0

// @f4 0x1409f85f0
// FastTravelCommand::FastTravelCommand   fasttravelcommand.cpp:39
namespace f4m_1409f8600 {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned int uiValue;
};
extern void* DAT_142d121b8[];
void PipboyCommand_ctor(Object* apThis);

Object* FastTravelCommand_ctor(Object* apThis)
{
	PipboyCommand_ctor(apThis);
	apThis->pVtable = DAT_142d121b8;
	apThis->uiValue = 0xffffffff;
	return apThis;
}
}   // namespace f4m_1409f8600

// @f4 0x1409f8620
// FastTravelCommand::Init   fasttravelcommand.cpp:46
namespace f4m_1409f8630 {
// src: reasoned name. The record that keeps the computed value at +0x28.
struct ComputedAt28 {
    char unk00[0x28];
    uint32_t value;  // 28
};

void* Json_Value_op_at(void* source, uint32_t index);  // the source's entry
uint32_t Json_Value_asUInt(void* entry);  // the entry's value

// src: reasoned name (one instance of a template). Stores the value of the source's first entry.
void FastTravelCommand_Init(ComputedAt28* record, void* source)
{
    record->value = Json_Value_asUInt(Json_Value_op_at(source, 0));
}
}   // namespace f4m_1409f8630

// @f4 0x1409f8650
// FastTravelCommand::DoValidate   fasttravelcommand.cpp:54
namespace f4m_1409f8660 {
class BSString_140044040;
class FastTravelCommand;
class MemoryManager;
class PipboyCommandResult;
namespace SendHUDMessage { void ShowHUDMessage(char const *, char const *, bool, bool); }
namespace nsPipboyMenu { bool CheckHardcoreFastTravel(unsigned int); }
class BSString_140044040 {
public:
    bool Set(char const *, unsigned __int64);
};
class FastTravelCommand {
public:
    virtual PipboyCommandResult const * DoValidate() const;
};
class MemoryManager {
    friend class FastTravelCommand;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t * DAT_14372f038;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t * pPlayer;

uint64_t FastTravelCommandResult_ctor(uint8_t *, uint32_t, bool, bool, uint8_t *);

bool PlayerCharacter_CanFastTravel(uint8_t *, uint32_t, uint8_t *);

// src: PC_PDB_2019 0x1409f8660
PipboyCommandResult const * FastTravelCommand::DoValidate() const
{
    uint8_t *self = (uint8_t *)this;
    bool v1;
    uint8_t *this_00;
    uint8_t *v2;
    char *v3;
    struct { char *f0; uint32_t f1; } m_s18;

    v2 = (uint8_t *)0x0;
    m_s18.f0 = (char *)0x0;
    m_s18.f1 = 0;
    v1 = nsPipboyMenu::CheckHardcoreFastTravel(*(uint32_t *)(self + 0x28));
    if (!v1) {
        ((BSString_140044040 *)((uint8_t *)&m_s18.f0))->Set((char const *)((char *)(DAT_14372f038)), 0);
    }
    else {
        v1 = PlayerCharacter_CanFastTravel(pPlayer,*(uint32_t *)(self + 0x28), (uint8_t *)&m_s18.f0);
        if (v1) goto LAB_1409f86de;
    }
    v3 = "";
    if (m_s18.f0 != (char *)0x0) {
        v3 = m_s18.f0;
    }
    SendHUDMessage::ShowHUDMessage((char const *)(v3), (char const *)((char *)0x0), true, true);
LAB_1409f86de:
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x28, 0, false)));
    if (this_00 != (uint8_t *)0x0) {
        v2 = (uint8_t *) FastTravelCommandResult_ctor (this_00,*(uint32_t *)(self + 8),v1,v1, (uint8_t *)&m_s18.f0);
    }
    v3 = m_s18.f0;
    if (m_s18.f0 != (char *)0x0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)((uint8_t *)(v3)), false);
    }
    return (PipboyCommandResult const *)(v2);
}
}   // namespace f4m_1409f8660

// @f4 0x1409f88a0
// CheckHardcoreFastTravelCommand::CheckHardcoreFastTravelCommand   fasttravelcommand.cpp:93
namespace f4m_1409f88b0 {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned int uiValue;
};
extern void* DAT_142d121e0[];
void PipboyCommand_ctor(Object* apThis);

Object* CheckHardcoreFastTravelCommand_ctor(Object* apThis)
{
	PipboyCommand_ctor(apThis);
	apThis->pVtable = DAT_142d121e0;
	apThis->uiValue = 0xffffffff;
	return apThis;
}
}   // namespace f4m_1409f88b0

// @f4 0x1409f88d0
// CheckHardcoreFastTravelCommand::Init   fasttravelcommand.cpp:100
namespace f4m_1409f88e0 {
// src: reasoned name. The record that keeps the computed value at +0x28.
struct ComputedAt28 {
    char unk00[0x28];
    uint32_t value;  // 28
};

void* Json_Value_op_at(void* source, uint32_t index);  // the source's entry
uint32_t Json_Value_asUInt(void* entry);  // the entry's value

// src: reasoned name (one instance of a template). Stores the value of the source's first entry.
void CheckHardcoreFastTravelCommand_Init(ComputedAt28* record, void* source)
{
    record->value = Json_Value_asUInt(Json_Value_op_at(source, 0));
}
}   // namespace f4m_1409f88e0

// @f4 0x1409f8a00
// <lambda_b2a66d3b5423d21b088cadf16b4b61c8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409f8a10 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_b2a66d3b_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f8a10

// @f4 0x1409f8a80
// <lambda_1aaebbe98406295d1b1c35717365c778>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409f8a90 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_1aaebbe9_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f8a90

// @f4 0x1409f8b10
// <lambda_bc991f828149007210407b5dfb56dc9c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409f8b20 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_bc991f82_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409f8b20

// @f4 0x1409f8b30
// <lambda_bc991f828149007210407b5dfb56dc9c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409f8b40 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_bc991f82(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409f8b40

// @f4 0x1409f8b80
// <lambda_c4d82778b4ea522e4032ff6731c34b9e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409f8b90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c4d82778_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409f8b90

// @f4 0x1409f8bd0
// <lambda_c4d82778b4ea522e4032ff6731c34b9e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409f8be0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c4d82778(ManagedObject* const& object)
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
}   // namespace f4m_1409f8be0

// @f4 0x1409f8c50
// CheckHardcoreFastTravelCommand::`scalar deleting destructor'
namespace f4m_1409f8c60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PipboyCommand_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CheckHardcoreFastTravelCommand_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PipboyCommand_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1409f8c60

// @f4 0x1409f8cb0
// FastTravelCommand::`scalar deleting destructor'
namespace f4m_1409f8cc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PipboyCommand_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* FastTravelCommand_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PipboyCommand_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1409f8cc0

// @f4 0x142a75f70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a75f80 {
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
}   // namespace f4m_142a75f80

// @f4 0x142a75fa0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a75fb0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a75fb0

// @f4 0x142a75fb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a75fc0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a75fc0

// @f4 0x142a75fc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a75fd0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a75fd0

// @f4 0x142a75fd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a75fe0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a75fe0

// @f4 0x142a75fe0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a75ff0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a75ff0

// @f4 0x142a76000
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a76010 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a76010

// @f4 0x142a76020
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a76030 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a76030

// @f4 0x142a76030
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a76040 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a76040

// @f4 0x142a76050
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a76060 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a76060

// @f4 0x142a76070
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a76080 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a76080

// @f4 0x142a76090
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a760a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a760a0

// @f4 0x142a760b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a760c0 {
// Fills a three-float global (x, y, z) with one value from another global.
// src: reasoned name unknown; kept as the placeholder.

extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5fb24;
extern float DAT_145a5fb28;

void bhkConvert_init_vBS2HkScaleSC()
{
    float value = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = value;
    DAT_145a5fb24 = value;
    DAT_145a5fb28 = value;
}
}   // namespace f4m_142a760c0

// @f4 0x142a760e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a760f0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5fb14;
extern float DAT_145a5fb18;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5fb14 = fHk2BSScaleSC;
	DAT_145a5fb18 = fHk2BSScaleSC;
}
}   // namespace f4m_142a760f0

// @f4 0x142bc7300
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc7310 {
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
}   // namespace f4m_142bc7310

// @f4 0x142bc7360
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc7370 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc7370

// @f4 0x142bc7370
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc7380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc7380

// @f4 0x142bc7380
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc7390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc7390
