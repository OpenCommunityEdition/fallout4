#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140b9c0d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b9c0e0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9c0e0

// @f4 0x140b9c120
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b9c130 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b9c130 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b9c130 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b9c130* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140b9c130* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140b9c130** item)
{
    EntryManager140b9c130* manager = DAT_1458cd0a0;
    Entry140b9c130* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b9c130

// @f4 0x140b9c170
// PipboyPlayerInfoMenu::PipboyPlayerInfoMenu   pipboyplayerinfomenu.cpp:53
namespace f4m_140b9c180 {
// The base sub-menu constructor (PipboySubMenu).  src: vtable/RTTI in the executable
extern "C" void PipboySubMenu_ctor(void* self, void* arg1, void* arg2);

// PipboyPlayerInfoMenu's vftable.  src: RTTI vtable ??_7PipboyPlayerInfoMenu@@6B@
extern "C" unsigned char DAT_142d237c8;

// Constructs a PipboyPlayerInfoMenu over its PipboySubMenu base and installs the
// derived vftable, returning the object.  src: RTTI (class key), reasoned name
void* ConstructPipboyPlayerInfoMenu(void* self, void* arg1, void* arg2) {
    PipboySubMenu_ctor(self, arg1, arg2);
    *(void**)self = &DAT_142d237c8;
    return self;
}
}   // namespace f4m_140b9c180

// @f4 0x140b9c1a0
// PipboyPlayerInfoMenu::UpdateData   pipboyplayerinfomenu.cpp:59
namespace f4m_140b9c1b0 {
struct FixedString { const char* text; };
struct MovieValue;
struct MovieInterface { void* dispatch; void* movie; };
struct MovieValue {
    MovieInterface* objectInterface;
    enum Kind { Undefined, UInt = 4, Number = 5, Display = 10, Managed = 0x40, Mask = 0x8f } type;
    union { void* object; double number; uint32_t integer; } data;
    void* auxiliary;
    MovieValue() : objectInterface(0), type(Undefined) {}
    MovieValue(double number) : objectInterface(0), type(Number) { data.number = number; }
    MovieValue(uint32_t number) : objectInterface(0), type(UInt) { data.integer = number; }
    bool IsManaged() const { return (type & Managed) != 0; }
    bool IsDisplay() const { return (type & Mask) == Display; }
    void Release();
    void Set(FixedString& name, MovieValue& input);
    void Read(const char* name, MovieValue& output);
    void ClearElements();
    void Append(MovieValue& item);
    void CreateObject(MovieValue& item);
};
const char* BSFixedStringCS_QString(FixedString*);
const char* BSFixedString_QString(FixedString*);
void Value_ObjectInterface_SetMember(MovieInterface*, void*, const char*, MovieValue*, bool);
void Value_ObjectInterface_GetMember(MovieInterface*, void*, const char*, MovieValue*, bool);
void Value_ObjectInterface_ObjectRelease(MovieInterface*, MovieValue*, void*);
void Value_ObjectInterface_RemoveElements(MovieInterface*, void*, unsigned, int);
void Value_ObjectInterface_PushBack(MovieInterface*, void*, MovieValue*);
void GFx_Movie_CreateObject(void*, MovieValue*, const char*, MovieValue*, unsigned);
void GFx_Movie_CreateArray(void*, MovieValue*);

inline void MovieValue::Release() {
    if (IsManaged()) {
        Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
        objectInterface = 0;
    }
    type = Undefined;
}
inline void MovieValue::Set(FixedString& name, MovieValue& input) {
    const char* text = BSFixedStringCS_QString(&name);
    Value_ObjectInterface_SetMember(objectInterface, data.object, text, &input, IsDisplay());
}
inline void MovieValue::Read(const char* name, MovieValue& output) {
    Value_ObjectInterface_GetMember(objectInterface, data.object, name, &output, IsDisplay());
}
inline void MovieValue::ClearElements() { Value_ObjectInterface_RemoveElements(objectInterface, data.object, 0, -1); }
inline void MovieValue::Append(MovieValue& item) { Value_ObjectInterface_PushBack(objectInterface, data.object, &item); }
inline void MovieValue::CreateObject(MovieValue& item) { GFx_Movie_CreateObject(objectInterface->movie, &item, 0, 0, 0); }

struct PipValue {
    void* dispatch;
    uint32_t id, flags;
    void* owner;
    union { float floating; uint32_t integer; int8_t day; } data;
};
struct PipCollection;
struct PipObject;
struct HashEntry { FixedString key; PipValue* value; HashEntry* next; };
void BSCRC32_GenerateCRC(uint32_t*, const char*, unsigned);
struct PipObject {
    PipValue base;
    uint32_t freeCount, capacity;
    uint32_t count, freeIndex;
    HashEntry* sentinel;
    void* allocator;
    HashEntry* entries;

    HashEntry* Find(const FixedString& key) const {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key.text, 0);
        HashEntry* found = 0;
        if (entries) {
            HashEntry* entry = entries + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key.text == key.text) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry) break;
                } while (entry != sentinel);
            }
        }
        return found;
    }
    PipValue* Get(const FixedString& key) const {
        PipValue* value = 0;
        HashEntry* entry = Find(key);
        if (entry) value = entry->value;
        return value;
    }
};
struct PipCollection {
    void* dispatch;
    uint64_t id, owner;
    union { PipObject** objects; PipCollection** groups; } children;
};
struct PlayerInfoGroup;
struct PipboyManager {
    PlayerInfoGroup* PlayerInfo() { return reinterpret_cast<PlayerInfoGroup*>(reinterpret_cast<char*>(this) + 0xad8); }
};
extern PipboyManager* DAT_1458d0af0;
extern __declspec(thread) int32_t etMemContextS;
struct AllocationContext {
    int32_t previous;
    void Enter(int32_t id) { previous = etMemContextS; etMemContextS = id; }
    void Leave() { etMemContextS = previous; }
};
PipObject* PipboyPlayerInfoData_QDataObject(PlayerInfoGroup*);
void PipboySubMenu_UpdateCSStringDataEntry(PipObject*, FixedString*, FixedString*, MovieValue*);
PipCollection* PipboyObject_GetMember(PipObject*, FixedString*);
PipValue* PipboyObject_GetPrimitiveMember(PipObject*, FixedString*);
PipValue* PipboyObject_GetPrimitiveMember_2(PipObject*, FixedString*);
uint32_t PipboyArray_GetSize(PipCollection*);

