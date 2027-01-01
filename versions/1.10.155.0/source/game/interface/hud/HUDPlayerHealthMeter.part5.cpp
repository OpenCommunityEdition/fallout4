#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x140a81690
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a816a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a816a0

// @f4 0x140a816e0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a816f0 {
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
}   // namespace f4m_140a816f0

// @f4 0x140a81760
// HUDPlayerHealthMeter::HUDPlayerHealthMeter   hudplayerhealthmeter.cpp:41
namespace f4m_140a81770 {
// Scaleform::GFx::Value  // src: PDB 1.10.155
struct GFxValue
{
    void* pObjectInterface; // +0
    uint32_t Type;          // +8
    uint32_t pad;           // +0xc
    void* value;            // +0x10
};

// The singleton that holds the player's ActorValue table.  // src: PDB 1.10.155
struct ActorValueSingleton
{
    char pad[0xd8];
    void* pHEALTH; // +0xd8
};

// BSTArray<BSGFxShaderFXTarget*,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct ShaderFXArray
{
    BSTArrayHeapAllocator allocator; // +0
    BSTArrayBase base;               // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct AllocFunctor
{
    const void* vftable; // +0
    void* owner;         // +8
};

// BSGFxShaderFXTarget  // src: PDB 1.10.155
struct ShaderTarget
{
    void* vftable;   // +0
    GFxValue object; // +8
    char rest[0xb0 - 0x20];
};

// The value returned by GetMember shares its stack slot with the allocator functor.
union ScratchValue
{
    GFxValue value;
    AllocFunctor functor;
};

// HUDPlayerHealthMeter  // src: PDB 1.10.155
struct HUDPlayerHealthMeter
{
    const void* displayVftable;    // +0x000
    GFxValue flashObject;          // +0x008
    char pad0[0x050 - 0x020];
    const void* sinkVftable;       // +0x050
    char pad1[0x090 - 0x058];
    ShaderFXArray shaderFXObjects; // +0x090
    char pad2[0x328 - 0x0a8];
    int eHUDMeterType;             // +0x328
    char pad3[0x408 - 0x32c];
    ShaderTarget radsBar;          // +0x408
    char showingWideSubtitle[0x18];  // +0x4b8
    char radsPercentOfLethal[0x18];  // +0x4d0

    HUDPlayerHealthMeter(const GFxValue* arFlashObject, const char* apMemberName); // src: PDB 1.10.155
};

extern "C" {
extern const unsigned char DAT_142c4a948[]; // allocator functor vftable
extern const char DAT_142d157c0[];          // "Percent"
extern const unsigned char DAT_142d18018[]; // display object vftable
extern const unsigned char DAT_142d180a0[]; // event sink vftable
extern const char DAT_142d180b0[];          // "RadsBar_mc"
extern const char DAT_142d180bc[];          // "$HP"

ActorValueSingleton* BSTSingletonImplicit_QInstance();
void BSTValueEventSink_ctor(void*);
void HUDActorValueMeterBase_ctor(HUDPlayerHealthMeter*, void*, const GFxValue*, const char*, const void*);
void HUDMeterBase_SetLabel(HUDPlayerHealthMeter*, const char*, bool);
void* nsHUDModes_QHealthMeterModesA();
void BSTValueEventSink_ctor_2(void*);
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase*, const AllocFunctor*, uint32_t, uint32_t);
void Value_ObjectInterface_ObjectRelease(void*, GFxValue*, void*);
GFxValue* BSGFxObject_GetMember(void*, GFxValue*, const char*);
void BSGFxObject_SetMemberFloat(void*, const char*, double);
void BSGFxShaderFXTarget_ctor(void*, GFxValue*);
}

// src: PDB 1.10.155
HUDPlayerHealthMeter::HUDPlayerHealthMeter(const GFxValue* arFlashObject, const char* apMemberName)
{
    ActorValueSingleton* singleton = BSTSingletonImplicit_QInstance();
    void* pHEALTH = singleton->pHEALTH;
    const void* initParams = nsHUDModes_QHealthMeterModesA();
    HUDActorValueMeterBase_ctor(this, pHEALTH, arFlashObject, apMemberName, initParams);

    displayVftable = DAT_142d18018;
    sinkVftable = DAT_142d180a0;

    ShaderTarget* radsTarget = &radsBar;
    ScratchValue scratch;
    GFxValue* radsMember = BSGFxObject_GetMember(&flashObject, &scratch.value, DAT_142d180b0);
    BSGFxShaderFXTarget_ctor(radsTarget, radsMember);
    uint32_t valueType = scratch.value.Type;
    if ((unsigned char)(valueType >> 6) & 1)
        Value_ObjectInterface_ObjectRelease(scratch.value.pObjectInterface, &scratch.value, scratch.value.value);

    BSTValueEventSink_ctor(showingWideSubtitle);
    BSTValueEventSink_ctor_2(radsPercentOfLethal);
    HUDMeterBase_SetLabel(this, DAT_142d180bc, false);

    eHUDMeterType = 4;
    BSGFxObject_SetMemberFloat(&this->radsBar.object, DAT_142d157c0, 0.0);

    ShaderFXArray* array = &shaderFXObjects;
    uint32_t allocSize = array->allocator.capacity;
    scratch.functor.vftable = DAT_142c4a948;
    scratch.functor.owner = array;
    uint32_t index = BSTArrayBase_AddUninitialized(&array->base, &scratch.functor, allocSize, 8u);
    ShaderTarget** buffer = (ShaderTarget**)array->allocator.data;
    ShaderTarget** slot = &buffer[index];
    HUDPlayerHealthMeter* result = this;
    if (slot != nullptr)
        *slot = radsTarget;
    (void)result;
}
}   // namespace f4m_140a81770

