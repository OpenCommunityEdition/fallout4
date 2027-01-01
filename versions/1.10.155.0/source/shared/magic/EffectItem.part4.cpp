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

// @f4 0x14006e5a0
// ourMemset   newoverloads.inl:44
namespace f4m_14006e5a0 {
extern "C" void* memset(void*, int, size_t);
void* ourMemset(void* p, int v, size_t n) { void* q = memset(p, v, n); return p; }
}   // namespace f4m_14006e5a0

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