extern FixedString PipboyPlayerInfoData_CurrentHealthKeySC, PipboyPlayerInfoMenu_ScaleformCurrentHealthKeySC; // CurrHP
extern FixedString PipboyPlayerInfoData_MaxHealthKeySC, PipboyPlayerInfoMenu_ScaleformMaxHealthKeySC; // MaxHP
extern FixedString PipboyPlayerInfoData_ActionPointKeySC, PipboyPlayerInfoMenu_ScaleformActionPointKeySC; // CurrAP
extern FixedString PipboyPlayerInfoData_MaxActionPointKeySC, PipboyPlayerInfoMenu_ScaleformMaxActionPointKeySC; // MaxAP
extern FixedString PipboyPlayerInfoData_InventoryEncumbranceKeySC, PipboyPlayerInfoMenu_ScaleformInventoryEncumbranceKeySC; // CurrWeight
extern FixedString PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC, PipboyPlayerInfoMenu_ScaleformMaxInventoryEncumbranceKeySC; // MaxWeight
extern FixedString PipboyPlayerInfoData_GoldKeySC, PipboyPlayerInfoMenu_ScaleformGoldKeySC; // Caps
extern FixedString PipboyPlayerInfoData_PerkPointsKeySC, PipboyPlayerInfoMenu_ScaleformPerkPointsKeySC; // PerkPoints
extern FixedString PipboyPlayerInfoData_LevelKeySC, PipboyPlayerInfoMenu_ScaleformLevelKeySC; // XPLevel
extern FixedString PipboyPlayerInfoData_ExperiencePercentKeySC, PipboyPlayerInfoMenu_ScaleformExperiencePercentKeySC; // XPProgressPct
extern FixedString PipboyPlayerInfoData_DateMonthKeySC, PipboyPlayerInfoMenu_ScaleformDateMonthKeySC; // DateMonth
extern FixedString PipboyPlayerInfoData_DateDayKeySC, PipboyPlayerInfoMenu_ScaleformDateDayKeySC; // DateDay
extern FixedString PipboyPlayerInfoData_DateYearKeySC, PipboyPlayerInfoMenu_ScaleformDateYearKeySC; // DateYear
extern FixedString PipboyPlayerInfoData_TimeHourKeySC, PipboyPlayerInfoMenu_ScaleformTimeHourKeySC; // TimeHour
extern FixedString PipboyPlayerInfoData_CurrentHPGainKeySC, PipboyPlayerInfoMenu_ScaleformCurrentHPGainKeySC; // CurrentHPGain
extern FixedString PipboyPlayerInfoData_PlayerNameKeySC, PipboyPlayerInfoMenu_ScaleformPlayerNameKeySC; // PlayerName
extern FixedString PipboyPlayerInfoData_TotalDamageKeySC; // TotalDamages
extern FixedString PipboyPlayerInfoData_TotalResistKeySC; // TotalResists
extern FixedString PipboyPlayerInfoData_SlotResistKeySC; // SlotResists
extern FixedString PipboyPlayerInfoData_TypeKeySC, PipboyPlayerInfoMenu_ScaleformTypeKeySC; // type
extern FixedString PipboyPlayerInfoData_ValueKeySC, PipboyPlayerInfoMenu_ScaleformValueKeySC; // value