// @f4 0x140a818b0
// HUDPlayerHealthMeter::UpdateDisplayObject   hudplayerhealthmeter.cpp:54
namespace f4m_140a818c0 {
void HUDMeter_UpdateDisplayObject(void*);
void HUDPlayerHealthMeter_UpdateRadsBar(void*);

void HUDPlayerHealthMeter_UpdateDisplayObject(void* apArg1)
{
    HUDPlayerHealthMeter_UpdateRadsBar(apArg1);
    HUDMeter_UpdateDisplayObject(apArg1);
}
}   // namespace f4m_140a818c0

// @f4 0x140a818e0
// HUDPlayerHealthMeter::SetColor   hudplayerhealthmeter.cpp:61
namespace f4m_140a818f0 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_GetElement(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetUndefined()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Value_ObjectInterface_Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->Value_ObjectInterface_GetElement(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The HUD colors.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum HUDColorTypes {
    HUDColorTypes_0,
    HUDColorTypes_1,
    HUDColorTypes_2,
    HUDColorTypes_3,
    HUDColorTypes_4,
    HUDColorTypes_5
};

// A HUD movie clip whose color follows the HUD color setting.  src: RTTI
class BSGFxShaderFXTarget {
public:
    // BSGFxShaderFXTarget::SetToHUDColor  // src: modding community (Buffout 4 PDB)
    void BSGFxShaderFXTarget_SetToHUDColor(bool useAltColor);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  // src: modding community (Buffout 4 PDB)
    void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(HUDColorTypes color, float strength);

    uint8_t pad000[0xb0];  // src: reasoned (0xb0 bytes in the meter)
    
};

// The strength of the HUD color filter.  src: reasoned
extern const float DAT_142c48d60;

// The player's health meter.  src: RTTI
class HUDPlayerHealthMeter {
public:
    // HUDPlayerHealthMeter::SetColor  // src: modding community (Buffout 4 PDB)
    void SetColor();

    uint8_t pad000[0xf8];  // src: reasoned (the first clip starts at +0xf8)
    BSGFxShaderFXTarget bar;
    BSGFxShaderFXTarget radsBar;
    BSGFxShaderFXTarget frame;
    BSGFxShaderFXTarget* label;  // src: reasoned (+0x308)
    uint8_t pad310[0xf8];  // src: reasoned (the last clip starts at +0x408)
    BSGFxShaderFXTarget warning;
};

// Sets the HUD color filters of the meter's clips.
void HUDPlayerHealthMeter::SetColor()
{
    float strength = DAT_142c48d60;
    bar.BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(HUDColorTypes_2, strength);
    radsBar.BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(HUDColorTypes_2, strength);
    frame.BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(HUDColorTypes_2, strength);
    label->BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(HUDColorTypes_2, strength);
    warning.BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(HUDColorTypes_5, strength);
}
}   // namespace f4m_140a818f0

// @f4 0x140a81970
// HUDPlayerHealthMeter::CanBeVisible   hudplayerhealthmeter.cpp:93
namespace f4m_140a81980 {
// addr: 0x140a81980
// src: public symbol name, PC_PDB_2019 0x140a81980
// HUDPlayerHealthMeter::CanBeVisible; the base visibility test is HUDComponentBase::Impl_IsVisible.

class HUDPlayerHealthMeter_140a81980
{
public:
    bool HUDPlayerHealthMeter_CanBeVisible();

    char base[0x4c0];
    bool showingWideSubtitles;
    bool hasRads;
    char pad[2];
    BSSpinLock dataLock;
};

bool HUDComponentBase_CanBeVisible(HUDPlayerHealthMeter_140a81980* self);

// Reads the subtitle state under the data lock; expanded in place in the caller.
static inline bool IsHiddenByWideSubtitles(HUDPlayerHealthMeter_140a81980* self)
{
    BSAutoLock<BSSpinLock> locker(self->dataLock);
    bool hidden = false;
    if (self->hasRads)
    {
        hidden = self->showingWideSubtitles == true;
    }
    return hidden;
}

bool HUDPlayerHealthMeter_140a81980::HUDPlayerHealthMeter_CanBeVisible()
{
    return HUDComponentBase_CanBeVisible(this) && !IsHiddenByWideSubtitles(this);
}
}   // namespace f4m_140a81980

// @f4 0x140a81a00
// HUDPlayerHealthMeter::SetPercent   hudplayerhealthmeter.cpp:102
namespace f4m_140a81a10 {
struct HealthMeterValues_140a81a10 {
    char unknown[0xd8];
    void* values;
};

struct HUDPlayerHealthMeter {
    char unknown[0x320];
    float additionalHealthPercent;

    void HUDPlayerHealthMeter_SetPercent(bool forceVisible);
};

float UIUtils_GetPlayerHPGain();
HealthMeterValues_140a81a10* BSTSingletonImplicit_QInstance();
float HUDMenuUtils_CalculatePercentRelativeToAdjustedMaximumValue(void* values);
void HUDMeter_SetPercent(HUDPlayerHealthMeter* meter, bool visible);
void HUDMeterBase_SetBackgroundPercent(HUDPlayerHealthMeter* meter, float percent);

void HUDPlayerHealthMeter::HUDPlayerHealthMeter_SetPercent(bool forceVisible)
{
    float percent = UIUtils_GetPlayerHPGain() * 100.0f;
    if (percent > 100.0f)
        percent = 100.0f;
    else if (!(percent >= 0.0f))
        percent = 0.0f;

    bool visible = forceVisible;
    if (!visible && !(percent > 0.0f))
    {
        if (!(HUDMenuUtils_CalculatePercentRelativeToAdjustedMaximumValue(BSTSingletonImplicit_QInstance()->values) >= 100.0f))
            visible = true;
    }
    else
        visible = true;
    HUDMeter_SetPercent(this, visible);

    if (visible)
    {
        percent += additionalHealthPercent;
        HUDMeterBase_SetBackgroundPercent(this, percent > 100.0f ? 100.0f : percent);
    }
}
}   // namespace f4m_140a81a10

// @f4 0x140a81b90
// <lambda_1e10745786e20ac37b5e8b5076844ebc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a81ba0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_1e107457_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a81ba0

// @f4 0x140a81c10
// <lambda_cca7edef60bab2eca8252f80e6ceb6d9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a81c20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_cca7edef_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a81c20

// @f4 0x140a81ca0
// <lambda_498d1d91ca19cf3bbe4fb9f6efed5b48>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a81cb0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a81cb0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a81cb0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a81cb0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140a81cb0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_498d1d91_op_call(void* context, Entry140a81cb0** item)
{
    EntryManager140a81cb0* manager = DAT_1438ccfd0;
    Entry140a81cb0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a81cb0

// @f4 0x140a81cf0
// <lambda_498d1d91ca19cf3bbe4fb9f6efed5b48>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a81d00 {
// lambda_498d1d91: visitor body. Queues the visited object with the manager when its state bits
// (28-30) say state 1 or 2. Returns true to keep visiting.

struct StatefulObject
{
    unsigned char pad00[0xc];
    volatile unsigned int stateFlags;
};

struct ObjectQueue
{
    void BSResource_EntryDBBase_ForceLoadEntry_2(StatefulObject* a_object);
};

struct ObjectManager
{
    unsigned char pad000[0x100];
    ObjectQueue queue;
};

extern ObjectManager* DAT_1438ccfd0;

inline void QueueIfPending(StatefulObject* a_object, ObjectManager* a_manager)
{
    unsigned int state = a_object->stateFlags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        a_manager->queue.BSResource_EntryDBBase_ForceLoadEntry_2(a_object);
        state = a_object->stateFlags;
    }
}

bool lambda_498d1d91(StatefulObject** a_object)
{
    QueueIfPending(*a_object, DAT_1438ccfd0);
    return true;
}
}   // namespace f4m_140a81d00

