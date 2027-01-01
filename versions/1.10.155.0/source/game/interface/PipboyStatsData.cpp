#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <intrin.h>
#include <stddef.h>
#include <atomic>
#include <string.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "BSTEventSink.h"
#include <type_traits>

// @f4 0x140c40500
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c40510 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c40510

// @f4 0x140c40550
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c40560 {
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
}   // namespace f4m_140c40560

// @f4 0x140c405a0
// PipboyStatsData::PipboyStatsData   pipboystatsdata.cpp:126
namespace f4m_140c405b0 {
// addr: 0x140c405b0
// src: reasoned name PipboyStatsData constructor (PC_PDB_2019 0x140c405b0, class layout from the same build)

class PipboyArray;
class PipboyThrottleManager;
class PipboyValue;

extern char DAT_142d2c658[];   // PipboyStatsData vtable, PipboyDataGroup part
extern char DAT_142d2c680[];   // BSTEventSink<ActorValueEvents::ActorValueChangedEvent> part
extern char DAT_142d2c698[];   // BSTEventSink<BGSInventoryListEvent::Event> part
extern char DAT_142d2c6b0[];   // BSTEventSink<PlayerActiveEffectChanged::Event> part
extern char DAT_142d2c6c8[];   // BSTEventSink<ConditionBoyEvent> part
extern char DAT_142d2c6e0[];   // BSTEventSink<ActorItemEquipped::Event> part
extern char DAT_142d2c6f8[];   // BSTEventSink<BGSInventoryItemEvent::Event> part
extern char DAT_1437860a8[];
extern char DAT_1437860ac[];

struct PipboyStatsData_140c405b0;

// PipboyDataGroup constructor
PipboyStatsData_140c405b0* PipboyDataGroup_ctor(PipboyStatsData_140c405b0* apThis, PipboyThrottleManager& arThrottleManager, PipboyValue& arValue);

struct ScatterTable_140c405b0
{
    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint32_t unk10;   // 10
    uint32_t unk14;   // 14
    void* unk18;      // 18
    uint8_t pad20[0x8];
    uint64_t unk28;   // 28
};

struct PipboyStatsData_140c405b0
{
    void* vtbl00;                                  // 00
    uint8_t pad08[0x90];
    void* vtbl98;                                  // 98
    void* vtblA0;                                  // A0
    void* vtblA8;                                  // A8
    void* vtblB0;                                  // B0
    void* vtblB8;                                  // B8
    void* vtblC0;                                  // C0
    PipboyValue* rPlayerStatsObject;               // C8
    PipboyArray* pActiveEffectsArray;              // D0
    ScatterTable_140c405b0 ActiveEffectsMap;        // D8
    ScatterTable_140c405b0 ActiveEffectEntriesMap;  // 108
};

PipboyStatsData_140c405b0* PipboyStatsData_ctor(PipboyStatsData_140c405b0* apThis, PipboyThrottleManager& arThrottleManager, PipboyValue& arStatsObject)
{
    PipboyDataGroup_ctor(apThis, arThrottleManager, arStatsObject);
    apThis->vtbl00 = DAT_142d2c658;
    apThis->vtbl98 = DAT_142d2c680;
    apThis->vtblA0 = DAT_142d2c698;
    apThis->vtblA8 = DAT_142d2c6b0;
    apThis->vtblB0 = DAT_142d2c6c8;
    apThis->vtblB8 = DAT_142d2c6e0;
    apThis->vtblC0 = DAT_142d2c6f8;
    apThis->rPlayerStatsObject = &arStatsObject;
    apThis->pActiveEffectsArray = 0;
    ScatterTable_140c405b0* pA = &apThis->ActiveEffectsMap;
    pA->unk0C = 0;
    pA->unk10 = 0;
    pA->unk14 = 0;
    pA->unk18 = DAT_1437860a8;
    pA->unk28 = 0;
    ScatterTable_140c405b0* pB = &apThis->ActiveEffectEntriesMap;
    pB->unk0C = 0;
    pB->unk10 = 0;
    pB->unk14 = 0;
    pB->unk18 = DAT_1437860ac;
    pB->unk28 = 0;
    return apThis;
}
}   // namespace f4m_140c405b0

// @f4 0x140c40a30
// PipboyStatsData::DoClearData   pipboystatsdata.cpp:132
namespace f4m_140c40a40 {
struct Object2;
struct Object4;

struct PipboyStatsData
{
    uint8_t pad0[0xc8];
    void* mc8;
    Object2* pActiveEffectsArray;
    uint8_t padd8[0xc];
    int me4;
    int me8;
    int mec;
    uint8_t padf0[0x10];
    Object2* m100;
    uint8_t pad108[0xc];
    int m114;
    int m118;
    int m11c;
    uint8_t pad120[0x10];
    Object2* m130;
};

struct Object2
{
    Object4* m0;
    void* m8;
    void* m10;
};

struct Object4
{
    virtual void* vf0(int);
    int m8;
};

extern "C" void BSTScatterTableKernel_NoOpFunctor(void*, void*);
extern "C" void BSTScatterTableKernel_NoOpFunctor_2(void*, void*);
extern "C" void PipboyObject_Clear(void*);

void PipboyStatsData_DoClearData(PipboyStatsData* a)
{
    Object2* entry;
    int count;
    a->pActiveEffectsArray = nullptr;
    entry = (&a->m100)[0];
    if (entry != nullptr)
    {
        count = a->me4;
        if (count != 0)
        {
            do
            {
                count--;
                if (entry->m10 != nullptr)
                {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->m8);
                    entry->m10 = nullptr;
                }
                entry = (Object2*)((uint8_t*)entry + 0x18);
            } while (count != 0);
        }
    }
    else
    {
        a->me4 = 0;
    }
    a->me8 = a->me4;
    (&a->mec)[0] = a->me4;
    entry = a->m130;
    if (entry != nullptr)
    {
        count = a->m114;
        if (count != 0)
        {
            do
            {
                count--;
                if (entry->m10 != nullptr)
                {
                    BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->m8);
                    Object4* sp = entry->m0;
                    entry->m10 = nullptr;
                    if (sp != nullptr)
                    {
                        if (_InterlockedDecrement((long*)&sp->m8) == 0)
                        {
                            sp->vf0(1);
                        }
                    }
                }
                entry = (Object2*)((uint8_t*)entry + 0x18);
            } while (count != 0);
        }
    }
    else
    {
        a->m114 = 0;
    }
    a->m118 = a->m114;
    (&a->m11c)[0] = a->m114;
    return PipboyObject_Clear(a->mc8);
}
}   // namespace f4m_140c40a40

// @f4 0x140c40b30
// PipboyStatsData::DoClearSink   pipboystatsdata.cpp:144
namespace f4m_140c40b40 {
class PlayerCharacter;

// src: reasoned (the data object seen as one of its event-sink bases: null stays null)
inline void* PipboyStatsSink(void* data, size_t offset) throw()
{
    return data ? static_cast<char*>(data) + offset : 0;
}

extern uint8_t* DAT_145a64378;            // an event source (its dispatcher at +0x10)
extern PlayerCharacter* pPlayer;    // the player character (modding community: PlayerCharacter singleton)
void BSTEventSource_UnregisterSink(void* dispatcher, void* sink);           // removes the sink
void BSTEventSource_UnregisterSink_2(void* dispatcher, void* sink);           // removes the sink from the player's +0x60 dispatcher
void TESObjectREFR_UnregisterInventoryEventSink(PlayerCharacter* player, void* sink);    // removes the sink from the player
void PlayerActiveEffectChanged_UnregisterSink(void* sink);                             // removes the sink from its global source
void ActorItemEquipped_UnregisterSink(void* sink);                             // removes the sink from its global source
void BGSInventoryItemEvent_UnregisterSink(void* sink);                             // removes the sink from its global source

// src: RTTI (slot 3 of PipboyStatsData's vtable); the function's name is not known. Unregisters the data's event
// sinks (its bases at +0x98 to +0xC0) from their sources.
void PipboyStatsData_DoClearSink(void* data)
{
    void* sinkB0 = PipboyStatsSink(data, 0xb0);
    if (DAT_145a64378) {
        BSTEventSource_UnregisterSink(DAT_145a64378 + 0x10, sinkB0);
    }
    if (pPlayer) {
        BSTEventSource_UnregisterSink_2(reinterpret_cast<char*>(pPlayer) + 0x60, PipboyStatsSink(data, 0x98));
        TESObjectREFR_UnregisterInventoryEventSink(pPlayer, PipboyStatsSink(data, 0xa0));
    }
    PlayerActiveEffectChanged_UnregisterSink(PipboyStatsSink(data, 0xa8));
    ActorItemEquipped_UnregisterSink(PipboyStatsSink(data, 0xb8));
    BGSInventoryItemEvent_UnregisterSink(PipboyStatsSink(data, 0xc0));
}
}   // namespace f4m_140c40b40

// @f4 0x140c40bf0
// PipboyStatsData::ProcessEvent   pipboystatsdata.cpp:445
namespace f4m_140c40c00 {
void PipboyDataGroup_LockDataGroup(char*);
void PipboyDataGroup_UnlockDataGroup(char*);
void PipboyStatsData_UpdateEntry(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyStatsData_ProcessEvent(char* arg0, char* arg1)
{
    PipboyDataGroup_LockDataGroup((arg0 - 0x98));
    char* value2 = *reinterpret_cast<char**>(arg1);
    PipboyStatsData_UpdateEntry((arg0 - 0x98), value2);
    PipboyDataGroup_UnlockDataGroup((arg0 - 0x98));
    return 0;
}
}   // namespace f4m_140c40c00

// @f4 0x140c40c40
// PipboyStatsData::ProcessEvent   pipboystatsdata.cpp:456
namespace f4m_140c40c50 {
struct FormRef_140c40c50 {
    uint8_t unk00[0x14];
    uint32_t formId;      // 0x14
};

struct Event_140c40c50 {
    uint16_t kind;        // 0x00
    uint16_t unk02;
    uint32_t signature;   // 0x04
    FormRef_140c40c50* form;   // 0x08
};

struct StatValue_140c40c50 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    uint8_t fields08[0x10];
    uint32_t current;     // 0x18
};

struct Sink_140c40c50 {
    uint8_t unk00[0x28];
    void* values;         // 0x28
};

struct StatsData_140c40c50;
void PipboyDataGroup_LockDataGroup(StatsData_140c40c50* data);
void PipboyDataGroup_UnlockDataGroup(StatsData_140c40c50* data);

struct StatsData_140c40c50 {
    uint8_t unk00[0xa0];
    Sink_140c40c50 sink;  // 0xa0