inline void SetUInt(MovieValue& item, FixedString& name, const PipValue* source) {
    MovieValue value(source->data.integer);
    item.Set(name, value);
    value.Release();
}
inline void SetFloat(MovieValue& item, FixedString& name, const PipValue* source) {
    MovieValue value(static_cast<double>(source->data.floating));
    item.Set(name, value);
    value.Release();
}

struct PlayerInfoView { void* dispatch; MovieValue* root; };

// Copies player statistics, damage totals and per-slot resistances into the Pip-Boy movie.
void PipboyPlayerInfoMenu_UpdateData(PlayerInfoView* view)
{
    AllocationContext context;
    context.Enter(0x44);
    PipObject* player = PipboyPlayerInfoData_QDataObject(DAT_1458d0af0->PlayerInfo());
    PipboySubMenu_UpdateCSStringDataEntry(player, &PipboyPlayerInfoData_PlayerNameKeySC, &PipboyPlayerInfoMenu_ScaleformPlayerNameKeySC, view->root);
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(PipboyPlayerInfoData_CurrentHealthKeySC)->data.floating));
        root->Set(PipboyPlayerInfoMenu_ScaleformCurrentHealthKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(PipboyPlayerInfoData_MaxHealthKeySC)->data.floating));
        root->Set(PipboyPlayerInfoMenu_ScaleformMaxHealthKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(PipboyPlayerInfoData_ActionPointKeySC)->data.floating));
        root->Set(PipboyPlayerInfoMenu_ScaleformActionPointKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(PipboyPlayerInfoData_MaxActionPointKeySC)->data.floating));
        root->Set(PipboyPlayerInfoMenu_ScaleformMaxActionPointKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(PipboyPlayerInfoData_InventoryEncumbranceKeySC)->data.floating));
        root->Set(PipboyPlayerInfoMenu_ScaleformInventoryEncumbranceKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC)->data.floating));
        root->Set(PipboyPlayerInfoMenu_ScaleformMaxInventoryEncumbranceKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<uint32_t>(player->Get(PipboyPlayerInfoData_GoldKeySC)->data.integer));
        root->Set(PipboyPlayerInfoMenu_ScaleformGoldKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<uint32_t>(player->Get(PipboyPlayerInfoData_PerkPointsKeySC)->data.integer));
        root->Set(PipboyPlayerInfoMenu_ScaleformPerkPointsKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<uint32_t>(player->Get(PipboyPlayerInfoData_LevelKeySC)->data.integer));
        root->Set(PipboyPlayerInfoMenu_ScaleformLevelKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(PipboyPlayerInfoData_ExperiencePercentKeySC)->data.floating));
        root->Set(PipboyPlayerInfoMenu_ScaleformExperiencePercentKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<uint32_t>(player->Get(PipboyPlayerInfoData_DateMonthKeySC)->data.integer));
        root->Set(PipboyPlayerInfoMenu_ScaleformDateMonthKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<uint32_t>(player->Get(PipboyPlayerInfoData_DateDayKeySC)->data.day));
        root->Set(PipboyPlayerInfoMenu_ScaleformDateDayKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<uint32_t>(player->Get(PipboyPlayerInfoData_DateYearKeySC)->data.integer));
        root->Set(PipboyPlayerInfoMenu_ScaleformDateYearKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(PipboyPlayerInfoData_TimeHourKeySC)->data.floating));
        root->Set(PipboyPlayerInfoMenu_ScaleformTimeHourKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(PipboyPlayerInfoData_CurrentHPGainKeySC)->data.floating));
        root->Set(PipboyPlayerInfoMenu_ScaleformCurrentHPGainKeySC, value);
        value.Release();
    }
    MovieValue damages;
    view->root->Read(BSFixedString_QString(&PipboyPlayerInfoData_TotalDamageKeySC), damages);
    damages.ClearElements();
    PipCollection* damageData = PipboyObject_GetMember(player, &PipboyPlayerInfoData_TotalDamageKeySC);
    for (uint32_t i = 0; i < PipboyArray_GetSize(damageData); ++i) {
        MovieValue item;
        PipObject* record = damageData->children.objects[i];
        damages.CreateObject(item);
        SetUInt(item, PipboyPlayerInfoMenu_ScaleformTypeKeySC, PipboyObject_GetPrimitiveMember(record, &PipboyPlayerInfoData_TypeKeySC));
        SetFloat(item, PipboyPlayerInfoMenu_ScaleformValueKeySC, PipboyObject_GetPrimitiveMember_2(record, &PipboyPlayerInfoData_ValueKeySC));
        damages.Append(item);
        item.Release();
    }
    MovieValue resistances;
    MovieValue slots;
    view->root->Read(BSFixedString_QString(&PipboyPlayerInfoData_TotalResistKeySC), resistances);
    view->root->Read(BSFixedString_QString(&PipboyPlayerInfoData_SlotResistKeySC), slots);
    resistances.ClearElements();
    slots.ClearElements();
    PipCollection* resistanceData = PipboyObject_GetMember(player, &PipboyPlayerInfoData_TotalResistKeySC);
    PipCollection* slotData = PipboyObject_GetMember(player, &PipboyPlayerInfoData_SlotResistKeySC);
    for (uint32_t i = 0; i < PipboyArray_GetSize(resistanceData); ++i) {
        PipObject* record = resistanceData->children.objects[i];
        MovieValue item;
        resistances.CreateObject(item);
        SetUInt(item, PipboyPlayerInfoMenu_ScaleformTypeKeySC, PipboyObject_GetPrimitiveMember(record, &PipboyPlayerInfoData_TypeKeySC));
        SetFloat(item, PipboyPlayerInfoMenu_ScaleformValueKeySC, PipboyObject_GetPrimitiveMember_2(record, &PipboyPlayerInfoData_ValueKeySC));
        resistances.Append(item);
        item.Release();
    }
    MovieValue group, item;
    for (uint32_t i = 0; i < PipboyArray_GetSize(slotData); ++i) {
        PipCollection* members = slotData->children.groups[i];
        GFx_Movie_CreateArray(slots.objectInterface->movie, &group);
        for (uint32_t j = 0; j < PipboyArray_GetSize(members); ++j) {
            PipObject* record = members->children.objects[j];
            slots.CreateObject(item);
            SetUInt(item, PipboyPlayerInfoMenu_ScaleformTypeKeySC, PipboyObject_GetPrimitiveMember(record, &PipboyPlayerInfoData_TypeKeySC));
            SetFloat(item, PipboyPlayerInfoMenu_ScaleformValueKeySC, PipboyObject_GetPrimitiveMember_2(record, &PipboyPlayerInfoData_ValueKeySC));
            group.Append(item);
        }
        slots.Append(group);
    }
    item.Release();
    group.Release();
    slots.Release();
    resistances.Release();
    damages.Release();
    context.Leave();
}
}   // namespace f4m_140b9c1b0

