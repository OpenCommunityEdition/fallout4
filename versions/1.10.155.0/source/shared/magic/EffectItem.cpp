#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <cstring>
#include <string.h>
#include <ctype.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <wchar.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x14006ca00
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14006ca00 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14006ca00

// @f4 0x14006ca50
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14006ca50 {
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
}   // namespace f4m_14006ca50

// @f4 0x14006cac0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_14006cac0 {
class ObjectStatusProcessor {
public:
    virtual ~ObjectStatusProcessor();
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual uint8_t ProcessFirst(const void* object) = 0;
    virtual uint8_t ProcessSecond(const void* object) = 0;
};

struct ObjectStatusAccumulator {
    uint8_t* result;
    ObjectStatusProcessor* processor;
};

// src: reasoned name; accumulates the corresponding processor status for each non-null object.
int AccumulateFirstObjectStatus(ObjectStatusAccumulator* context, const void* key, const void* object)
{
    (void)key;
    if (object)
        *context->result &= context->processor->ProcessFirst(object);
    return 1;
}
}   // namespace f4m_14006cac0

// @f4 0x14006cb20
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_14006cb20 {
class ObjectStatusProcessor {
public:
    virtual ~ObjectStatusProcessor();
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual uint8_t ProcessFirst(const void* object) = 0;
    virtual uint8_t ProcessSecond(const void* object) = 0;
};

struct ObjectStatusAccumulator {
    uint8_t* result;
    ObjectStatusProcessor* processor;
};

// src: reasoned name; accumulates the corresponding processor status for each non-null object.
int AccumulateSecondObjectStatus(ObjectStatusAccumulator* context, const void* key, const void* object)
{
    (void)key;
    if (object)
        *context->result &= context->processor->ProcessSecond(object);
    return 1;
}
}   // namespace f4m_14006cb20

// @f4 0x14006cb60
// EffectItemData::SaveGame   effectitem.cpp:232
namespace f4m_14006cb60 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Src_14006cb60 {
    float f00;
    uint32_t u04;
    uint32_t u08;
};

struct Dst_14006cb60 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void EffectItemData_SaveGame(Src_14006cb60* src, Dst_14006cb60* dst)
{
    uint32_t idx = dst->size + 4;
    float f = src->f00;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    uint32_t v1 = src->u08;
    idx += 4;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<uint32_t*>(dst->data + dst->size) = v1;
    dst->size = idx;

    uint32_t v2 = src->u04;
    idx += 4;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<uint32_t*>(dst->data + dst->size) = v2;
    dst->size = idx;
}
}   // namespace f4m_14006cb60

// @f4 0x14006cc10
// EffectItemData::LoadGame   effectitem.cpp:241
namespace f4m_14006cc10 {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* field, uint32_t size, uint32_t elementSize);

// src: reasoned name; serializes three 32-bit fields in first, third, second order.
void SerializeThreeFields(uint32_t* fields, void* stream)
{
    BGSLoadGameBuffer_LoadDataEndian(stream, &fields[0], 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, &fields[2], 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, &fields[1], 4, 4);
}
}   // namespace f4m_14006cc10

// @f4 0x14006cc70
// EffectItem::EffectItem   effectitem.cpp:113
namespace f4m_14006cc70 {
struct BlendDefinition;
struct BlendController;

struct BlendState
{
    float blend;
    int32_t firstIndex;
    int32_t secondIndex;
    BlendDefinition* definition;
    float cachedWeight;
    BlendController* controller;
};

void TESCondition_ctor(BlendController** controller);
void EffectItem_RecalculateRawCost(BlendState* state);
void EffectItem_Copy(BlendState* state, const BlendState* source);

BlendState* EffectItem_ctor(BlendState* state, const BlendState* source)
{
    state->blend = 0.0f;
    state->firstIndex = 0;
    state->secondIndex = 0;
    state->definition = 0;
    state->cachedWeight = 0.0f;
    TESCondition_ctor(&state->controller);

    state->definition = source->definition;
    EffectItem_RecalculateRawCost(state);

    state->firstIndex = 0;
    state->secondIndex = 0;
    state->blend = 0.0f;
    EffectItem_RecalculateRawCost(state);

    EffectItem_Copy(state, source);
    return state;
}
}   // namespace f4m_14006cc70

// @f4 0x14006cce0
// EffectItem::EffectItem   effectitem.cpp:83
namespace f4m_14006cce0 {
extern "C" {
void TESCondition_ctor(void* state);
void EffectItem_RecalculateRawCost(void* object);
}

// src: reasoned name
void* InitializeStateWithParameters(void* object, void* owner, float value,
                                    uint32_t flags, uint32_t parameter)
{
    uint8_t* state = static_cast<uint8_t*>(object);
    *reinterpret_cast<uint64_t*>(state) = 0;
    *reinterpret_cast<uint32_t*>(state + 0x08) = 0;
    *reinterpret_cast<void**>(state + 0x10) = 0;
    *reinterpret_cast<uint32_t*>(state + 0x18) = 0;
    TESCondition_ctor(state + 0x20);

    *reinterpret_cast<void**>(state + 0x10) = owner;
    EffectItem_RecalculateRawCost(object);

    *reinterpret_cast<float*>(state) = value;
    *reinterpret_cast<uint32_t*>(state + 0x04) = parameter;
    *reinterpret_cast<uint32_t*>(state + 0x08) = flags;
    EffectItem_RecalculateRawCost(object);
    return object;
}
}   // namespace f4m_14006cce0

