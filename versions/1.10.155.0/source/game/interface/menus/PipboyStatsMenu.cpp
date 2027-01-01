#include "f4_common.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140b9e540
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b9e550 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9e550

// @f4 0x140b9e590
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b9e5a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b9e5a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b9e5a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b9e5a0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140b9e5a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140b9e5a0** item)
{
    EntryManager140b9e5a0* manager = DAT_1458cd0a0;
    Entry140b9e5a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b9e5a0

// @f4 0x140b9e5e0
// PipboyStatsMenu::PipboyStatsMenu   pipboystatsmenu.cpp:42
namespace f4m_140b9e5f0 {
struct PipboyStatsMenuVTable;

// src: RTTI for the menu name. The inherited state is opaque here.
struct PipboyStatsMenu
{
    const PipboyStatsMenuVTable* vtable;
    uintptr_t submenuState;
    uintptr_t submenuContext;
    int32_t selectedEntry;  // src: reasoned name for the signed selection sentinel.
    bool selectionChanged;  // src: reasoned name for the cleared selection state.
    bool refreshPending;    // src: reasoned name for the cleared refresh state.
};

extern const PipboyStatsMenuVTable DAT_142d23b88;
void PipboySubMenu_ctor(PipboyStatsMenu* menu);

// src: RTTI for the menu name and the initialization of a new instance.
PipboyStatsMenu* ConstructPipboyStatsMenu(PipboyStatsMenu* menu)
{
    PipboySubMenu_ctor(menu);
    menu->vtable = &DAT_142d23b88;
    menu->selectedEntry = -1;
    menu->selectionChanged = false;
    menu->refreshPending = false;
    return menu;
}
}   // namespace f4m_140b9e5f0

// @f4 0x140b9e620
// PipboyStatsMenu::UpdateData   pipboystatsmenu.cpp:47
namespace f4m_140b9e630 {
struct FixedString { const char* text; };
struct MovieInterface;
struct MovieValue;
void Value_ObjectInterface_SetMember(MovieInterface*, void*, const char*, const MovieValue*, bool);
void Value_ObjectInterface_ObjectRelease(MovieInterface*, MovieValue*, void*);
struct MovieValue {
    MovieInterface* objectInterface;
    enum Type { UInt = 4, Number = 5, Display = 10, Mask = 0x8f } type;
    union { uint32_t integer; double floating; void* object; } data;
    void* movieState;
    explicit MovieValue(uint32_t value) : objectInterface(0), type(UInt) { data.integer = value; }
    explicit MovieValue(float value) : objectInterface(0), type(Number) { data.floating = value; }
    void Release() {
        if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0)
            Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
    }
    void Set(const char* name, MovieValue& value) {
        Value_ObjectInterface_SetMember(objectInterface, data.object, name, &value, (type & Mask) == Display);
    }
};

struct PipValue {
    void* dispatch;
    uint32_t id, flags;
    void* owner;
    union { float floating; uint32_t integer; bool boolean; int32_t signedInteger; FixedString string; } data;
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
            HashEntry* entry = entries + (static_cast<size_t>(capacity - 1) & hash);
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

struct PipDataManager { unsigned char dataGroups[0x168]; PipObject* stats; };
extern PipDataManager* DAT_1458d0af0;
extern FixedString PipboyStatsData_StimpakCountKeySC;
extern FixedString PipboyStatsData_RadawayCountKeySC;
extern FixedString PipboyStatsData_HeadConditionKeySC;
extern FixedString PipboyStatsData_TorsoConditionKeySC;
extern FixedString PipboyStatsData_LArmConditionKeySC;
extern FixedString PipboyStatsData_RArmConditionKeySC;
extern FixedString PipboyStatsData_LLegConditionKeySC;
extern FixedString PipboyStatsData_RLegConditionKeySC;
extern FixedString PipboyStatsData_HeadFlagKeySC;
extern FixedString PipboyStatsData_BodyFlagKeySC;
struct StatsMenu {
    void* methods;
    MovieValue* display;
    void Set(const char* name, MovieValue& value) {
        display->Set(name, value);
        value.Release();
    }
};
void PipboyStatsMenu_UpdateActiveEffects(StatsMenu*);
void PipboyStatsMenu_UpdateData(StatsMenu* menu) {
    PipObject* stats = DAT_1458d0af0->stats;
    {
        MovieValue value(stats->Get(PipboyStatsData_StimpakCountKeySC)->data.integer);
        menu->Set("StimpakCount", value);
    }
    {
        MovieValue value(stats->Get(PipboyStatsData_RadawayCountKeySC)->data.integer);
        menu->Set("RadawayCount", value);
    }
    {
        MovieValue value(stats->Get(PipboyStatsData_HeadConditionKeySC)->data.floating);
        menu->Set("HeadCondition", value);
    }
    {
        MovieValue value(stats->Get(PipboyStatsData_TorsoConditionKeySC)->data.floating);
        menu->Set("TorsoCondition", value);
    }
    {
        MovieValue value(stats->Get(PipboyStatsData_LArmConditionKeySC)->data.floating);
        menu->Set("LArmCondition", value);
    }
    {
        MovieValue value(stats->Get(PipboyStatsData_RArmConditionKeySC)->data.floating);
        menu->Set("RArmCondition", value);
    }
    {
        MovieValue value(stats->Get(PipboyStatsData_LLegConditionKeySC)->data.floating);
        menu->Set("LLegCondition", value);
    }
    {
        MovieValue value(stats->Get(PipboyStatsData_RLegConditionKeySC)->data.floating);
        menu->Set("RLegCondition", value);
    }
    {
        MovieValue value(stats->Get(PipboyStatsData_HeadFlagKeySC)->data.integer);
        menu->Set("HeadFlags", value);
    }
    {
        MovieValue value(stats->Get(PipboyStatsData_BodyFlagKeySC)->data.integer);
        menu->Set("BodyFlags", value);
    }
    PipboyStatsMenu_UpdateActiveEffects(menu);
}
}   // namespace f4m_140b9e630

// @f4 0x140b9ee00
// PipboyStatsMenu::UpdateActiveEffects   pipboystatsmenu.cpp:68
namespace f4m_140b9ee10 {
struct FixedString { const char* text; };
struct MovieInterface {void* methods; void* movie;};
struct MovieValue;
void Value_ObjectInterface_SetMember(MovieInterface*, void*, const char*, const MovieValue*, bool);
void Value_ObjectInterface_ObjectRelease(MovieInterface*, MovieValue*, void*);
struct MovieValue {
    MovieInterface* objectInterface;
    enum Type { Undefined, Boolean = 2, String = 6, Array = 9, UInt = 4, Number = 5, Display = 10, Mask = 0x8f } type;
    union { uint32_t integer; double floating; void* object; bool boolean; const char* text; } data;
    void* movieState;
    MovieValue() : objectInterface(0), type(Undefined) {}
    explicit MovieValue(bool v) : objectInterface(0), type(Boolean) { data.boolean = v; }
    explicit MovieValue(const char* v) : objectInterface(0), type(String) { data.text = v; }
    explicit MovieValue(uint32_t value) : objectInterface(0), type(UInt) { data.integer = value; }
    explicit MovieValue(float value) : objectInterface(0), type(Number) { data.floating = value; }
    void Release() {
        if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0)
            Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
    }
    void Clear() {
        if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0) {
            Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    void Set(const char* name, MovieValue& value) {
        Value_ObjectInterface_SetMember(objectInterface, data.object, name, &value, (type & Mask) == Display);
    }
};

struct PipValue {
    void* dispatch;
    uint32_t id, flags;
    void* owner;
    union { float floating; uint32_t integer; bool boolean; int32_t signedInteger; FixedString string; } data;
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
            HashEntry* entry = entries + (static_cast<size_t>(capacity - 1) & hash);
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


struct PipCollection { void* methods; uint64_t id, owner; PipObject** objects; };
struct PipDataManager { unsigned char otherGroups[0x170]; PipCollection* activeEffects; };
extern PipDataManager* DAT_1458d0af0;
struct StatsMenu { void* methods; MovieValue* display; };
struct BSString {
    char* text;
    uint16_t length, capacity;
    BSString() : text(0), length(0), capacity(0) {}
};
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*,uint32_t*);
void MemoryManager_Deallocate(MemoryManager*,void*,bool);
void BSStringT_Set(BSString*,const char*,uint32_t);
bool Value_ObjectInterface_GetMember(MovieInterface*, void*, const char*, MovieValue*, bool);
void Value_ObjectInterface_RemoveElements(MovieInterface*, void*, uint32_t, int32_t);
void GFx_Movie_CreateObject(void*, MovieValue*, const char*, MovieValue*, uint32_t);
void GFx_Movie_CreateArray(void*, MovieValue*);
void Value_ObjectInterface_PushBack(MovieInterface*, void*, MovieValue*);
uint32_t PipboyArray_GetSize(PipCollection*);
extern __declspec(thread) int32_t etMemContextS;
extern FixedString PipboyStatsData_ActiveEffectSourceNameKeySC, PipboyStatsData_ActiveEffectTypeKeySC, PipboyStatsData_ActiveEffectsArrayKeySC, PipboyStatsData_ActiveEffectEntryNameKeySC, PipboyStatsData_ActiveEffectEntryValueKeySC, PipboyStatsData_ActiveEffectEntryDurationKeySC, PipboyStatsData_ActiveEffectEntryActiveKeySC, PipboyStatsData_ActiveEffectEntryCustomDescKeySC, PipboyStatsData_ActiveEffectEntryShowPercentKeySC;
template<class T> inline void SetProperty(MovieValue& object, const char* name, T input) {
    MovieValue value(input);
    object.Set(name, value);
    value.Release();
}
inline char* TakeText(BSString& text) {
    char* data = text.text;
    text.text = 0;
    text.length = text.capacity = 0;
    return data;
}
inline void FreeText(char* data) {
    if (data) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, data, false);
    }
}
struct AllocationContext {
    int32_t previous;
    void Enter(int32_t context) { previous = etMemContextS; etMemContextS = context; }
    void Leave() { etMemContextS = previous; }
};
void PipboyStatsMenu_UpdateActiveEffects(StatsMenu* menu) {
    AllocationContext allocation;
    allocation.Enter(0x44);
    MovieValue active;
    MovieValue* display = menu->display;
    Value_ObjectInterface_GetMember(display->objectInterface, display->data.object, "ActiveEffects", &active, (display->type & MovieValue::Mask) == MovieValue::Display);
    if ((active.type & MovieValue::Mask) == MovieValue::Array) {
        Value_ObjectInterface_RemoveElements(active.objectInterface, active.data.object, 0, -1);
        void* movie = active.objectInterface->movie;
        PipCollection* groups = DAT_1458d0af0->activeEffects;
        MovieValue group;
        for (uint32_t i=0; i<PipboyArray_GetSize(groups); ++i) {
            PipObject* record = groups->objects[i];
            uint32_t type = record->Get(PipboyStatsData_ActiveEffectTypeKeySC)->data.integer;
            if (type == 59) continue;
            PipCollection* children = reinterpret_cast<PipCollection*>(record->Get(PipboyStatsData_ActiveEffectsArrayKeySC));
            MovieValue effects, effect;
            for (uint32_t j=0; j<PipboyArray_GetSize(children); ++j) {
                PipObject* child = children->objects[j];
                if (!child->Get(PipboyStatsData_ActiveEffectEntryActiveKeySC)->data.boolean) continue;
                GFx_Movie_CreateObject(movie,&effect,0,0,0);
                {
                    const char* label = child->Get(PipboyStatsData_ActiveEffectEntryNameKeySC)->data.string.text;
                    BSString text;
                    BSStringT_Set(&text, label ? label : "", 0);
                    char* data = TakeText(text);
                    MovieValue name(data ? data : "");
                    effect.Set("text", name);
                    name.Clear();
                    FreeText(data);
                }
                {
                    MovieValue value(child->Get(PipboyStatsData_ActiveEffectEntryValueKeySC)->data.floating);
                    effect.Set("value", value);
                    value.Release();
                }
                if (child->Get(PipboyStatsData_ActiveEffectEntryDurationKeySC)) {
                    MovieValue duration(child->Get(PipboyStatsData_ActiveEffectEntryDurationKeySC)->data.floating);
                    effect.Set("duration", duration);
                    duration.Release();
                }
                SetProperty(effect,"showAsPercent",child->Get(PipboyStatsData_ActiveEffectEntryShowPercentKeySC)->data.boolean);
                if (PipValue* custom = child->Get(PipboyStatsData_ActiveEffectEntryCustomDescKeySC))
                    SetProperty(effect,"usesCustomDesc",custom->data.boolean);
                if (!(effects.type & MovieValue::Mask)) GFx_Movie_CreateArray(movie,&effects);
                Value_ObjectInterface_PushBack(effects.objectInterface,effects.data.object,&effect);
            }
            if (effects.type & MovieValue::Mask) {
                GFx_Movie_CreateObject(movie,&group,0,0,0);
                {
                    const char* label = record->Get(PipboyStatsData_ActiveEffectSourceNameKeySC)->data.string.text;
                    BSString text;
                    BSStringT_Set(&text, label ? label : "", 0);
                    char* data = TakeText(text);
                    MovieValue name(data ? data : "");
                    group.Set("text", name);
                    name.Clear();
                    FreeText(data);
                }
                SetProperty(group,"type",type);
                group.Set("effects",effects);
                Value_ObjectInterface_PushBack(active.objectInterface,active.data.object,&group);
            }
            effect.Clear();
            effects.Clear();
        }
        group.Clear();
    }
    active.Clear();
    allocation.Leave();
}
}   // namespace f4m_140b9ee10