// @f4 0x140b9d570
// <lambda_85331dbf3058ff21922e3f34997c0616>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b9d580 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_85331dbf_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9d580

// @f4 0x140b9d5f0
// <lambda_99b3916814a293d247cd4a79a4f9a314>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b9d600 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_99b39168_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9d600

// @f4 0x140b9d680
// <lambda_9d2f138e6457dc592bfa326f2ce32e18>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b9d690 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_9d2f138e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b9d690

// @f4 0x140b9d6a0
// <lambda_9d2f138e6457dc592bfa326f2ce32e18>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b9d6b0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_9d2f138e(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b9d6b0

// @f4 0x140b9d6f0
// <lambda_6b9f353af3efaff4453347ec60e4b058>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b9d700 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6b9f353a_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b9d700

// @f4 0x140b9d740
// <lambda_6b9f353af3efaff4453347ec60e4b058>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b9d750 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6b9f353a(ManagedObject* const& object)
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
}   // namespace f4m_140b9d750

// @f4 0x140b9d7c0
// PipboyObject::GetPrimitiveMember<char>   pipboyobject.h:138
namespace f4m_140b9d7d0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b9d7d0 { uint64_t key; void* value; ScatterEntry_140b9d7d0* next; };

struct ScatterTable_140b9d7d0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b9d7d0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b9d7d0* entries;

    __forceinline ScatterEntry_140b9d7d0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_140b9d7d0* result = 0;
        if (entries) {
            ScatterEntry_140b9d7d0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140b9d7d0 {
    uint8_t pad0[0x20];
    ScatterTable_140b9d7d0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b9d7d0(Owner_140b9d7d0* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b9d7d0* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b9d7d0

// @f4 0x140b9da10
// PipboyPlayerInfoMenu::`scalar deleting destructor'
namespace f4m_140b9da20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct PipboyValueChangedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPipboyValueChangedEvent@@@@)
template <>
class BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVPipboySubMenu@@)
class PipboySubMenu : public BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~PipboySubMenu() {}
};

// src: RTTI (.?AVPipboyPlayerInfoMenu@@)
class PipboyPlayerInfoMenu : public PipboySubMenu {
public:
    virtual ~PipboyPlayerInfoMenu() {}
};