// @f4 0x14006cd60
// EffectItem::EffectItem   effectitem.cpp:123
namespace f4m_14006cd60 {
class EffectSetting;
class TESConditionItem;

class TESCondition {
    TESConditionItem* head;

public:
    TESCondition();
};

struct EffectItem {
    struct Data {
        float magnitude;
        int area;
        int duration;
    };

    Data effectData;
    EffectSetting* baseEffect;
    float cost;
    TESCondition conditions;

    EffectItem();
};

// src: PC_PDB_2019 0x14006cd60
EffectItem::EffectItem()
    : effectData(), baseEffect(nullptr), cost(0.0f), conditions()
{
    std::memset(&effectData, 0, sizeof(effectData));
}
}   // namespace f4m_14006cd60

// @f4 0x14006cda0
// EffectItem::~EffectItem   effectitem.cpp:129
namespace f4m_14006cda0 {
struct ObjectBufferRange {
    void* data;
    uint32_t size;
};
struct OwnedObjectNodes {
    void* head;
};
struct DualBufferContext {
    ObjectBufferRange primary;
    ObjectBufferRange secondary;
    OwnedObjectNodes nodes;
};

extern void TESCondition_ClearAllConditionItems(OwnedObjectNodes* nodes);
extern void TESCondition_dtor(OwnedObjectNodes* nodes);

// src: reasoned name; clears the owned nodes before destroying their list storage.
void DestroyDualBufferContext(DualBufferContext* context)
{
    OwnedObjectNodes* nodes = &context->nodes;
    TESCondition_ClearAllConditionItems(nodes);
    TESCondition_dtor(nodes);
}
}   // namespace f4m_14006cda0

// @f4 0x14006cdd0
// EffectItem::Load   effectitem.cpp:266
namespace f4m_14006cdd0 {
struct PluginFile
{
    uint16_t FormatVersion() const
    {
        const size_t versionOffset = 0x2b0;
        return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const char*>(this) + versionOffset);
    }
};

struct EffectSetting;
struct Condition;
struct EffectParameters
{
    float magnitude;
    uint32_t area;
    uint32_t duration;
};

struct LegacyEffectParameters
{
    int32_t magnitude;
    uint32_t area;
    uint32_t duration;
};

struct EffectItem
{
    EffectParameters parameters;
    EffectSetting* setting;
    float cost;
    Condition* conditions;

    bool EffectItem_Load(PluginFile* file);
};

uint32_t TESFile_GetTESChunk(PluginFile* file);
bool TESFile_GetChunkData(PluginFile* file, void* data, uint32_t size);
void TESCondition_Load(Condition** conditions, PluginFile* file);
void EffectItem_RecalculateRawCost(EffectItem* effect);

bool EffectItem::EffectItem_Load(PluginFile* file)
{
    const uint32_t tag = TESFile_GetTESChunk(file);
    switch (tag)
    {
    case 0x54494645: // EFIT
    {
        parameters.magnitude = 0.0f;
        parameters.area = 0;
        parameters.duration = 0;
        if (file->FormatVersion() < 22)
        {
            LegacyEffectParameters legacy = {};
            TESFile_GetChunkData(file, &legacy, sizeof(legacy));
            parameters.area = legacy.area;
            parameters.magnitude = static_cast<float>(legacy.magnitude);
            parameters.duration = legacy.duration;
            EffectItem_RecalculateRawCost(this);
            return true;
        }
        TESFile_GetChunkData(file, &parameters, sizeof(parameters));
        EffectItem_RecalculateRawCost(this);
        return true;
    }
    case 0x41445443: // CTDA
        TESCondition_Load(&conditions, file);
        return true;
    default:
        return false;
    }
}
}   // namespace f4m_14006cdd0

// @f4 0x14006cfc0
// EffectItem::InitItem   effectitem.cpp:137
namespace f4m_14006cfc0 {
extern "C" void TESCondition_InitItem(void* a, void* b);

struct B {
    char pad[0x10];
    unsigned int flags;
};

void EffectItem_InitItem(char* a1, B* a2)
{
    unsigned int f = a2->flags;
    unsigned char bit = (unsigned char)(f >> 3);
    if (bit & 1)
        return;
    char* p = a1 + 0x20;
    if (p)
        TESCondition_InitItem(p, a2);
}
}   // namespace f4m_14006cfc0

// @f4 0x14006d0a0
// EffectItem::SaveGame   effectitem.cpp:206
namespace f4m_14006d0a0 {
struct SavedReference;
struct SaveBuffer;

void BGSSaveGameBuffer_ExpandBuffer(SaveBuffer* buffer, uint32_t size);

// Growable byte buffer the record is written into.
struct SaveBuffer
{
    void* vtable;
    uint8_t* data;      // 0x08
    uint32_t capacity;  // 0x10
    uint32_t position;  // 0x14