// @f4 0x140a81d70
// <lambda_952509a805c8f01160f5bd0287d443a6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a81d80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_952509a8_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a81d80

// @f4 0x140a81d90
// <lambda_952509a805c8f01160f5bd0287d443a6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a81da0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_952509a8(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a81da0

// @f4 0x140a81e40
// Find<BSTEventSink<CurrentRadsPercentOfLethal> *,ArrayEqualFunctor<BSTEventSink<CurrentRadsPercentOfLethal> *,BSTEventSink<CurrentRadsPercentOfLethal> *>,BSTArrayHeapAllocator,BSTEventSink<CurrentRadsP   bstarrayalg.h:197
namespace f4m_140a81e50 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a81e50

// @f4 0x140a81e90
// Find<BSTEventSink<CurrentRadsPercentOfLethal> *,BSTArrayHeapAllocator,BSTEventSink<CurrentRadsPercentOfLethal> *>   bstarrayalg.h:220
namespace f4m_140a81ea0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a81ea0

// @f4 0x140a81ee0
// Find<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal> > *,BSTEventSink<BSTValueRequestEvent<CurrentRads   bstarrayalg.h:197
namespace f4m_140a81ef0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a81ef0

// @f4 0x140a81f30
// Find<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal> > *>   bstarrayalg.h:220
namespace f4m_140a81f40 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a81f40