// src: RTTI (slot 0 of PipboyPlayerInfoMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPlayerInfoMenu* object, unsigned int flags)
{
    object->PipboyPlayerInfoMenu::~PipboyPlayerInfoMenu();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b9da20

// @f4 0x142a88d80
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a88d90 {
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
}   // namespace f4m_142a88d90

// @f4 0x142a88db0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a88dc0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a88dc0

// @f4 0x142a88dc0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a88dd0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a88dd0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a88dd0

// @f4 0x142a88e10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a88e20 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a88e20

// @f4 0x142a88e20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a88e30 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a88e30

// @f4 0x142a88e30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a88e40 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a88e40

// @f4 0x142a88e40
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformActionPointKeySC''   pipboyplayerinfomenu.cpp:34
namespace f4m_142a88e50 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformActionPointKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformActionPointKeySC();
int atexit_f(void (*function)());

// Builds the global "CurrAP" string and schedules its release.  src: STRING "CurrAP"
int init_ScaleformActionPointKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformActionPointKeySC, "CurrAP");
    return atexit_f(destroy_ScaleformActionPointKeySC);
}
}   // namespace f4m_142a88e50

// @f4 0x142a88e70
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformCurrentHPGainKeySC''   pipboyplayerinfomenu.cpp:49
namespace f4m_142a88e80 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformCurrentHPGainKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformCurrentHPGainKeySC();
int atexit_f(void (*function)());

// Builds the global "CurrentHPGain" string and schedules its release.  src: STRING "CurrentHPGain"
int init_ScaleformCurrentHPGainKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformCurrentHPGainKeySC, "CurrentHPGain");
    return atexit_f(destroy_ScaleformCurrentHPGainKeySC);
}
}   // namespace f4m_142a88e80

// @f4 0x142a88ea0
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformCurrentHealthKeySC''   pipboyplayerinfomenu.cpp:26
namespace f4m_142a88eb0 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformCurrentHealthKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformCurrentHealthKeySC();
int atexit_f(void (*function)());

// Builds the global "CurrHP" string and schedules its release.  src: STRING "CurrHP"
int init_ScaleformCurrentHealthKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformCurrentHealthKeySC, "CurrHP");
    return atexit_f(destroy_ScaleformCurrentHealthKeySC);
}
}   // namespace f4m_142a88eb0

// @f4 0x142a88ed0
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformDateDayKeySC''   pipboyplayerinfomenu.cpp:41
namespace f4m_142a88ee0 {
extern char PipboyPlayerInfoMenu_ScaleformDateDayKeySC;
extern char destroy_ScaleformDateDayKeySC;
extern void BSFixedStringCS_ctor(char*, const char*);
extern void atexit_f(char*);

void init_ScaleformDateDayKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformDateDayKeySC, "DateDay");
    atexit_f(&destroy_ScaleformDateDayKeySC);
}
}   // namespace f4m_142a88ee0

// @f4 0x142a88f00
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformDateMonthKeySC''   pipboyplayerinfomenu.cpp:40
namespace f4m_142a88f10 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformDateMonthKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformDateMonthKeySC();
int atexit_f(void (*function)());

// Builds the global "DateMonth" string and schedules its release.  src: STRING "DateMonth"
int init_ScaleformDateMonthKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformDateMonthKeySC, "DateMonth");
    return atexit_f(destroy_ScaleformDateMonthKeySC);
}
}   // namespace f4m_142a88f10

// @f4 0x142a88f30
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformDateYearKeySC''   pipboyplayerinfomenu.cpp:42
namespace f4m_142a88f40 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformDateYearKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformDateYearKeySC();
int atexit_f(void (*function)());

// Builds the global "DateYear" string and schedules its release.  src: STRING "DateYear"
int init_ScaleformDateYearKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformDateYearKeySC, "DateYear");
    return atexit_f(destroy_ScaleformDateYearKeySC);
}
}   // namespace f4m_142a88f40

// @f4 0x142a88f60
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformExperienceKeySC''   pipboyplayerinfomenu.cpp:37
namespace f4m_142a88f70 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformExperienceKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformExperienceKeySC();
int atexit_f(void (*function)());

// Builds the global "experience" string and schedules its release.  src: STRING "experience"
int init_ScaleformExperienceKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformExperienceKeySC, "experience");
    return atexit_f(destroy_ScaleformExperienceKeySC);
}
}   // namespace f4m_142a88f70

// @f4 0x142a88f90
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformExperiencePercentKeySC''   pipboyplayerinfomenu.cpp:38
namespace f4m_142a88fa0 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformExperiencePercentKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformExperiencePercentKeySC();
int atexit_f(void (*function)());

// Builds the global "XPProgressPct" string and schedules its release.  src: STRING "XPProgressPct"
int init_ScaleformExperiencePercentKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformExperiencePercentKeySC, "XPProgressPct");
    return atexit_f(destroy_ScaleformExperiencePercentKeySC);
}
}   // namespace f4m_142a88fa0

// @f4 0x142a88fc0
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformGoldKeySC''   pipboyplayerinfomenu.cpp:30
namespace f4m_142a88fd0 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformGoldKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformGoldKeySC();
int atexit_f(void (*function)());

// Builds the global "Caps" string and schedules its release.  src: STRING "Caps"
int init_ScaleformGoldKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformGoldKeySC, "Caps");
    return atexit_f(destroy_ScaleformGoldKeySC);
}
}   // namespace f4m_142a88fd0