    void WriteFloat(float value)
    {
        uint32_t end = position + 4;
        if (end > capacity)
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        *reinterpret_cast<float*>(data + position) = value;
        position = end;
    }
};

// Record saved as its reference, its base data and one float.
struct FloatRecord
{
    void* vtable;
    uint8_t baseData[0x8];
    SavedReference* reference;  // 0x10
    float value;                // 0x18
};

void BGSSaveGameBuffer_SaveFormID(SaveBuffer* buffer, SavedReference* reference, int flags);
void EffectItemData_SaveGame(FloatRecord* record, SaveBuffer* buffer);

// Writes the record: its reference, the shared part, then its value.
void EffectItem_SaveGame(FloatRecord* record, SaveBuffer* buffer)
{
    BGSSaveGameBuffer_SaveFormID(buffer, record->reference, 0);
    EffectItemData_SaveGame(record, buffer);
    buffer->WriteFloat(record->value);
}
}   // namespace f4m_14006d0a0

// @f4 0x14006d110
// EffectItem::LoadGame   effectitem.cpp:219
namespace f4m_14006d110 {
class EffectSetting : public TESForm
{
public:
    virtual ~EffectSetting();
};

struct Reader;

void BGSLoadGameBuffer_LoadDataEndian(Reader* reader, void* destination, uint32_t size, uint32_t align);
void BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* value);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

inline TESForm* ReadForm(Reader* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

struct EffectData_14006d110
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    EffectSetting* effect; 
    uint32_t unk18;
};

void EffectItem_LoadGame(EffectData_14006d110* data, Reader* reader)
{
    data->effect = dynamic_cast<EffectSetting*>(ReadForm(reader));
    BGSLoadGameBuffer_LoadDataEndian(reader, data, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->unk08, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->unk04, 4, 4);
    return BGSLoadGameBuffer_LoadDataEndian(reader, &data->unk18, 4, 4);
}
}   // namespace f4m_14006d110

// @f4 0x14006d1d0
// EffectItem::GetMagnitude   effectitem.cpp:336
namespace f4m_14006d1d0 {
struct Flags70 {
    char pad[0x70];
    unsigned int bits;
};

struct Self {
    float value;
    char pad0[0xc];
    Flags70* flags;
};

float EffectItem_GetMagnitude(Self* self)
{
    unsigned int bits = self->flags->bits;
    unsigned char bit = (unsigned char)(bits >> 10);
    if (bit & 1)
        return 0.0f;
    return self->value;
}
}   // namespace f4m_14006d1d0

// @f4 0x14006d1f0
// EffectItem::SetMagnitude   effectitem.cpp:346
namespace f4m_14006d1f0 {
class EffectSetting {
public:
    bool HasNoMagnitude() const
    {
        uint32_t flags = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x70);
        return (flags >> 10) & 1;
    }
};
struct EffectItemData {
    float magnitude;
    uint32_t area;
    uint32_t duration;
};
class Effect {
public:
    bool SetMagnitude(float magnitude);
    bool SetArea(int32_t area);
    bool SetDuration(int32_t duration);
    EffectItemData data;
    EffectSetting* baseEffect;
};
extern void EffectItem_RecalculateRawCost(Effect* effect);

// src: reasoned name; updates the effect parameter when the base effect permits it.
bool Effect::SetMagnitude(float magnitude)
{
    if (!baseEffect->HasNoMagnitude() && magnitude >= 0.0f) {
        data.magnitude = magnitude;
        EffectItem_RecalculateRawCost(this);
        return true;
    }
    return false;
}
}   // namespace f4m_14006d1f0

// @f4 0x14006d230
// EffectItem::GetArea   effectitem.cpp:364
namespace f4m_14006d230 {
struct Flags70 {
    char pad[0x70];
    unsigned int bits;
};

struct Self {
    char pad0[4];
    int value;
    char pad1[8];
    Flags70* flags;
};

int EffectItem_GetArea(Self* self)
{
    unsigned int bits = self->flags->bits;
    unsigned char bit = (unsigned char)(bits >> 11);
    if (bit & 1)
        return 0;
    return self->value;
}
}   // namespace f4m_14006d230

// @f4 0x14006d250
// EffectItem::SetArea   effectitem.cpp:375
namespace f4m_14006d250 {
class EffectSetting {
public:
    bool HasNoArea() const
    {
        uint32_t flags = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x70);
        return (flags >> 11) & 1;
    }
};
struct EffectItemData {
    float magnitude;
    uint32_t area;
    uint32_t duration;
};
class Effect {
public:
    bool SetMagnitude(float magnitude);
    bool SetArea(int32_t area);
    bool SetDuration(int32_t duration);
    EffectItemData data;
    EffectSetting* baseEffect;
};
extern void EffectItem_RecalculateRawCost(Effect* effect);

// src: reasoned name; updates the effect parameter when the base effect permits it.
bool Effect::SetArea(int32_t area)
{
    if (!baseEffect->HasNoArea() && area >= 0) {
        data.area = area;
        EffectItem_RecalculateRawCost(this);
        return true;
    }
    return false;
}
}   // namespace f4m_14006d250

// @f4 0x14006d290
// EffectItem::GetDuration   effectitem.cpp:393
namespace f4m_14006d290 {
struct Flags70 {
    char pad[0x70];
    unsigned int bits;
};

struct Self {
    char pad0[8];
    int value;
    char pad1[4];
    Flags70* flags;
};

int EffectItem_GetDuration(Self* self)
{
    unsigned int bits = self->flags->bits;
    unsigned char bit = (unsigned char)(bits >> 9);
    if (bit & 1)
        return 0;
    return self->value;
}
}   // namespace f4m_14006d290