// @f4 0x140b9f8b0
// PipboyStatsMenu::UseStimpak   pipboystatsmenu.cpp:137
namespace f4m_140b9f8c0 {
class TESBoundObject : public TESForm
{
};

class TESObjectREFR : public TESForm
{
public:
    unsigned GetInventoryObjectCount(const TESBoundObject* object) const;
};

class Actor : public TESObjectREFR
{
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    volatile long m_uiRefCount;
};

class BGSEquipSlot
{
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* form, TBO_InstanceData* instance);
    TESForm* pForm;
    TBO_InstanceData* pInstanceData;
};

class ActorEquipManager
{
public:
    bool EquipObject(Actor* actor, const BGSObjectInstance& object, unsigned int auiStackCount, unsigned int auiQueueMode,
                     const BGSEquipSlot* equipSlot, bool a6, bool a7, bool a8, bool a9, bool a10);
};

namespace UIUtils
{
void PlayPipboySound(const char* name);
}

extern Actor* pPlayer;
extern TESBoundObject* DAT_1459dcbb0;
extern ActorEquipManager* DAT_1459d75c8;

class PipboyStatsMenu
{
public:
    void UseStimpak();
};

// src: PC_PDB_2019 0x140b9f8c0
void PipboyStatsMenu::UseStimpak()
{
    if (pPlayer->GetInventoryObjectCount(DAT_1459dcbb0) > 0)
    {
        BGSObjectInstance object(DAT_1459dcbb0, 0);
        DAT_1459d75c8->EquipObject(pPlayer, object, 0, 1, 0, false, false, true, false, false);
        TBO_InstanceData* instanceData = object.pInstanceData;
        if (instanceData && _InterlockedDecrement(&instanceData->m_uiRefCount) == 0)
            delete instanceData;
    }
    else
    {
        UIUtils::PlayPipboySound("UIMenuCancel");
    }
}
}   // namespace f4m_140b9f8c0