    void Lock() { PipboyDataGroup_LockDataGroup(this); }
    void Unlock() { PipboyDataGroup_UnlockDataGroup(this); }
};

struct Player_140c451e0;

extern uint32_t hPlayer;
extern FormRef_140c40c50* DAT_1459dcbb0;
extern FormRef_140c40c50* DAT_1459dcc20;
extern Player_140c451e0* pPlayer;
extern uint8_t PipboyStatsData_StimpakCountKeySC;
extern uint8_t PipboyStatsData_RadawayCountKeySC;

StatValue_140c40c50* PipboyObject_GetMember(void* values, void* key);
uint32_t TESObjectREFR_GetInventoryObjectCount(Player_140c451e0* player, FormRef_140c40c50* form);

// Stores a new amount in the stat for KEY and notifies it when it changed.
static inline void SetStat_140c40c50(Sink_140c40c50* sink, void* key, uint32_t amount)
{
    StatValue_140c40c50* value = PipboyObject_GetMember(sink->values, key);
    if (value->current != amount) {
        value->current = amount;
        value->unk28();
    }
}

int PipboyStatsData_ProcessEvent_2(Sink_140c40c50* sink, Event_140c40c50* event)
{
    if (event->signature == hPlayer && event->kind != 4 && event->form) {
        StatsData_140c40c50* data = (StatsData_140c40c50*)((uint8_t*)sink - offsetof(StatsData_140c40c50, sink));
        data->Lock();
        uint32_t formId = event->form->formId;
        if (formId == DAT_1459dcbb0->formId)
            SetStat_140c40c50(sink, &PipboyStatsData_StimpakCountKeySC, TESObjectREFR_GetInventoryObjectCount(pPlayer, DAT_1459dcbb0));
        else if (formId == DAT_1459dcc20->formId)
            SetStat_140c40c50(sink, &PipboyStatsData_RadawayCountKeySC, TESObjectREFR_GetInventoryObjectCount(pPlayer, DAT_1459dcc20));
        data->Unlock();
    }
    return 0;
}
}   // namespace f4m_140c40c50

// @f4 0x140c40d10
// PipboyStatsData::ProcessEvent   pipboystatsdata.cpp:481
namespace f4m_140c40d20 {
// addr: 0x140c40d20
// src: reasoned from PC_PDB_2019 0x140c40d20

struct EffectSetting140c40d20 {
    char pad[0x70];
    uint32_t flags;
};

struct ActiveEffect140c40d20 {
    char pad[0x48];
    uint64_t effectId;
};

struct EffectPtr140c40d20 {
    ActiveEffect140c40d20* ptr;
};

struct EffectEvent140c40d20 {
    EffectPtr140c40d20 spEffect;
    int eStatus;
};

struct HashEntry140c40d20 {
    uint64_t key;
    void* value;
    HashEntry140c40d20* next;
};

struct Sink140c40d20 {
    char pad0[0x3c];
    uint32_t mapCapacity;
    char pad1[0x48 - 0x40];
    void* mapSentinel;
    char pad2[0x58 - 0x50];
    HashEntry140c40d20* mapBuckets;
};

extern "C" int nsPipboyStatsData_GetEffectIconID(EffectPtr140c40d20 const& effect);
extern "C" EffectSetting140c40d20* ActiveEffect_QEffectSetting(ActiveEffect140c40d20 const* effect);
extern "C" void PipboyDataGroup_LockDataGroup(void* obj);
extern "C" void PipboyDataGroup_UnlockDataGroup(void* obj);
extern "C" void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t key, uint32_t flags);
extern "C" void PipboyStatsData_AddEffect(void* obj, EffectPtr140c40d20 const& effect);
extern "C" void PipboyStatsData_UpdateEffect(void* obj, EffectPtr140c40d20 const& effect);
extern "C" void PipboyStatsData_RemoveEffect(void* obj, EffectPtr140c40d20 const& effect);

int PipboyStatsData_ProcessEvent_3(Sink140c40d20* sink, EffectEvent140c40d20 const& arEvent, void*)
{
    int icon = nsPipboyStatsData_GetEffectIconID(arEvent.spEffect);

    if (arEvent.spEffect.ptr) {
        EffectSetting140c40d20* setting = ActiveEffect_QEffectSetting(arEvent.spEffect.ptr);
        uint8_t shifted = static_cast<uint8_t>(setting->flags >> 15);
        if (!(shifted & 1) && icon != 0x3b) {
            char* obj = reinterpret_cast<char*>(sink) - 0xa8;
            PipboyDataGroup_LockDataGroup(obj);

            switch (arEvent.eStatus) {
            case 0:
                PipboyStatsData_AddEffect(obj, arEvent.spEffect);
                break;
            case 1:
                PipboyStatsData_RemoveEffect(obj, arEvent.spEffect);
                break;
            case 2: {
                uint64_t key = arEvent.spEffect.ptr->effectId;
                uint32_t crc;
                BSCRC32_GenerateCRC(crc, key, 0);

                HashEntry140c40d20* buckets = sink->mapBuckets;
                HashEntry140c40d20* found = 0;
                if (buckets) {
                    uint32_t index = crc & (sink->mapCapacity - 1);
                    HashEntry140c40d20* bucket = &buckets[index];
                    if (bucket && bucket->next) {
                        for (;;) {
                            if (bucket->key == key) {
                                found = bucket;
                                break;
                            }
                            bucket = bucket->next;
                            if (!bucket)
                                break;
                            if (bucket != sink->mapSentinel)
                                continue;
                            break;
                        }
                    }
                }
                if (!found)
                    PipboyStatsData_AddEffect(obj, arEvent.spEffect);
                else
                    PipboyStatsData_UpdateEffect(obj, arEvent.spEffect);
                break;
            }
            }

            PipboyDataGroup_UnlockDataGroup(obj);
        }
    }
    return 0;
}
}   // namespace f4m_140c40d20

// @f4 0x140c40e20
// PipboyStatsData::ProcessEvent   pipboystatsdata.cpp:377
namespace f4m_140c40e30 {
void BSCRC32_GenerateCRC(uint32_t* crc, const void* value, uint32_t seed);

// A map key: the address of a pooled string.
struct Unknown140c40e30Key {
    const char* data;
};

extern Unknown140c40e30Key PipboyStatsData_BodyFlagKeySC;
extern Unknown140c40e30Key PipboyStatsData_HeadFlagKeySC;

// A value the map holds; the class is not identified yet.
class Unknown140c40e30Value {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();

    void SetState(uint32_t value)
    {
        if (state != value) {
            state = value;
            Unk28();
        }
    }

    uint64_t unk08;
    uint64_t unk10;
    uint32_t state;
};

// A key and its value.
struct Unknown140c40e30Pair {
    const char* key;
    Unknown140c40e30Value* value;
};

// Points at a pair of the map, or nowhere.
struct Unknown140c40e30Iterator {
    explicit Unknown140c40e30Iterator(Unknown140c40e30Pair* pair) : pair(pair) {}

    Unknown140c40e30Pair* pair;
};

// One slot of the map.
struct Unknown140c40e30Entry {
    Unknown140c40e30Pair pair;
    Unknown140c40e30Entry* next;
};

// A hash map from pooled strings to values.  src: modding community (BSTScatterTable layout)
struct Unknown140c40e30Map {
    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown140c40e30Entry* sentinel;
    void* unk20;
    Unknown140c40e30Entry* entries;

    Unknown140c40e30Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool Find(const Unknown140c40e30Key& key, Unknown140c40e30Value*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key.data, 0);
        Unknown140c40e30Pair* found = nullptr;
        if (entries) {
            Unknown140c40e30Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->pair.key == key.data) {
                        found = &entry->pair;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown140c40e30Iterator it(found);
        bool result = it.pair != nullptr;
        if (result) {
            value = it.pair->value;
        }
        return result;
    }
};

// The owner of the map; the class is not identified yet.
struct Unknown140c40e30Holder {
    void* unk00;
    void* unk08;
    void* unk10;
    Unknown140c40e30Map values;
};

// The event: two optional values sharing one flag; the type is not identified yet.
struct Unknown140c40e30Event {
    uint32_t first;
    uint32_t second;
    bool valid;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const T& event, void* source);
};

// The primary part of the receiver; the class is not identified yet.
class Unknown140c40e30Base {
public:
    virtual ~Unknown140c40e30Base();

    void PipboyDataGroup_LockDataGroup();
    void PipboyDataGroup_UnlockDataGroup();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
};

// The receiver; the class is not identified yet.
class Unknown140c40e30 : public Unknown140c40e30Base, public BSTEventSink<Unknown140c40e30Event> {
public:
    virtual int ProcessEvent(const Unknown140c40e30Event& event, void* source);

    uint64_t unkb8;
    uint64_t unkc0;
    Unknown140c40e30Holder* holder;
};

// Copies the two values of the event into the two named entries, notifying each one that changes.
int Unknown140c40e30::ProcessEvent(const Unknown140c40e30Event& event, void* source)
{
    PipboyDataGroup_LockDataGroup();
    uint32_t first = event.valid ? event.first : 0;
    Unknown140c40e30Value* firstValue = nullptr;
    holder->values.Find(PipboyStatsData_BodyFlagKeySC, firstValue);
    firstValue->SetState(first);
    uint32_t second = event.valid ? event.second : 0;
    Unknown140c40e30Value* secondValue = nullptr;
    holder->values.Find(PipboyStatsData_HeadFlagKeySC, secondValue);
    secondValue->SetState(second);
    PipboyDataGroup_UnlockDataGroup();
    return 0;
}
}   // namespace f4m_140c40e30

// @f4 0x140c40f90
// PipboyStatsData::ProcessEvent   pipboystatsdata.cpp:518
namespace f4m_140c40fa0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};

extern unsigned char DAT_1459dcbb0[];
extern unsigned char DAT_1459dcc20[];
extern unsigned char PipboyStatsData_StimpakCountKeySC[];
extern unsigned char PipboyStatsData_RadawayCountKeySC[];
extern unsigned char pPlayer[];
__int64 TESObjectREFR_GetInventoryObjectCount(__int64, __int64);
void PipboyDataGroup_LockDataGroup(__int64);
void PipboyDataGroup_UnlockDataGroup(__int64);
__int64 PipboyObject_GetMember(__int64, __int64);