// @f4 0x14006d2b0
// EffectItem::SetDuration   effectitem.cpp:403
namespace f4m_14006d2b0 {
class EffectSetting {
public:
    bool HasNoDuration() const
    {
        uint32_t flags = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x70);
        return (flags >> 9) & 1;
    }
};
struct EffectItemData {
    float magnitude;
    uint32_t area;
    uint32_t duration;
};
class Effect {
public:
    bool SetMagnitude(float magnitude);
    bool SetArea(int32_t area);
    bool SetDuration(int32_t duration);
    EffectItemData data;
    EffectSetting* baseEffect;
};
extern void EffectItem_RecalculateRawCost(Effect* effect);

// src: reasoned name; updates the effect parameter when the base effect permits it.
bool Effect::SetDuration(int32_t duration)
{
    if (!baseEffect->HasNoDuration() && duration >= 0) {
        data.duration = duration;
        EffectItem_RecalculateRawCost(this);
        return true;
    }
    return false;
}
}   // namespace f4m_14006d2b0

// @f4 0x14006d2f0
// EffectItem::IsHostile   effectitem.cpp:448
namespace f4m_14006d2f0 {
class EffectSetting;
struct EffectItemData {
    float magnitude;
    uint32_t area;
    uint32_t duration;
};
class Effect {
public:
    uint32_t GetHostileFlag() const;
    bool MatchesReferenceEffectSetting() const;
    const void* GetBaseEffectNameStorage() const;
    EffectItemData data;
    EffectSetting* baseEffect;
};

// src: reasoned name; returns the hostile bit from the base effect flags.
uint32_t Effect::GetHostileFlag() const
{
    uint32_t flags = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(baseEffect) + 0x70);
    return flags & 1;
}
}   // namespace f4m_14006d2f0

// @f4 0x14006d310
// EffectItem::IsUsageMonitorEffect   effectitem.cpp:455
namespace f4m_14006d310 {
class EffectSetting;
struct EffectItemData {
    float magnitude;
    uint32_t area;
    uint32_t duration;
};
class Effect {
public:
    uint32_t GetHostileFlag() const;
    bool MatchesReferenceEffectSetting() const;
    const void* GetBaseEffectNameStorage() const;
    EffectItemData data;
    EffectSetting* baseEffect;
};

extern EffectSetting* EffectSettingCollection_GetUsageMonitorEffectSetting();

// src: reasoned name; compares the stored base effect with the shared reference effect.
bool Effect::MatchesReferenceEffectSetting() const
{
    EffectSetting* effect = baseEffect;
    return effect == EffectSettingCollection_GetUsageMonitorEffectSetting();
}
}   // namespace f4m_14006d310

// @f4 0x14006d340
// EffectItem::GetEffectName   effectitem.cpp:439
namespace f4m_14006d340 {
class EffectSetting;
struct EffectItemData {
    float magnitude;
    uint32_t area;
    uint32_t duration;
};
class Effect {
public:
    uint32_t GetHostileFlag() const;
    bool MatchesReferenceEffectSetting() const;
    const void* GetBaseEffectNameStorage() const;
    EffectItemData data;
    EffectSetting* baseEffect;
};

// src: reasoned name; returns the address of the base effect's embedded name storage.
const void* Effect::GetBaseEffectNameStorage() const
{
    return reinterpret_cast<const uint8_t*>(baseEffect) + 0x28;
}
}   // namespace f4m_14006d340

// @f4 0x14006d350
// EffectItem::GetScript   effectitem.cpp:422
namespace f4m_14006d350 {
extern "C" uint32_t EffectArchetypes_GetAssociatedFormType(uint32_t type);

// src: reasoned name
void* GetLightBaseForm(const void* reference)
{
    const uint8_t* data =
        *reinterpret_cast<const uint8_t* const*>(
            static_cast<const uint8_t*>(reference) + 0x10);

    if (EffectArchetypes_GetAssociatedFormType(*reinterpret_cast<const uint32_t*>(data + 0xd0)) == 0x16) {
        const uint8_t* form =
            *reinterpret_cast<const uint8_t* const*>(data + 0x78);
        if (form && form[0x1a] == 0x16) {
            const uint8_t* currentData =
                *reinterpret_cast<const uint8_t* const*>(
                    static_cast<const uint8_t*>(reference) + 0x10);
            return *reinterpret_cast<void* const*>(currentData + 0x78);
        }
    }

    return 0;
}
}   // namespace f4m_14006d350

// @f4 0x14006d3b0
// EffectItem::GetCost   effectitem.cpp:193
namespace f4m_14006d3b0 {
extern "C" {
float ActorValueOwner_GetClampedActorValue(void* values, void* source);
float MagicFormulas_AdjustMagicSpellCost(void* values, float amount, int32_t index);
}

// src: reasoned name; adjusts the amount for a type-2 source and clamps it to zero.
float GetAdjustedNonnegativeAmount(const void* context, void* target)
{
    const uint8_t* contextBytes = static_cast<const uint8_t*>(context);
    const uint8_t* owner = *reinterpret_cast<const uint8_t* const*>(contextBytes + 0x10);
    uint8_t* source = *reinterpret_cast<uint8_t* const*>(owner + 0x80);
    float amount = *reinterpret_cast<const float*>(contextBytes + 0x18);

    if (target && source && *reinterpret_cast<const uint32_t*>(source + 0x170) == 2) {
        const float index = ActorValueOwner_GetClampedActorValue(static_cast<uint8_t*>(target) + 0x58, source);
        amount = MagicFormulas_AdjustMagicSpellCost(static_cast<uint8_t*>(target) + 0x58, amount, static_cast<int32_t>(index));
    }

    return amount > 0.0f ? amount : 0.0f;
}
}   // namespace f4m_14006d3b0

