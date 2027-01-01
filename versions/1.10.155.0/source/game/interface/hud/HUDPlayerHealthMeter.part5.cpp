#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>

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
