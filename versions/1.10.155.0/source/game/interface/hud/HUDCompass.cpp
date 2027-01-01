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

// @f4 0x140a1cff0
// BSTArray<BSGFxShaderFXTarget *,BSTArrayHeapAllocator>::Add<HUDCompassDirectionMarker *>   bstarray.inl:629
namespace f4m_140a1d000 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140a1d000 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add(PointerArray_140a1d000* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140a1d000

// @f4 0x140a1d050
// BSTArray<std::unique_ptr<HUDCompassDirectionMarker,std::default_delete<HUDCompassDirectionMarker> >,BSTArrayHeapAllocator>::Add<HUDCompassDirectionMarker *>   bstarray.inl:629
namespace f4m_140a1d060 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140a1d060 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_2(PointerArray_140a1d060* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140a1d060

// @f4 0x140a1d0b0
// BSTArray<BSGFxShaderFXTarget *,BSTArrayHeapAllocator>::Add<HUDCompassMarker *>   bstarray.inl:629
namespace f4m_140a1d0c0 {
struct ArrayEntry;
extern const void* const DAT_142c4a948[];

struct EntryArray;
struct ArrayAllocatorCall
{
    const void* const* vtable;
    EntryArray* array;
};

struct ArrayCount
{
    uint32_t value;
};

uint32_t BSTArrayBase_AddUninitialized(ArrayCount* count, ArrayAllocatorCall* allocator, uint32_t capacity, uint32_t stride);

struct EntryArray
{
    ArrayEntry** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    ArrayCount count;

    uint32_t BSTArray_Add_3(ArrayEntry* entry);
};

uint32_t EntryArray::BSTArray_Add_3(ArrayEntry* entry)
{
    ArrayAllocatorCall allocator = { DAT_142c4a948, this };
    uint32_t index = BSTArrayBase_AddUninitialized(&count, &allocator, capacity, sizeof(*entries));
    if (index != uint32_t(-1))
    {
        ArrayEntry** slot = entries + index;
        if (slot)
            *slot = entry;
    }
    return index;
}
}   // namespace f4m_140a1d0c0

// @f4 0x140a1d110
// BSTArray<std::unique_ptr<HUDCompassMarker,std::default_delete<HUDCompassMarker> >,BSTArrayHeapAllocator>::Add<HUDCompassMarker *>   bstarray.inl:629
namespace f4m_140a1d120 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_4(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140a1d120

// @f4 0x140a1d170
// BSTArray<HUDMarkerData const *,BSScrapArrayAllocator>::Add<HUDMarkerData *>   bstarray.inl:629
namespace f4m_140a1d180 {
// BSTArray<T*, BSScrapArrayAllocator>::push_back: appends one pointer to a scrap-heap array, returns its index.

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

uint32_t BSTArray_Add_5(ScrapArray<void*>* array, void* item)
{
    return array->push_back(item);
}
}   // namespace f4m_140a1d180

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

// @f4 0x140a1d610
// BSTObjectArena<HUDMarkerData,BSTObjectArenaHeapAlloc,48>::CopyTo<BSTObjectArenaScrapAlloc,48>   bstobjectarena.h:299
namespace f4m_140a1d620 {
struct CompassEntry {
  unsigned id;
  float position[3];
  void *reference;
  float values[3];
  unsigned kind;
  unsigned attributes[3];
  unsigned char flags[2];

  CompassEntry(const CompassEntry &other) {
    id = other.id;
    position[0] = other.position[0];
    position[1] = other.position[1];
    position[2] = other.position[2];
    reference = other.reference;
    values[0] = other.values[0];
    values[1] = other.values[1];
    values[2] = other.values[2];
    kind = other.kind;
    attributes[0] = other.attributes[0];
    attributes[1] = other.attributes[1];
    attributes[2] = other.attributes[2];
    flags[0] = other.flags[0];
    flags[1] = other.flags[1];
  }
};

struct MarkerBlock {
  CompassEntry entries[48];
  MarkerBlock *next;
};

struct MarkerIterator {
  CompassEntry *entry;
  MarkerBlock *block;
  MarkerIterator(CompassEntry *p, MarkerBlock *b) : entry(p), block(b) {}
  void advance() {
    if (++entry >= block->entries + 48) {
      block = block->next;
      if (block)
        entry = block->entries;
    }
  }
};

struct MarkerAllocator {
  void *heap;
};
struct EmptyAllocator {};
template <class Allocator> struct BlockQueue : Allocator {
  MarkerBlock *head, **tailLink, *tail, *freeBlocks;
  CompassEntry *write, *read;
  unsigned count;

  void recycle() {
    MarkerBlock *next = head->next;
    if (head == tail) {
      write = 0;
      read = 0;
      tailLink = &head;
      tail = 0;
    } else {
      read = next->entries;
    }
    head->next = freeBlocks;
    MarkerBlock *old = head;
    head = next;
    freeBlocks = old;
  }

  MarkerIterator end() const {
    CompassEntry *limit = write;
    if (tail && limit >= tail->entries + 48 && tail->next)
      limit = tail->next->entries;
    return MarkerIterator(limit, 0);
  }

  MarkerIterator begin() const {
    return read == write ? end() : MarkerIterator(head ? read : 0, head);
  }
};

extern MarkerBlock *BSTObjectArenaScrapAlloc_Allocate(MarkerAllocator *, unsigned);
typedef BlockQueue<MarkerAllocator> MarkerBuffer;
typedef BlockQueue<EmptyAllocator> MarkerQueue;

void BSTObjectArena_CopyTo(const MarkerQueue &source, MarkerBuffer &destination) {
  while (destination.count) {
    if (++destination.read >= destination.head->entries + 48)
      destination.recycle();
    --destination.count;
  }
  while (destination.head)
    destination.recycle();
  destination.tailLink = &destination.head;
  destination.tail = 0;
  destination.write = 0;
  destination.read = 0;
  MarkerIterator it = source.begin();
  MarkerIterator end = source.end();
  for (; it.entry != end.entry; it.advance()) {
    if (!destination.tail ||
        destination.write == destination.tail->entries + 48) {
      MarkerBlock *block = destination.freeBlocks;
      if (block)
        destination.freeBlocks = block->next;
      else
        block = BSTObjectArenaScrapAlloc_Allocate(&destination, sizeof(MarkerBlock));
      if (block) {
        block->next = 0;
        *destination.tailLink = block;
        destination.tailLink = &block->next;
      } else {
        block = 0;
      }
      destination.tail = block;
      destination.write = reinterpret_cast<CompassEntry *>(block);
      if (!destination.read)
        destination.read = destination.write;
    }
    ++destination.count;
    new (destination.write++) CompassEntry(*it.entry);
  }
}
}   // namespace f4m_140a1d620

// @f4 0x140a1d8b0
// Find<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent> > *,BSTEventSink<BSTValueRequestEvent<ShowingLongSubt   bstarrayalg.h:197
namespace f4m_140a1d8c0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_f(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a1d8c0

// @f4 0x140a1d900
// Find<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent> > *>   bstarrayalg.h:220
namespace f4m_140a1d910 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a1d910

// @f4 0x140a1d950
// Find<BSTEventSink<ShowingLongSubtitleEvent> *,ArrayEqualFunctor<BSTEventSink<ShowingLongSubtitleEvent> *,BSTEventSink<ShowingLongSubtitleEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ShowingLongSubtitl   bstarrayalg.h:197
namespace f4m_140a1d960 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_3(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a1d960

// @f4 0x140a1d9a0
// Find<BSTEventSink<ShowingLongSubtitleEvent> *,BSTArrayHeapAllocator,BSTEventSink<ShowingLongSubtitleEvent> *>   bstarrayalg.h:220
namespace f4m_140a1d9b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_4(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a1d9b0

// @f4 0x140a1d9f0
// Find<HUDModeType,ArrayEqualFunctor<HUDModeType,HUDModeType>,BSTArrayHeapAllocator,HUDModeType>   bstarrayalg.h:197
namespace f4m_140a1da00 {
struct HandleArray
{
    uint64_t* entries;
    uint8_t unk08[8];
    uint32_t count;

    int32_t Find_5(const uint64_t* value, uint32_t start);
};

// Returns the first index at or after start holding the value, or -1.
int32_t HandleArray::Find_5(const uint64_t* value, uint32_t start)
{
    int32_t result = -1;
    for (uint32_t index = start; index < count && result == -1; ++index)
    {
        if (entries[index] == *value)
        {
            result = index;
        }
    }
    return result;
}
}   // namespace f4m_140a1da00

// @f4 0x140a1da40
// Find<HUDModeType,BSTArrayHeapAllocator,HUDModeType>   bstarrayalg.h:220
namespace f4m_140a1da50 {
struct PointerArray
{
    void** entries;
    size_t capacity;
    uint32_t count;

    int32_t Find_6(void* const& value) const;
};

int32_t PointerArray::Find_6(void* const& value) const
{
    const uint32_t entryCount = count;
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (entryCount)
    {
        size_t byteOffset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            const uint8_t* data = reinterpret_cast<const uint8_t*>(entries);
            if (*reinterpret_cast<void* const*>(data + byteOffset) == value)
                foundIndex = index;
            ++index;
            byteOffset += sizeof(void*);
        } while (index < entryCount);
    }
    return foundIndex;
}
}   // namespace f4m_140a1da50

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

// @f4 0x140a1dad0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a1dae0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60ac0;   // the static object
extern LazyResult* DAT_145a60a40;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a60a40) {
        DAT_145a60a40 = BSTGlobalEvent_EventSource_ctor(&DAT_145a60ac0, argument);
    }
}
}   // namespace f4m_140a1dae0

// @f4 0x140a1db00
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a1db10 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60a50;   // the static object
extern LazyResult* DAT_145a60a38;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a60a38) {
        DAT_145a60a38 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a60a50, argument);
    }
}
}   // namespace f4m_140a1db10