int PipboyStatsData_ProcessEvent_4(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    unsigned char v1009;
    __int64 v1010;
    unsigned char v1011;
    unsigned int v1012;
    __int64 v1015;
    __int64 v1029;
    __int64 v1030;
    __int64 v1035;
    __int64 v1044;
    __int64 v1045;
    __int64 v1058;
    unsigned int v1059;
    __int64 v1064;
    __int64 v1073;
    __int64 v1074;
    __int64 v1088;
    unsigned int v1104;
    unsigned int v1106;
    v1004 = (__int64)((__int64)(*(__int64*)pPlayer));
    v1005 = (__int64)((__int64)(a0));
    if ((__int64)*(__int64*)((char*)((__int64)(a1)) + 8) == v1004) {
        v1006 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
        if (v1006 != (__int64)0) {
            v1007 = (__int64)((__int64)(*(__int64*)DAT_1459dcbb0));
            if (v1007 != (__int64)0) {
                v1008 = (unsigned int)(*(int*)((char*)(v1007) + 20));
                if ((int)*(int*)((char*)(v1006) + 20) == (int)(v1008)) {
                    v1009 = (unsigned char)((unsigned char)1);
                    v1010 = (unsigned int)((unsigned int)0);
                    goto L140c40fee;
                }
            }
            v1010 = (__int64)((__int64)(*(__int64*)DAT_1459dcc20));
            v1009 = (unsigned char)((unsigned char)0);
            L140c40fee:;
            std::atomic_signal_fence(std::memory_order_seq_cst); if (v1010 != (__int64)0) {
                v1010 = (unsigned int)(*(int*)((char*)(v1010) + 20));
                if ((int)*(int*)((char*)(v1006) + 20) == (int)((unsigned int)(v1010))) {
                    v1011 = (unsigned char)((unsigned char)1);
                    goto L140c41001;
                }
            }
            v1011 = (unsigned char)((unsigned char)0);
            L140c41001:;
            if (v1009 == (unsigned char)0) {
                if (v1011 == (unsigned char)0) {
                    v1012 = (unsigned int)((unsigned int)0);
                    return (int)((int)(v1012));
                }
            }
            v1015 = (__int64)((__int64)(a0) + (__int64)(-184));
            PipboyDataGroup_LockDataGroup((__int64)(v1015));
            v1029 = (__int64)((__int64)(*(__int64*)pPlayer));
            if (v1009 != (unsigned char)0) {
                v1030 = (__int64)((__int64)(*(__int64*)DAT_1459dcbb0));
                v1035 = (__int64)TESObjectREFR_GetInventoryObjectCount((__int64)(v1029), (__int64)(v1030));
                v1044 = (__int64)((__int64)PipboyStatsData_StimpakCountKeySC);
            } else {
                v1045 = (__int64)((__int64)(*(__int64*)DAT_1459dcc20));
                v1035 = (__int64)TESObjectREFR_GetInventoryObjectCount((__int64)(v1029), (__int64)(v1045));
                v1044 = (__int64)((__int64)PipboyStatsData_RadawayCountKeySC);
            }
            v1058 = (__int64)(*(__int64*)((char*)(v1005) + 16));
            v1059 = (unsigned int)((unsigned int)(v1035) + (unsigned int)(-1));
            v1064 = (__int64)PipboyObject_GetMember((__int64)(v1058), (__int64)(v1044));
            if ((int)*(int*)((char*)(v1064) + 24) != (int)(v1059)) {
                v1073 = (__int64)(*(__int64*)((char*)(v1064)));
                v1074 = (__int64)(v1064);
                *(int*)((char*)(v1064) + 24) = (int)(v1059);
                ((vc0*)(v1074))->s5();
            }
            v1088 = (__int64)(v1005 + (__int64)(-184));
            PipboyDataGroup_UnlockDataGroup((__int64)(v1088));
            v1104 = (unsigned int)((unsigned int)0);
            return (int)((int)(v1104));
        }
    }
    v1106 = (unsigned int)((unsigned int)0);
    return (int)((int)(v1106));
}
}   // namespace f4m_140c40fa0

// @f4 0x140c410a0
// PipboyStatsData::ProcessEvent   pipboystatsdata.cpp:542
namespace f4m_140c410b0 {
struct _RTL_CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

namespace BGSInventoryItemEvent {
    struct Event {
        uint32_t hOwner;
        uint32_t hItem;
    };
}

template <typename T>
class BSTEventSource;

template <typename T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apEventSource) = 0;
};

namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace PlayerActiveEffectChanged { struct Event; }
struct ConditionBoyEvent;
namespace ActorItemEquipped { struct Event; }

class TESBoundObject {
public:
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

class BGSInventoryItem {
public:
    TESBoundObject* object;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& arHandle) const;
};

class TESObjectREFR {
public:
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
};

class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void MarkChanged();
};

template <typename T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    uint64_t unk08;
    uint64_t unk10;
    T value;
};

class PipboyObject {
public:
    template <typename T>
    T* GetMember(const uint64_t& arKey);
};

class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    CRITICAL_SECTION dataLock;
    uint64_t unk88;
    uint64_t unk90;
};

class PipboyStatsData
    : public PipboyDataGroup
    , public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public BSTEventSink<PlayerActiveEffectChanged::Event>
    , public BSTEventSink<ConditionBoyEvent>
    , public BSTEventSink<ActorItemEquipped::Event>
    , public BSTEventSink<BGSInventoryItemEvent::Event>
{
public:
    PipboyObject* pPlayerStatsObject;

protected:
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryItemEvent::Event& arEvent, BSTEventSource<BGSInventoryItemEvent::Event>* apEventSource);
};

extern uint32_t hPlayer;
extern BGSInventoryInterface* DAT_1458d4980;
extern TESObjectREFR* pPlayer;
extern TESBoundObject* DAT_1459dcbb0;
extern TESBoundObject* DAT_1459dcc20;
extern uint64_t PipboyStatsData_StimpakCountKeySC;
extern uint64_t PipboyStatsData_RadawayCountKeySC;

PipboyPrimitiveValue<unsigned int>* PipboyObject_GetMember(PipboyObject* apObject, const uint64_t& arKey);

// src: PC_PDB_2019 0x140c410b0
BSEventNotifyControl PipboyStatsData::ProcessEvent(const BGSInventoryItemEvent::Event& arEvent, BSTEventSource<BGSInventoryItemEvent::Event>*)
{
    if (arEvent.hOwner == hPlayer) {
        const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(arEvent.hItem);
        if (item) {
            uint32_t formID = item->object->formID;
            if (formID == DAT_1459dcbb0->formID) {
                unsigned int count = pPlayer->GetInventoryObjectCount(DAT_1459dcbb0);
                CRITICAL_SECTION* lock = &dataLock;
                EnterCriticalSection(lock);
                PipboyPrimitiveValue<unsigned int>* member = PipboyObject_GetMember(pPlayerStatsObject, PipboyStatsData_StimpakCountKeySC);
                if (member->value != count) {
                    member->value = count;
                    member->MarkChanged();
                }
                if (lock) {
                    LeaveCriticalSection(lock);
                }
            } else if (formID == DAT_1459dcc20->formID) {
                unsigned int count = pPlayer->GetInventoryObjectCount(DAT_1459dcc20);
                CRITICAL_SECTION* lock = &dataLock;
                EnterCriticalSection(lock);
                PipboyPrimitiveValue<unsigned int>* member = PipboyObject_GetMember(pPlayerStatsObject, PipboyStatsData_RadawayCountKeySC);
                if (member->value != count) {
                    member->value = count;
                    member->MarkChanged();
                }
                if (lock) {
                    LeaveCriticalSection(lock);
                }
            }
        }
    }

    return kContinue;
}
}   // namespace f4m_140c410b0

// @f4 0x140c411a0
// PipboyStatsData::PopulateActiveEffectsFunctor::operator()   pipboystatsdata.cpp:433
namespace f4m_140c411b0 {
uint32_t nsPipboyStatsData_GetEffectIconID(char*);
char* ActiveEffect_QEffectSetting(char*);
void PipboyStatsData_AddEffect(char*, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyStatsData_PopulateActiveEffectsFunctor_op_call(char* arg0, char* arg1)
{
    uint32_t result1 = nsPipboyStatsData_GetEffectIconID(arg1);
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        char* result3 = ActiveEffect_QEffectSetting(value2);
        uint32_t value4 = *reinterpret_cast<uint32_t*>((result3 + 0x70));
        uint32_t value5 = value4 >> 0xf;
        if ((value5 & 1) == 0) {
            if (result1 != 0x3B) {
                char* value6 = *reinterpret_cast<char**>(arg0);
                PipboyStatsData_AddEffect(value6, arg1, value5);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140c411b0

// @f4 0x140c41380
// PipboyStatsData::GetKeyByActorValue   pipboystatsdata.cpp:391
namespace f4m_140c41390 {
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" uint8_t PipboyStatsData_LArmConditionKeySC;
extern "C" uint8_t PipboyStatsData_RArmConditionKeySC;
extern "C" uint8_t PipboyStatsData_LLegConditionKeySC;
extern "C" uint8_t PipboyStatsData_RLegConditionKeySC;
extern "C" uint8_t PipboyStatsData_HeadConditionKeySC;
extern "C" uint8_t PipboyStatsData_TorsoConditionKeySC;
extern "C" uint8_t PipboyStatsData_DefaultConditionKeySC;

extern "C" void* PipboyStatsData_GetKeyByActorValue(void* self, void* key)
{
    void* rax = BSTSingletonImplicit_QInstance();
    if (key == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x118)) {
        return &PipboyStatsData_LArmConditionKeySC;
    }
    rax = BSTSingletonImplicit_QInstance();
    if (key == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x1f8)) {
        return &PipboyStatsData_RArmConditionKeySC;
    }
    rax = BSTSingletonImplicit_QInstance();
    if (key == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x128)) {
        return &PipboyStatsData_LLegConditionKeySC;
    }
    rax = BSTSingletonImplicit_QInstance();
    if (key == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x208)) {
        return &PipboyStatsData_RLegConditionKeySC;
    }
    rax = BSTSingletonImplicit_QInstance();
    if (key == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x178)) {
        return &PipboyStatsData_HeadConditionKeySC;
    }
    rax = BSTSingletonImplicit_QInstance();
    if (key == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xc8)) {
        return &PipboyStatsData_TorsoConditionKeySC;
    }
    return &PipboyStatsData_DefaultConditionKeySC;
}
}   // namespace f4m_140c41390

// @f4 0x140c41440
// PipboyStatsData::PopulateActiveEffects   pipboystatsdata.cpp:191
namespace f4m_140c41450 {
struct PipboyOwner_140c41450;

struct PipboyChild_140c41450 {
    uint8_t unk00[0x18];
    uint8_t holdCount;      // 0x18
};

struct Holder_140c41450 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual PipboyChild_140c41450* unk38();   // 0x38
};

struct Player_140c41450 {
    uint8_t unk00[0x110];
    Holder_140c41450 holder;    // 0x110
};

struct PipboyOwner_140c41450 {
    uint8_t unk00[0xc8];
    void* unkC8;                // 0xc8
    void* unkD0;                // 0xd0
};

struct Player_140c451e0;

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern Player_140c451e0* pPlayer;
extern uint8_t PipboyStatsData_ActiveEffectsKeySC;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void* PipboyArray_ctor(void* storage, void* owner);
void PipboyObject_AddMember(void* owner, void* key, void* object);
void BSTArray_ForEach(PipboyChild_140c41450* child, PipboyOwner_140c41450** owner);

void PipboyStatsData_PopulateActiveEffects(PipboyOwner_140c41450* self)
{
    void* owner = self->unkC8;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x80, 0, false);
    void* object;
    if (storage)
        object = PipboyArray_ctor(storage, owner);
    else
        object = 0;
    PipboyObject_AddMember(owner, &PipboyStatsData_ActiveEffectsKeySC, object);
    self->unkD0 = object;
    PipboyOwner_140c41450* target = self;
    PipboyChild_140c41450* child = ((Player_140c41450*)pPlayer)->holder.unk38();
    if (child) {
        ++child->holdCount;
        BSTArray_ForEach(child, &target);
        --child->holdCount;
    }
}
}   // namespace f4m_140c41450