// @f4 0x140b9f960
// PipboyStatsMenu::UseRadaway   pipboystatsmenu.cpp:150
namespace f4m_140b9f970 {
void BGSObjectInstance_ctor(void*, char*, uint32_t);
void ActorEquipManager_EquipObject(char*, char*, void*, uint32_t, uint32_t, uint64_t, uint8_t, uint8_t, uint8_t, uint8_t, uint8_t);
extern char* DAT_1459d75c8;
extern char* DAT_1459dcc20;
extern char* pPlayer;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyStatsMenu_UseRadaway()
{
    struct Local60 {
        uint64_t f0;
        char* f8;
    };
    Local60 out1;
    char* value1 = DAT_1459dcc20;
    BGSObjectInstance_ctor(&out1, value1, 0);
    char* value3 = pPlayer;
    char* value4 = DAT_1459d75c8;
    ActorEquipManager_EquipObject(value4, value3, &out1, 0, 0x1, 0x0, 0x0, 0x0, 0x1, 0x0, 0x0);
    char* value6 = out1.f8;
    if (value6 != 0) {
        long value7 = _InterlockedDecrement(reinterpret_cast<long*>((value6 + 0x8)));
        if (value7 == 0) {
            char* value8 = *reinterpret_cast<char**>(value6);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value6))[0](value6, 1);
        }
    }
}
}   // namespace f4m_140b9f970