// @f4 0x140a81f80
// BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a81f90 {
extern unsigned char DAT_145a65690[];
extern void* DAT_145a65618;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDM_InitSDM(void* apArg1)
{
    if (DAT_145a65618 == 0)
    {
        DAT_145a65618 = BSTGlobalEvent_EventSource_ctor(DAT_145a65690, apArg1);
    }
}
}   // namespace f4m_140a81f90

// @f4 0x140a81fb0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a81fc0 {
extern unsigned char DAT_145a65620[];
extern void* DAT_145a65610;
void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);

void BSTSingletonSDM_InitSDM_2(void* apArg1)
{
    if (DAT_145a65610 == 0)
    {
        DAT_145a65610 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a65620, apArg1);
    }
}
}   // namespace f4m_140a81fc0

// @f4 0x140a81fe0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal> > > >::InitSDM<BSTGlobalE   bstsingleton.h:111
namespace f4m_140a81ff0 {
extern unsigned char DAT_145a65690[];
extern void* DAT_145a65618;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM(void* apArg1)
{
    if (DAT_145a65618 == 0)
    {
        DAT_145a65618 = BSTGlobalEvent_EventSource_ctor(DAT_145a65690, apArg1);
    }
}
}   // namespace f4m_140a81ff0

// @f4 0x140a82010
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRa   bstsingleton.h:111
namespace f4m_140a82020 {
extern unsigned char DAT_145a65620[];
extern void* DAT_145a65610;
void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);

void BSTSingletonSDMBase_InitSDM_2(void* apArg1)
{
    if (DAT_145a65610 == 0)
    {
        DAT_145a65610 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a65620, apArg1);
    }
}
}   // namespace f4m_140a82020

// @f4 0x140a82040
// IsInArray<BSTEventSink<CurrentRadsPercentOfLethal> *,ArrayEqualFunctor<BSTEventSink<CurrentRadsPercentOfLethal> *,BSTEventSink<CurrentRadsPercentOfLethal> *>,BSTArrayHeapAllocator,BSTEventSink<Current   bstarrayalg.h:305
namespace f4m_140a82050 {
struct BSTEventSinkCurrentRadsPercentOfLethal;  // BSTEventSink<CurrentRadsPercentOfLethal>

// BSTArray<BSTEventSink<CurrentRadsPercentOfLethal>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CurrentRadsPercentOfLethal>*, BSTEventSink<CurrentRadsPercentOfLethal>*>: tells whether two items are the same.
struct BSTEventSinkCurrentRadsPercentOfLethalEqualFunctor {
    bool operator()(const BSTEventSinkCurrentRadsPercentOfLethal* a, const BSTEventSinkCurrentRadsPercentOfLethal* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkCurrentRadsPercentOfLethalPtrArray& array, BSTEventSinkCurrentRadsPercentOfLethal*& key, BSTEventSinkCurrentRadsPercentOfLethalEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkCurrentRadsPercentOfLethal**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a82050

// @f4 0x140a820a0
// IsInArray<BSTEventSink<CurrentRadsPercentOfLethal> *,BSTArrayHeapAllocator,BSTEventSink<CurrentRadsPercentOfLethal> *>   bstarrayalg.h:310
namespace f4m_140a820b0 {
// Private type for IsInArray_f (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_f(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140a820b0

// @f4 0x140a82100
// IsInArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal> > *,BSTEventSink<BSTValueRequestEvent<Curren   bstarrayalg.h:305
namespace f4m_140a82110 {
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*, BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal* a, const BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray& array, BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal*& key, BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a82110

// @f4 0x140a82160
// IsInArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal> > *>   bstarrayalg.h:310
namespace f4m_140a82170 {
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray& array, BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a82170

// @f4 0x140a821c0
// BSTGlobalEvent::Notify<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >   bstglobalevent.h:86
namespace f4m_140a821d0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a65610;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a65620;
Owner* BSTGlobalEvent_EventSource_ctor_2(Pool* pool, Part* part);
void BSTEventSource_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify(Item* item)
{
    if (!DAT_145a65610)
        DAT_145a65610 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a65620, &DAT_1458cec18->part);
    BSTEventSource_Notify(&DAT_145a65610->part, item);
}
}   // namespace f4m_140a821d0

// @f4 0x140a82280
// BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a82290 {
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
}   // namespace f4m_140a82290

// @f4 0x140a822a0
// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a822b0 {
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
}   // namespace f4m_140a822b0

// @f4 0x140a822f0
// BSTEventSource<CurrentRadsPercentOfLethal>::BSTEventSource<CurrentRadsPercentOfLethal>   bstevent.h:126
namespace f4m_140a82300 {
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
struct LockedLists140A82300 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A82300();
};

// Starts unlocked with empty lists.
LockedLists140A82300::LockedLists140A82300() : flag(false)
{
}
}   // namespace f4m_140a82300

// @f4 0x140a82360
// BSTEventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >::BSTEventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >   bstevent.h:126
namespace f4m_140a82370 {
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
struct LockedLists140A82370 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A82370();
};

// Starts unlocked with empty lists.
LockedLists140A82370::LockedLists140A82370() : flag(false)
{
}
}   // namespace f4m_140a82370