// @f4 0x142a88ff0
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformInventoryEncumbranceKeySC''   pipboyplayerinfomenu.cpp:28
namespace f4m_142a89000 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformInventoryEncumbranceKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformInventoryEncumbranceKeySC();
int atexit_f(void (*function)());

// Builds the global "CurrWeight" string and schedules its release.  src: STRING "CurrWeight"
int init_ScaleformInventoryEncumbranceKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformInventoryEncumbranceKeySC, "CurrWeight");
    return atexit_f(destroy_ScaleformInventoryEncumbranceKeySC);
}
}   // namespace f4m_142a89000

// @f4 0x142a89020
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformLevelKeySC''   pipboyplayerinfomenu.cpp:36
namespace f4m_142a89030 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformLevelKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformLevelKeySC();
int atexit_f(void (*function)());

// Builds the global "XPLevel" string and schedules its release.  src: STRING "XPLevel"
int init_ScaleformLevelKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformLevelKeySC, "XPLevel");
    return atexit_f(destroy_ScaleformLevelKeySC);
}
}   // namespace f4m_142a89030

// @f4 0x142a89050
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformMaxActionPointKeySC''   pipboyplayerinfomenu.cpp:35
namespace f4m_142a89060 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformMaxActionPointKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformMaxActionPointKeySC();
int atexit_f(void (*function)());

// Builds the global "MaxAP" string and schedules its release.  src: STRING "MaxAP"
int init_ScaleformMaxActionPointKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformMaxActionPointKeySC, "MaxAP");
    return atexit_f(destroy_ScaleformMaxActionPointKeySC);
}
}   // namespace f4m_142a89060

// @f4 0x142a89080
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformMaxHealthKeySC''   pipboyplayerinfomenu.cpp:27
namespace f4m_142a89090 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformMaxHealthKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformMaxHealthKeySC();
int atexit_f(void (*function)());

// Builds the global "MaxHP" string and schedules its release.  src: STRING "MaxHP"
int init_ScaleformMaxHealthKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformMaxHealthKeySC, "MaxHP");
    return atexit_f(destroy_ScaleformMaxHealthKeySC);
}
}   // namespace f4m_142a89090

// @f4 0x142a890b0
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformMaxInventoryEncumbranceKeySC''   pipboyplayerinfomenu.cpp:29
namespace f4m_142a890c0 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformMaxInventoryEncumbranceKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformMaxInventoryEncumbranceKeySC();
int atexit_f(void (*function)());

// Builds the global "MaxWeight" string and schedules its release.  src: STRING "MaxWeight"
int init_ScaleformMaxInventoryEncumbranceKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformMaxInventoryEncumbranceKeySC, "MaxWeight");
    return atexit_f(destroy_ScaleformMaxInventoryEncumbranceKeySC);
}
}   // namespace f4m_142a890c0

// @f4 0x142a890e0
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformMaxStaminaKeySC''   pipboyplayerinfomenu.cpp:33
namespace f4m_142a890f0 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformMaxStaminaKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformMaxStaminaKeySC();
int atexit_f(void (*function)());

// Builds the global "maxStamina" string and schedules its release.  src: STRING "maxStamina"
int init_ScaleformMaxStaminaKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformMaxStaminaKeySC, "maxStamina");
    return atexit_f(destroy_ScaleformMaxStaminaKeySC);
}
}   // namespace f4m_142a890f0

// @f4 0x142a89110
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformPerkPointsKeySC''   pipboyplayerinfomenu.cpp:31
namespace f4m_142a89120 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformPerkPointsKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformPerkPointsKeySC();
int atexit_f(void (*function)());

// Builds the global "PerkPoints" string and schedules its release.  src: STRING "PerkPoints"
int init_ScaleformPerkPointsKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformPerkPointsKeySC, "PerkPoints");
    return atexit_f(destroy_ScaleformPerkPointsKeySC);
}
}   // namespace f4m_142a89120

// @f4 0x142a89140
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformPlayerNameKeySC''   pipboyplayerinfomenu.cpp:39
namespace f4m_142a89150 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformPlayerNameKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformPlayerNameKeySC();
int atexit_f(void (*function)());

// Builds the global "PlayerName" string and schedules its release.  src: STRING "PlayerName"
int init_ScaleformPlayerNameKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformPlayerNameKeySC, "PlayerName");
    return atexit_f(destroy_ScaleformPlayerNameKeySC);
}
}   // namespace f4m_142a89150

// @f4 0x142a89170
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformSlotResistKeySC''   pipboyplayerinfomenu.cpp:46
namespace f4m_142a89180 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformSlotResistKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformSlotResistKeySC();
int atexit_f(void (*function)());