// @f4 0x140b9f9f0
// PipboyStatsMenu::PlayPerkSound   pipboystatsmenu.cpp:156
namespace f4m_140b9fa00 {
struct BSISoundDescriptor;

struct BGSSoundDescriptor {
    BSISoundDescriptor* GetInterface() { return reinterpret_cast<BSISoundDescriptor*>(reinterpret_cast<uint8_t*>(this) + 0x20); }
};

class TESForm {
public:
    const void* const* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class BGSSoundDescriptorForm : public TESForm {
public:
    BGSSoundDescriptor* GetDescriptor() { return *reinterpret_cast<BGSSoundDescriptor**>(reinterpret_cast<uint8_t*>(this) + 0x88); }
};

struct BSSoundHandle {
    uint32_t soundID;
    bool assumeSuccess;
    uint32_t state;

    bool BSSoundHandle_Stop();
    bool BSSoundHandle_Play();
};

struct BSAudioManager {
    bool BSAudioManager_GetSoundHandle(BSSoundHandle* handle, BSISoundDescriptor* descriptor, float delay, uint32_t flags, void* source);
};

BSAudioManager* BSAudioManager_QInstance();
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

struct SoundEmitter {
    void* unk00;
    void* unk08;
    void* unk10;
    BSSoundHandle sound;

