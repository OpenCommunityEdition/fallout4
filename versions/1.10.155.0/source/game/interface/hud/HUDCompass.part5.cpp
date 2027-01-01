#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <type_traits>

// @f4 0x140a1b6b0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a1b6c0 {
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
}   // namespace f4m_140a1b6c0

// @f4 0x140a1b700
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a1b710 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a1b710 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a1b710 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a1b710* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140a1b710* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140a1b710** item)
{
    EntryManager140a1b710* manager = DAT_1458cd0a0;
    Entry140a1b710* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a1b710

// @f4 0x140a1bce0
// HUDCompassBase::UpdateDisplayObject   hudcompass.cpp:251
namespace f4m_140a1bcf0 {
void HUDCompassBase_ProcessCompassMarkerFunctor(void*);
void HUDComponentBase_UpdateDisplayObject(void*);

void HUDCompassBase_UpdateDisplayObject(void* apArg1)
{
    HUDCompassBase_ProcessCompassMarkerFunctor(apArg1);
    HUDComponentBase_UpdateDisplayObject(apArg1);
}
}   // namespace f4m_140a1bcf0

// @f4 0x140a1bd10
// HUDCompassBase::SetColor   hudcompass.cpp:91
namespace f4m_140a1bd20 {
struct Widget_140a1bd20;
void HUDCompassMarkerBase_SetCompassMarkerColor(Widget_140a1bd20* widget);

struct WidgetArray_140a1bd20
{
    Widget_140a1bd20** data;    // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Widget_140a1bd20** begin() { return size == 0 ? 0 : data; }
    Widget_140a1bd20** end() { return size == 0 ? 0 : data + size; }
};

struct Compass_140a1bd20
{
    uint8_t pad000[0x3b8];
    WidgetArray_140a1bd20 markers;      // 0x3b8
    uint8_t pad3d0[0x530 - 0x3d0];
    WidgetArray_140a1bd20 locations;    // 0x530
    WidgetArray_140a1bd20 quests;       // 0x548

    void HUDCompassBase_SetColor();
};

void Compass_140a1bd20::HUDCompassBase_SetColor()
{
    Widget_140a1bd20** it = markers.begin();
    Widget_140a1bd20** last = markers.end();
    for (; it != last; ++it)
        HUDCompassMarkerBase_SetCompassMarkerColor(*it);
    it = locations.begin();
    last = locations.end();
    for (; it != last; ++it)
        HUDCompassMarkerBase_SetCompassMarkerColor(*it);
    it = quests.begin();
    last = quests.end();
    for (; it != last; ++it)
        HUDCompassMarkerBase_SetCompassMarkerColor(*it);
}
}   // namespace f4m_140a1bd20

// @f4 0x140a1c8d0
// HUDCompassBase::UpdateCompassDirection   hudcompass.cpp:232
namespace f4m_140a1c8e0 {
struct Settings_140a1c8e0
{
    char pad00[0x194];
    float value;                // 0x194
};

struct Manager_140a1c8e0
{
    char pad00[0xb8];
    void* object;               // 0xb8
};

struct Child_140a1c8e0;

extern Settings_140a1c8e0* DAT_1458ceb28;
extern Manager_140a1c8e0* pPlayer;
extern float HUDCompassBase_CompassViewAngle_SC;

float TESObjectCELL_GetNorthRotation(void* object) throw();
void HUDCompassMarkerBase_UpdateCompassMarkerDisplay(Child_140a1c8e0* child, float a, float b, float c) throw();

class Owner_140a1c8e0
{
public:
    void HUDCompassBase_UpdateCompassDirection();

    char pad00[0x548];
    Child_140a1c8e0** children;     // 0x548
    uint32_t capacity;              // 0x550
    uint32_t pad554;
    uint32_t count;                 // 0x558
    uint32_t pad55c;
    float start;                    // 0x560
    float elapsed;                  // 0x564

    Child_140a1c8e0** begin() { return count == 0 ? 0 : children; }
    Child_140a1c8e0** end() { return count == 0 ? 0 : children + count; }
};

void Owner_140a1c8e0::HUDCompassBase_UpdateCompassDirection()
{
    elapsed = DAT_1458ceb28->value;
    void* object = pPlayer->object;
    if (object)
        elapsed += TESObjectCELL_GetNorthRotation(object);
    Child_140a1c8e0** it = begin();
    Child_140a1c8e0** last = end();
    for (; it != last; ++it)
        HUDCompassMarkerBase_UpdateCompassMarkerDisplay(*it, start, elapsed, HUDCompassBase_CompassViewAngle_SC);
}
}   // namespace f4m_140a1c8e0

// @f4 0x140a1cac0
// HUDCompass::CanBeVisible   hudcompass.cpp:226
namespace f4m_140a1cad0 {
// addr: 0x140a1cad0
// src: public symbol name, PC_PDB_2019 0x140a1cad0
// HUDCompass::CanBeVisible; the base visibility test is HUDComponentBase::Impl_IsVisible.

extern bool DAT_14375f3c0;             // compass display setting
class UI_140a1cad0
{
public:
    bool UI_IsMenuVisible(const void* menuName); // UI::IsMenuVisible
};

extern UI_140a1cad0* DAT_1458d0898; // UI singleton instance

class HUDCompass_140a1cad0
{
public:
    bool HUDCompass_CanBeVisible();

    char base[0x570];
    bool showingLongSubtitle;           // optional value payload
    bool showingLongSubtitleSet;        // optional value presence flag
    char pad[2];
    BSSpinLock dataLock;
    char pad2[4];
    bool testWhetherSitWaitIsVisible;
};

bool HUDComponentBase_CanBeVisible(HUDCompass_140a1cad0* self);     // HUDComponentBase::Impl_IsVisible
const void* InterfaceStrings_QSitWaitMenu();                        // InterfaceStrings::QSitWaitMenu

// Reads the long subtitle state under the data lock; expanded in place in the caller.
static inline bool IsHiddenByLongSubtitle(HUDCompass_140a1cad0* self)
{
    BSAutoLock<BSSpinLock> locker(self->dataLock);
    bool hidden = false;
    if (self->showingLongSubtitleSet)
    {
        hidden = self->showingLongSubtitle == true;
    }
    return hidden;
}

// Asks the UI whether the sit and wait menu is open; expanded in place in the caller.
static inline bool IsSitWaitMenuVisible()
{
    UI_140a1cad0* ui = DAT_1458d0898;
    return ui->UI_IsMenuVisible(InterfaceStrings_QSitWaitMenu());
}

bool HUDCompass_140a1cad0::HUDCompass_CanBeVisible()
{
    return HUDComponentBase_CanBeVisible(this) && DAT_14375f3c0 && !IsHiddenByLongSubtitle(this)
        && (!testWhetherSitWaitIsVisible || !IsSitWaitMenuVisible());
}
}   // namespace f4m_140a1cad0

// @f4 0x140a1cb90
// HUDCompass::SetColor   hudcompass.cpp:85
namespace f4m_140a1cba0 {
// src: reasoned name. The fields this function touches.
struct Record_140a1cba0 {
    char unk0[0xf8];
    void* part;  // f8
};

extern float DAT_142c48d60;  // the value passed

void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(void* part, uint32_t mode, float value);  // sets the part
void HUDCompassBase_SetColor(Record_140a1cba0* record);  // the follow-up

// src: reasoned name. Sets the part at +0xf8 (mode 2, DAT_142c48d60), then runs 0x140a1bd20.
void HUDCompass_SetColor(Record_140a1cba0* record)
{
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(&record->part, 2, DAT_142c48d60);
    HUDCompassBase_SetColor(record);
}
}   // namespace f4m_140a1cba0

// @f4 0x140a1cbd0
// HUDCompass::UpdateHUDMode   hudcompass.cpp:220
namespace f4m_140a1cbe0 {
struct CompassMarkerList {
    BSTArrayHeapAllocator entries;
    BSTArrayBase count;
};

struct CompassMarker {
    void* identity;
};

struct CompassView {
    char base[0x580];
    bool hasCurrentMarker;
};

extern void HUDComponentBase_UpdateHUDMode(CompassView*, CompassMarkerList*);
extern const CompassMarker* HUDMode_QSitWaitMode();

void HUDCompass_UpdateHUDMode(CompassView* compass, CompassMarkerList* markers)
{
    HUDComponentBase_UpdateHUDMode(compass, markers);
    const CompassMarker* current = HUDMode_QSitWaitMode();

    const uint32_t missing = UINT32_MAX;
    uint32_t found = missing;
    for (uint32_t index = 0; index < markers->count.size && found == missing; ++index) {
        void* const* entries = static_cast<void* const*>(markers->entries.data);
        if (entries[index] == current->identity)
            found = index;
    }

    compass->hasCurrentMarker = found != missing;
}
}   // namespace f4m_140a1cbe0

// @f4 0x140a1cc40
// PowerArmorHUDCompass::PowerArmorHUDCompass   hudcompass.cpp:53
namespace f4m_140a1cc50 {
extern uint8_t DAT_142d14598[];
extern uint8_t DAT_142d145e8[];
uint64_t nsHUDModes_QPowerArmorGeometryModesA();
void HUDCompassBase_ctor(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSGFxDisplayObjectScopedUpdate_ctor(uint64_t, uint64_t);
void BSGFxDisplayObjectScopedUpdate_SetVisible(uint64_t, uint64_t);
void BSGFxDisplayObjectScopedUpdate_dtor(uint64_t);

uint64_t * PowerArmorHUDCompass_ctor(uint64_t *argument1,uint64_t argument2,uint64_t argument3)

{
  uint64_t value1;
  uint8_t value2 [464];
  
  value1 = nsHUDModes_QPowerArmorGeometryModesA();
  HUDCompassBase_ctor((uint64_t)(argument1),(uint64_t)(argument2),(uint64_t)(argument3),(uint64_t)(value1));
  *argument1 = (uint64_t)DAT_142d14598;
  argument1[10] = (uint64_t)DAT_142d145e8;
  value1 = BSGFxDisplayObjectScopedUpdate_ctor((uint64_t)(value2),(uint64_t)(argument1 + 0x1f));
  BSGFxDisplayObjectScopedUpdate_SetVisible((uint64_t)(value1),(uint64_t)(0));
  BSGFxDisplayObjectScopedUpdate_dtor((uint64_t)(value2));
  value1 = BSGFxDisplayObjectScopedUpdate_ctor((uint64_t)(value2),(uint64_t)(argument1 + 0x35));
  BSGFxDisplayObjectScopedUpdate_SetVisible((uint64_t)(value1),(uint64_t)(0));
  BSGFxDisplayObjectScopedUpdate_dtor((uint64_t)(value2));
  return argument1;
}
}   // namespace f4m_140a1cc50

// @f4 0x140a1cd00
// <lambda_212e8c87d70e50da7124f9ddb08e90d4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a1cd10 {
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

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_212e8c87_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a1cd10

// @f4 0x140a1cd80
// <lambda_ff1036ee287663daaa4a18b0cfcae1d2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a1cd90 {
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

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_ff1036ee_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a1cd90

// @f4 0x140a1ce10
// <lambda_7227d76967c8722b845af25fd62c7fba>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a1ce20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7227d769_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a1ce20

// @f4 0x140a1ce60
// <lambda_7227d76967c8722b845af25fd62c7fba>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a1ce70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7227d769(ManagedObject* const& object)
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
}   // namespace f4m_140a1ce70

// @f4 0x140a1cee0
// <lambda_df9ed1e293bc8a1492bdbbb944abff42>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a1cef0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_df9ed1e2_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a1cef0

// @f4 0x140a1cf00
// <lambda_df9ed1e293bc8a1492bdbbb944abff42>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a1cf10 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_df9ed1e2(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a1cf10

// @f4 0x140a1cf90
// <lambda_5a2c7178788e68d1ef5562cad698a712>::operator()   hudcompass.cpp:109
namespace f4m_140a1cfa0 {
// src: engine handle-resolution pattern (resolve a subobject handle, cache pointer, report result)
bool HUDMarkerData_IsMatchFor(char* object, void* value);

struct FUN_140a1cfa0_Context {
    void*   target;    // +0x00
    char**  outPtr;    // +0x08
    bool*   outFlag;   // +0x10
};

bool lambda_5a2c7178_op_call(FUN_140a1cfa0_Context* ctx, char** handle, bool* found)
{
    if (HUDMarkerData_IsMatchFor(*handle + 0xb8, ctx->target))
    {
        *ctx->outPtr = *handle;
        *found = true;
        *ctx->outFlag = true;
    }
    return !*found;
}
}   // namespace f4m_140a1cfa0

// @f4 0x140a1d290
// BSTArray<HUDCompassMarker *,BSScrapArrayAllocator>::ConditionalRemove<<lambda_5a2c7178788e68d1ef5562cad698a712> >   bstarray.h:614
namespace f4m_140a1d2a0 {
extern "C" {
bool __fastcall HUDMarkerData_IsMatchFor(void* fieldB8, void* target);
}

struct Item_140a1d2a0 {
    uint8_t pad00[0xb8];
    uint8_t fieldB8[8];
};

struct Ctx_140a1d2a0 {
    void* target;
    Item_140a1d2a0** foundPtrOut;
    bool* foundBoolOut;
};

struct Array_140a1d2a0 {
    uint64_t pad00;
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    Item_140a1d2a0** Data() const { return static_cast<Item_140a1d2a0**>(alloc.data); }

    Item_140a1d2a0** RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = base.size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        base.MoveItems(alloc.data, idx, base.size - count, count, sizeof(Item_140a1d2a0*));
        if (--base.size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    Item_140a1d2a0** RemoveOrderedAt(uint32_t idx) {
        if (base.size == 1) {
            if (alloc.data) {
                base.size = 0;
                return 0;
            }
        } else {
            base.MoveItems(alloc.data, idx, idx + 1, base.size - idx - 1, sizeof(Item_140a1d2a0*));
            --base.size;
        }
        if (base.size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(Ctx_140a1d2a0* ctx, bool fastRemove);
};

struct EndIter_140a1d2a0 {
    Item_140a1d2a0** ptr;
    EndIter_140a1d2a0(const Array_140a1d2a0* arr)
        : ptr(!arr->base.size ? 0 : (arr->Data() + arr->base.size)) {}
    ~EndIter_140a1d2a0() {}
};

// Iterates array elements, outputs and removes the first matching entry.
// src: PC_PDB_2019 0x140a1d2a0
void Array_140a1d2a0::ForEachRemovable(Ctx_140a1d2a0* ctx, bool fastRemove) {
    Item_140a1d2a0** it;
    if (base.size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter_140a1d2a0(this).ptr && result == 1) {
        bool removeItem = false;
        if (HUDMarkerData_IsMatchFor((*it)->fieldB8, ctx->target)) {
            *ctx->foundPtrOut = *it;
            removeItem = true;
            *ctx->foundBoolOut = true;
        }
        result = !removeItem;
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_140a1d2a0

// @f4 0x140a1d590
// HUDDataModel::CopyOutHUDMarkerData<BSTObjectArena<HUDMarkerData,BSTObjectArenaScrapAlloc,48> >   huddatamodel.h:175
namespace f4m_140a1d5a0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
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

    BSSpinLock* lock;
};

// src: reasoned name. An object with a spin lock at +0x1398 and the part worked on under it at +0x1340.
struct LockedWorkOwner_1398_1340 {
    char unk000[0x1340];
    char part[8];  // 1340
    char unk1348[0x50];
    BSSpinLock lock;  // 1398
};

void BSTObjectArena_CopyTo(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x140a1d620 on the part at +0x1340 with the argument while
// holding the object's lock.
void HUDDataModel_CopyOutHUDMarkerData(LockedWorkOwner_1398_1340* owner, void* argument)
{
    BSAutoSpinLock locker(&owner->lock);
    BSTObjectArena_CopyTo(owner->part, argument);
}
}   // namespace f4m_140a1d5a0

// @f4 0x140a1da90
// nsFlashCompass::FindFirstMatchAndRemove<BSScrapArray<HUDCompassMarker *>,HUDMarkerData>   hudcompass.cpp:106
namespace f4m_140a1daa0 {
// src: reasoned name. What the walk is given: two values and where to record a find.
struct FindContext {
    void* first;   // 00
    void* second;  // 08
    bool* found;   // 10
};

void BSTArray_ConditionalRemove(void* owner, FindContext* context, bool deep);  // the walk

// src: reasoned name. Whether the walk finds a match for the two values.
bool nsFlashCompass_FindFirstMatchAndRemove(void* owner, void* first, void* second)
{
    bool found = false;
    FindContext context = {first, second, &found};
    BSTArray_ConditionalRemove(owner, &context, true);
    return found;
}
}   // namespace f4m_140a1daa0

// @f4 0x140a1e6e0
// BSScrapArray<HUDCompassMarker *>::~BSScrapArray<HUDCompassMarker *>
namespace f4m_140a1e6f0 {
struct HUDCompassMarker;  // HUDCompassMarker
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<HUDCompassMarker*, BSScrapArrayAllocator>
struct HUDCompassMarkerPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void HUDCompassMarkerPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140a1e6f0

// @f4 0x140a1e710
// BSScrapArray<HUDMarkerData const *>::~BSScrapArray<HUDMarkerData const *>
namespace f4m_140a1e720 {
struct HUDMarkerData;  // HUDMarkerData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<HUDMarkerData*, BSScrapArrayAllocator>
struct HUDMarkerDataPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void HUDMarkerDataPtrArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140a1e720

// @f4 0x140a1ed70
// HUDCompass::~HUDCompass
namespace f4m_140a1ed80 {
// Destructor of a record holding a value event sink for ShowingLongSubtitleEvent (+0x568) after another part (+0, destroyed by
// HUDCompassBase_dtor). The sink unregisters from the global ShowingLongSubtitleEvent source (DAT_145a60a38, sink list at +0x10,
// BSTEventSource_UnregisterSink) and drops its stored value. Record name unknown.
// src: RTTI (BSTEventSink<ShowingLongSubtitleEvent>, BSTValueEventSink<ShowingLongSubtitleEvent>)

// src: RTTI (ShowingLongSubtitleEvent)
class ShowingLongSubtitleEvent
{
public:
    bool showing;
};

struct EventSource140a1ed80
{
    char unk00[0x10];
    char sinks[8];   // 10
};

extern EventSource140a1ed80* DAT_145a60a38;   // the ShowingLongSubtitleEvent source
void BSTEventSource_UnregisterSink(void* sinks, void* sink) throw();   // removes a sink

// src: RTTI (BSTEventSink<T>)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// src: modding community (BSTOptional<T>)
template <class T>
struct BSTOptional
{
    ~BSTOptional()
    {
        if (hasValue)
            hasValue = false;
    }

    T value;
    bool hasValue;
};

// src: RTTI (BSTValueEventSink<T>)
template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
    virtual ~BSTValueEventSink()
    {
        EventSource140a1ed80* source = DAT_145a60a38;
        if (source)
            BSTEventSource_UnregisterSink(source->sinks, this);
    }
    virtual int ProcessEvent(const T& event, void* source);

    BSTOptional<T> optionalValue;   // 08
};

struct FirstPart140a1ed80
{
    ~FirstPart140a1ed80() throw() { HUDCompassBase_dtor(); }
    void HUDCompassBase_dtor() throw();

    char unk00[0x568];
};

struct Record140a1ed80
{
    ~Record140a1ed80();

    FirstPart140a1ed80 first;                        // 00
    BSTValueEventSink<ShowingLongSubtitleEvent> subtitleSink;   // 568
};

Record140a1ed80::~Record140a1ed80()
{
}
}   // namespace f4m_140a1ed80

// @f4 0x140a1ede0
// HUDCompassBase::~HUDCompassBase
namespace f4m_140a1edf0 {
// src: reasoned name. The object being torn down, seen as the members its destructor visits.
struct MemberChain_140a1edf0 {
    char unk0[0xf8];  // 0
    char partf8[8];    // f8
    char unk100[0xa8];  // 100
    char part1a8[8];    // 1a8
    char unk1b0[0xa8];  // 1b0
    char part258[8];    // 258
    char unk260[0xa8];  // 260
    char part308[8];    // 308
    char unk310[0xa8];  // 310
    char part3b8[8];    // 3b8
    char unk3c0[0x10];  // 3c0
    char part3d0[8];    // 3d0
    char unk3d8[0xa8];  // 3d8
    char part480[8];    // 480
    char unk488[0xa8];  // 488
    char part530[8];    // 530
    char unk538[0x10];  // 538
    char part548[8];    // 548
};

void BSTArray_dtor_5(void* part);  // destroys one member
void BSTArray_dtor_6(void* part);  // destroys one member
void BSGFxShaderFXTarget_dtor(void* part);  // destroys one member
void HUDComponentBase_dtor(MemberChain_140a1edf0* object);  // the rest of the teardown (base part)

// src: reasoned name (a destructor body, written out as a free function). Destroys the members in reverse order
// of declaration, then runs the base part's teardown.
void HUDCompassBase_dtor(MemberChain_140a1edf0* object)
{
    BSTArray_dtor_5(object->part548);
    BSTArray_dtor_6(object->part530);
    BSGFxShaderFXTarget_dtor(object->part480);
    BSGFxShaderFXTarget_dtor(object->part3d0);
    BSTArray_dtor_6(object->part3b8);
    BSGFxShaderFXTarget_dtor(object->part308);
    BSGFxShaderFXTarget_dtor(object->part258);
    BSGFxShaderFXTarget_dtor(object->part1a8);
    BSGFxShaderFXTarget_dtor(object->partf8);
    HUDComponentBase_dtor(object);
}
}   // namespace f4m_140a1edf0

// @f4 0x140a1f3d0
// HUDCompass::`scalar deleting destructor'
namespace f4m_140a1f3e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDCompass_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDCompass_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDCompass_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a1f3e0

// @f4 0x140a1f430
// HUDCompassBase::`scalar deleting destructor'
namespace f4m_140a1f440 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDCompassBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDCompassBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDCompassBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a1f440

// @f4 0x140a1f490
// PowerArmorHUDCompass::`scalar deleting destructor'
namespace f4m_140a1f4a0 {
struct Node;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void HUDCompassBase_dtor(Node* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

Node* PowerArmorHUDCompass_scalar_deleting_destructor(Node* node, uint32_t deletionFlags)
{
    HUDCompassBase_dtor(node);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
    }
    return node;
}
}   // namespace f4m_140a1f4a0

// @f4 0x140a1fc10
// BSTObjectArena<HUDMarkerData,BSTObjectArenaScrapAlloc,48>::ClearFront   bstobjectarena.h:346
namespace f4m_140a1fc20 {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaScrapAlloc_Deallocate(void* block);

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// class key unknown (no RTTI)
class HUDMarkerData {
public:
    uint8_t bytes[0x38];  // src: reasoned (the page holds 48 items)
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<HUDMarkerData*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePage) {
            BSTObjectArenaScrapAlloc_Deallocate(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace f4m_140a1fc20

// @f4 0x140a1fe50
// BSTValueEventSink<ShowingLongSubtitleEvent>::HasValueAndValueIs   bstvalueevent.h:224
namespace f4m_140a1fe60 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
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

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool BSTValueEventSink_HasValueAndValueIs(ValueEventSinkFields<uint8_t>* sink, const uint8_t* value)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *value;
    }
    return same;
}
}   // namespace f4m_140a1fe60

// @f4 0x142a787d0
// `dynamic initializer for 'HUDCompassBase::CompassViewAngle_SC''   hudcompass.cpp:32
namespace f4m_142a787e0 {
extern float DEG_1_f;
extern float DAT_142c66c1c;
extern float HUDCompassBase_CompassViewAngle_SC;

void init_CompassViewAngle_SC()
{
	HUDCompassBase_CompassViewAngle_SC = DAT_142c66c1c * DEG_1_f;
}
}   // namespace f4m_142a787e0

// @f4 0x142a787f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a78800 {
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
}   // namespace f4m_142a78800

// @f4 0x142a78820
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a78830 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a78830

// @f4 0x142a78830
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a78840 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a78840()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a78840

// @f4 0x142a78880
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a78890 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a78890

// @f4 0x142a78890
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a788a0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a788a0

// @f4 0x142a788a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a788b0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a788b0

// @f4 0x142a788b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a788c0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_4;

void init_MaxKeyValue_4()
{
    atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a788c0

// @f4 0x142a788c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a788d0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_5;

void init_MaxKeyValue_5()
{
    atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a788d0

// @f4 0x142a78970
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a78980 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a78980

// @f4 0x142a78a40
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a78a50 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a78a50

// @f4 0x142a78a60
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a78a70 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a78a70

// @f4 0x142a78a80
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a78a90 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a78a90

// @f4 0x142a78aa0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a78ab0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a78ab0

// @f4 0x142a78ac0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a78ad0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a60a24;
extern float DAT_145a60a28;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a60a24 = fBS2HkScaleSC_f;
	DAT_145a60a28 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a78ad0

// @f4 0x142a78af0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a78b00 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a60a14;
extern float DAT_145a60a18;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a60a14 = fHk2BSScaleSC;
	DAT_145a60a18 = fHk2BSScaleSC;
}
}   // namespace f4m_142a78b00

// @f4 0x142bc8180
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc8190 {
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
void DestroyNiPtrArray_142bc8190() {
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
}   // namespace f4m_142bc8190

// @f4 0x142bc81e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc81f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc81f0

// @f4 0x142bc81f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bc8200 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bc8200

// @f4 0x142bc8200
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc8210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bc8210

// @f4 0x142bc8210
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bc8220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bc8220

// @f4 0x142bc8220
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc8230 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bc8230