// @f4 0x140c41cf0
// PipboyStatsData::RemoveEffect   pipboystatsdata.cpp:283
namespace f4m_140c41d00 {
struct PipboyValue;
struct PipboyArray {
  char valueState[0x18];
  PipboyValue **items;
  unsigned PipboyArray_GetSize() const;
  void PipboyArray_RemoveElement(unsigned index);
};
struct ActiveEffect {
  char form[0x48];
  void *source;
};
struct KeyName {
  const char *text;
};
extern KeyName PipboyStatsData_ActiveEffectsArrayKeySC;
struct PipboyValue {
  PipboyArray *PipboyObject_GetMember_2(const KeyName &);
};
extern void BSCRC32_GenerateCRC(unsigned *, const void *, unsigned);
struct Visitor {
  PipboyValue **value;
};
template <class Key> struct ValueMap {
  struct Entry {
    Key key;
    PipboyValue *value;
    Entry *next;
  };
  unsigned allocation, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  unsigned long long storage;
  unsigned hash(const Key &key) const {
    unsigned result;
    BSCRC32_GenerateCRC(&result, key, 0);
    return result;
  }
  bool locate(const Key &key, Entry *&out) const {
    Entry *found = 0;
    unsigned h = hash(key);
    if (entries) {
      Entry *entry = entries + (h & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    out = found;
    return found != 0;
  }
  bool find(const Key &key, PipboyValue *&result) const {
    Entry *found = 0;
    locate(key, found);
    bool present = found != 0;
    if (present)
      result = found->value;
    return present;
  }
  void BSTScatterTableKernel_ConditionalRemoveAt(Entry *, unsigned, const Key &, Visitor &);
};
struct PipboyEffectList {
  char menuState[0xd0];
  PipboyArray *groups;
  char groupState[8];
  ValueMap<void *> groupMap;
  ValueMap<ActiveEffect *> effectMap;
};
// src: STRING Effects, removal from a grouped Pip-Boy effect list.
void PipboyStatsData_RemoveEffect(PipboyEffectList *list, ActiveEffect *const &effect) {
  PipboyValue *value = 0;
  list->effectMap.find(effect, value);
  if (value) {
    void *key = effect->source;
    PipboyValue *group = 0;
    list->groupMap.find(key, group);
    if (group) {
      PipboyArray *children = group->PipboyObject_GetMember_2(PipboyStatsData_ActiveEffectsArrayKeySC);
      for (unsigned i = 0; i < children->PipboyArray_GetSize(); ++i)
        if (children->items[i] == value) {
          children->PipboyArray_RemoveElement(i);
          break;
        }
      if (!children->PipboyArray_GetSize()) {
        for (unsigned i = 0; i < list->groups->PipboyArray_GetSize(); ++i)
          if (list->groups->items[i] == group) {
            list->groups->PipboyArray_RemoveElement(i);
            break;
          }
        do {
          void *key = effect->source;
          unsigned h = list->groupMap.hash(key);
          if (!list->groupMap.entries)
            break;
          ValueMap<void *>::Entry *e =
              list->groupMap.entries + (h & (list->groupMap.capacity - 1));
          if (!e->next)
            break;
          ValueMap<void *>::Entry *prev = 0;
          do {
            if (e->key == key) {
              ValueMap<void *>::Entry *next = e->next;
              if (next == list->groupMap.sentinel) {
                if (prev)
                  prev->next = list->groupMap.sentinel;
                e->next = 0;
              } else {
                e->next = 0;
                memcpy_s(e, sizeof(*e), next, sizeof(*e));
                next->next = 0;
              }
              ++list->groupMap.freeCount;
              break;
            }
            prev = e;
            e = e->next;
          } while (e != list->groupMap.sentinel);
        } while (false);
      }
    }
    unsigned hash = list->effectMap.hash(effect);
    Visitor visit = {&value};
    list->effectMap.BSTScatterTableKernel_ConditionalRemoveAt(list->effectMap.entries, hash, effect, visit);
  }
}
}   // namespace f4m_140c41d00

// @f4 0x140c41fe0
// PipboyStatsData::UpdateEffect   pipboystatsdata.cpp:331
namespace f4m_140c41ff0 {
// PipboyStatsData::UpdateEffect (0x140c41ff0): refreshes an active effect's Pip-Boy entries: the icon of its spell's
// group and whether the effect is shown.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Destroy every entry and keep the storage.
    __forceinline void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class Key, template <class> class HashPolicy>
class BSTSet
{
public:
    char cTableData[0x30];
};



class MagicItem;
class EffectItem;

class EffectSetting
{
public:
    bool GetFlag9() const { return ((uiFlags >> 9) & 1) != 0; }

    char cPad00[0x70];
    unsigned int uiFlags;   // 70
};

class ActiveEffect
{
public:
    EffectSetting* QEffectSetting() const;
    bool GetActive() const { return ((uiFlags >> 15) & 1) == 0; }

    char cPad00[0x48];
    MagicItem* pSpell;          // 48
    EffectItem* pEffect;        // 50
    char cPad58[0x84 - 0x58];
    unsigned int uiFlags;       // 84
    char cPad88[0x90 - 0x88];
    int eCastingType;           // 90
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

class PipboyInventoryData
{
public:
    enum ITEM_ICON_ID
    {
        ITEM_ICON_ID_NONE = 0
    };
};

namespace nsPipboyStatsData
{
    PipboyInventoryData::ITEM_ICON_ID GetEffectIconID(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect);

    inline bool ShouldDisplayEffect(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect, float afDuration)
    {
        return arspEffect->GetActive() && (arspEffect->eCastingType != 3 || afDuration > 0.0f || arspEffect->QEffectSetting()->GetFlag9());
    }
}

namespace nsStatsMenuUtils
{
    void GetEffectDisplayInfo(MagicItem* apSpell, EffectItem* apEffect, float& arfMagnitude, float& arfDuration);
}

template <class T>
class PipboyPrimitiveValue
{
public:
    virtual ~PipboyPrimitiveValue();
    virtual void ClearDirtyToGame();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void SetDirtyToGame();      // 28

    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (Value != aValue)
        {
            Value = aValue;
            SetDirtyToGame();
        }
        return *this;
    }

    unsigned int uiID;
    bool bDirtyToGame;
    void* pParent;
    T Value;    // 18
};

class PipboyObject
{
public:
    template <class T>
    T* GetMember(const BSFixedString& arName);
};

class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();
};

extern BSFixedString PipboyStatsData_ActiveEffectTypeKeySC;     // the icon
extern BSFixedString PipboyStatsData_ActiveEffectEntryActiveKeySC;     // shown

class PipboyStatsData : public PipboyDataGroup
{
private:
    void UpdateEffect(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect);

public:
    char cPad008[0xd8 - 0x08];
    BSTHashMap<const MagicItem*, PipboyObject*, BSTDefaultScatterTable> SpellObjects;     // d8
    BSTHashMap<ActiveEffect*, PipboyObject*, BSTDefaultScatterTable> EffectObjects;    // 108
};

// src: PC_PDB_2019 0x140c41ff0
void PipboyStatsData::UpdateEffect(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect)
{
    PipboyObject* pSpellObject;
    if (SpellObjects.GetValue(static_cast<const MagicItem*>(arspEffect->pSpell), pSpellObject))
        *pSpellObject->GetMember<PipboyPrimitiveValue<unsigned int> >(PipboyStatsData_ActiveEffectTypeKeySC) = nsPipboyStatsData::GetEffectIconID(arspEffect);
    PipboyObject* pEffectObject;
    if (EffectObjects.GetValue(arspEffect.pObject, pEffectObject))
    {
        float fMagnitude = 0.0f;
        float fDuration = 0.0f;
        nsStatsMenuUtils::GetEffectDisplayInfo(arspEffect->pSpell, arspEffect->pEffect, fMagnitude, fDuration);
        *pEffectObject->GetMember<PipboyPrimitiveValue<bool> >(PipboyStatsData_ActiveEffectEntryActiveKeySC) = nsPipboyStatsData::ShouldDisplayEffect(arspEffect, fDuration);
    }
}
}   // namespace f4m_140c41ff0

// @f4 0x140c421b0
// nsPipboyStatsData::GetEffectIconID   pipboystatsdata.cpp:72
namespace f4m_140c421c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x48];
    Object3* m48; // +0x48
    uint8_t pad50[0x20];
    void* m70; // +0x70
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual int vf103();
};

int PipboyInventoryData_GetItemIconID(void*, int);

int nsPipboyStatsData_GetEffectIconID(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        void* value2 = apArg1->m0->m48;
        if (apArg1->m0->m48 != 0)
        {
            void* value = apArg1->m0->m48;
            if (apArg1->m0->m48->vf103() == 0xa)
            {
                auto t1 = apArg1->m0->m70;
                return PipboyInventoryData_GetItemIconID(t1, 0);
            }
            value2 = value;
        }
        return PipboyInventoryData_GetItemIconID(value2, 0);
    }
    return 1;
}
}   // namespace f4m_140c421c0