    void PipboyStatsMenu_PlayPerkSound(uint32_t formID);
};

// Replaces the emitter's sound with the sound descriptor form of the given ID and starts it.
void SoundEmitter::PipboyStatsMenu_PlayPerkSound(uint32_t formID)
{
    BGSSoundDescriptor* descriptor = 0;
    TESForm* form = TESForm_GetFormByNumericID(formID);
    if (form && form->formType == 0x5f) {
        descriptor = static_cast<BGSSoundDescriptorForm*>(form)->GetDescriptor();
    }
    sound.BSSoundHandle_Stop();
    if (descriptor) {
        BSAudioManager_QInstance()->BSAudioManager_GetSoundHandle(&sound, descriptor->GetInterface(), 0.0f, 0x10, 0);
        sound.BSSoundHandle_Play();
    }
}
}   // namespace f4m_140b9fa00

// @f4 0x140b9fa70
// PipboyStatsMenu::StopPerkSound   pipboystatsmenu.cpp:175
namespace f4m_140b9fa80 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void BSSoundHandle_Stop(void*);

void PipboyStatsMenu_StopPerkSound(Object* apArg1)
{
    BSSoundHandle_Stop(&apArg1->m18);
}
}   // namespace f4m_140b9fa80

// @f4 0x140b9fa80
// <lambda_4fde7147c806d377eb78af70c7c5cb04>::<lambda_4fde7147c806d377eb78af70c7c5cb04>   bsqueuedresourcecollection.h:216
namespace f4m_140b9fa90 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_4fde7147_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140b9fa90