// @f4 0x140a824d0
// BSTValueEventSink<CurrentRadsPercentOfLethal>::BSTValueEventSink<CurrentRadsPercentOfLethal>   bstvalueevent.h:192
namespace f4m_140a824e0 {
// Value event CurrentRadsPercentOfLethal.  src: RTTI
struct CurrentRadsPercentOfLethal {
    int value;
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

// The cached value and whether it is set.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false) {}

    T value;
    bool hasValue;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    bool requested;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a65618;
extern GlobalEventSourceHolder* DAT_145a65610;
extern char DAT_145a65690[];
extern char DAT_145a65620[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_2(void* buffer, void* manager);
void BSTEventSource_RegisterSink(void* source, BSTEventSink<CurrentRadsPercentOfLethal>* sink);
void BSTEventSource_Notify(void* source, BSTValueRequestEvent<CurrentRadsPercentOfLethal>* event);

template <>
BSTValueEventSink<CurrentRadsPercentOfLethal>::BSTValueEventSink() : requested(false)
{
    GlobalEventSourceHolder* holder = DAT_145a65618;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor(DAT_145a65690, DAT_1458cec18 + 0x10);
        DAT_145a65618 = holder;
    }
    BSTEventSource_RegisterSink(holder->source, this);

    BSTValueRequestEvent<CurrentRadsPercentOfLethal> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a65610;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_2(DAT_145a65620, DAT_1458cec18 + 0x10);
        DAT_145a65610 = requestHolder;
    }
    BSTEventSource_Notify(requestHolder->source, &request);
}
}   // namespace f4m_140a824e0

// @f4 0x140a82720
// BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a82730 {
struct BSTEventSinkCurrentRadsPercentOfLethal;  // BSTEventSink<CurrentRadsPercentOfLethal>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CurrentRadsPercentOfLethal>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCurrentRadsPercentOfLethalPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a82730

// @f4 0x140a82760
// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a82770 {
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a82770

// @f4 0x140a827d0
// BSTEventSource<CurrentRadsPercentOfLethal>::~BSTEventSource<CurrentRadsPercentOfLethal>
namespace f4m_140a827e0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140a827e0