// @f4 0x140a1db30
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLong   bstsingleton.h:111
namespace f4m_140a1db40 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60ac0;   // the static object
extern LazyResult* DAT_145a60a40;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a60a40) {
        DAT_145a60a40 = BSTGlobalEvent_EventSource_ctor(&DAT_145a60ac0, argument);
    }
}
}   // namespace f4m_140a1db40

// @f4 0x140a1db60
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent> > > >::InitSDM<BSTGlobalEvent   bstsingleton.h:111
namespace f4m_140a1db70 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60a50;   // the static object
extern LazyResult* DAT_145a60a38;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a60a38) {
        DAT_145a60a38 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a60a50, argument);
    }
}
}   // namespace f4m_140a1db70

// @f4 0x140a1db90
// IsInArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent> > *,BSTEventSink<BSTValueRequestEvent<ShowingLon   bstarrayalg.h:305
namespace f4m_140a1dba0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_f(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a1dba0

// @f4 0x140a1dbf0
// IsInArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent> > *>   bstarrayalg.h:310
namespace f4m_140a1dc00 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a1dc00

// @f4 0x140a1dc50
// IsInArray<BSTEventSink<ShowingLongSubtitleEvent> *,ArrayEqualFunctor<BSTEventSink<ShowingLongSubtitleEvent> *,BSTEventSink<ShowingLongSubtitleEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ShowingLongSu   bstarrayalg.h:305
namespace f4m_140a1dc60 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_3(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a1dc60

// @f4 0x140a1dcb0
// IsInArray<BSTEventSink<ShowingLongSubtitleEvent> *,BSTArrayHeapAllocator,BSTEventSink<ShowingLongSubtitleEvent> *>   bstarrayalg.h:310
namespace f4m_140a1dcc0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_4(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a1dcc0

// @f4 0x140a1dd10
// BSTGlobalEvent::Notify<BSTValueRequestEvent<ShowingLongSubtitleEvent> >   bstglobalevent.h:86
namespace f4m_140a1dd20 {
struct Manager140a1dd20 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a1dd20 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a1dd20* DAT_145a60a40;
extern Source140a1dd20* DAT_1458cec18;
extern char DAT_145a60ac0[];
Manager140a1dd20* BSTGlobalEvent_EventSource_ctor(void* storage, void* source);
void BSTEventSource_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify(void* item)
{
    Manager140a1dd20* manager = DAT_145a60a40;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor(DAT_145a60ac0, DAT_1458cec18->data);
        DAT_145a60a40 = manager;
    }
    BSTEventSource_Notify(manager->items, item);
}
}   // namespace f4m_140a1dd20

// @f4 0x140a1dde0
// BSScrapArray<HUDCompassMarker *>::BSScrapArray<HUDCompassMarker *>   bsscraparray.inl:35
namespace f4m_140a1ddf0 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSScrapArray_ctor(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_140a1ddf0

// @f4 0x140a1de50
// BSScrapArray<HUDMarkerData const *>::BSScrapArray<HUDMarkerData const *>   bsscraparray.inl:35
namespace f4m_140a1de60 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSScrapArray_ctor_2(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_140a1de60

// @f4 0x140a1dec0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a1ded0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a1ded0

// @f4 0x140a1dee0
// BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a1def0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a1def0

// @f4 0x140a1df00
// BSTArray<HUDCompassMarker *,BSScrapArrayAllocator>::BSTArray<HUDCompassMarker *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140a1df10 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSTArray_ctor_3(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_140a1df10

// @f4 0x140a1df70
// BSTArray<HUDMarkerData const *,BSScrapArrayAllocator>::BSTArray<HUDMarkerData const *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140a1df80 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSTArray_ctor_4(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_140a1df80

// @f4 0x140a1dfe0
// BSTArray<std::unique_ptr<HUDCompassDirectionMarker,std::default_delete<HUDCompassDirectionMarker> >,BSTArrayHeapAllocator>::BSTArray<std::unique_ptr<HUDCompassDirectionMarker,std::default_delete<HUDCo   bstarray.inl:56
namespace f4m_140a1dff0 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor8ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x8);
    return fields;
}
}   // namespace f4m_140a1dff0

// @f4 0x140a1e040
// BSTArray<std::unique_ptr<HUDCompassMarker,std::default_delete<HUDCompassMarker> >,BSTArrayHeapAllocator>::BSTArray<std::unique_ptr<HUDCompassMarker,std::default_delete<HUDCompassMarker> >,BSTArrayHeap   bstarray.inl:56
namespace f4m_140a1e050 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor_5(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_140a1e050

// @f4 0x140a1e170
// BSTEventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent> >::BSTEventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent> >   bstevent.h:126
namespace f4m_140a1e180 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A1E180 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A1E180();
};

// Starts unlocked with empty lists.
LockedLists140A1E180::LockedLists140A1E180() : flag(false)
{
}
}   // namespace f4m_140a1e180