// @f4 0x140b9fa90
// <lambda_4fde7147c806d377eb78af70c7c5cb04>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b9faa0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_4fde7147_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9faa0

// @f4 0x140b9fb10
// <lambda_d1b6a301a20d2f15889f7a36c04def2c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b9fb20 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d1b6a301_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9fb20

// @f4 0x140b9fb90
// <lambda_23f0b50025960c8998d8263b83ba1a7e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b9fba0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_23f0b500_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9fba0

// @f4 0x140b9fc20
// <lambda_86e93fdf09783e7313751604c73c3ad2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b9fc30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_86e93fdf_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b9fc30

// @f4 0x140b9fc40
// <lambda_86e93fdf09783e7313751604c73c3ad2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b9fc50 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_86e93fdf(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b9fc50

// @f4 0x140b9fc90
// <lambda_0edc3a3eef6996453406449d573e3b56>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b9fca0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0edc3a3e_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b9fca0

// @f4 0x140b9fce0
// <lambda_0edc3a3eef6996453406449d573e3b56>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b9fcf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0edc3a3e(ManagedObject* const& object)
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
}   // namespace f4m_140b9fcf0

// @f4 0x140b9fd40
// <lambda_e94d7415985497147e48c7c18116a0aa>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b9fd50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e94d7415_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b9fd50

// @f4 0x140b9fd90
// <lambda_e94d7415985497147e48c7c18116a0aa>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b9fda0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e94d7415(ManagedObject* const& object)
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
}   // namespace f4m_140b9fda0

// @f4 0x140b9fdf0
// PipboyStatsMenu::`scalar deleting destructor'
namespace f4m_140b9fe00 {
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

// src: RTTI (.?AVPipboyStatsMenu@@)
class PipboyStatsMenu : public PipboySubMenu {
public:
    virtual ~PipboyStatsMenu() {}
};

// src: RTTI (slot 0 of PipboyStatsMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyStatsMenu* object, unsigned int flags)
{
    object->PipboyStatsMenu::~PipboyStatsMenu();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b9fe00

// @f4 0x142a895e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a895f0 {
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
}   // namespace f4m_142a895f0

// @f4 0x142a89610
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a89620 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a89620

// @f4 0x142a89620
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a89630 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a89630()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a89630

// @f4 0x142a89670
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a89680 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a89680

// @f4 0x142a89680
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a89690 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a89690

// @f4 0x142a89690
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a896a0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a896a0

// @f4 0x142a896a0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a896b0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a896b0

// @f4 0x142a896c0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a896d0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a896d0

// @f4 0x142a896e0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a896f0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a896f0

// @f4 0x142a896f0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a89700 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a89700

// @f4 0x142a89710
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a89720 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a89720

// @f4 0x142a89730
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a89740 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a89740

// @f4 0x142a89750
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a89760 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a89760

// @f4 0x142a89770
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a89780 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a68574;
extern float DAT_145a68578;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a68574 = fBS2HkScaleSC_f;
    DAT_145a68578 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a89780

// @f4 0x142a897a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a897b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a68564;
extern float DAT_145a68568;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a68564 = fHk2BSScaleSC;
    DAT_145a68568 = fHk2BSScaleSC;
}
}   // namespace f4m_142a897b0

// @f4 0x142bcf820
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcf830 {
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
}   // namespace f4m_142bcf830

// @f4 0x142bcf880
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcf890 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bcf890

// @f4 0x142bcf890
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcf8a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bcf8a0

// @f4 0x142bcf8a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bcf8b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bcf8b0