// Builds the global "SlotResists" string and schedules its release.  src: STRING "SlotResists"
int init_ScaleformSlotResistKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformSlotResistKeySC, "SlotResists");
    return atexit_f(destroy_ScaleformSlotResistKeySC);
}
}   // namespace f4m_142a89180

// @f4 0x142a891a0
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformStaminaKeySC''   pipboyplayerinfomenu.cpp:32
namespace f4m_142a891b0 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformStaminaKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformStaminaKeySC();
int atexit_f(void (*function)());

// Builds the global "stamina" string and schedules its release.  src: STRING "stamina"
int init_ScaleformStaminaKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformStaminaKeySC, "stamina");
    return atexit_f(destroy_ScaleformStaminaKeySC);
}
}   // namespace f4m_142a891b0

// @f4 0x142a891d0
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformTimeHourKeySC''   pipboyplayerinfomenu.cpp:43
namespace f4m_142a891e0 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformTimeHourKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformTimeHourKeySC();
int atexit_f(void (*function)());

// Builds the global "TimeHour" string and schedules its release.  src: STRING "TimeHour"
int init_ScaleformTimeHourKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformTimeHourKeySC, "TimeHour");
    return atexit_f(destroy_ScaleformTimeHourKeySC);
}
}   // namespace f4m_142a891e0

// @f4 0x142a89200
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformTotalDamageKeySC''   pipboyplayerinfomenu.cpp:44
namespace f4m_142a89210 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformTotalDamageKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformTotalDamageKeySC();
int atexit_f(void (*function)());

// Builds the global "TotalDamages" string and schedules its release.  src: STRING "TotalDamages"
int init_ScaleformTotalDamageKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformTotalDamageKeySC, "TotalDamages");
    return atexit_f(destroy_ScaleformTotalDamageKeySC);
}
}   // namespace f4m_142a89210

// @f4 0x142a89230
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformTotalResistKeySC''   pipboyplayerinfomenu.cpp:45
namespace f4m_142a89240 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformTotalResistKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformTotalResistKeySC();
int atexit_f(void (*function)());

// Builds the global "TotalResists" string and schedules its release.  src: STRING "TotalResists"
int init_ScaleformTotalResistKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformTotalResistKeySC, "TotalResists");
    return atexit_f(destroy_ScaleformTotalResistKeySC);
}
}   // namespace f4m_142a89240

// @f4 0x142a89260
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformTypeKeySC''   pipboyplayerinfomenu.cpp:47
namespace f4m_142a89270 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformTypeKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformTypeKeySC();
int atexit_f(void (*function)());

// Builds the global "type" string and schedules its release.  src: STRING "type"
int init_ScaleformTypeKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformTypeKeySC, "type");
    return atexit_f(destroy_ScaleformTypeKeySC);
}
}   // namespace f4m_142a89270

// @f4 0x142a89290
// `dynamic initializer for 'PipboyPlayerInfoMenu::ScaleformValueKeySC''   pipboyplayerinfomenu.cpp:48
namespace f4m_142a892a0 {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformValueKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformValueKeySC();
int atexit_f(void (*function)());

// Builds the global "value" string and schedules its release.  src: STRING "value"
int init_ScaleformValueKeySC()
{
    BSFixedStringCS_ctor(&PipboyPlayerInfoMenu_ScaleformValueKeySC, "value");
    return atexit_f(destroy_ScaleformValueKeySC);
}
}   // namespace f4m_142a892a0

// @f4 0x142a892c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a892d0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a892d0

// @f4 0x142a892e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a892f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a892f0

// @f4 0x142a89300
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a89310 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a89310

// @f4 0x142a89310
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a89320 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a89320

// @f4 0x142a89330
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a89340 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a89340

// @f4 0x142a89350
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a89360 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a89360

// @f4 0x142a89370
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a89380 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a89380

// @f4 0x142a89390
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a893a0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a684f4;
extern float DAT_145a684f8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a684f4 = fBS2HkScaleSC_f;
    DAT_145a684f8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a893a0

// @f4 0x142a893c0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a893d0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a684e4;
extern float DAT_145a684e8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a684e4 = fHk2BSScaleSC;
    DAT_145a684e8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a893d0

// @f4 0x142bcf580
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcf590 {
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
}   // namespace f4m_142bcf590

// @f4 0x142bcf5e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcf5f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bcf5f0

// @f4 0x142bcf5f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcf600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bcf600

// @f4 0x142bcf600
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bcf610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bcf610

// @f4 0x142bcf610
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformActionPointKeySC''
namespace f4m_142bcf620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformActionPointKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformActionPointKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformActionPointKeySC); }
}   // namespace f4m_142bcf620

// @f4 0x142bcf620
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformCurrentHPGainKeySC''
namespace f4m_142bcf630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformCurrentHPGainKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformCurrentHPGainKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformCurrentHPGainKeySC); }
}   // namespace f4m_142bcf630

