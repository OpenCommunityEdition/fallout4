#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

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