// @f4 0x14006d420
// EffectItem::SetConditions   effectitem.cpp:464
namespace f4m_14006d420 {
extern "C" {
void TESCondition_ctor(void** handle);
void TESCondition_dtor(void** handle);
void TESCondition_Copy(void* member, void* handle, uint32_t flags);
}

// src: reasoned name
void SetMemberHandle(void* self, void* handle)
{
    if (handle) {
        TESCondition_Copy(static_cast<char*>(self) + 0x20, handle, 0);
    } else {
        void* defaultHandle;
        TESCondition_ctor(&defaultHandle);
        TESCondition_Copy(static_cast<char*>(self) + 0x20, &defaultHandle, 0);
        TESCondition_dtor(&defaultHandle);
    }
}
}   // namespace f4m_14006d420

// @f4 0x14006d480
// EffectItem::GetDescription   effectitem.cpp:555
namespace f4m_14006d480 {
struct MemoryManager;
struct LocalizedString;
struct FormatArgument;
struct FormatVariable;

struct GameString
{
    char* text;
    uint16_t length;
    uint16_t capacity;
};

struct MessageData
{
    void* vtable;
    uint32_t formFlags;
    uint32_t formId;
    uint8_t formType;
    uint8_t formVersion;
    uint16_t formState;
    void* owner;
    uint8_t messageFields[0x178];
    LocalizedString* description;
};

struct Message
{
    void* vtable;
    void* form;
    MessageData* data;
};

struct MessageFormatContext
{
    void* scratch;
    uint32_t scratchCount;
    Message* message;
    const FormatArgument* arguments;
    const FormatVariable* variables;
    float firstValue;
    float secondValue;

    MessageFormatContext(Message* source, const FormatArgument* args, const FormatVariable* vars,
                         float first, float second)
        : scratch(0), scratchCount(0), message(source), arguments(args), variables(vars),
          firstValue(first), secondValue(second)
    {
    }
};

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

const char* BGSLocalizedString_QString(LocalizedString** description);
bool BSStringT_Set(GameString* result, const char* text, size_t length);
void ReplaceTagsWithText_f(GameString* result, MessageFormatContext* context);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void EffectItem_GetDescription(Message* message, GameString* result, const FormatArgument* arguments,
                   const FormatVariable* variables, float firstValue, float secondValue)
{

    AllocationContextScope scope;
    scope.Enter(0x5c);
    MessageFormatContext context(message, arguments, variables, firstValue, secondValue);
    BSStringT_Set(result, BGSLocalizedString_QString(&message->data->description), 0);
    ReplaceTagsWithText_f(result, &context);
    if (void* scratch = context.scratch)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, scratch, false);
    }
    scope.Leave();
}
}   // namespace f4m_14006d480

// @f4 0x14006d570
// EffectItem::RecalculateRawCost   effectitem.cpp:156
namespace f4m_14006d570 {
struct Settings_14006d570 {
    char pad00[0x70];
    uint32_t flags;             // 0x70
    float value;                // 0x74
    char pad78[0xf0 - 0x78];
    int modeA;                  // 0xf0
    int modeB;                  // 0xf4

    bool Bit(int n) const { return (flags >> n) & 1; }
    static int GetModeA(const Settings_14006d570* p) { return p ? p->modeA : 3; }
    static int GetModeB(const Settings_14006d570* p) { return p ? p->modeB : 5; }
};

struct Params_14006d570 {
    float x;                    // 0x00
    int y;                      // 0x04
    int z;                      // 0x08
    char pad0c[4];
    Settings_14006d570* settings;   // 0x10
    float result;               // 0x18

    void EffectItem_RecalculateRawCost();
    int ModeA() const { Settings_14006d570* s = settings; return s ? s->modeA : 3; }
    int ModeB() const { Settings_14006d570* s = settings; return s ? s->modeB : 5; }
};

float MagicFormulas_GetMagicEffectCost(float value, int y, int z, float x, bool modeB, bool modeA);

void Params_14006d570::EffectItem_RecalculateRawCost()
{
    int a = ModeA();
    Settings_14006d570* p = settings;
    int b = ModeB();
    float fx = p->Bit(10) ? 0.0f : x;
    int fz = p->Bit(9) ? 0 : z;
    int fy = p->Bit(11) ? 0 : y;
    result = MagicFormulas_GetMagicEffectCost(p->value, fy, fz, fx, b == 2, a == 2);
}
}   // namespace f4m_14006d570

// @f4 0x14006d610
// EffectItem::Initialize   effectitem.cpp:93
namespace f4m_14006d610 {
struct EffectSetting;

struct EffectValues
{
    float magnitude;
    uint32_t area;
    uint32_t duration;
    EffectSetting* setting;
    float cost;

    void EffectItem_RecalculateRawCost();
    void EffectItem_Initialize(EffectSetting* effect, float newMagnitude,
                       uint32_t newDuration, uint32_t newArea);
};

void EffectValues::EffectItem_Initialize(EffectSetting* effect, float newMagnitude,
                                 uint32_t newDuration, uint32_t newArea)
{
    setting = effect;
    EffectItem_RecalculateRawCost();
    magnitude = newMagnitude;
    area = newArea;
    duration = newDuration;
    EffectItem_RecalculateRawCost();
}
}   // namespace f4m_14006d610