// @f4 0x140a1e1e0
// BSTEventSource<ShowingLongSubtitleEvent>::BSTEventSource<ShowingLongSubtitleEvent>   bstevent.h:126
namespace f4m_140a1e1f0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A1E1F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A1E1F0();
};

// Starts unlocked with empty lists.
LockedLists140A1E1F0::LockedLists140A1E1F0() : flag(false)
{
}
}   // namespace f4m_140a1e1f0

// @f4 0x140a1e250
// BSTObjectArena<HUDMarkerData,BSTObjectArenaScrapAlloc,48>::BSTObjectArena<HUDMarkerData,BSTObjectArenaScrapAlloc,48>   bstobjectarena.h:145
namespace f4m_140a1e260 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140a1e260

// @f4 0x140a1e370
// BSTValueEventSink<ShowingLongSubtitleEvent>::BSTValueEventSink<ShowingLongSubtitleEvent>   bstvalueevent.h:192
namespace f4m_140a1e380 {
// Value event ShowingLongSubtitleEvent.  src: RTTI
class ShowingLongSubtitleEvent {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a60a38;
extern GlobalEventSourceHolder* DAT_145a60a40;
extern char DAT_145a60a50[];
extern char DAT_145a60ac0[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_2(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor(void* buffer, void* manager);
void BSTEventSource_RegisterSink(void* source, BSTEventSink<ShowingLongSubtitleEvent>* sink);
void BSTEventSource_Notify(void* source, BSTValueRequestEvent<ShowingLongSubtitleEvent>* event);

template <>
BSTValueEventSink<ShowingLongSubtitleEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a60a38;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor_2(DAT_145a60a50, DAT_1458cec18 + 0x10);
        DAT_145a60a38 = holder;
    }
    BSTEventSource_RegisterSink(holder->source, this);

    BSTValueRequestEvent<ShowingLongSubtitleEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a60a40;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor(DAT_145a60ac0, DAT_1458cec18 + 0x10);
        DAT_145a60a40 = requestHolder;
    }
    BSTEventSource_Notify(requestHolder->source, &request);
}
}   // namespace f4m_140a1e380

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