// @f4 0x142bcf630
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformCurrentHealthKeySC''
namespace f4m_142bcf640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformCurrentHealthKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformCurrentHealthKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformCurrentHealthKeySC); }
}   // namespace f4m_142bcf640

// @f4 0x142bcf640
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformDateDayKeySC''
namespace f4m_142bcf650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformDateDayKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformDateDayKeySC_2() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformDateDayKeySC); }
}   // namespace f4m_142bcf650

// @f4 0x142bcf650
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformDateMonthKeySC''
namespace f4m_142bcf660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformDateMonthKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformDateMonthKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformDateMonthKeySC); }
}   // namespace f4m_142bcf660

// @f4 0x142bcf660
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformDateYearKeySC''
namespace f4m_142bcf670 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformDateYearKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformDateYearKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformDateYearKeySC); }
}   // namespace f4m_142bcf670

// @f4 0x142bcf670
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformExperienceKeySC''
namespace f4m_142bcf680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformExperienceKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformExperienceKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformExperienceKeySC); }
}   // namespace f4m_142bcf680

// @f4 0x142bcf680
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformExperiencePercentKeySC''
namespace f4m_142bcf690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformExperiencePercentKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformExperiencePercentKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformExperiencePercentKeySC); }
}   // namespace f4m_142bcf690

// @f4 0x142bcf690
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformGoldKeySC''
namespace f4m_142bcf6a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformGoldKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformGoldKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformGoldKeySC); }
}   // namespace f4m_142bcf6a0

// @f4 0x142bcf6a0
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformInventoryEncumbranceKeySC''
namespace f4m_142bcf6b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformInventoryEncumbranceKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformInventoryEncumbranceKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformInventoryEncumbranceKeySC); }
}   // namespace f4m_142bcf6b0

// @f4 0x142bcf6b0
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformLevelKeySC''
namespace f4m_142bcf6c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformLevelKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformLevelKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformLevelKeySC); }
}   // namespace f4m_142bcf6c0

// @f4 0x142bcf6c0
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformMaxActionPointKeySC''
namespace f4m_142bcf6d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformMaxActionPointKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformMaxActionPointKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformMaxActionPointKeySC); }
}   // namespace f4m_142bcf6d0

// @f4 0x142bcf6d0
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformMaxHealthKeySC''
namespace f4m_142bcf6e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformMaxHealthKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformMaxHealthKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformMaxHealthKeySC); }
}   // namespace f4m_142bcf6e0

// @f4 0x142bcf6e0
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformMaxInventoryEncumbranceKeySC''
namespace f4m_142bcf6f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformMaxInventoryEncumbranceKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformMaxInventoryEncumbranceKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformMaxInventoryEncumbranceKeySC); }
}   // namespace f4m_142bcf6f0

// @f4 0x142bcf6f0
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformMaxStaminaKeySC''
namespace f4m_142bcf700 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformMaxStaminaKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformMaxStaminaKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformMaxStaminaKeySC); }
}   // namespace f4m_142bcf700

// @f4 0x142bcf700
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformPerkPointsKeySC''
namespace f4m_142bcf710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformPerkPointsKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformPerkPointsKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformPerkPointsKeySC); }
}   // namespace f4m_142bcf710

// @f4 0x142bcf710
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformPlayerNameKeySC''
namespace f4m_142bcf720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformPlayerNameKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformPlayerNameKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformPlayerNameKeySC); }
}   // namespace f4m_142bcf720

// @f4 0x142bcf720
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformSlotResistKeySC''
namespace f4m_142bcf730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformSlotResistKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformSlotResistKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformSlotResistKeySC); }
}   // namespace f4m_142bcf730

// @f4 0x142bcf730
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformStaminaKeySC''
namespace f4m_142bcf740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformStaminaKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformStaminaKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformStaminaKeySC); }
}   // namespace f4m_142bcf740

// @f4 0x142bcf740
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformTimeHourKeySC''
namespace f4m_142bcf750 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformTimeHourKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformTimeHourKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformTimeHourKeySC); }
}   // namespace f4m_142bcf750

// @f4 0x142bcf750
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformTotalDamageKeySC''
namespace f4m_142bcf760 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformTotalDamageKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformTotalDamageKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformTotalDamageKeySC); }
}   // namespace f4m_142bcf760

// @f4 0x142bcf760
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformTotalResistKeySC''
namespace f4m_142bcf770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformTotalResistKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformTotalResistKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformTotalResistKeySC); }
}   // namespace f4m_142bcf770

// @f4 0x142bcf770
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformTypeKeySC''
namespace f4m_142bcf780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformTypeKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformTypeKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformTypeKeySC); }
}   // namespace f4m_142bcf780

// @f4 0x142bcf780
// `dynamic atexit destructor for 'PipboyPlayerInfoMenu::ScaleformValueKeySC''
namespace f4m_142bcf790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformValueKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformValueKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformValueKeySC); }
}   // namespace f4m_142bcf790