// @f4 0x14006d670
// <lambda_916c2b9fd59a235ffd8999f8aa4dd505>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14006d670 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_916c2b9f_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14006d670

// @f4 0x14006d6f0
// <lambda_3e75b2462a8f94558c64a9ac00d2b01e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14006d6f0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3e75b246_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14006d6f0

// @f4 0x14006d770
// <lambda_20116068aa2f23ea5c3a608a7ee10fe9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14006d770 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_20116068_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14006d770

// @f4 0x14006d800
// <lambda_832ad1c33c6cc52ff5551f35eaf44f37>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14006d800 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_832ad1c3_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14006d800

// @f4 0x14006d820
// <lambda_832ad1c33c6cc52ff5551f35eaf44f37>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14006d820 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_832ad1c3(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14006d820

// @f4 0x14006d850
// <lambda_79e4706a9c0696e5f598eece79f1a25c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14006d850 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_79e4706a_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14006d850

// @f4 0x14006d8a0
// <lambda_79e4706a9c0696e5f598eece79f1a25c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14006d8a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_79e4706a(ManagedObject* const& object)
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
}   // namespace f4m_14006d8a0

// @f4 0x14006d920
// <lambda_04fde7f1aff56ee8cf55371668552f05>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14006d920 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_04fde7f1_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14006d920

// @f4 0x14006d970
// <lambda_04fde7f1aff56ee8cf55371668552f05>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14006d970 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_04fde7f1(ManagedObject* const& object)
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
}   // namespace f4m_14006d970

// @f4 0x14006d9f0
// BGSLoadGameBuffer::LoadFormID<EffectSetting>   bgsloadgamebuffer.h:123
namespace f4m_14006d9f0 {
// src: RTTI
class EffectSetting : public TESForm
{
public:
    virtual ~EffectSetting();
};

struct Stream_14006d9f0
{
    bool BGSLoadGameBuffer_LoadFormID(uint32_t* value) throw();
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId) throw();

bool BGSLoadGameBuffer_LoadFormID_2(Stream_14006d9f0* stream, EffectSetting** result)
{
    uint32_t formId = 0;
    bool ok = stream->BGSLoadGameBuffer_LoadFormID(&formId);
    *result = dynamic_cast<EffectSetting*>(TESForm_GetFormByNumericID(formId));
    return ok;
}
}   // namespace f4m_14006d9f0

// @f4 0x14006da50
// ReplaceTagsWithText<`anonymous namespace'::EffectItemReplaceTagsFunc>   globalfunc.h:166
namespace f4m_14006da50 {
// ReplaceTagsWithText<EffectItemReplaceTagsFunc> (src: PDB 1.10.155, function name): copies the text into a scrap
// buffer, then rebuilds it with each <tag.member=label> replaced by what the functor gives for it ("Cap" in the member
// capitalizes the first letter of the replacement); a tag the functor does not know, and any other '<', is copied as
// it is. The functor is a class in an anonymous namespace of the game's source, so the target keeps its placeholder.
// src: f4decomp symbol map (ScrapHeap::Allocate and Deallocate, MemoryManager::GetThreadScrapHeap and
//      UpdateInitState, BSStringT::Set, QLength and operator+=)
// src: PDB 1.10.155 (MemoryManager::Instance, BSStringT's template arguments, members and member functions,
//      EffectItemReplaceTagsFunc and its operator(), the parameter names)

class ScrapHeap
{
public:
    void* Allocate(size_t aSize, size_t aAlignment);
    void Deallocate(void* apMemory);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

template <class, int> class DynamicMemoryManagementPol;
template <class, int, template <class, int> class> class BSStringT;

template <>
class BSStringT<char, -1, DynamicMemoryManagementPol>
{
public:
    bool Set(const char* apString, size_t aMaxLength);
    const char* QString() const { return pString ? pString : ""; }
    size_t QByteLength() const { return sLen == 0xFFFF ? strlen(pString) : sLen; }
    size_t QByteLengthWithNull() const { return QByteLength() + 1; }
    size_t QLength() const { return sLen == 0xFFFF ? static_cast<unsigned int>(strlen(pString)) : sLen; }
    void SetLength(size_t auiLength) { sLen = static_cast<unsigned short>(auiLength <= 0xFFFF ? auiLength : 0xFFFF); }
    void SetChar(size_t auiIndex, const char& arChar)
    {
        if (pString && auiIndex < QLength())
        {
            pString[auiIndex] = arChar;
            if (arChar == 0)
                SetLength(auiIndex);
        }
    }
    BSStringT& operator+=(const char* apString);

    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class EffectItemReplaceTagsFunc
{
public:
    // EffectItemReplaceTagsFunc::operator() (src: PDB 1.10.155), local to the game's EffectItem.cpp
    const char* EffectItemReplaceTagsFunc_op_call(const char* apTag, const char* apMember, const char* apLabel);
};

void ReplaceTagsWithText_f(BSString& aInOutText, EffectItemReplaceTagsFunc& arReplaceFunc)
{
    if (!strchr(aInOutText.QString(), '<'))
        return;

    unsigned int uiBufferSize = static_cast<unsigned int>(aInOutText.QByteLengthWithNull());
    char* pBuffer = static_cast<char*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiBufferSize, 8));
    strcpy_s(pBuffer, uiBufferSize, aInOutText.QString());
    aInOutText.Set("", 0);