// @f4 0x140a1e740
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a1e750 {
struct BSTEventSinkBSTValueRequestEventShowingLongSubtitleEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingLongSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventShowingLongSubtitleEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a1e750

// @f4 0x140a1e780
// BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a1e790 {
struct BSTEventSinkShowingLongSubtitleEvent;  // BSTEventSink<ShowingLongSubtitleEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowingLongSubtitleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingLongSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowingLongSubtitleEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a1e790

// @f4 0x140a1e7c0
// BSTArray<HUDCompassMarker *,BSScrapArrayAllocator>::~BSTArray<HUDCompassMarker *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140a1e7d0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140a1e7d0

// @f4 0x140a1e7f0
// BSTArray<HUDMarkerData const *,BSScrapArrayAllocator>::~BSTArray<HUDMarkerData const *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140a1e800 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_4();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_4()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140a1e800

// @f4 0x140a1e820
// BSTArray<std::unique_ptr<HUDCompassDirectionMarker,std::default_delete<HUDCompassDirectionMarker> >,BSTArrayHeapAllocator>::~BSTArray<std::unique_ptr<HUDCompassDirectionMarker,std::default_delete<HUDC   bstarray.inl:155
namespace f4m_140a1e830 {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class OwnedArrayItem {
public:
    virtual ~OwnedArrayItem();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_dtor(BSTArrayBase* base);                  // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// src: reasoned name (the destructor of a BSTArray that owns its items, one instance of the template, written out
// as a free function). Deletes every item, frees the block, then runs the base destructors.
void BSTArray_dtor_5(OwnedItemArray* array)
{
    OwnedArrayItem** items = static_cast<OwnedArrayItem**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        array->Deallocate();
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace f4m_140a1e830

// @f4 0x140a1e890
// BSTArray<std::unique_ptr<HUDCompassMarker,std::default_delete<HUDCompassMarker> >,BSTArrayHeapAllocator>::~BSTArray<std::unique_ptr<HUDCompassMarker,std::default_delete<HUDCompassMarker> >,BSTArrayHea   bstarray.inl:155
namespace f4m_140a1e8a0 {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class OwnedArrayItem {
public:
    virtual ~OwnedArrayItem();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_dtor(BSTArrayBase* base);                  // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// src: reasoned name (the destructor of a BSTArray that owns its items, one instance of the template, written out
// as a free function). Deletes every item, frees the block, then runs the base destructors.
void BSTArray_dtor_6(OwnedItemArray* array)
{
    OwnedArrayItem** items = static_cast<OwnedArrayItem**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        array->Deallocate();
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace f4m_140a1e8a0

// @f4 0x140a1e9b0
// BSTEventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent> >::~BSTEventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent> >
namespace f4m_140a1e9c0 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a1e9c0

// @f4 0x140a1ea50
// BSTEventSource<ShowingLongSubtitleEvent>::~BSTEventSource<ShowingLongSubtitleEvent>
namespace f4m_140a1ea60 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_2();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_2()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a1ea60

// @f4 0x140a1eaf0
// BSTObjectArena<HUDMarkerData,BSTObjectArenaScrapAlloc,48>::~BSTObjectArena<HUDMarkerData,BSTObjectArenaScrapAlloc,48>   bstobjectarena.h:149
namespace f4m_140a1eb00 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item_140a1eb00 {
    uint8_t data[0x38];
};

struct Page_140a1eb00 {
    Item_140a1eb00 items[48];
    Page_140a1eb00* next;
};

struct ChunkQueue_140a1eb00 {
    uint64_t unk00;
    Page_140a1eb00* head;
    Page_140a1eb00** tailNext;
    Page_140a1eb00* tail;
    Page_140a1eb00* freeList;
    Item_140a1eb00* headPtr;
    Item_140a1eb00* curItem;
    uint32_t count;

    void PopFrontPage(Page_140a1eb00* cur, Page_140a1eb00* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_140a1eb00();
};

// Drains remaining 56-byte items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_140a1eb00::~ChunkQueue_140a1eb00() {
    while (count != 0) {
        Page_140a1eb00* cur = head;
        ++curItem;
        if (curItem >= &cur->items[48]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_140a1eb00* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_140a1eb00

// @f4 0x140a1ec70
// BSTValueEventSink<ShowingLongSubtitleEvent>::~BSTValueEventSink<ShowingLongSubtitleEvent>   bstvalueevent.h:201
namespace f4m_140a1ec80 {
// BSTValueEventSink<ShowingLongSubtitleEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingLongSubtitleEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingLongSubtitleEvent> and of its base BSTEventSink<ShowingLongSubtitleEvent> (src: RTTI)
extern const void* const DAT_142d14508[];
extern const void* const DAT_142d144f0[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a60a38;
// BSTEventSource<ShowingLongSubtitleEvent>::UnregisterSink
void BSTEventSource_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingLongSubtitleEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingLongSubtitleEvent(BSTValueEventSink_ShowingLongSubtitleEvent* sink)
{
    sink->vtable = DAT_142d14508;
    if (DAT_145a60a38) {
        BSTEventSource_UnregisterSink(DAT_145a60a38 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d144f0;
}
}   // namespace f4m_140a1ec80

// @f4 0x140a1ecc0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent> >::~EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent> >
namespace f4m_140a1ecd0 {
struct RegisteredObject140a1ecd0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a60a40;

void BSTGlobalEvent_EventSource_dtor(RegisteredObject140a1ecd0* self)
{
    BSTEventSource_dtor(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a60a40 = nullptr;
}
}   // namespace f4m_140a1ecd0

// @f4 0x140a1ecf0
// BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>::~EventSource<ShowingLongSubtitleEvent>
namespace f4m_140a1ed00 {
struct RegisteredObject140a1ed00 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_2(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a60a38;

void BSTGlobalEvent_EventSource_dtor_2(RegisteredObject140a1ed00* self)
{
    BSTEventSource_dtor_2(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a60a38 = nullptr;
}
}   // namespace f4m_140a1ed00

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

// @f4 0x140a1f130
// BSTEventSink<ShowingLongSubtitleEvent>::`scalar deleting destructor'
namespace f4m_140a1f140 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class ShowingLongSubtitleEvent;

// src: RTTI (BSTEventSink<ShowingLongSubtitleEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingLongSubtitleEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a1f140

// @f4 0x140a1f180
// BSTValueEventSink<ShowingLongSubtitleEvent>::`scalar deleting destructor'
namespace f4m_140a1f190 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (ShowingLongSubtitleEvent): the event; its value is one byte.
class ShowingLongSubtitleEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<ShowingLongSubtitleEvent>* DAT_145a60a38;  // the event's value source

void BSTEventSource_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingLongSubtitleEvent>::~BSTValueEventSink()
{
    if (DAT_145a60a38) {
        BSTEventSource_UnregisterSink(DAT_145a60a38->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingLongSubtitleEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingLongSubtitleEvent>* BSTValueEventSink_scalar_deleting_destructor(BSTValueEventSink<ShowingLongSubtitleEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingLongSubtitleEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a1f190

// @f4 0x140a1f210
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent> >::`scalar deleting destructor'
namespace f4m_140a1f220 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a60a40;

struct EventSource140a1f220 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a1f220* BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a1f220* EventSource140a1f220::BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags)
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a60a40 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a1f220

// @f4 0x140a1f280
// BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>::`scalar deleting destructor'
namespace f4m_140a1f290 {
extern void* DAT_145a60a38;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_2(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfShowingLongSubtitleEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfShowingLongSubtitleEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_2(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a60a38 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a1f290

// @f4 0x140a1f2f0
// std::unique_ptr<HUDCompassDirectionMarker,std::default_delete<HUDCompassDirectionMarker> >::`scalar deleting destructor'
namespace f4m_140a1f300 {
// src: reasoned name. An object owned outright and deleted through its virtual destructor.
class OwnedPolymorphicObject {
public:
    virtual ~OwnedPolymorphicObject();
};

// src: reasoned name (a unique-pointer holder: one owned object).
struct OwnedObjectHolder {
    OwnedPolymorphicObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one owned object, written out).
// Deletes the object, and returns the holder's memory to the engine heap when bit 0 of flags is set.
OwnedObjectHolder* std_unique_ptr_scalar_deleting_destructor(OwnedObjectHolder* holder, uint32_t flags)
{
    if (holder->object) {
        delete holder->object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140a1f300

// @f4 0x140a1f360
// std::unique_ptr<HUDCompassMarker,std::default_delete<HUDCompassMarker> >::`scalar deleting destructor'
namespace f4m_140a1f370 {
// src: reasoned name. An object owned outright and deleted through its virtual destructor.
class OwnedPolymorphicObject {
public:
    virtual ~OwnedPolymorphicObject();
};

// src: reasoned name (a unique-pointer holder: one owned object).
struct OwnedObjectHolder {
    OwnedPolymorphicObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one owned object, written out).
// Deletes the object, and returns the holder's memory to the engine heap when bit 0 of flags is set.
OwnedObjectHolder* std_unique_ptr_scalar_deleting_destructor_2(OwnedObjectHolder* holder, uint32_t flags)
{
    if (holder->object) {
        delete holder->object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140a1f370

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

// @f4 0x140a1f4f0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a1f500 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_6(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a1f500

// @f4 0x140a1f550
// BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a1f560 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_7(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a1f560

// @f4 0x140a1f5b0
// BSTArray<HUDCompassMarker *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_140a1f5c0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t BSTArray_Add_8(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(value));
    new (array->elements + index) void*(value);
    return index;
}
}   // namespace f4m_140a1f5c0

// @f4 0x140a1f610
// BSTObjectArena<HUDMarkerData,BSTObjectArenaScrapAlloc,48>::Add   bstobjectarena.h:176
namespace f4m_140a1f620 {
struct Head {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

struct Entry {
    Head head;
    uint64_t e;
    uint32_t f;
    uint32_t g;
    uint32_t h;
    uint32_t i;
    uint32_t j;
    uint32_t k;
    uint32_t l;
    uint8_t m;
    uint8_t n;
};

struct Container {
    uint8_t data[0x38];
    int32_t count;
};

Entry* BSTObjectArena_Reserve(Container* c);

int BSTObjectArena_Add(Container* self, Entry* src)
{
    Entry* dst = BSTObjectArena_Reserve(self);
    if (dst) {
        dst->head = src->head;
        dst->e = src->e;
        dst->f = src->f;
        dst->g = src->g;
        dst->h = src->h;
        dst->i = src->i;
        dst->j = src->j;
        dst->k = src->k;
        dst->l = src->l;
        dst->m = src->m;
        dst->n = src->n;
    }
    return self->count - 1;
}
}   // namespace f4m_140a1f620

// @f4 0x140a1f6a0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a1f6b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a1f6b0

// @f4 0x140a1f6e0
// BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a1f6f0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_2(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a1f6f0

// @f4 0x140a1f720
// BSTArray<HUDCompassMarker *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a1f730 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_3(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a1f730

// @f4 0x140a1f760
// BSTArray<HUDMarkerData const *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a1f770 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_4(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a1f770

// @f4 0x140a1f7a0
// BSTArray<std::unique_ptr<HUDCompassDirectionMarker,std::default_delete<HUDCompassDirectionMarker> >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a1f7b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_5(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a1f7b0

// @f4 0x140a1f7e0
// BSTArray<std::unique_ptr<HUDCompassMarker,std::default_delete<HUDCompassMarker> >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a1f7f0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_6(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a1f7f0

// @f4 0x140a1f820
// BSTObjectArena<HUDMarkerData,BSTObjectArenaHeapAlloc,48>::Begin   bstobjectarena.h:554
namespace f4m_140a1f830 {
struct Page
{
    uint8_t unknown000[0xa80];
    void* next;
};

struct BufferRange
{
    BufferRange(void* first, void* second) : first(first), second(second) {}

    void* first;
    void* second;
};

struct File
{
    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    void* position;
    void* end;
};

BufferRange* BSTObjectArena_Begin(File* file, BufferRange* range)
{
    void* end = file->end;
    void* position = file->position;

    *range = end == position
        ? BufferRange(
            file->page
                ? (position >= (void*)&file->page->next
                    ? (file->page->next ? file->page->next : position)
                    : position)
                : position,
            0)
        : BufferRange(file->owner ? end : 0, file->owner);

    return range;
}
}   // namespace f4m_140a1f830

// @f4 0x140a1f890
// BSTObjectArena<HUDMarkerData,BSTObjectArenaScrapAlloc,48>::Begin   bstobjectarena.h:554
namespace f4m_140a1f8a0 {
struct Page
{
    void* firstEntry;
};

struct PagePool
{
    std::aligned_storage<0xa80, 8>::type poolState;
    Page endPage;
};

struct EntryIterator
{
    void* entry;
    void* owner;
};

struct EntryRange
{
    void* poolAllocator;
    void* owner;
    void* poolControl;
    PagePool* pool;
    Page* firstPage;
    Page* begin;
    Page* end;

    EntryIterator BSTObjectArena_Begin_2() const;
};

EntryIterator EntryRange::BSTObjectArena_Begin_2() const
{
    Page* endEntry = end;
    Page* beginEntry = begin;
    EntryIterator empty;
    EntryIterator nonempty;
    const EntryIterator* selected;
    if (endEntry == beginEntry)
    {
        void* entry = beginEntry;
        if (pool && beginEntry >= &pool->endPage)
        {
            void* firstEntry = pool->endPage.firstEntry;
            if (firstEntry)
                entry = firstEntry;
        }

        empty.entry = entry;
        empty.owner = 0;
        selected = &empty;
    }
    else
    {
        nonempty.owner = owner;
        nonempty.entry = nonempty.owner ? endEntry : 0;
        selected = &nonempty;
    }
    return *selected;
}
}   // namespace f4m_140a1f8a0

// @f4 0x140a1f900
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a1f910 {
struct BSTEventSinkBSTValueRequestEventShowingLongSubtitleEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingLongSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingLongSubtitleEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a1f910

// @f4 0x140a1f930
// BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a1f940 {
struct BSTEventSinkShowingLongSubtitleEvent;  // BSTEventSink<ShowingLongSubtitleEvent>

// BSTArray<BSTEventSink<ShowingLongSubtitleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingLongSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowingLongSubtitleEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a1f940

// @f4 0x140a1f960
// BSTArray<HUDCompassMarker *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a1f970 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140a1f970

// @f4 0x140a1f990
// BSTArray<HUDMarkerData const *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a1f9a0 {
struct ScrapBuffer {
    uint64_t unk00;
    void* data;
    uint64_t unk10;
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(ScrapBuffer* buffer);

// Empties the buffer when it holds data; frees the block too when release is set.
void BSTArray_Clear_2(ScrapBuffer* buffer, bool release) {
    if (buffer->data) {
        if (release) {
            BSScrapArrayAllocator_Deallocate(buffer);
        }
        buffer->count = 0;
    }
}
}   // namespace f4m_140a1f9a0

// @f4 0x140a1f9c0
// BSTArray<std::unique_ptr<HUDCompassDirectionMarker,std::default_delete<HUDCompassDirectionMarker> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a1f9d0 {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class OwnedArrayItem {
public:
    virtual ~OwnedArrayItem();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (the clear of a BSTArray that owns its items, one instance of the template). Deletes every
// item, frees the block when asked to, and empties the array.
void BSTArray_Clear_3(OwnedItemArray* array, bool freeMemory)
{
    OwnedArrayItem** items = static_cast<OwnedArrayItem**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_140a1f9d0

// @f4 0x140a1fa40
// BSTArray<std::unique_ptr<HUDCompassMarker,std::default_delete<HUDCompassMarker> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a1fa50 {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class OwnedArrayItem {
public:
    virtual ~OwnedArrayItem();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (the clear of a BSTArray that owns its items, one instance of the template). Deletes every
// item, frees the block when asked to, and empties the array.
void BSTArray_Clear_4(OwnedItemArray* array, bool freeMemory)
{
    OwnedArrayItem** items = static_cast<OwnedArrayItem**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_140a1fa50

// @f4 0x140a1fac0
// BSTObjectArena<HUDMarkerData,BSTObjectArenaScrapAlloc,48>::Clear   bstobjectarena.h:367
namespace f4m_140a1fad0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* arena, void* page);

// BSTObjectArena<T>::Clear  // src: modding community
class BSTObjectArena {
public:
    struct Elem {
        uint8_t data[56];
    };

    struct Page {
        Elem items[48];
        Page* next;
    };

    void* vftable;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Elem* cur;
    Elem* end;
    uint32_t count;

    void BSTObjectArena_Clear(bool freePages);
};

void BSTObjectArena::BSTObjectArena_Clear(bool freePages) {
    while (count != 0) {
        ++end;
        Page* h = head;
        if (end >= h->items + 48) {
            Page* nextPage = h->next;
            if (h == tail) {
                cur = nullptr;
                end = nullptr;
                tailNext = &head;
                tail = nullptr;
            } else {
                end = nextPage->items;
            }
            if (freePages) {
                BSTObjectArenaScrapAlloc_Deallocate(this, h);
            } else {
                h->next = freeList;
                freeList = head;
            }
            head = nextPage;
        }
        --count;
    }

    while (head != nullptr) {
        Page* nextPage = head->next;
        if (head == tail) {
            cur = nullptr;
            end = nullptr;
            tailNext = &head;
            tail = nullptr;
        } else {
            end = nextPage->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nextPage;
    }

    tail = nullptr;
    cur = nullptr;
    end = nullptr;
    tailNext = &head;

    if (freePages) {
        while (freeList != nullptr) {
            Page* nextFree = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = nextFree;
        }
    }
}
}   // namespace f4m_140a1fad0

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

// @f4 0x140a1fd00
// BSTArray<std::unique_ptr<HUDCompassDirectionMarker,std::default_delete<HUDCompassDirectionMarker> >,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140a1fd10 {
// src: reasoned name. An object owned through a pointer slot (virtual destructor in slot 0).
class OwnedSlotObject {
public:
    virtual ~OwnedSlotObject();
};

// src: reasoned name. An array of owning pointers whose block is at +0.
struct OwnedSlotArray {
    OwnedSlotObject** data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, here owning
// pointers, so each one deletes its object).
void BSTArray_DestructItems(OwnedSlotArray* array, uint32_t index, uint32_t count)
{
    OwnedSlotObject** slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            delete *slot;
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_140a1fd10

// @f4 0x140a1fd50
// BSTArray<std::unique_ptr<HUDCompassMarker,std::default_delete<HUDCompassMarker> >,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140a1fd60 {
// src: reasoned name. An object owned through a pointer slot (virtual destructor in slot 0).
class OwnedSlotObject {
public:
    virtual ~OwnedSlotObject();
};

// src: reasoned name. An array of owning pointers whose block is at +0.
struct OwnedSlotArray {
    OwnedSlotObject** data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, here owning
// pointers, so each one deletes its object).
void BSTArray_DestructItems_2(OwnedSlotArray* array, uint32_t index, uint32_t count)
{
    OwnedSlotObject** slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            delete *slot;
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_140a1fd60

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

// @f4 0x140a1fed0
// BSTArray<HUDCompassMarker *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140a1fee0 {
extern "C" {
void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
}

class BSScrapArrayAllocator {};

// BSTArray_InitialReserve: grow a BSTArray using a scrap-array allocator functor.
void BSTArray_InitialReserve(BSScrapArrayAllocator* self, uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    BSTArrayBase_InitialReserve((char*)self + 0x18, &functor, count, 8);
}
}   // namespace f4m_140a1fee0

// @f4 0x140a1ff10
// BSTArray<HUDMarkerData const *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140a1ff20 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140a1ff20 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_2(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140a1ff20::BSTArray_InitialReserve_2(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a1ff20

// @f4 0x140a1ff50
// BSTArray<std::unique_ptr<HUDCompassDirectionMarker,std::default_delete<HUDCompassDirectionMarker> >,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140a1ff60 {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x8 bytes
// through a temporary heap-allocator functor.
void BSTArray_InitialReserve_3(HeapArrayParts* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), count, 0x8);
}
}   // namespace f4m_140a1ff60

// @f4 0x140a1ff90
// BSTArray<std::unique_ptr<HUDCompassMarker,std::default_delete<HUDCompassMarker> >,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140a1ffa0 {
class HeapArray_140a1ffa0 : public BSTArrayHeapAllocator
{
public:
    void BSTArray_InitialReserve_4(uint32_t count);

    BSTArrayBase base;      // 0x10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

void HeapArray_140a1ffa0::BSTArray_InitialReserve_4(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace f4m_140a1ffa0

// @f4 0x140a1ffe0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a1fff0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent* g_145a60a40;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEventSingleton::KillSDM()
{
    if (g_145a60a40) {
        g_145a60a40->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent();
        g_145a60a40 = nullptr;
    }
}
}   // namespace f4m_140a1fff0

// @f4 0x140a20010
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a20020 {
// BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingLongSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingLongSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceShowingLongSubtitleEvent* g_145a60a38;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingLongSubtitleEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingLongSubtitleEventSingleton::KillSDM()
{
    if (g_145a60a38) {
        g_145a60a38->~BSTGlobalEvent_EventSourceShowingLongSubtitleEvent();
        g_145a60a38 = nullptr;
    }
}
}   // namespace f4m_140a20020

// @f4 0x140a20040
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLong   bstsingleton.h:128
namespace f4m_140a20050 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent* g_145a60a40;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEventSDMBase::KillSDM()
{
    if (g_145a60a40) {
        g_145a60a40->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent();
        g_145a60a40 = nullptr;
    }
}
}   // namespace f4m_140a20050

// @f4 0x140a20070
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a20080 {
// BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingLongSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingLongSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceShowingLongSubtitleEvent* g_145a60a38;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>>>>
struct BSTGlobalEvent_EventSourceShowingLongSubtitleEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingLongSubtitleEventSDMBase::KillSDM()
{
    if (g_145a60a38) {
        g_145a60a38->~BSTGlobalEvent_EventSourceShowingLongSubtitleEvent();
        g_145a60a38 = nullptr;
    }
}
}   // namespace f4m_140a20080

// @f4 0x140a200a0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a200b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a200b0

// @f4 0x140a200d0
// BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a200e0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_2(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a200e0

// @f4 0x140a20100
// BSTArray<HUDCompassMarker *,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a20110 {
// src: reasoned name. A scrap-heap array, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

// src: reasoned name (BSTArray<T>::MoveItems for 8-byte items, one instance of the template). Moves count items
// within the array's block.
void BSTArray_MoveItems_3(ScrapArrayParts* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->base.MoveItems(array->allocator.data, destIndex, srcIndex, count, 8);
}
}   // namespace f4m_140a20110

// @f4 0x140a20130
// BSTEventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent> >::Notify   bstevent.h:207
namespace f4m_140a20140 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a20140Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a20140Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a20140;
class Unknown140a20140;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a20140 {
public:
    virtual ~UnknownSink140a20140();
    virtual int ProcessEvent(const UnknownEvent140a20140* event, Unknown140a20140* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a20140 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a20140*> sinks;
    BSTArray<UnknownSink140a20140*> pendingRegisters;
    BSTArray<UnknownSink140a20140*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140a20140* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a20140::BSTEventSource_Notify(const UnknownEvent140a20140* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a20140

// @f4 0x140a20430
// BSTValueEventSink<ShowingLongSubtitleEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a20440 {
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

// src: RTTI (ShowingLongSubtitleEvent): the event; its value is one byte.
class ShowingLongSubtitleEvent {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<ShowingLongSubtitleEvent>, called from its ProcessEvent at 0x140a20520). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_OnEventReceived(ValueEventSinkFields<ShowingLongSubtitleEvent>* sink, const OptionalEventValue<ShowingLongSubtitleEvent>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140a20440

// @f4 0x140a20510
// BSTValueEventSink<ShowingLongSubtitleEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a20520 {
void BSTValueEventSink_OnEventReceived();

int BSTValueEventSink_ProcessEvent()
{
    BSTValueEventSink_OnEventReceived();
    return 0;
}
}   // namespace f4m_140a20520

// @f4 0x140a20520
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a20530 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a60a40;
void BSTEventSource_UnregisterSink_2(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_ProcessEvent(void* source, void*, void* target) {
    BSTEventSource_UnregisterSink_2(target, source);
    if (DAT_145a60a40) {
        DAT_145a60a40->Destroy(false);
        DAT_145a60a40 = nullptr;
    }
    return 0;
}
}   // namespace f4m_140a20530

// @f4 0x140a20560
// BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a20570 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class ShowingLongSubtitleEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_2(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent >* g_145a60a38;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_2(this);
    if (g_145a60a38) {
        g_145a60a38->~EventSource();
        g_145a60a38 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a20570

// @f4 0x140a206a0
// BSTEventSource<ShowingLongSubtitleEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a206b0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a206b0

// @f4 0x140a20850
// BSTArray<HUDCompassMarker *,BSScrapArrayAllocator>::Remove   bstarray.inl:1040
namespace f4m_140a20860 {
// A dynamic array of pointers: the heap block followed by the element count.
struct PointerArray_140a20860 : BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

// An object whose array of pointers starts after one word.
struct ArrayOwner_140a20860
{
    void* unk00;
    PointerArray_140a20860 array;
};

// Removes count elements starting at first, shifting the rest down.
void BSTArray_Remove(ArrayOwner_140a20860* owner, uint32_t first, uint32_t count)
{
    PointerArray_140a20860* array = &owner->array;
    if (count == array->base.size)
    {
        if (array->data != 0)
            array->base.size = 0;
    }
    else
    {
        array->base.MoveItems(array->data, first, first + count,
                              array->base.size - first - count, 8);
        array->base.size -= count;
    }
}
}   // namespace f4m_140a20860

// @f4 0x140a208c0
// BSTArray<HUDCompassMarker *,BSScrapArrayAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140a208d0 {
class HUDCompassMarker;

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140a208d0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<HUDCompassMarker*> BSTArray<HUDCompassMarker*, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<HUDCompassMarker*>);
}   // namespace f4m_140a208d0

// @f4 0x140a20960
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a20970 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a20970

// @f4 0x140a209c0
// BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a209d0 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a209d0

// @f4 0x140a20a20
// BSTArray<HUDCompassMarker *,BSScrapArrayAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140a20a30 {
class ScrapHeap;
class HUDCompassMarker;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<HUDCompassMarker*, BSScrapArrayAllocator> MarkerArray;
typedef BSTArrayIterator<HUDCompassMarker*> MarkerIterator;

template<>
// src: PC_PDB_2019 0x140a20a30
MarkerIterator MarkerArray::RemoveFast(MarkerIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(HUDCompassMarker*));
    --size;
    return MarkerIterator(*this, index);
}
}   // namespace f4m_140a20a30

// @f4 0x140a20ab0
// BSTArray<HUDCompassMarker *,BSScrapArrayAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a20ac0 {
struct FUN_140a20ac0_Array {
    void* unknown0;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_RemoveFast_3(uint32_t index, uint32_t count);
};

// Removes a range of eight-byte items by moving the trailing items down over it.
void FUN_140a20ac0_Array::BSTArray_RemoveFast_3(uint32_t index, uint32_t count)
{
    uint32_t moved = count;
    uint32_t size = base.size;
    uint32_t tail = size - index - count;
    if (tail < count) {
        moved = tail;
    }
    base.MoveItems(allocator.data, index, size - moved, moved, 8);
    base.size -= count;
}
}   // namespace f4m_140a20ac0

// @f4 0x140a20b10
// BSTObjectArena<HUDMarkerData,BSTObjectArenaScrapAlloc,48>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140a20b20 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page_140a20b20 {
    uint8_t items[0xa80];
    Page_140a20b20* next;
};

struct ChunkQueue_140a20b20 {
    uint64_t unk00;
    Page_140a20b20* head;
    Page_140a20b20** tailNext;
    Page_140a20b20* tail;
    Page_140a20b20* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_140a20b20(ChunkQueue_140a20b20* queue, bool freePages) {
    Page_140a20b20* cur = queue->head;
    Page_140a20b20* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace f4m_140a20b20

// @f4 0x140a20ba0
// BSTObjectArena<HUDMarkerData,BSTObjectArenaScrapAlloc,48>::Reserve   bstobjectarena.h:72
namespace f4m_140a20bb0 {
struct Pool_140a20bb0;

extern "C" void* BSTObjectArenaScrapAlloc_Allocate(Pool_140a20bb0* pool, unsigned int size);

struct Block_140a20bb0
{
    unsigned char data[0xa80];
    Block_140a20bb0* next;
};

struct Pool_140a20bb0
{
    unsigned char pad_0[0x10];
    Block_140a20bb0** tail;
    Block_140a20bb0* current;
    Block_140a20bb0* recycled;
    unsigned char* cursor;
    Block_140a20bb0* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_140a20bb0(Pool_140a20bb0* pool)
{
    Block_140a20bb0* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0xa80)
    {
        Block_140a20bb0* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_140a20bb0*)BSTObjectArenaScrapAlloc_Allocate(pool, 0xa88);
        }
        if (fresh != 0)
        {
            Block_140a20bb0** link = &fresh->next;
            *link = 0;
            Block_140a20bb0** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x38;
    return result;
}
}   // namespace f4m_140a20bb0

// @f4 0x140a20c30
// BSTEventSource<ShowingLongSubtitleEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a20c40 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_2(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a20c40

// @f4 0x140a20eb0
// BSTObjectArena<HUDMarkerData,BSTObjectArenaHeapAlloc,48>::begin   bstobjectarena.h:555
namespace f4m_140a20ec0 {
struct Page
{
    uint8_t unknown000[0xa80];
    void* next;
};

struct BufferRange
{
    BufferRange(void* first, void* second) : first(first), second(second) {}

    void* first;
    void* second;
};

struct File
{
    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    void* position;
    void* end;
};

BufferRange* BSTObjectArena_begin(File* file, BufferRange* range)
{
    void* end = file->end;
    void* position = file->position;

    *range = end == position
        ? BufferRange(
            file->page
                ? (position >= (void*)&file->page->next
                    ? (file->page->next ? file->page->next : position)
                    : position)
                : position,
            0)
        : BufferRange(file->owner ? end : 0, file->owner);

    return range;
}
}   // namespace f4m_140a20ec0

// @f4 0x140a20f20
// BSTObjectArena<HUDMarkerData,BSTObjectArenaScrapAlloc,48>::begin   bstobjectarena.h:555
namespace f4m_140a20f30 {
// src: reasoned name. A block of a chunked queue: 0xa80 bytes of items, then the link to the next block.
struct QueueBlockA80 {
    char items[0xa80];    // 000
    QueueBlockA80* next;  // a80
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePositionA80 {
    QueuePositionA80(char* item, QueueBlockA80* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlockA80* block;  // 08
};

// src: reasoned name. A chunked queue of 0xa80-byte blocks.
struct ChunkedQueueA80 {
    void* unk00;           // 00
    QueueBlockA80* first;  // 08
    void* unk10;           // 10
    QueueBlockA80* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueueA80Reader_140a20f30 : public ChunkedQueueA80 {
public:
    QueuePositionA80 BSTObjectArena_begin_2();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePositionA80 ChunkedQueueA80Reader_140a20f30::BSTObjectArena_begin_2()
{
    return writePosition == readPosition ? QueuePositionA80(ReadStart(), 0)
                                         : QueuePositionA80(first ? writePosition : 0, first);
}
}   // namespace f4m_140a20f30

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

// @f4 0x142a788d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a788e0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a788e0

// @f4 0x142a788f0
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142a78900 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

void init_DEG_180()
{
	DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_142a78900

// @f4 0x142a78910
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a78920 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a78920

// @f4 0x142a78930
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142a78940 {
extern float DEG_1_f;
extern float DAT_142c97380;
extern float DEG_270_f;

void init_DEG_270()
{
	DEG_270_f = DAT_142c97380 * DEG_1_f;
}
}   // namespace f4m_142a78940

// @f4 0x142a78950
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142a78960 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_142a78960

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

// @f4 0x142a78980
// `dynamic initializer for 'bCompMarkerLog''   hudcompass.cpp:36
namespace f4m_142a78990 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting bCompMarkerLog_f;   // INISetting "bCompMarkerLog:Interface"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bCompMarkerLog();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bCompMarkerLog:Interface": registers it with the INISettingCollection.
// src: STRING "bCompMarkerLog:Interface" (the key of the setting at bCompMarkerLog_f)
void InitINISetting_bCompMarkerLog_Interface()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&bCompMarkerLog_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_bCompMarkerLog);
}
}   // namespace f4m_142a78990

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

// @f4 0x142bc8230
// `dynamic atexit destructor for 'bCompMarkerLog''
namespace f4m_142bc8240 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bCompMarkerLog:Interface".
extern SettingT<INISettingCollection> bCompMarkerLog_f;

// Exit-time destructor of the INI setting "bCompMarkerLog:Interface".  src: STRING "bCompMarkerLog:Interface" (the setting's key)
void DestroyINISetting_bCompMarkerLog_Interface()
{
    bCompMarkerLog_f.~SettingT();
}
}   // namespace f4m_142bc8240