// @f4 0x140c42230
// nsPipboyStatsData::ShouldStoreEffectData   pipboystatsdata.cpp:94
namespace f4m_140c42240 {
struct Object;
struct Result0;

struct Object
{
	unsigned __int64 u0;
};

struct Result0
{
	char pad00[0x70];
	unsigned int u70;
};

Result0* ActiveEffect_QEffectSetting(unsigned __int64);

unsigned char nsPipboyStatsData_ShouldStoreEffectData(Object* apThis, unsigned int auiArg1)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	Result0* r0 = ActiveEffect_QEffectSetting(v0);
	Result0* v1 = r0;
	if (!((unsigned char)(r0->u70 >> 0xf) & 1))
	{
	if ((unsigned int)auiArg1 != 0x3b)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140c42240

// @f4 0x140c42270
// nsPipboyStatsData::ShouldStoreEffectData   pipboystatsdata.cpp:103
namespace f4m_140c42280 {
struct Object;
struct Result1;

struct Object
{
	unsigned __int64 u0;
};

struct Result1
{
	char pad00[0x70];
	unsigned int u70;
};

unsigned int nsPipboyStatsData_GetEffectIconID();
Result1* ActiveEffect_QEffectSetting(unsigned __int64);

unsigned char nsPipboyStatsData_ShouldStoreEffectData_2(Object* apThis)
{
	unsigned int r0 = nsPipboyStatsData_GetEffectIconID();
	unsigned __int64 v0 = apThis->u0;
	unsigned int v1 = (unsigned int)r0;
	if (v0)
	{
	Result1* r1 = ActiveEffect_QEffectSetting(v0);
	Result1* v2 = r1;
	if (!((unsigned char)(r1->u70 >> 0xf) & 1))
	{
	if (v1 != 0x3b)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140c42280

// @f4 0x140c422d0
// nsPipboyStatsData::ShouldDisplayEffect   pipboystatsdata.cpp:112
namespace f4m_140c422e0 {
extern "C" void* ActiveEffect_QEffectSetting(void* self);

struct Obj
{
    char pad000[0x70];
    unsigned int m_u70;
    char pad074[0x10];
    unsigned int m_u84;
    char pad088[0x08];
    int m_i90;
};

struct Self
{
    Obj* m_p0;
};

bool nsPipboyStatsData_ShouldDisplayEffect(Self* self, float a2)
{
    Obj* p = self->m_p0;
    bool b = (p->m_u84 & 0x8000) == 0;
    if (b)
    {
        if (p->m_i90 != 3 || a2 > 0.0f)
            return true;
        Obj* r = (Obj*)ActiveEffect_QEffectSetting(p);
        bool ok = (r->m_u70 >> 9) & 1;
        if (ok)
            return true;
    }
    return false;
}
}   // namespace f4m_140c422e0

// @f4 0x140c42330
// <lambda_b5d03d07a865bf58dd09d7049e1e2b2e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c42340 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b5d03d07_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c42340

// @f4 0x140c423b0
// <lambda_688a890503cbe3ffaba302d175b70558>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c423c0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_688a8905_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c423c0

// @f4 0x140c42430
// <lambda_86d537a93e52bab6c6d9501b91bd40c9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c42440 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_86d537a9_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c42440

// @f4 0x140c424c0
// <lambda_a70f3fef7efcf4442894b1aa920a0e7e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c424d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_a70f3fef_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c424d0

// @f4 0x140c424e0
// <lambda_a70f3fef7efcf4442894b1aa920a0e7e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c424f0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_a70f3fef(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c424f0

// @f4 0x140c42530
// <lambda_950755d7ceca272add95e4c3b6ed26fa>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c42540 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c42540 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c42540 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c42540* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140c42540* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_950755d7_op_call(void* context, Entry140c42540** item)
{
    EntryManager140c42540* manager = DAT_1438ccfd0;
    Entry140c42540* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c42540

// @f4 0x140c42580
// <lambda_950755d7ceca272add95e4c3b6ed26fa>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c42590 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_950755d7(ManagedObject* const& object)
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
}   // namespace f4m_140c42590

// @f4 0x140c425e0
// <lambda_bc9b805d59fdefd3b2c4e9c0da7e10c4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c425f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bc9b805d_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c425f0

// @f4 0x140c42630
// <lambda_bc9b805d59fdefd3b2c4e9c0da7e10c4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c42640 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bc9b805d(ManagedObject* const& object)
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
}   // namespace f4m_140c42640

// @f4 0x140c42690
// BSCRC32::CRC<MagicItem *>   bscrc32.h:107
namespace f4m_140c426a0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140c426a0

// @f4 0x140c426b0
// BSCRC32::CRC<MagicItem *>   bscrc32.h:96
namespace f4m_140c426c0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_2(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140c426c0

// @f4 0x140c426d0
// BSCRC32::CRC<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount> >   bscrc32.h:107
namespace f4m_140c426e0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_3: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_3(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140c426e0

// @f4 0x140c426f0
// BSCRC32::CRC<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount> >   bscrc32.h:96
namespace f4m_140c42700 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_4(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140c42700

// @f4 0x140c42710
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<M   bstscattertable.h:606
namespace f4m_140c42720 {
struct ScatterTableEntry140c42720
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry140c42720* next;
};

struct ScatterTable140c42720
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140c42720* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140c42720(ScatterTable140c42720* table, ScatterTableEntry140c42720* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140c42720* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140c42720* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140c42720* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c42720

// @f4 0x140c427f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSTSmartPoint   bstscattertable.h:606
namespace f4m_140c42800 {
struct RefObj_140c42800 {
    virtual ~RefObj_140c42800();
    volatile long refCount;
};

struct SmartPtr_140c42800 {
    RefObj_140c42800* ptr;

    __forceinline ~SmartPtr_140c42800() {
        RefObj_140c42800* p = ptr;
        if (p && (_InterlockedExchangeAdd(&p->refCount, -1) - 1) == 0) {
            delete p;
        }
    }
};

struct ScatterEntry_140c42800 {
    SmartPtr_140c42800 key;
    uint64_t value;
    ScatterEntry_140c42800* next;

    __forceinline ~ScatterEntry_140c42800() {
        next = 0;
    }
};

struct ExtractFunctor_140c42800 {
    uint64_t* outValue;
};

struct ScatterTable_140c42800 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140c42800* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_140c42800* entries, uint32_t hash, const SmartPtr_140c42800* key, ExtractFunctor_140c42800* pred);
};

// src: PC_PDB_2019 0x140c42800
bool ScatterTable_140c42800::ConditionalRemoveAt(ScatterEntry_140c42800* entries, uint32_t hash, const SmartPtr_140c42800* key, ExtractFunctor_140c42800* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_140c42800* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_140c42800* prev = 0;
            do {
                if (cur->key.ptr == key->ptr) {
                    *pred->outValue = cur->value;
                    ScatterEntry_140c42800* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_140c42800();
                    } else {
                        cur->~ScatterEntry_140c42800();
                        memcpy_s(cur, sizeof(ScatterEntry_140c42800), next, sizeof(ScatterEntry_140c42800));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c42800

// @f4 0x140c42920
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<PipboyStatsData::PopulateActiveEffectsFunctor>   bstarray.h:676
namespace f4m_140c42930 {
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : current(item) {}
    T& operator*() const { return *current; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
private:
    T* current;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
    template <class F> BSContainer::ForEachResult ForEach(F& functor);
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != nullptr; }

    T* pObject;
};

// src: PC_PDB_2019 (class names)
class TESForm {
public:
    virtual void VirtualFunction00();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction0A();
    virtual void VirtualFunction0B();
    virtual void VirtualFunction0C();
    virtual void VirtualFunction0D();
    virtual void VirtualFunction0E();
    virtual void VirtualFunction0F();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction1A();
    virtual void VirtualFunction1B();
    virtual void VirtualFunction1C();
    virtual void VirtualFunction1D();
    virtual void VirtualFunction1E();
    virtual void VirtualFunction1F();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction2A();
    virtual void VirtualFunction2B();
    virtual void VirtualFunction2C();
    virtual void VirtualFunction2D();
    virtual void VirtualFunction2E();
    virtual void VirtualFunction2F();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction3A();
    virtual void VirtualFunction3B();
    virtual void VirtualFunction3C();
    virtual void VirtualFunction3D();
    virtual void VirtualFunction3E();
    virtual void VirtualFunction3F();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void VirtualFunction47();
    virtual void VirtualFunction48();
    virtual void VirtualFunction49();
    virtual void VirtualFunction4A();
    virtual void VirtualFunction4B();
    virtual void VirtualFunction4C();
    virtual void VirtualFunction4D();
    virtual void VirtualFunction4E();
    virtual void VirtualFunction4F();
    virtual void VirtualFunction50();
    virtual void VirtualFunction51();
    virtual void VirtualFunction52();
    virtual void VirtualFunction53();
    virtual void VirtualFunction54();
    virtual void VirtualFunction55();
    virtual void VirtualFunction56();
    virtual void VirtualFunction57();
    virtual void VirtualFunction58();
    virtual void VirtualFunction59();
    virtual void VirtualFunction5A();
    virtual void VirtualFunction5B();
    virtual void VirtualFunction5C();
    virtual void VirtualFunction5D();
    virtual void VirtualFunction5E();
    virtual void VirtualFunction5F();
    virtual void VirtualFunction60();
    virtual void VirtualFunction61();
    virtual void VirtualFunction62();
    virtual void VirtualFunction63();
    virtual void VirtualFunction64();
    virtual void VirtualFunction65();
    virtual void VirtualFunction66();
};

// The spell type an active effect reports.  Reasoned name; 10 marks an addiction.
enum SPELL_TYPE {
    SPELL_TYPE_ADDICTION = 10
};

// src: PC_PDB_2019 (class name); the spell type is read through the vtable.
class MagicItem : public TESForm {
public:
    virtual SPELL_TYPE GetSpellType() const;
};

// src: PC_PDB_2019 (class name)
class EffectSetting {
public:
    enum {
        HIDE_IN_UI_BIT = 15
    };

    bool IsHiddenInUI() const { return ((uiFlags >> HIDE_IN_UI_BIT) & 1) != 0; }

    char Unknown00[0x70];
    unsigned int uiFlags;   // +0x70
};

// src: PC_PDB_2019 (class name and QEffectSetting)
class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;

    char Unknown00[0x48];
    MagicItem* pSpell;     // +0x48
    char Unknown50[0x20];
    TESForm* pSource;      // +0x70  the item an addiction came from.  Reasoned name.
};

// src: PC_PDB_2019 (class names)
class BGSInventoryItem {
public:
    class Stack;
};

// src: PC_PDB_2019 (class name and GetItemIconID)
class PipboyInventoryData {
public:
    enum ITEM_ICON_ID {
        ITEM_ICON_NONE = 0x3b
    };

    static ITEM_ICON_ID GetItemIconID(TESForm* apForm, const BGSInventoryItem::Stack* apStack);
};

// src: PC_PDB_2019 (class name, AddEffect and the functor layout)
class PipboyStatsData {
private:
    void AddEffect(const BSTSmartPointer<ActiveEffect>& arEffect);

public:
    class PopulateActiveEffectsFunctor {
    public:
        BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& arEffect)
        {
            if (arEffect) {
                MagicItem* pSpell = arEffect->pSpell;
                PipboyInventoryData::ITEM_ICON_ID eIcon;
                if (pSpell && pSpell->GetSpellType() == SPELL_TYPE_ADDICTION) {
                    TESForm* pSource = arEffect->pSource;
                    eIcon = PipboyInventoryData::GetItemIconID(pSource, nullptr);
                } else {
                    eIcon = PipboyInventoryData::GetItemIconID(pSpell, nullptr);
                }
                if (arEffect && !arEffect->QEffectSetting()->IsHiddenInUI() && eIcon != PipboyInventoryData::ITEM_ICON_NONE) {
                    rStatsData.AddEffect(arEffect);
                }
            }
            return BSContainer::Continue;
        }

        PipboyStatsData& rStatsData;
    };
};

// src: PC_PDB_2019 0x140c42930
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult
BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>::ForEach(PipboyStatsData::PopulateActiveEffectsFunctor&);
}   // namespace f4m_140c42930

// @f4 0x140c429e0
// ActiveEffectList::ForEach<PipboyStatsData::PopulateActiveEffectsFunctor>   magictarget.h:62
namespace f4m_140c429f0 {
class TESObjectREFR;

void BSTArray_ForEach(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach()
{
    unk18++;
    BSTArray_ForEach(this);
    unk18--;
}
}   // namespace f4m_140c429f0

// @f4 0x140c42a00
// MagicTarget::ForEachActiveEffect<PipboyStatsData::PopulateActiveEffectsFunctor>   magictarget.h:258
namespace f4m_140c42a10 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c42a10

// @f4 0x140c42a40
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<M   bstscattertable.h:342
namespace f4m_140c42a50 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140c42a50

// @f4 0x140c42ab0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSTSmartPoint   bstscattertable.h:342
namespace f4m_140c42ac0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140c42ac0

// @f4 0x140c42b20
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<M   bstscattertable.h:342
namespace f4m_140c42b30 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_140c42b30
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_3(HashTableHeader_140c42b30* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140c42b30

// @f4 0x140c42b90
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<M   bstscattertable.h:438
namespace f4m_140c42ba0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c42ba0

// @f4 0x140c42d00
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSTSmartPoint   bstscattertable.h:438
namespace f4m_140c42d10 {
struct RefKey_140c42d10 {
    uint64_t unk00;
    volatile long refCount;
};

struct SPKey_140c42d10 {
    RefKey_140c42d10* ptr;
    SPKey_140c42d10(const SPKey_140c42d10& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_140c42d10 {
    SPKey_140c42d10 key;
    uint64_t value;
    ScatterEntry_140c42d10* next;
    ScatterEntry_140c42d10(const SPKey_140c42d10& newKey, const uint64_t& newValue, ScatterEntry_140c42d10* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140c42d10;
extern ScatterEntry_140c42d10* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_140c42d10* table, ScatterEntry_140c42d10* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, RefKey_140c42d10* key, uint32_t seed);

struct ScatterTable_140c42d10 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140c42d10* sentinel;
    bool SetAt(ScatterEntry_140c42d10* entries, uint32_t hash, const SPKey_140c42d10* key, const uint64_t* value);
};

// src: PC_PDB_2019 0x140c42d10
bool ScatterTable_140c42d10::SetAt(ScatterEntry_140c42d10* entries, uint32_t hash, const SPKey_140c42d10* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140c42d10* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140c42d10(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140c42d10* cur = entry;
            do {
                if (cur->key.ptr == key->ptr) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140c42d10* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.ptr, 0);
                    ScatterEntry_140c42d10* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140c42d10(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140c42d10), entry, sizeof(ScatterEntry_140c42d10));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140c42d10(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c42d10

// @f4 0x140c42ea0
// BSTScatterTableBase<BSTScatterTableTraits<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<Mag   bstscattertable.h:1058
namespace f4m_140c42eb0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140c42eb0

// @f4 0x140c42f30
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSTSmartPointer   bstscattertable.h:1058
namespace f4m_140c42f40 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

// The 32-bit hash of a 64-bit key.
inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

struct TableEntry;

struct Table {
    void BSTScatterTableBase_SetAtImpl_2(const uint64_t& key, void* value, TableEntry** result);
    bool BSTScatterTableKernel_SetAt_2(TableEntry* entries, uint32_t hash, const uint64_t& key, void* value, TableEntry** result);
    void BSTScatterTableBase_Rehash_2();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TableEntry* entries;
};

// Inserts the key and value, growing the table until the insertion succeeds; `result` receives the entry.
void Table::BSTScatterTableBase_SetAtImpl_2(const uint64_t& key, void* value, TableEntry** result)
{
    uint32_t hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt_2(entries, hash, key, value, result)) {
        BSTScatterTableBase_Rehash_2();
    }
}
}   // namespace f4m_140c42f40

// @f4 0x140c432f0
// PipboyStatsData::`scalar deleting destructor'
namespace f4m_140c43300 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PipboyStatsData;

void PipboyStatsData_dtor(PipboyStatsData* object);  // PipboyStatsData's destructor

// src: RTTI (slot 0 of PipboyStatsData's vtable, .?AVPipboyStatsData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyStatsData* object, unsigned int flags)
{
    PipboyStatsData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c43300

// @f4 0x140c43350
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140c43360 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c43360

// @f4 0x140c433a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140c433b0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c433b0

// @f4 0x140c434c0
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<M   bstscattertable.h:301
namespace f4m_140c434d0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140c434d0

// @f4 0x140c43520
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSTSmartPoint   bstscattertable.h:301
namespace f4m_140c43530 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140c43530

// @f4 0x140c43580
// BSTScatterTableBase<BSTScatterTableTraits<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<Mag   bstscattertable.h:1133
namespace f4m_140c43590 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140c43590

// @f4 0x140c43620
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSTSmartPointer   bstscattertable.h:1133
namespace f4m_140c43630 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_140c43630
{
    uint64_t key;
    uint64_t value;
    HashEntry_140c43630* next;
};

struct HashMap_140c43630
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_140c43630* sentinel;
    uint64_t unk18;
    HashEntry_140c43630* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(HashMap_140c43630* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_140c43630* found = nullptr;
    if (map->entries) {
        HashEntry_140c43630* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_140c43630

// @f4 0x140c436c0
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<M   bstscattertable.h:236
namespace f4m_140c436d0 {
// BSTScatterTableEntry<MagicItem*, PipboyObject*>: one slot of the hash table.
struct MagicItemPipboyObjectEntry {
    void* key;
    void* value;
    MagicItemPipboyObjectEntry* next;
};

// BSTScatterTableKernel for keys MagicItem* and values PipboyObject*: the counts of a hash table.
struct MagicItemPipboyObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    MagicItemPipboyObjectEntry* GetNewEntry(MagicItemPipboyObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
MagicItemPipboyObjectEntry* MagicItemPipboyObjectEntryKernel::GetNewEntry(MagicItemPipboyObjectEntry* entries)
{
    MagicItemPipboyObjectEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140c436d0

// @f4 0x140c43720
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSTSmartPoint   bstscattertable.h:236
namespace f4m_140c43730 {
// BSTScatterTableEntry<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>, PipboyObject*>: one slot of the hash table.
struct BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry {
    void* key;
    void* value;
    BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* next;
};

// BSTScatterTableKernel for keys BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount> and values PipboyObject*: the counts of a hash table.
struct BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* GetNewEntry(BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntryKernel::GetNewEntry(BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* entries)
{
    BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140c43730

// @f4 0x140c43780
// BSTScatterTableDefaultHashPolicy<MagicItem *>::Hash   bstscattertable.h:1634
namespace f4m_140c43790 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_140c43790

// @f4 0x140c437a0
// BSTScatterTableDefaultHashPolicy<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount> >::Hash   bstscattertable.h:1634
namespace f4m_140c437b0 {
struct Result_140c437b0
{
    Result_140c437b0(const Result_140c437b0& o) : value(o.value) {}
    uint32_t value;
};

Result_140c437b0 BSCRC32_GenerateCRC(void* object, uint32_t flag);

uint32_t BSTScatterTableDefaultHashPolicy_Hash_2(void* unused, void** object)
{
    Result_140c437b0 r = BSCRC32_GenerateCRC(*object, 0);
    return r.value;
}
}   // namespace f4m_140c437b0

// @f4 0x140c438c0
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<M   bstscattertable.h:360
namespace f4m_140c438d0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_140c438d0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey(HashTableHeader_140c438d0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140c438d0

// @f4 0x140c43930
// BSTScatterTableBase<BSTScatterTableTraits<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<Mag   bstscattertable.h:1138
namespace f4m_140c43940 {
struct HashEntry_140c43940
{
    uint64_t key;                     // 0x00
    void* value;                      // 0x08
    HashEntry_140c43940* next;        // 0x10: null when the slot is empty
};

struct HashTable_140c43940
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    char pad08[0x8];
    HashEntry_140c43940* sentinel;    // 0x10
    char pad18[0x8];
    HashEntry_140c43940* entries;     // 0x20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

static inline HashEntry_140c43940* Find_140c43940(HashTable_140c43940* table, HashEntry_140c43940* entries, uint32_t hash, const uint64_t* key)
{
    HashEntry_140c43940* result = 0;
    if (entries)
    {
        HashEntry_140c43940* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool BSTScatterTableBase_QContainsKeyImpl(HashTable_140c43940* table, const uint64_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_140c43940* entry = Find_140c43940(table, table->entries, hash, key);
    return entry ? true : false;
}
}   // namespace f4m_140c43940

// @f4 0x140c439d0
// ActorValue::QENDURANCE_CONDITION   actorvalue.h:216
namespace f4m_140c439e0 {
// ActorValue_QENDURANCE_CONDITION: the pointer at +0xC8 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_140c439e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    void*    value;  // C8
};

Inner_140c439e0* BSTSingletonImplicit_QInstance();

void* ActorValue_QENDURANCE_CONDITION()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_140c439e0

// @f4 0x140c43a10
// BSTScatterTableBase<BSTScatterTableTraits<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<Mag   bstscattertable.h:916
namespace f4m_140c43a20 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_3(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_3(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140c43a20

// @f4 0x140c43b20
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSTSmartPointer   bstscattertable.h:916
namespace f4m_140c43b30 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_4(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_2();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_2() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140c43b30

// @f4 0x140c43c30
// BSTHashMapBase<BSTHashMapTraits<MagicItem *,PipboyObject *,BSTDefaultScatterTable<MagicItem *,PipboyObject *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_140c43c40 {
// BSTHashMapBase_RemoveAt: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140c43c40
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_2(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_140c43c40
{
	void*           vtbl;   // 00
	Table_140c43c40 table;  // 08

	void BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value);
};
void Owner_140c43c40::BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value)
{
	Table_140c43c40* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_2(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c43c40

// @f4 0x140c43c90
// BSTHashMapBase<BSTHashMapTraits<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *,BSTDefaultScatterTable<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,Pipb   bsthashmap.h:228
namespace f4m_140c43ca0 {
// BSTHashMapBase_RemoveAt_2: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140c43ca0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_140c43ca0
{
	void*           vtbl;   // 00
	Table_140c43ca0 table;  // 08

	void BSTHashMapBase_RemoveAt_2(void* const& a_key, void* a_value);
};
void Owner_140c43ca0::BSTHashMapBase_RemoveAt_2(void* const& a_key, void* a_value)
{
	Table_140c43ca0* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c43ca0

// @f4 0x140c43cf0
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<M   bstscattertable.h:681
namespace f4m_140c43d00 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_2(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_2(a, b, c, d, &value);
}
}   // namespace f4m_140c43d00

// @f4 0x140c43d20
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSTSmartPoint   bstscattertable.h:681
namespace f4m_140c43d30 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_2(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_140c43d30

// @f4 0x140c43d50
// BSTScatterTableBase<BSTScatterTableTraits<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<Mag   bstscattertable.h:1150
namespace f4m_140c43d60 {
// BSTScatterTableBase_RemoveAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140c43d60
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_2(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value);
};

void Table_140c43d60::BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value)
{
	Table_140c43d60* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_2(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c43d60

// @f4 0x140c43db0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSTSmartPointer   bstscattertable.h:1150
namespace f4m_140c43dc0 {
// BSTScatterTableBase_RemoveAtImpl_2: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140c43dc0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_2(void* const& a_key, void* a_value);
};

void Table_140c43dc0::BSTScatterTableBase_RemoveAtImpl_2(void* const& a_key, void* a_value)
{
	Table_140c43dc0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c43dc0

// @f4 0x140c43e30
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<M   bstscattertable.h:370
namespace f4m_140c43e40 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_3(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_3(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140c43e40

// @f4 0x140c43f80
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSTSmartPoint   bstscattertable.h:370
namespace f4m_140c43f90 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_4(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_2(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_4(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_2(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140c43f90

// @f4 0x140c440d0
// BSTScatterTableBase<BSTScatterTableTraits<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<Mag   bstscattertable.h:1077
namespace f4m_140c440e0 {
struct HashMap_140c440e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140c440e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140c440e0* map);

void BSTScatterTableBase_SetAtImpl_3(HashMap_140c440e0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140c440e0

// @f4 0x140c44160
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSTSmartPointer   bstscattertable.h:1077
namespace f4m_140c44170 {
struct HashMap_140c44170
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_140c44170* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_140c44170* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_140c44170* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_140c44170

// @f4 0x142a930a0
// `dynamic initializer for 'PipboyStatsData::ActiveEffectEntryActiveKeySC''   pipboystatsdata.cpp:56
namespace f4m_142a930b0 {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectEntryActiveKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_ActiveEffectEntryActiveKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsActiveFixedString()
{
    BSFixedString_ctor(&PipboyStatsData_ActiveEffectEntryActiveKeySC, "IsActive");
    atexit_f(destroy_ActiveEffectEntryActiveKeySC);
}
}   // namespace f4m_142a930b0

// @f4 0x142a930d0
// `dynamic initializer for 'PipboyStatsData::ActiveEffectEntryCustomDescKeySC''   pipboystatsdata.cpp:57
namespace f4m_142a930e0 {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectEntryCustomDescKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_ActiveEffectEntryCustomDescKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCustomDescFixedString()
{
    BSFixedString_ctor(&PipboyStatsData_ActiveEffectEntryCustomDescKeySC, "CustomDesc");
    atexit_f(destroy_ActiveEffectEntryCustomDescKeySC);
}
}   // namespace f4m_142a930e0

// @f4 0x142a93100
// `dynamic initializer for 'PipboyStatsData::ActiveEffectEntryDurationKeySC''   pipboystatsdata.cpp:55
namespace f4m_142a93110 {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectEntryDurationKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_ActiveEffectEntryDurationKeySC();
extern int atexit_f(void (*cleanup)());

void init_ActiveEffectEntryDurationKeySC()
{
    BSFixedString_ctor(&PipboyStatsData_ActiveEffectEntryDurationKeySC, "Duration");
    atexit_f(destroy_ActiveEffectEntryDurationKeySC);
}
}   // namespace f4m_142a93110

// @f4 0x142a93130
// `dynamic initializer for 'PipboyStatsData::ActiveEffectEntryNameKeySC''   pipboystatsdata.cpp:53
namespace f4m_142a93140 {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectEntryNameKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_ActiveEffectEntryNameKeySC();
extern int atexit_f(void (*cleanup)());

void init_ActiveEffectEntryNameKeySC()
{
    BSFixedString_ctor(&PipboyStatsData_ActiveEffectEntryNameKeySC, "Name");
    atexit_f(destroy_ActiveEffectEntryNameKeySC);
}
}   // namespace f4m_142a93140

// @f4 0x142a93160
// `dynamic initializer for 'PipboyStatsData::ActiveEffectEntryShowPercentKeySC''   pipboystatsdata.cpp:58
namespace f4m_142a93170 {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectEntryShowPercentKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_ActiveEffectEntryShowPercentKeySC();
extern int atexit_f(void (*cleanup)());

void init_ActiveEffectEntryShowPercentKeySC()
{
    BSFixedString_ctor(&PipboyStatsData_ActiveEffectEntryShowPercentKeySC, "ShowAsPercent");
    atexit_f(destroy_ActiveEffectEntryShowPercentKeySC);
}
}   // namespace f4m_142a93170

// @f4 0x142a93190
// `dynamic initializer for 'PipboyStatsData::ActiveEffectEntryValueKeySC''   pipboystatsdata.cpp:54
namespace f4m_142a931a0 {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectEntryValueKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_ActiveEffectEntryValueKeySC();
extern int atexit_f(void (*cleanup)());

void init_ActiveEffectEntryValueKeySC()
{
    BSFixedString_ctor(&PipboyStatsData_ActiveEffectEntryValueKeySC, "Value");
    atexit_f(destroy_ActiveEffectEntryValueKeySC);
}
}   // namespace f4m_142a931a0

// @f4 0x142a931c0
// `dynamic initializer for 'PipboyStatsData::ActiveEffectSourceNameKeySC''   pipboystatsdata.cpp:50
namespace f4m_142a931d0 {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectSourceNameKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_ActiveEffectSourceNameKeySC();

// src: The initializer's string literal supplies the name.
void InitializeSourceFixedString()
{
    BSFixedString_ctor(&PipboyStatsData_ActiveEffectSourceNameKeySC, "Source");
    atexit_f(destroy_ActiveEffectSourceNameKeySC);
}
}   // namespace f4m_142a931d0

// @f4 0x142a931f0
// `dynamic initializer for 'PipboyStatsData::ActiveEffectTypeKeySC''   pipboystatsdata.cpp:51
namespace f4m_142a93200 {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectTypeKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_ActiveEffectTypeKeySC();
extern int atexit_f(void (*cleanup)());

void init_ActiveEffectTypeKeySC()
{
    BSFixedString_ctor(&PipboyStatsData_ActiveEffectTypeKeySC, "Type");
    atexit_f(destroy_ActiveEffectTypeKeySC);
}
}   // namespace f4m_142a93200

// @f4 0x142a93220
// `dynamic initializer for 'PipboyStatsData::ActiveEffectsArrayKeySC''   pipboystatsdata.cpp:52
namespace f4m_142a93230 {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectsArrayKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_ActiveEffectsArrayKeySC();

// src: The initializer's string literal supplies the name.
void InitializeEffectsFixedString()
{
    BSFixedString_ctor(&PipboyStatsData_ActiveEffectsArrayKeySC, "Effects");
    atexit_f(destroy_ActiveEffectsArrayKeySC);
}
}   // namespace f4m_142a93230

// @f4 0x142a93250
// `dynamic initializer for 'PipboyStatsData::ActiveEffectsKeySC''   pipboystatsdata.cpp:49
namespace f4m_142a93260 {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectsKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_ActiveEffectsKeySC();

// src: The initializer's string literal supplies the name.
void InitializeActiveEffectsFixedString()
{
    BSFixedString_ctor(&PipboyStatsData_ActiveEffectsKeySC, "ActiveEffects");
    atexit_f(destroy_ActiveEffectsKeySC);
}
}   // namespace f4m_142a93260

// @f4 0x142a93280
// `dynamic initializer for 'PipboyStatsData::BodyFlagKeySC''   pipboystatsdata.cpp:44
namespace f4m_142a93290 {
class BSFixedString;

extern BSFixedString PipboyStatsData_BodyFlagKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_BodyFlagKeySC();

// src: The initializer's string literal supplies the name.
void InitializeBodyFlagsFixedString()
{
    BSFixedString_ctor(&PipboyStatsData_BodyFlagKeySC, "BodyFlags");
    atexit_f(destroy_BodyFlagKeySC);
}
}   // namespace f4m_142a93290

// @f4 0x142a932b0
// `dynamic initializer for 'PipboyStatsData::DefaultConditionKeySC''   pipboystatsdata.cpp:48
namespace f4m_142a932c0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char PipboyStatsData_DefaultConditionKeySC[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void destroy_DefaultConditionKeySC();

void init_DefaultConditionKeySC()
{
    BSFixedString_ctor(PipboyStatsData_DefaultConditionKeySC, DAT_142c4bb83);
    atexit_f(destroy_DefaultConditionKeySC);
}
}   // namespace f4m_142a932c0

// @f4 0x142a93320
// `dynamic initializer for 'PipboyStatsData::HeadConditionKeySC''   pipboystatsdata.cpp:38
namespace f4m_142a93330 {
class BSFixedString;

extern BSFixedString PipboyStatsData_HeadConditionKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HeadConditionKeySC();

// src: The initializer's string literal supplies the name.
void InitializeHeadConditionFixedString()
{
    BSFixedString_ctor(&PipboyStatsData_HeadConditionKeySC, "HeadCondition");
    atexit_f(destroy_HeadConditionKeySC);
}
}   // namespace f4m_142a93330

// @f4 0x142a93350
// `dynamic initializer for 'PipboyStatsData::HeadFlagKeySC''   pipboystatsdata.cpp:45
namespace f4m_142a93360 {
class BSFixedString;

extern BSFixedString PipboyStatsData_HeadFlagKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HeadFlagKeySC();

// src: The initializer's string literal supplies the name.
void InitializeHeadFlagsFixedString()
{
    BSFixedString_ctor(&PipboyStatsData_HeadFlagKeySC, "HeadFlags");
    atexit_f(destroy_HeadFlagKeySC);
}
}   // namespace f4m_142a93360

// @f4 0x142a933d0
// `dynamic initializer for 'PipboyStatsData::LArmConditionKeySC''   pipboystatsdata.cpp:40
namespace f4m_142a933e0 {
class BSFixedString;

extern BSFixedString PipboyStatsData_LArmConditionKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_LArmConditionKeySC();

// src: The initializer's string literal supplies the name.
void InitializeLArmConditionFixedString()
{
    BSFixedString_ctor(&PipboyStatsData_LArmConditionKeySC, "LArmCondition");
    atexit_f(destroy_LArmConditionKeySC);
}
}   // namespace f4m_142a933e0

// @f4 0x142a93400
// `dynamic initializer for 'PipboyStatsData::LLegConditionKeySC''   pipboystatsdata.cpp:42
namespace f4m_142a93410 {
class BSFixedString;

extern BSFixedString PipboyStatsData_LLegConditionKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_LLegConditionKeySC();

// src: The initializer's string literal supplies the name.
void InitializeLLegConditionFixedString()
{
    BSFixedString_ctor(&PipboyStatsData_LLegConditionKeySC, "LLegCondition");
    atexit_f(destroy_LLegConditionKeySC);
}
}   // namespace f4m_142a93410

// @f4 0x142a93460
// `dynamic initializer for 'PipboyStatsData::RArmConditionKeySC''   pipboystatsdata.cpp:41
namespace f4m_142a93470 {
class BSFixedString;

extern BSFixedString PipboyStatsData_RArmConditionKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_RArmConditionKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRArmConditionFixedString()
{
    BSFixedString_ctor(&PipboyStatsData_RArmConditionKeySC, "RArmCondition");
    atexit_f(destroy_RArmConditionKeySC);
}
}   // namespace f4m_142a93470

// @f4 0x142a93490
// `dynamic initializer for 'PipboyStatsData::RLegConditionKeySC''   pipboystatsdata.cpp:43
namespace f4m_142a934a0 {
class BSFixedString;

extern BSFixedString PipboyStatsData_RLegConditionKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_RLegConditionKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRLegConditionFixedString()
{
    BSFixedString_ctor(&PipboyStatsData_RLegConditionKeySC, "RLegCondition");
    atexit_f(destroy_RLegConditionKeySC);
}
}   // namespace f4m_142a934a0

// @f4 0x142a934c0
// `dynamic initializer for 'PipboyStatsData::RadawayCountKeySC''   pipboystatsdata.cpp:47
namespace f4m_142a934d0 {
class BSFixedString;

extern BSFixedString PipboyStatsData_RadawayCountKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_RadawayCountKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRadawayCountFixedString()
{
    BSFixedString_ctor(&PipboyStatsData_RadawayCountKeySC, "RadawayCount");
    atexit_f(destroy_RadawayCountKeySC);
}
}   // namespace f4m_142a934d0

// @f4 0x142a934f0
// `dynamic initializer for 'PipboyStatsData::StimpakCountKeySC''   pipboystatsdata.cpp:46
namespace f4m_142a93500 {
class BSFixedString;

extern BSFixedString PipboyStatsData_StimpakCountKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_StimpakCountKeySC();

// src: The initializer's string literal supplies the name.
void InitializeStimpakCountFixedString()
{
    BSFixedString_ctor(&PipboyStatsData_StimpakCountKeySC, "StimpakCount");
    atexit_f(destroy_StimpakCountKeySC);
}
}   // namespace f4m_142a93500

// @f4 0x142a93520
// `dynamic initializer for 'PipboyStatsData::TorsoConditionKeySC''   pipboystatsdata.cpp:39
namespace f4m_142a93530 {
class BSFixedString;

extern BSFixedString PipboyStatsData_TorsoConditionKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TorsoConditionKeySC();

// src: The initializer's string literal supplies the name.
void InitializeTorsoConditionFixedString()
{
    BSFixedString_ctor(&PipboyStatsData_TorsoConditionKeySC, "TorsoCondition");
    atexit_f(destroy_TorsoConditionKeySC);
}
}   // namespace f4m_142a93530

// @f4 0x142a93550
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a93560 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a93560

// @f4 0x142a93570
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a93580 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a93580

// @f4 0x142a93590
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a935a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a935a0

// @f4 0x142a935a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a935b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a935b0

// @f4 0x142a935c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a935d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a935d0

// @f4 0x142a935e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a935f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a935f0

// @f4 0x142a93600
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a93610 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a93610

// @f4 0x142a93620
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a93630 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a69cb4;
extern float DAT_145a69cb8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a69cb4 = fBS2HkScaleSC_f;
	DAT_145a69cb8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a93630

// @f4 0x142a93650
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a93660 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a69ca4;
extern float DAT_145a69ca8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a69ca4 = fHk2BSScaleSC;
	DAT_145a69ca8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a93660

// @f4 0x142bd41a0
// `dynamic atexit destructor for 'PipboyStatsData::ActiveEffectEntryActiveKeySC''
namespace f4m_142bd41b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectEntryActiveKeySC;
void BSFixedString_dtor(void *object);

void destroy_ActiveEffectEntryActiveKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectEntryActiveKeySC); }
}   // namespace f4m_142bd41b0

// @f4 0x142bd41b0
// `dynamic atexit destructor for 'PipboyStatsData::ActiveEffectEntryCustomDescKeySC''
namespace f4m_142bd41c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectEntryCustomDescKeySC;
void BSFixedString_dtor(void *object);

void destroy_ActiveEffectEntryCustomDescKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectEntryCustomDescKeySC); }
}   // namespace f4m_142bd41c0

// @f4 0x142bd41c0
// `dynamic atexit destructor for 'PipboyStatsData::ActiveEffectEntryDurationKeySC''
namespace f4m_142bd41d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectEntryDurationKeySC;
void BSFixedString_dtor(void *object);

void destroy_ActiveEffectEntryDurationKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectEntryDurationKeySC); }
}   // namespace f4m_142bd41d0

// @f4 0x142bd41d0
// `dynamic atexit destructor for 'PipboyStatsData::ActiveEffectEntryNameKeySC''
namespace f4m_142bd41e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectEntryNameKeySC;
void BSFixedString_dtor(void *object);

void destroy_ActiveEffectEntryNameKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectEntryNameKeySC); }
}   // namespace f4m_142bd41e0

// @f4 0x142bd41e0
// `dynamic atexit destructor for 'PipboyStatsData::ActiveEffectEntryShowPercentKeySC''
namespace f4m_142bd41f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectEntryShowPercentKeySC;
void BSFixedString_dtor(void *object);

void destroy_ActiveEffectEntryShowPercentKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectEntryShowPercentKeySC); }
}   // namespace f4m_142bd41f0

// @f4 0x142bd41f0
// `dynamic atexit destructor for 'PipboyStatsData::ActiveEffectEntryValueKeySC''
namespace f4m_142bd4200 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectEntryValueKeySC;
void BSFixedString_dtor(void *object);

void destroy_ActiveEffectEntryValueKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectEntryValueKeySC); }
}   // namespace f4m_142bd4200

// @f4 0x142bd4200
// `dynamic atexit destructor for 'PipboyStatsData::ActiveEffectSourceNameKeySC''
namespace f4m_142bd4210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectSourceNameKeySC;
void BSFixedString_dtor(void *object);

void destroy_ActiveEffectSourceNameKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectSourceNameKeySC); }
}   // namespace f4m_142bd4210

// @f4 0x142bd4210
// `dynamic atexit destructor for 'PipboyStatsData::ActiveEffectTypeKeySC''
namespace f4m_142bd4220 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectTypeKeySC;
void BSFixedString_dtor(void *object);

void destroy_ActiveEffectTypeKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectTypeKeySC); }
}   // namespace f4m_142bd4220

// @f4 0x142bd4220
// `dynamic atexit destructor for 'PipboyStatsData::ActiveEffectsArrayKeySC''
namespace f4m_142bd4230 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectsArrayKeySC;
void BSFixedString_dtor(void *object);

void destroy_ActiveEffectsArrayKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectsArrayKeySC); }
}   // namespace f4m_142bd4230

// @f4 0x142bd4230
// `dynamic atexit destructor for 'PipboyStatsData::ActiveEffectsKeySC''
namespace f4m_142bd4240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectsKeySC;
void BSFixedString_dtor(void *object);

void destroy_ActiveEffectsKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectsKeySC); }
}   // namespace f4m_142bd4240

// @f4 0x142bd4240
// `dynamic atexit destructor for 'PipboyStatsData::BodyFlagKeySC''
namespace f4m_142bd4250 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_BodyFlagKeySC;
void BSFixedString_dtor(void *object);

void destroy_BodyFlagKeySC() { BSFixedString_dtor(&PipboyStatsData_BodyFlagKeySC); }
}   // namespace f4m_142bd4250

// @f4 0x142bd4250
// `dynamic atexit destructor for 'PipboyStatsData::DefaultConditionKeySC''
namespace f4m_142bd4260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_DefaultConditionKeySC;
void BSFixedString_dtor(void *object);

void destroy_DefaultConditionKeySC() { BSFixedString_dtor(&PipboyStatsData_DefaultConditionKeySC); }
}   // namespace f4m_142bd4260

// @f4 0x142bd4260
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd4270 {
struct HandleRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long referenceCount;

    void Release()
    {
        uint32_t previous = _InterlockedExchangeAdd(&referenceCount, -1);
        if (((previous - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct HandleEntry
{
    uint32_t handle;
    HandleRefObject* object;
};

const int32_t handleCapacity = 0x200000;
extern HandleEntry BSPointerHandleManager_HandleEntries[handleCapacity];

void destroy_HandleEntries()
{
    HandleEntry* entry = BSPointerHandleManager_HandleEntries + handleCapacity;
    for (int32_t index = handleCapacity - 1; index >= 0; --index)
    {
        HandleRefObject* object = (--entry)->object;
        if (object)
            object->Release();
    }
}
}   // namespace f4m_142bd4270

// @f4 0x142bd42c0
// `dynamic atexit destructor for 'PipboyStatsData::HeadConditionKeySC''
namespace f4m_142bd42d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_HeadConditionKeySC;
void BSFixedString_dtor(void *object);

void destroy_HeadConditionKeySC() { BSFixedString_dtor(&PipboyStatsData_HeadConditionKeySC); }
}   // namespace f4m_142bd42d0

// @f4 0x142bd42d0
// `dynamic atexit destructor for 'PipboyStatsData::HeadFlagKeySC''
namespace f4m_142bd42e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_HeadFlagKeySC;
void BSFixedString_dtor(void *object);

void destroy_HeadFlagKeySC() { BSFixedString_dtor(&PipboyStatsData_HeadFlagKeySC); }
}   // namespace f4m_142bd42e0

// @f4 0x142bd42e0
// `dynamic atexit destructor for 'PipboyStatsData::LArmConditionKeySC''
namespace f4m_142bd42f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_LArmConditionKeySC;
void BSFixedString_dtor(void *object);

void destroy_LArmConditionKeySC() { BSFixedString_dtor(&PipboyStatsData_LArmConditionKeySC); }
}   // namespace f4m_142bd42f0

// @f4 0x142bd42f0
// `dynamic atexit destructor for 'PipboyStatsData::LLegConditionKeySC''
namespace f4m_142bd4300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_LLegConditionKeySC;
void BSFixedString_dtor(void *object);

void destroy_LLegConditionKeySC() { BSFixedString_dtor(&PipboyStatsData_LLegConditionKeySC); }
}   // namespace f4m_142bd4300

// @f4 0x142bd4330
// `dynamic atexit destructor for 'PipboyStatsData::RArmConditionKeySC''
namespace f4m_142bd4340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_RArmConditionKeySC;
void BSFixedString_dtor(void *object);

void destroy_RArmConditionKeySC() { BSFixedString_dtor(&PipboyStatsData_RArmConditionKeySC); }
}   // namespace f4m_142bd4340

// @f4 0x142bd4340
// `dynamic atexit destructor for 'PipboyStatsData::RLegConditionKeySC''
namespace f4m_142bd4350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_RLegConditionKeySC;
void BSFixedString_dtor(void *object);

void destroy_RLegConditionKeySC() { BSFixedString_dtor(&PipboyStatsData_RLegConditionKeySC); }
}   // namespace f4m_142bd4350

// @f4 0x142bd4350
// `dynamic atexit destructor for 'PipboyStatsData::RadawayCountKeySC''
namespace f4m_142bd4360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_RadawayCountKeySC;
void BSFixedString_dtor(void *object);

void destroy_RadawayCountKeySC() { BSFixedString_dtor(&PipboyStatsData_RadawayCountKeySC); }
}   // namespace f4m_142bd4360

// @f4 0x142bd4360
// `dynamic atexit destructor for 'PipboyStatsData::StimpakCountKeySC''
namespace f4m_142bd4370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_StimpakCountKeySC;
void BSFixedString_dtor(void *object);

void destroy_StimpakCountKeySC() { BSFixedString_dtor(&PipboyStatsData_StimpakCountKeySC); }
}   // namespace f4m_142bd4370

// @f4 0x142bd4370
// `dynamic atexit destructor for 'PipboyStatsData::TorsoConditionKeySC''
namespace f4m_142bd4380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_TorsoConditionKeySC;
void BSFixedString_dtor(void *object);

void destroy_TorsoConditionKeySC() { BSFixedString_dtor(&PipboyStatsData_TorsoConditionKeySC); }
}   // namespace f4m_142bd4380