    char* pText = pBuffer;
    char* pTagStart = strchr(pBuffer, '<');
    while (pTagStart)
    {
        bool bReplaced = false;
        char* pTagEnd = strchr(pTagStart, '>');
        if (pTagEnd)
        {
            *pTagEnd = 0;
            char* pMember = strchr(pTagStart, '.');
            if (pMember && pMember > pTagEnd)
                pMember = NULL;
            char* pLabel = strchr(pTagStart, '=');
            if (pLabel && pLabel > pTagEnd)
                pLabel = NULL;
            if (pMember)
                *pMember++ = 0;
            if (pLabel)
                *pLabel++ = 0;

            bool bCapitalize = false;
            if (pMember)
            {
                char* pCap = strstr(pMember, "Cap");
                if (pCap)
                {
                    bCapitalize = true;
                    *pCap = 0;
                }
            }

            const char* pReplacement = arReplaceFunc.EffectItemReplaceTagsFunc_op_call(pTagStart + 1, pMember, pLabel);
            if (pReplacement)
            {
                *pTagStart = 0;
                aInOutText += pText;
                unsigned int uiStart = 0;
                if (bCapitalize)
                    uiStart = static_cast<unsigned int>(aInOutText.QLength());
                aInOutText += pReplacement;
                if (bCapitalize && *pReplacement && !isupper(static_cast<unsigned char>(*pReplacement)))
                    aInOutText.SetChar(uiStart, static_cast<char>(toupper(static_cast<unsigned char>(*pReplacement))));
                pText = pTagEnd + 1;
                bReplaced = true;
            }
            else
            {
                *pTagEnd = '>';
                if (pMember)
                    pMember[-1] = '.';
                if (pLabel)
                    pLabel[-1] = '=';
            }
        }
        if (!bReplaced)
        {
            *pTagStart = 0;
            aInOutText += pText;
            aInOutText += "<";
            pText = pTagStart + 1;
        }
        pTagStart = strchr(pText, '<');
    }
    aInOutText += pText;
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pBuffer);
}
}   // namespace f4m_14006da50

// @f4 0x14006dda0
// SettingT<GameSettingCollection>::SettingT<GameSettingCollection>   setting.h:992
namespace f4m_14006dda0 {
extern "C" {
    extern void* DAT_142c4a918[];
    extern __declspec(thread) uint32_t etMemContextS;
    extern void __fastcall SettingT_InitCollection();
}

struct _14006dda0_Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" _14006dda0_Coll* SettingT_pCollection;

struct _14006dda0_Setting {
    void* vtbl;
    void* name;
    void* defVal;

    // src: reasoned name
    _14006dda0_Setting(void* a2, void* a3);
};

_14006dda0_Setting::_14006dda0_Setting(void* a2, void* a3)
    : defVal(a2), name(a3), vtbl(DAT_142c4a918)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(this);
    etMemContextS = saved;
}
}   // namespace f4m_14006dda0

// @f4 0x14006de70
// BSStringT<char,-1,DynamicMemoryManagementPol>::~BSStringT<char,-1,DynamicMemoryManagementPol>   bsstring.h:670
namespace f4m_14006de70 {
struct Object
{
    void* resource;
};

extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, void* resource, void* context);

void BSStringT_dtor(Object* object)
{
    void* resource = object->resource;
    if (resource != NULL)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, resource, NULL);
        object->resource = NULL;
    }
}
}   // namespace f4m_14006de70

// @f4 0x14006dee0
// `anonymous namespace'::EffectItemReplaceTagsFunc::~EffectItemReplaceTagsFunc
namespace f4m_14006dee0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Pointer to a block on the game heap.
struct HeapBlockPointer
{
    void* block;

    void EffectItemReplaceTagsFunc_dtor();
};

// Frees the block, if any, and clears the pointer.
void HeapBlockPointer::EffectItemReplaceTagsFunc_dtor()
{
    void* memory = block;
    if (memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
        block = 0;
    }
}
}   // namespace f4m_14006dee0

// @f4 0x14006e150
// BSStringT<char,-1,DynamicMemoryManagementPol>::operator+=   bsstring.h:869
namespace f4m_14006e150 {
extern "C" {
bool __fastcall BSStringT_Set(void* self, const char* str, size_t minSize);
}

struct BSStringT_14006e150 {
    char* pData;
    uint16_t usLen;
    uint16_t usMax;

    uint32_t Length() const {
        if (usLen == 0xffff) {
            return static_cast<uint32_t>(strlen(pData));
        }
        return usLen;
    }

    BSStringT_14006e150& Append(const char* apStr);
};

// Appends a null-terminated string to a BSStringT buffer, resizing if necessary.
// src: PC_PDB_2019 0x14006e150
BSStringT_14006e150& BSStringT_14006e150::Append(const char* apStr) {
    if (apStr) {
        size_t addLen = strlen(apStr);
        size_t newLen = static_cast<size_t>(Length()) + addLen;
        size_t maxLen = usMax;
        if (newLen >= maxLen) {
            BSStringT_Set(this, pData, newLen);
            maxLen = usMax;
            size_t cap = maxLen - 1;
            newLen = (newLen < cap) ? newLen : cap;
            addLen = newLen - Length();
        }
        if (pData) {
            uint32_t curLen = Length();
            size_t remain = maxLen - curLen;
            char* dst = pData + curLen;
            size_t dstSize = (remain < addLen) ? remain : addLen;
            if (apStr + addLen > dst && pData + dstSize > apStr) {
                memmove_s(dst, dstSize, apStr, addLen);
            } else {
                memcpy_s(dst, dstSize, apStr, addLen);
            }
            pData[newLen] = 0;
            usLen = static_cast<uint16_t>(newLen <= 0xffff ? newLen : 0xffff);
        } else {
            BSStringT_Set(this, apStr, 0);
        }
    }
    return *this;
}
}   // namespace f4m_14006e150