// @f4 0x140a82870
// BSTEventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >::~BSTEventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >
namespace f4m_140a82880 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_2(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140a82880

// @f4 0x140a82970
// BSTValueEventSink<CurrentRadsPercentOfLethal>::~BSTValueEventSink<CurrentRadsPercentOfLethal>   bstvalueevent.h:201
namespace f4m_140a82980 {
// BSTValueEventSink<CurrentRadsPercentOfLethal>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_CurrentRadsPercentOfLethal {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<CurrentRadsPercentOfLethal> and of its base BSTEventSink<CurrentRadsPercentOfLethal> (src: RTTI)
extern const void* const DAT_142d18000[];
extern const void* const DAT_142d17fe8[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a65618;
// BSTEventSource<CurrentRadsPercentOfLethal>::UnregisterSink
void BSTEventSource_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<CurrentRadsPercentOfLethal> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_CurrentRadsPercentOfLethal(BSTValueEventSink_CurrentRadsPercentOfLethal* sink)
{
    sink->vtable = DAT_142d18000;
    if (DAT_145a65618) {
        BSTEventSource_UnregisterSink(DAT_145a65618 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d17fe8;
}
}   // namespace f4m_140a82980

// @f4 0x140a829c0
// BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>::~EventSource<CurrentRadsPercentOfLethal>
namespace f4m_140a829d0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a65618;

struct EventSource140a829d0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a829d0::BSTGlobalEvent_EventSource_dtor()
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a65618 = NULL;
}
}   // namespace f4m_140a829d0

// @f4 0x140a829f0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >::~EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >
namespace f4m_140a82a00 {
struct RegisteredObject140a82a00 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_2(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65610;

void BSTGlobalEvent_EventSource_dtor_2(RegisteredObject140a82a00* self)
{
    BSTEventSource_dtor_2(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65610 = nullptr;
}
}   // namespace f4m_140a82a00

// @f4 0x140a82a30
// HUDPlayerHealthMeter::~HUDPlayerHealthMeter
namespace f4m_140a82a40 {
// addr: 0x140a82a40
// src: PC_PDB_2019 0x140a82a40

struct HUDPlayerHealthMeter_140a82a40;

extern "C" {
    void HUDMeterBase_dtor(HUDPlayerHealthMeter_140a82a40* thisPtr);
    void BSTEventSource_UnregisterSink_2(void* apSource, void* apSink);
    void BSTEventSource_UnregisterSink(void* apSource, void* apSink);
    void BSGFxShaderFXTarget_dtor(void* thisPtr);
    void BSFixedString_dtor(void* thisPtr);
}

extern const unsigned char DAT_142d136a0[];
extern const unsigned char DAT_142d136b8[];
extern const unsigned char DAT_142d17fe8[];
extern const unsigned char DAT_142d18000[];
extern unsigned __int64 DAT_145a601c0;
extern unsigned __int64 DAT_145a65618;

struct BSGFxShaderFXTarget_140a82a40 { // src: PC_PDB_2019 0x140a82a40
    void* __vftable;
    unsigned char body[0xA8];
};

struct BSTValueEventSink_ShowingWideSubtitleEvent_140a82a40 { // src: PC_PDB_2019 0x140a82a40
    void* __vftable;
    bool value;
    bool hasValue;
    unsigned __int64 dataLock;
};

struct BSTValueEventSink_CurrentRadsPercentOfLethal_140a82a40 { // src: PC_PDB_2019 0x140a82a40
    void* __vftable;
    float value;
    bool hasValue;
    unsigned __int64 dataLock;
};

struct HUDPlayerHealthMeter_140a82a40 { // src: PC_PDB_2019 0x140a82a40
    unsigned char meterBase[0x330];
    BSGFxShaderFXTarget_140a82a40 Bar_mc;
    const char* unk3E0;
    const char* unk3E8;
    const char* unk3F0;
    unsigned __int64 unk3F8;
    unsigned __int64 unk400;
    BSGFxShaderFXTarget_140a82a40 RadsBar_mc;
    BSTValueEventSink_ShowingWideSubtitleEvent_140a82a40 ShowingWideSubtitle;
    BSTValueEventSink_CurrentRadsPercentOfLethal_140a82a40 RadsPercentOfLethal;
};

// src: RTTI HUDPlayerHealthMeter::~HUDPlayerHealthMeter
void HUDPlayerHealthMeter_dtor(HUDPlayerHealthMeter_140a82a40* thisPtr)
{
    BSTValueEventSink_CurrentRadsPercentOfLethal_140a82a40* radsSink = &thisPtr->RadsPercentOfLethal;
    radsSink->__vftable = (void*)DAT_142d18000;
    if (DAT_145a65618 != 0) {
        BSTEventSource_UnregisterSink((void*)(DAT_145a65618 + 0x10), radsSink);
    }
    if (radsSink->hasValue) {
        radsSink->hasValue = false;
    }
    radsSink->__vftable = (void*)DAT_142d17fe8;
    BSTValueEventSink_ShowingWideSubtitleEvent_140a82a40* subtitleSink = &thisPtr->ShowingWideSubtitle;
    subtitleSink->__vftable = (void*)DAT_142d136b8;
    if (DAT_145a601c0 != 0) {
        BSTEventSource_UnregisterSink_2((void*)(DAT_145a601c0 + 0x10), subtitleSink);
    }
    if (subtitleSink->hasValue) {
        subtitleSink->hasValue = false;
    }
    subtitleSink->__vftable = (void*)DAT_142d136a0;
    BSGFxShaderFXTarget_dtor(&thisPtr->RadsBar_mc);
    BSFixedString_dtor(&thisPtr->unk3F0);
    BSFixedString_dtor(&thisPtr->unk3E8);
    BSFixedString_dtor(&thisPtr->unk3E0);
    BSGFxShaderFXTarget_dtor(&thisPtr->Bar_mc);
    HUDMeterBase_dtor(thisPtr);
}
}   // namespace f4m_140a82a40

// @f4 0x140a82ba0
// BSTEventSink<CurrentRadsPercentOfLethal>::`scalar deleting destructor'
namespace f4m_140a82bb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct CurrentRadsPercentOfLethal;

// src: RTTI (BSTEventSink<CurrentRadsPercentOfLethal>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<CurrentRadsPercentOfLethal>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a82bb0

// @f4 0x140a82bf0
// BSTValueEventSink<CurrentRadsPercentOfLethal>::`scalar deleting destructor'
namespace f4m_140a82c00 {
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

// src: RTTI (CurrentRadsPercentOfLethal): the event; its value is four bytes.
struct CurrentRadsPercentOfLethal {
    uint32_t value;
};

extern BSTValueEventSourceSingleton<CurrentRadsPercentOfLethal>* DAT_145a65618;  // the event's value source

void BSTEventSource_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<CurrentRadsPercentOfLethal>::~BSTValueEventSink()
{
    if (DAT_145a65618) {
        BSTEventSource_UnregisterSink(DAT_145a65618->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<CurrentRadsPercentOfLethal>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<CurrentRadsPercentOfLethal>* BSTValueEventSink_scalar_deleting_destructor(BSTValueEventSink<CurrentRadsPercentOfLethal>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<CurrentRadsPercentOfLethal>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a82c00

// @f4 0x140a82c80
// BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>::`scalar deleting destructor'
namespace f4m_140a82c90 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a65618;

struct EventSource140a82c90 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a82c90* BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a82c90* EventSource140a82c90::BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags)
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a65618 = NULL;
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
}   // namespace f4m_140a82c90

// @f4 0x140a82cf0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >::`scalar deleting destructor'
namespace f4m_140a82d00 {
extern void* DAT_145a65610;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_2(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventCurrentRadsPercentOfLethal; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventCurrentRadsPercentOfLethal(void* object, uint32_t flags) {
    BSTEventSource_dtor_2(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65610 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a82d00

// @f4 0x140a82d60
// HUDPlayerHealthMeter::`scalar deleting destructor'
namespace f4m_140a82d70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDPlayerHealthMeter_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDPlayerHealthMeter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDPlayerHealthMeter_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a82d70

// @f4 0x140a82dc0
// BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a82dd0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a82dd0

// @f4 0x140a82e20
// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a82e30 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a82e30

// @f4 0x140a82e80
// BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a82e90 {
struct BSTEventSinkCurrentRadsPercentOfLethal;  // BSTEventSink<CurrentRadsPercentOfLethal>

// BSTArray<BSTEventSink<CurrentRadsPercentOfLethal>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCurrentRadsPercentOfLethalPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCurrentRadsPercentOfLethal*));
}
}   // namespace f4m_140a82e90

// @f4 0x140a82ec0
// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a82ed0 {
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal*));
}
}   // namespace f4m_140a82ed0

// @f4 0x140a82f00
// BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a82f10 {
struct BSTEventSinkCurrentRadsPercentOfLethal;  // BSTEventSink<CurrentRadsPercentOfLethal>

// BSTArray<BSTEventSink<CurrentRadsPercentOfLethal>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCurrentRadsPercentOfLethalPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a82f10

// @f4 0x140a82f30
// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a82f40 {
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a82f40

// @f4 0x140a82f60
// BSTValueEventSink<CurrentRadsPercentOfLethal>::CopyEventData   bstvalueevent.h:238
namespace f4m_140a82f70 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x04
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

struct CurrentRadsPercentOfLethal : public BSTValueEvent<float> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<float> OptionalValue;     // +0x00
        bool EventReceived;     // +0x08
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x14
};

// src: PC_PDB_2019 0x140a82f70
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<CurrentRadsPercentOfLethal>::BSTEventValueData
BSTValueEventSink<CurrentRadsPercentOfLethal>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace f4m_140a82f70

// @f4 0x140a83040
// BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a83050 {
// BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal {
public:
    virtual ~BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal();
};

extern BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal* g_145a65618;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethalSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethalSDM::KillSDM()
{
    if (g_145a65618) {
        g_145a65618->~BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal();
        g_145a65618 = nullptr;
    }
}
}   // namespace f4m_140a83050

// @f4 0x140a83070
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a83080 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal* g_145a65610;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethalSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethalSDM::KillSDM()
{
    if (g_145a65610) {
        g_145a65610->~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal();
        g_145a65610 = nullptr;
    }
}
}   // namespace f4m_140a83080

// @f4 0x140a830a0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a830b0 {
// BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal {
public:
    virtual ~BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal();
};