// @f4 0x14006e420
// BSStringT<char,-1,DynamicMemoryManagementPol>::QLength   bsstring.h:514
namespace f4m_14006e420 {
// A string with its length cached in 16 bits; 0xFFFF means it must be measured.
struct CachedString14006e420 {
    const char* text;
    uint16_t length;
};

// The length of the string.
size_t BSStringT_QLength(CachedString14006e420* string)
{
    if (string->length == 0xFFFF)
        return (uint32_t)strlen(string->text);
    return string->length;
}
}   // namespace f4m_14006e420

// @f4 0x14006e450
// EffectSetting::QMagicItemDescription   effectsetting.h:459
namespace f4m_14006e450 {
struct Object;

struct Object
{
    uint8_t pad0[0x198];
    unsigned char m8; // +0x8
};

void BGSLocalizedString_QString(void*);

void EffectSetting_QMagicItemDescription(Object* apArg1)
{
    BGSLocalizedString_QString(&apArg1->m8);
}
}   // namespace f4m_14006e450

// @f4 0x14006e460
// EffectSetting::QPrimaryAV   effectsetting.h:270
namespace f4m_14006e460 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* EffectSetting_QPrimaryAV(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14006e460

// @f4 0x14006e470
// EffectItem::QRawCost   effectitem.h:181
namespace f4m_14006e470 {
// EffectItem_QRawCost: float getter at offset 0x18.
// src: reasoned â€” movss getter shape.
struct Self14006e470 {
    void* f00;
    void* f08;
    void* f10;
    float value;
};
float EffectItem_QRawCost(Self14006e470* self) { return self->value; }
}   // namespace f4m_14006e470

// @f4 0x14006e480
// ActorValueInfo::QType   actorvalue.h:423
namespace f4m_14006e480 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    unsigned int unk170;
};

unsigned int ActorValueInfo_QType(C* self)
{
    return self->unk170;
}
}   // namespace f4m_14006e480

// @f4 0x14006e490
// BSStringT<char,-1,DynamicMemoryManagementPol>::SPrintF   bsstring.h:813
namespace f4m_14006e490 {
class BSString;
int BSStringT_VSPrintF(BSString* output, const char* format, va_list args);

// src: the callee formats the argument list and assigns the result to the output string.
int FormatBSString(BSString* output, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int length = BSStringT_VSPrintF(output, format, args);
    va_end(args);
    return length;
}
}   // namespace f4m_14006e490

// @f4 0x14006e520
// BSStringT<char,-1,DynamicMemoryManagementPol>::VSPrintF   bsstring.h:779
namespace f4m_14006e520 {
extern "C" void BSStringT_Set(void* output, const char* text, bool flag);

// src: reasoned name
int PrintFormattedV(void* output, char* format, va_list args)
{
    char buffer[0x1000];

    if (strlen(format) > sizeof(buffer))
        format[sizeof(buffer) - 1] = '\0';

    int result = vsprintf_s(buffer, sizeof(buffer), format, args);
    BSStringT_Set(output, buffer, false);
    return result;
}
}   // namespace f4m_14006e520

// @f4 0x14006e5a0
// ourMemset   newoverloads.inl:44
namespace f4m_14006e5a0 {
extern "C" void* memset(void*, int, size_t);
void* ourMemset(void* p, int v, size_t n) { void* q = memset(p, v, n); return p; }
}   // namespace f4m_14006e5a0

// @f4 0x1429a3900
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429a3910 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429a3910

// @f4 0x1429a3920
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429a3930 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429a3930

// @f4 0x1429a3940
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a3950 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a3950

// @f4 0x1429a3950
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429a3960 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429a3960

// @f4 0x1429a3970
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429a3980 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429a3980

// @f4 0x1429a3990
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429a39a0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429a39a0

// @f4 0x1429a39b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429a39c0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429a39c0

// @f4 0x1429a4090
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429a40a0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1458d04a4;
extern float DAT_1458d04a8;

void bhkConvert_init_vBS2HkScaleSC()
{
    const float defaultComponent = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = defaultComponent;
    DAT_1458d04a4 = defaultComponent;
    DAT_1458d04a8 = defaultComponent;
}
}   // namespace f4m_1429a40a0

// @f4 0x1429a40c0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429a40d0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d0494;
extern "C" float DAT_1458d0498;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d0494 = v;
    DAT_1458d0498 = v;
}
}   // namespace f4m_1429a40d0

// @f4 0x142b52b60
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b52b70 {
class BSHandleRefObject142b52b70 {
public:
    virtual ~BSHandleRefObject142b52b70();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b52b70 {
    BSHandleRefObject142b52b70* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b52b70 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b52b70()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b52b70* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b52b70* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b52b70