extern BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal* g_145a65618;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>>>>
struct BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethalSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethalSDMBase::KillSDM()
{
    if (g_145a65618) {
        g_145a65618->~BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal();
        g_145a65618 = nullptr;
    }
}
}   // namespace f4m_140a830b0

// @f4 0x140a830d0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRa   bstsingleton.h:128
namespace f4m_140a830e0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal* g_145a65610;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethalSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethalSDMBase::KillSDM()
{
    if (g_145a65610) {
        g_145a65610->~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal();
        g_145a65610 = nullptr;
    }
}
}   // namespace f4m_140a830e0

// @f4 0x140a83100
// BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a83110 {
struct BSTEventSinkCurrentRadsPercentOfLethal;  // BSTEventSink<CurrentRadsPercentOfLethal>

// BSTArray<BSTEventSink<CurrentRadsPercentOfLethal>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkCurrentRadsPercentOfLethalPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkCurrentRadsPercentOfLethal*));
}
}   // namespace f4m_140a83110

// @f4 0x140a83130
// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a83140 {
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal*));
}
}   // namespace f4m_140a83140

// @f4 0x140a83160
// BSTEventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >::Notify   bstevent.h:207
namespace f4m_140a83170 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a83170Functor {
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
        Unknown140a83170Functor functor;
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

class UnknownEvent140a83170;
class Unknown140a83170;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a83170 {
public:
    virtual ~UnknownSink140a83170();
    virtual int ProcessEvent(const UnknownEvent140a83170* event, Unknown140a83170* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a83170 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a83170*> sinks;
    BSTArray<UnknownSink140a83170*> pendingRegisters;
    BSTArray<UnknownSink140a83170*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140a83170* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a83170::BSTEventSource_Notify(const UnknownEvent140a83170* event)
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
}   // namespace f4m_140a83170

// @f4 0x140a83460
// BSTValueEventSink<CurrentRadsPercentOfLethal>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a83470 {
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

// src: RTTI (CurrentRadsPercentOfLethal): the event; its value is four bytes.
struct CurrentRadsPercentOfLethal {
    uint32_t value;
};

// src: reasoned name (BSTValueEventSink<CurrentRadsPercentOfLethal>, called from its ProcessEvent at 0x140a83510). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_OnEventReceived(ValueEventSinkFields<CurrentRadsPercentOfLethal>* sink, const OptionalEventValue<CurrentRadsPercentOfLethal>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140a83470

// @f4 0x140a83500
// BSTValueEventSink<CurrentRadsPercentOfLethal>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a83510 {
void BSTValueEventSink_OnEventReceived();

int BSTValueEventSink_ProcessEvent()
{
    BSTValueEventSink_OnEventReceived();
    return 0;
}
}   // namespace f4m_140a83510

// @f4 0x140a83510
// BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a83520 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a65618;
void BSTEventSource_UnregisterSink_3(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_ProcessEvent(void* source, void*, void* target) {
    BSTEventSource_UnregisterSink_3(target, source);
    if (DAT_145a65618) {
        DAT_145a65618->Destroy(false);
        DAT_145a65618 = nullptr;
    }
    return 0;
}
}   // namespace f4m_140a83520

// @f4 0x140a83550
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a83560 {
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

template <class T0>
class BSTValueRequestEvent;
struct CurrentRadsPercentOfLethal;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_3(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal > >* g_145a65610;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_3(this);
    if (g_145a65610) {
        g_145a65610->~EventSource();
        g_145a65610 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a83560

// @f4 0x140a83660
// BSTEventSource<CurrentRadsPercentOfLethal>::RegisterSink   bstevent.h:131
namespace f4m_140a83670 {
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
}   // namespace f4m_140a83670

// @f4 0x140a83810
// BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a83820 {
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
}   // namespace f4m_140a83820

// @f4 0x140a83870
// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a83880 {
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
}   // namespace f4m_140a83880

// @f4 0x140a838d0
// BSTEventSource<CurrentRadsPercentOfLethal>::UnregisterSink   bstevent.h:166
namespace f4m_140a838e0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a838e0

// @f4 0x142a80570
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a80580 {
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
}   // namespace f4m_142a80580

// @f4 0x142a805a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a805b0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a805b0

// @f4 0x142a805b0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a805c0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a805c0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a805c0

// @f4 0x142a80600
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a80610 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a80610

// @f4 0x142a80610
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a80620 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a80620

// @f4 0x142a80620
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a80630 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a80630

// @f4 0x142a80630
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a80640 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a80640

// @f4 0x142a80650
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a80660 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a80660

// @f4 0x142a80670
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a80680 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a80680

// @f4 0x142a80680
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a80690 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a80690

// @f4 0x142a806a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a806b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a806b0

// @f4 0x142a806c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a806d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a806d0

// @f4 0x142a806e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a806f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a806f0

// @f4 0x142a80700
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a80710 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a65604;
extern float DAT_145a65608;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a65604 = fBS2HkScaleSC_f;
    DAT_145a65608 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a80710

// @f4 0x142a80730
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a80740 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a655f4;
extern float DAT_145a655f8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a655f4 = fHk2BSScaleSC;
    DAT_145a655f8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a80740

// @f4 0x142bca870
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bca880 {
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
void DestroyNiPtrArray_142bca880() {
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
}   // namespace f4m_142bca880

// @f4 0x142bca8d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bca8e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bca8e0

// @f4 0x142bca8e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bca8f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bca8f0

// @f4 0x142bca8f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bca900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bca900
