#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>
#include <memory>
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"

// @f4 0x140b34620
// FlashHitIndicator::FlashHitIndicator   hudflashobjects.cpp:32
#pragma push_macro("SF_INLINE")
namespace f4m_140b34630 {
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    SF_INLINE void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }
    SF_INLINE void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    SF_INLINE void SetString(const char* v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = v;
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
struct ApplyColorUpdateEvent;

// The Scaleform callbacks an object takes.  src: PC_PDB_2019 (class name)
namespace Scaleform {
namespace GFx {
// A Scaleform callback.  src: PC_PDB_2019 (class name)
class FunctionHandler {
public:
    // The arguments of a callback.  src: PC_PDB_2019 (struct name)
    struct Params;
};
}  // namespace GFx
}  // namespace Scaleform
// The engine's shared string that ignores case.  src: PC_PDB_2019 (class name)
class BSFixedStringCS {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedStringCS(const char* text);
    ~BSFixedStringCS();
    const char* data;
};
class UsesBSGFXFunctionHandler {
public:
    // Adds a callback the movie can call by name.  src: PC_PDB_2019 (bound name)
    template <class T>
    void AddFunction(T& object, void (T::*function)(const Scaleform::GFx::FunctionHandler::Params&), const BSFixedStringCS& name);
    uint8_t pad00[0x18];
};
// A movie object the game holds.  src: PC_PDB_2019 (class name, bases and size)
class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    // src: PC_PDB_2019 (bound names)
    BSGFxObject(const Scaleform::GFx::Value& value);
    Scaleform::GFx::Value GetMember(const char* name) const;
    void SetMemberString(const char* name, const char* value);
};
// A display object of a movie.  src: PC_PDB_2019 (class name, bases and field names)
class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
    // src: PC_PDB_2019 (bound name)
    bool SetText(const char* text);
    BSGFxDisplayObject* pParentDisplayObject;   // +40
    uint8_t InitialState[8];                    // +48
};
// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name, bases and field names)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    virtual ~BSGFxShaderFXTarget();
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableVerticalGradient();

    uint8_t ShaderFX[0x38];                                  // +58
    PointerArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;     // +90
    HUDColorTypes eHUDColorType;                             // +A8
    BackgroundColorTypes eBackgroundColorType;               // +AC
};

// The HUD modes a part shows in.  src: PC_PDB_2019 (struct name)
struct HUDModeInitParams;

// The base of the HUD's parts.  src: PC_PDB_2019 (class name and layout)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    HUDComponentBase(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName, const HUDModeInitParams& modes);
    // HUDComponentBase::DisableWidgetDisplay  // src: modding community (Buffout 4 PDB) 0x140a22ce0
    void HUDComponentBase_DisableWidgetDisplay();

    uint8_t padB0[0x38];
    float fadeTime;   // +E8  src: reasoned
    uint8_t padEC[0xC];
};

// The alpha of the shaded objects.  src: reasoned
extern float DAT_142c48d60;

// The HUD's modes.  src: PC_PDB_2019 (namespace name)
namespace nsHUDModes {
    // nsHUDModes::QHitIndicatorModesA  // src: PC_PDB_2019 0x140a4f930
    const HUDModeInitParams& nsHUDModes_QHitIndicatorModesA();
}

// The HUD's hit indicator.  src: PC_PDB_2019 (class name and base)
class FlashHitIndicator : public HUDComponentBase {
public:
    // src: PC_PDB_2019 (bound name)
    FlashHitIndicator(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName);
    virtual ~FlashHitIndicator();
    // The movie's call when the hit animation ends.  src: reasoned
    void FlashHitIndicator_onAnimationComplete(const Scaleform::GFx::FunctionHandler::Params& params);
};

// Builds the HUD's hit indicator with its HUD modes and the callback for the end of its animation.
// src: PC_PDB_2019 0x140b34630
FlashHitIndicator::FlashHitIndicator(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::nsHUDModes_QHitIndicatorModesA())
{
    fadeTime = 100000.0f;
    AddFunction(*this, &FlashHitIndicator::FlashHitIndicator_onAnimationComplete, BSFixedStringCS("onAnimationComplete"));
}
}   // namespace f4m_140b34630
#pragma pop_macro("SF_INLINE")

// @f4 0x140b347d0
// FlashStealth::SetStealthMeterValues   hudflashobjects.cpp:75
namespace f4m_140b347e0 {
namespace Scaleform {
namespace GFx {
class Value {
    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    enum ValueType : unsigned { VT_Undefined = 0, VT_Boolean = 2, VT_Number = 5, VT_String = 6 };
    ObjectInterface* objectInterface;
    ValueType type;
    union ValueUnion {
        const char* string;
        double number;
        bool boolean;
        void* object;
    } data;
    uint64_t dataAux;

    bool IsManagedValue() const { return (static_cast<unsigned char>(type >> 6) & 1) != 0; }

public:
    Value() : objectInterface(nullptr), type(VT_Undefined) {}
    void SetString(const char* text)
    {
        ReleaseManagedValue();
        type = VT_String;
        data.string = text;
    }
    void SetNumber(double number)
    {
        ReleaseManagedValue();
        type = VT_Number;
        data.number = number;
    }
    void SetBoolean(bool boolean)
    {
        ReleaseManagedValue();
        type = VT_Boolean;
        data.boolean = boolean;
    }
    ~Value()
    {
        ReleaseManagedValue();
        type = VT_Undefined;
    }

private:
    void ReleaseManagedValue()
    {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
    }
};
}
}

class BSGFxObject {
    unsigned char objectState[0x38];

public:
    bool Invoke(const char* method, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, unsigned count);
};

class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject();

protected:
    BSGFxObject FlashObject;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject {
public:
    virtual void AppendShaderFXInfos(class BSTArrayUIShaderFXInfo* hud, class BSTArrayUIShaderFXInfo* background);
};

class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    virtual void OnHUDModeChanged();
    virtual void Update();
    virtual void UpdateDisplayObject();
    virtual void UpdateDisplayVisibility();
    virtual void UpdateDisplayColor();

protected:
    void SetDisplayWarningColor(bool warning);
};

class FlashStealth : public HUDComponentBase {
protected:
    void SetStealthMeterValues(const char* apSneakText, float afPercent, bool abForceValue, bool abInWarningMode);
};

// src: PC_PDB_2019 0x140b347e0
void FlashStealth::SetStealthMeterValues(const char* apSneakText, float afPercent, bool abForceValue, bool abInWarningMode)
{
    SetDisplayWarningColor(abInWarningMode);
    UpdateDisplayColor();
    Scaleform::GFx::Value args[3];
    args[0].SetString(apSneakText);
    if (afPercent > 100.0f)
        afPercent = 100.0f;
    else if (!(afPercent >= 0.0f))
        afPercent = 0.0f;
    args[1].SetNumber(afPercent * 0.7f);
    args[2].SetBoolean(abForceValue);
    FlashObject.Invoke("SetStealthMeter", nullptr, args, 3);
}
}   // namespace f4m_140b347e0

// @f4 0x140b34b50
// FlashVaultBoyCondition::UpdateDisplayObject   hudflashobjects.cpp:135
namespace f4m_140b34b60 {
extern SettingT<INISettingCollection> uVaultBoyConditionDisplayTime;

template<class T> struct BSTEventSink { virtual ~BSTEventSink(); };
template<class T> struct BSTOptional
{
    BSTOptional(const BSTOptional& rhs) : hasValue(false)
    {
        if (rhs.hasValue)
        {
            value = rhs.value;
            hasValue = true;
        }
    }
    void Reset()   // name is a guess
    {
        if (hasValue)
            hasValue = false;
    }
    T value;
    bool hasValue;
};

struct ConditionBoyEventData
{
    unsigned int BodyFlags;   // named from the Flash member it sets
    unsigned int HeadFlags;   // named from the Flash member it sets
};
class ConditionBoyEvent { public: typedef ConditionBoyEventData Value; };

// Bit flags; enumerator names are guesses.
enum CopyEventDataAction
{
    COPY_ONLY = 0,
    CLEAR_CHANGED = 1,
    CLEAR_DATA = 2,
    CLEAR_ALL = 3
};

template<class E> struct BSTValueEventSink : BSTEventSink<E>
{
    class BSTEventValueData
    {
    public:
        BSTOptional<typename E::Value> data;
        bool changed;
    };
    BSTEventValueData CopyEventData(CopyEventDataAction action)
    {
        BSAutoLock<BSSpinLock> guard(lock);
        BSTEventValueData current(eventData);
        if (action & CLEAR_CHANGED)
            eventData.changed = false;
        if (action & CLEAR_DATA)
            eventData.data.Reset();
        return current;
    }
    BSTEventValueData eventData;   // field name is a guess
    mutable BSSpinLock lock;
};

class BSGFxObject
{
public:
    void SetMemberUInt(const char* name, unsigned int value);
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
};

class BSGFxDisplayObject : public BSGFxObject
{
public:
    virtual ~BSGFxDisplayObject();
    BSGFxDisplayObject* pParentDisplayObject;
    uint64_t InitialState;   // BSGFxDisplayObject::InitialDisplayState, layout unknown
};

struct ApplyColorUpdateEvent;

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    uint64_t ShaderFX;           // UIShaderColors (+0x58, 56 bytes), layout unknown
    uint64_t uiUnknown60;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown68;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown70;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown78;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown80;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown88;        // rest of ShaderFX, meaning unknown
    uint64_t ShaderFXObjectsA;   // BSTArray<BSGFxShaderFXTarget*> (+0x90, 24 bytes), layout unknown
    uint64_t uiUnknown98;        // rest of ShaderFXObjectsA, meaning unknown
    uint64_t uiUnknownA0;        // rest of ShaderFXObjectsA, meaning unknown
    int eHUDColorType;
    int eBackgroundColorType;
};

class HUDComponentBase : public BSGFxShaderFXTarget
{
public:
    virtual void UpdateDisplayObject();
    bool IsWidgetDisplayEnabled() const;
    void EnableWidgetDisplayMS(unsigned int ms);
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
};

// HUDComponentBase::DisableWidgetDisplay: two overloads, not bound in the symbol map.
void HUDComponentBase_EnableWidgetDisplay(HUDComponentBase* component);
void HUDComponentBase_DisableWidgetDisplay(HUDComponentBase* component);

class FlashVaultBoyCondition : public HUDComponentBase
{
    BSGFxDisplayObject ConditionBoy_mc;
    BSTValueEventSink<ConditionBoyEvent> ConditionBoy;
    virtual void UpdateDisplayObject();
};

// src: PC_PDB_2019 0x140b34b60
void FlashVaultBoyCondition::UpdateDisplayObject()
{
    BSTValueEventSink<ConditionBoyEvent>::BSTEventValueData conditionBoyEvent = ConditionBoy.CopyEventData(CLEAR_ALL);
    if (conditionBoyEvent.changed)
    {
        if (conditionBoyEvent.data.hasValue)
        {
            ConditionBoy_mc.SetMemberUInt("BodyFlags", conditionBoyEvent.data.value.BodyFlags);
            ConditionBoy_mc.SetMemberUInt("HeadFlags", conditionBoyEvent.data.value.HeadFlags);
            if (conditionBoyEvent.data.value.BodyFlags == 0 && (conditionBoyEvent.data.value.HeadFlags & 0x10) == 0)
            {
                if (IsWidgetDisplayEnabled())
                    EnableWidgetDisplayMS(uVaultBoyConditionDisplayTime.uValue.u);
            }
            else
            {
                HUDComponentBase_EnableWidgetDisplay(this);
            }
        }
        else
        {
            HUDComponentBase_DisableWidgetDisplay(this);
        }
    }
    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace f4m_140b34b60

// @f4 0x140b34c90
// FlashExplosiveIndicators::FlashExplosiveIndicators   hudflashobjects.cpp:178
namespace f4m_140b34ca0 {
#define BSTARRAY_SPECIAL_MEMBERS

extern SettingT<INISettingCollection> HUDNamespace_iMaxExplosiveIndicators;   // iMaxExplosiveIndicators:Interface

extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The game's global new: its heap, no failure check (same body as the game's own copy at 0x1400030d0).
inline void* __cdecl operator new(size_t uiSize)
{
    return MemoryManager::GetSingleton().Allocate(uiSize, 0, false);
}

namespace BSStringPool { class Entry; }

class BSFixedStringCS
{
public:
    BSFixedStringCS();
    ~BSFixedStringCS();
    BSFixedStringCS& operator<<(const char* apString);

private:
    BSStringPool::Entry* pData;
};

namespace Scaleform {

class MemoryHeap
{
public:
    virtual void UnknownVirtual00();  // placeholder slots, not used here
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void Free(void* p);
};

namespace Memory {
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;  // the global Scaleform heap
}

class String
{
public:
    struct DataDesc
    {
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Memory::Scaleform_Memory_pGlobalHeap->Free(this);
        }

        unsigned __int64         Size;      // the top bit is a flag
        volatile long RefCount;
    };

    ~String() { GetData()->Release(); }

    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(uiDataBits & ~static_cast<unsigned __int64>(3)); }

private:
    unsigned __int64 uiDataBits;   // data pointer, heap type in the low two bits
};

// Same loop as the game's copy for MemberValue (0x140a08eb0): last element first.
template<class T>
struct ConstructorCPP
{
    static void DestructArray(T* apObjects, unsigned __int64 auiCount)
    {
        T* pObject = apObjects + auiCount - 1;
        for (unsigned __int64 i = 0; i < auiCount; ++i, --pObject)
            pObject->~T();
    }
};

struct ArrayDefaultPolicy { unsigned __int64 uiCapacity; };

template<class T>
class ArrayLH
{
public:
    ~ArrayLH()
    {
        ConstructorCPP<T>::DestructArray(Data, Size);
        if (Data)
            Memory::Scaleform_Memory_pGlobalHeap->Free(Data);
    }

    T*                 Data;
    unsigned __int64              Size;
    ArrayDefaultPolicy kPolicy;
};

namespace Render {
template<class T> class Matrix3x4 { public: T M[3][4]; };   // the real matrix storage; class name is a guess
template<class T> class __declspec(align(16)) Matrix4x4 { public: T M[4][4]; };   // the real matrix storage; 16-byte aligned (DisplayInfo is 0xe0 bytes)
}

namespace GFx {

class Value
{
public:
    enum ValueType { TypeUndefined = 0, ManagedFlag = 0x40 };

    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* apValue, void* apData);
    };

    // The display properties sent with SetDisplayInfo; only the fields with their bit in usSetFlags are applied.
    class DisplayInfo
    {
    public:
        // Bits of usSetFlags, one per field (names are guesses).
        enum
        {
            FlagPosX = 0x1,
            FlagPosY = 0x2,
            FlagRotation = 0x4,
            FlagAlpha = 0x20,
            FlagVisible = 0x40
        };

        double dPosX;                           // name is a guess
        double dPosY;                           // name is a guess
        double dRotation;                       // name is a guess
        double dUnknown18;                      // meaning unknown
        double dUnknown20;                      // meaning unknown
        double dAlpha;                          // percent; name is a guess
        double dUnknown30;                      // meaning unknown
        double dUnknown38;                      // meaning unknown
        double dUnknown40;                      // meaning unknown
        double dUnknown48;                      // meaning unknown
        double dFieldOfView;                    // written by SetFOV
        double dUnknown58;                      // meaning unknown
        Render::Matrix3x4<float> kViewMatrix;   // name is a guess; identity in DisplayObjectInit()
        Render::Matrix4x4<float> kProjectionMatrix;  // written by SetProjectionMatrix3D
        unsigned int uiUnknownD0;               // meaning unknown
        unsigned short usSetFlags;              // name is a guess; tested by IsFlagSet
        bool bVisible;                          // name is a guess
    };

    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = TypeUndefined;
    }

protected:
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

private:
    bool IsManagedValue() const { return (Type & ManagedFlag) != 0; }
    union ValueUnion { void* pData; };

    ObjectInterface*  pObjectInterface;
    ValueType         Type;
    ValueUnion        mValue;
    unsigned __int64  DataAux;
};

// One named initial member value for AttachMovie (game destructor 0x140a08610).
struct MemberValue
{
    String sName;   // name is a guess
    Value  kValue;  // name is a guess
};

}  // namespace GFx
}  // namespace Scaleform

class BSGFxObject
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
};

class BSGFxDisplayObject : public BSGFxObject
{
public:
    // How a child clip is attached (read by CreateChildDisplayObject, 0x14210d4d0).
    struct DisplayObjectInit
    {
        DisplayObjectInit();

        Scaleform::GFx::Value::DisplayInfo DisplayInfo;   // name is a guess
        BSFixedStringCS SymbolName;                       // AttachMovie symbol; name is a guess
        BSFixedStringCS InstanceName;                     // AttachMovie instance name; name is a guess
        int iDepth;                                       // AttachMovie depth; name is a guess
        Scaleform::ArrayLH<Scaleform::GFx::MemberValue> InitialMembers;  // AttachMovie initial members; name is a guess
    };

    virtual ~BSGFxDisplayObject();

    // Builds a child of this clip, keeps it in arChildren and returns it.
    template<class ArrayT, class InitT>
    typename ArrayT::value_type::element_type& AddChild(ArrayT& arChildren, const InitT& arInit)
    {
        typedef typename ArrayT::value_type::element_type ChildT;
        arChildren.Add(new ChildT(*this, arInit));
        return *arChildren[arChildren.size - 1];
    }

    BSGFxDisplayObject* pParentDisplayObject;
    uint64_t InitialState;   // BSGFxDisplayObject::InitialDisplayState, layout unknown
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef T value_type;
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    explicit BSTArray(uint32_t auiReserve)
    {
        InitialReserve(Functor(this), auiReserve, sizeof(T));
    }
    ~BSTArray();

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    template<class U>
    uint32_t Add(U&& aItem)
    {
        uint32_t uiIndex = AddUninitialized(Functor(this), this->capacity, sizeof(T));
        if (uiIndex != uint32_t(-1))
            new (static_cast<T*>(this->data) + uiIndex) T(std::forward<U>(aItem));
        return uiIndex;
    }
};

struct ApplyColorUpdateEvent;
template<class T> struct BSTEventSink { virtual ~BSTEventSink(); };

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    BSGFxShaderFXTarget(BSGFxDisplayObject& arParent, const DisplayObjectInit& arInit);

    uint64_t ShaderFX;           // UIShaderColors (+0x58, 56 bytes), layout unknown
    uint64_t uiUnknown60;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown68;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown70;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown78;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown80;        // rest of ShaderFX, meaning unknown
    uint64_t uiUnknown88;        // rest of ShaderFX, meaning unknown
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;
    int eHUDColorType;
    int eBackgroundColorType;
};

struct HUDModeInitParams;
const HUDModeInitParams& nsHUDModes_QExplosiveIndicatorsModesA();   // nsHUDModes::QExplosiveAmmoTextModesA

class HUDComponentBase : public BSGFxShaderFXTarget
{
public:
    HUDComponentBase(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName, const HUDModeInitParams& arModes);

protected:
    void SetDisplayWarningColor(bool abWarning);

public:
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
};

// HUDComponentBase::DisableWidgetDisplay: two overloads, not bound in the symbol map.
void HUDComponentBase_EnableWidgetDisplay(HUDComponentBase* component);

class FlashExplosiveIndicators : public HUDComponentBase
{
public:
    class SingleExplosiveIndicator : public BSGFxShaderFXTarget
    {
    public:
        SingleExplosiveIndicator(BSGFxDisplayObject& arParent, const DisplayObjectInit& arInit);

        BSGFxDisplayObject GrenadeIcon_mc;   // named from the Flash member it wraps
        BSGFxDisplayObject CarIcon_mc;       // named from the Flash member it wraps
        BSGFxDisplayObject MineIcon_mc;      // named from the Flash member it wraps
        BSGFxDisplayObject Arrow_mc;         // named from the Flash member it wraps
    };

    FlashExplosiveIndicators(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName);
    virtual ~FlashExplosiveIndicators();

private:
    BSTArray<std::unique_ptr<SingleExplosiveIndicator>, BSTArrayHeapAllocator> ExplosiveIndicatorsA;
};

// src: PC_PDB_2019 0x140b34ca0
FlashExplosiveIndicators::FlashExplosiveIndicators(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes_QExplosiveIndicatorsModesA()),
      ExplosiveIndicatorsA(HUDNamespace_iMaxExplosiveIndicators.uValue.u)
{
    HUDComponentBase_EnableWidgetDisplay(this);
    SetDisplayWarningColor(true);

    DisplayObjectInit SubObjectsInit;
    SubObjectsInit.SymbolName << "ExplosiveIndicator";
    SubObjectsInit.DisplayInfo.usSetFlags |= Scaleform::GFx::Value::DisplayInfo::FlagAlpha;
    SubObjectsInit.DisplayInfo.dAlpha = 100.0;
    SubObjectsInit.DisplayInfo.usSetFlags |= Scaleform::GFx::Value::DisplayInfo::FlagVisible;
    SubObjectsInit.DisplayInfo.bVisible = false;
    SubObjectsInit.DisplayInfo.usSetFlags |= Scaleform::GFx::Value::DisplayInfo::FlagRotation;
    SubObjectsInit.DisplayInfo.dRotation = 0.0;
    SubObjectsInit.DisplayInfo.usSetFlags |= Scaleform::GFx::Value::DisplayInfo::FlagPosX;
    SubObjectsInit.DisplayInfo.dPosX = 0.0;
    SubObjectsInit.DisplayInfo.usSetFlags |= Scaleform::GFx::Value::DisplayInfo::FlagPosY;
    SubObjectsInit.DisplayInfo.dPosY = 0.0;
    for (uint32_t i = 0; i < HUDNamespace_iMaxExplosiveIndicators.uValue.u; ++i)
        ShaderFXObjectsA.Add(&AddChild(ExplosiveIndicatorsA, SubObjectsInit));
}
}   // namespace f4m_140b34ca0

// @f4 0x140b350b0
// FlashExplosiveIndicators::SingleExplosiveIndicator::SingleExplosiveIndicator   hudflashobjects.cpp:249
namespace f4m_140b350c0 {
namespace Scaleform {
namespace GFx {

// A movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateString  src: PC_PDB_2019 (bound name)
    void CreateString(class Value* value, const char* string);
};

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VTC_ManagedBit = 0x40,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;

protected:
    // Leaves the value unset, for the game's GFxValue, whose constructor does not initialise it.  src: reasoned
    // (the game's code stores nothing before passing a new GFxValue to GetChildElement)
    struct NoInit {};
    Value(NoInit) {}
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() : Scaleform::GFx::Value(NoInit()) {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds (0x38 bytes: the value and its display data).  src: PC_PDB_2019 (class name);
// size src: reasoned (BSTSmallArrayHeapAllocator<0x118> holds five)
class BSGFxObject : public GFxValue {
public:
    // BSGFxObject::BSGFxObject  // src: PC_PDB_2019 (bound name)
    BSGFxObject(const Scaleform::GFx::Value& value);
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
    // BSGFxObject::GetMemberFloat  // src: PC_PDB_2019 0x1420f1020
    float GetMemberFloat(const char* name) const;
    // BSGFxObject::GetParentMovie  // src: PC_PDB_2019 (bound name)
    Scaleform::GFx::Movie& GetParentMovie();
    // BSGFxObject::Invoke  src: PC_PDB_2019 (bound name)
    bool Invoke(const char* name, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, uint32_t argCount);

    uint8_t displayData[0x18];
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    // How a display object is created inside its parent.  src: PC_PDB_2019 (struct name); size src: reasoned
    struct DisplayObjectInit {
        uint8_t pad00[0x110];
    };

    // BSGFxDisplayObject::BSGFxDisplayObject  src: PC_PDB_2019 (bound name)
    BSGFxDisplayObject(const Scaleform::GFx::Value& value);
    virtual ~BSGFxDisplayObject();
    // BSGFxDisplayObject::SetText  src: PC_PDB_2019 (bound name)
    bool SetText(const char* text);
    uint8_t pad40[0x10];
};

struct ApplyColorUpdateEvent;
template <class Event> class BSTEventSource;
enum BSEventNotifyControl {
    kContinue = 0,
};

// A receiver of one event type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// The HUD colours.  src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kPlayerSetColor = 3,
    kPowerArmorColorOnly = 4,
    kWarningColor = 5,
    kAltWarningColor = 6,
    kCustomColor = 7,
};

enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
    uint32_t Add(T&& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(static_cast<T&&>(item));
        return index;
    }
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4: shaderFXObjects at +0x90)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    // BSGFxShaderFXTarget::BSGFxShaderFXTarget  // src: PC_PDB_2019 0x1420f1770
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    // src: PC_PDB_2019 (bound name)
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

// The HUD modes a HUD part shows in.  src: PC_PDB_2019 (struct name)
struct HUDModeInitParams;

// One part of the HUD.  src: PC_PDB_2019 (class name); size src: reasoned (the first member of each part at +0xF8)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    // HUDComponentBase::HUDComponentBase  // src: PC_PDB_2019 0x140a22a70
    HUDComponentBase(const Scaleform::GFx::Value& value, const char* name, const HUDModeInitParams& params);

protected:
    // HUDComponentBase::SetDisplayWarningColor  src: PC_PDB_2019 (bound name)
    void SetDisplayWarningColor(bool warning);

public:

    uint8_t padB0[0x48];
};

// The HUD modes of each HUD part.  src: PC_PDB_2019 (namespace name)
namespace nsHUDModes {
    // src: PC_PDB_2019 (bound names)
    const HUDModeInitParams& QActionPointsMeterModesA();
}
// nsHUDModes::QExperienceMeterModesA  src: PC_PDB_2019 0x140a4f7e0
const HUDModeInitParams& nsHUDModes_QExperienceMeterModesA();
// nsHUDModes::QQuestUpdateModesA  src: PC_PDB_2019 0x140a4fa40
const HUDModeInitParams& nsHUDModes_QQuestUpdateModesA();

// A sink that keeps the last value of an event.  src: PC_PDB_2019 (class name); size src: reasoned (0x18 between
// the sinks)
template <class Event>
class BSTValueEventSink {
public:
    // BSTValueEventSink::BSTValueEventSink  src: PC_PDB_2019 (bound name)
    BSTValueEventSink();

    uint8_t pad00[0x18];
};

// The HUD's explosive indicators.  src: PC_PDB_2019 (class name)
class FlashExplosiveIndicators {
public:
    // One explosive's indicator.  src: PC_PDB_2019 (class name); layout src: PC_PDB_2019
    class SingleExplosiveIndicator : public BSGFxShaderFXTarget {
    public:
        SingleExplosiveIndicator(BSGFxDisplayObject& arParentObject, const BSGFxDisplayObject::DisplayObjectInit& arObjectInit);
        BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

        BSGFxDisplayObject GrenadeIcon_mc;   // +0B0
        BSGFxDisplayObject CarIcon_mc;       // +100
        BSGFxDisplayObject MineIcon_mc;      // +150
        BSGFxDisplayObject Arrow_mc;         // +1A0
    };
};

// Creates the indicator inside its arParentObject and finds its icons and Arrow_mc.  src: PC_PDB_2019 0x140b350c0
FlashExplosiveIndicators::SingleExplosiveIndicator::SingleExplosiveIndicator(BSGFxDisplayObject& arParentObject,
                                                                             const BSGFxDisplayObject::DisplayObjectInit& arObjectInit)
    : BSGFxShaderFXTarget(arParentObject, arObjectInit),
      GrenadeIcon_mc(*GetChildElement(this, GFxValue(), "GrenadeIcon_mc")),
      CarIcon_mc(*GetChildElement(this, GFxValue(), "CarIcon_mc")),
      MineIcon_mc(*GetChildElement(this, GFxValue(), "MineIcon_mc")),
      Arrow_mc(*GetChildElement(this, GFxValue(), "Arrow_mc"))
{
}
}   // namespace f4m_140b350c0

// @f4 0x140b35420
// FlashDirectionalHitIndicators::FlashDirectionalHitIndicators   hudflashobjects.cpp:319
namespace f4m_140b35430 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140b35430 (function name, parameter names arFlashObject and apMemberName, the local SubObjectsInit)
// src: PDB 1.10.155 (class, struct, union, enumeration, enumerator, member, method and template argument names and the layouts of
// the stand-in types)

// The engine's global allocation, through its memory manager
// src: PC_PDB_2019 0x1400030d0 (the parameter aSize)
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110 (the parameter apPtr)
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

namespace Scaleform
{
struct AllocInfo;
class SysAllocPaged;

// src: PDB 1.10.155 (struct, the intrusive list node base of the heap; its two link unions are one gap)
template <class Owner>
struct ListNode
{
    unsigned char unknown000[0x10];
};

// src: PDB 1.10.155 (class, base and its slots up to Free)
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc;
    struct LimitHandler;
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, SysAllocPaged*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
    virtual void SetLimitHandler(LimitHandler*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const AllocInfo* = 0) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo* = 0) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155; no map name)

// src: PDB 1.10.155 (Free)
class Memory
{
public:
    static void Free(void* block) { Scaleform_Memory_pGlobalHeap->Free(block); }
};

// src: PDB 1.10.155 (class template; its new and delete operators are left out)
template <int Tag>
class NewOverrideBase
{
};

// src: PDB 1.10.155 (struct, the base of the raw atomic operations)
struct AtomicOpsRawBase
{
};

// src: PDB 1.10.155 (struct, base, the four-byte exchange-add)
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    static long ExchangeAdd_NoSync(volatile long* target, long amount) { return _InterlockedExchangeAdd(target, amount); }
};

// src: PDB 1.10.155 (struct template, base)
template <class Ops4>
struct AtomicOpsRaw_DefImpl : public Ops4
{
};

// src: PDB 1.10.155 (struct template, the raw operations by size)
template <int Bytes>
struct AtomicOpsRaw;

// src: PDB 1.10.155 (struct, base)
template <>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};

// src: PDB 1.10.155 (class template, the exchange-add through the union of the value and the raw word)
template <class Elem>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(Elem)> RawOps;
    union Overlay
    {
        Elem typed;
        long raw;
    };

public:
    static Elem ExchangeAdd_NoSync(volatile Elem* target, Elem amount)
    {
        Overlay cell;
        cell.typed = amount;
        cell.raw = RawOps::ExchangeAdd_NoSync(target, cell.raw);
        return cell.typed;
    }
};

// src: PDB 1.10.155 (class, the data pointer with the heap-type bits, the data union, the data descriptor and its release; the constructors are out of line)
class String
{
protected:
    struct DataDesc
    {
        size_t Size;
        volatile long RefCount;
        char Data[1];
        void Release()
        {
            if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }
    };
    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
    // the data pointer without the heap-type bits, read and masked through the class's data union
    union DataDescUnion
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
    DataDesc* GetData() const
    {
        DataDescUnion bits;
        bits.pData = pData;
        bits.HeapTypeBits = bits.HeapTypeBits & ~static_cast<unsigned __int64>(3);
        return bits.pData;
    }

public:
    String();
    String(const char*, const char*, const char*);
    ~String() { GetData()->Release(); }
    const char* ToCStr() const { return GetData()->Data; }
};

// src: PDB 1.10.155 (struct, member Capacity)
struct ArrayDefaultPolicy
{
private:
    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the global-heap array allocator: Free, which skips a null block)
template <int StatTag>
class AllocatorBaseGH
{
public:
    static void Free(void* block)
    {
        if (block)
            Memory::Free(block);
    }
};

// src: PDB 1.10.155 (class template, the construction and destruction of class elements: DestructArray, the last element first)
template <class Elem>
class ConstructorCPP
{
public:
    static void DestructArray(Elem* last, size_t howMany)
    {
        last += howMany - 1;
        for (size_t n = 0; n < howMany; ++n, --last)
            last->~Elem();
    }
};

// src: PDB 1.10.155 (struct template, bases)
template <class Elem, int StatTag>
struct AllocatorGH_CPP : AllocatorBaseGH<StatTag>, ConstructorCPP<Elem>
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy, the destructor)
template <class Elem, class AllocType, class PolicyType>
struct ArrayDataBase
{
    ~ArrayDataBase()
    {
        AllocType::DestructArray(Data, Size);
        AllocType::Free(Data);
    }

    Elem* Data;
    size_t Size;
    PolicyType Policy;
};

// src: PDB 1.10.155 (struct template, base)
template <class Elem, class AllocType, class PolicyType>
struct ArrayData : ArrayDataBase<Elem, AllocType, PolicyType>
{
};

// src: PDB 1.10.155 (class template, member Data)
template <class DataType>
class ArrayBase
{
protected:
    DataType Data;
};

// src: PDB 1.10.155 (class template, base; the statistics tag 2 is the default)
template <class Elem, int StatTag = 2, class PolicyType = ArrayDefaultPolicy>
class ArrayCPP : public ArrayBase<ArrayData<Elem, AllocatorGH_CPP<Elem, StatTag>, PolicyType> >
{
};

namespace Render
{
// src: PDB 1.10.155 (enumeration; only its first enumerator is written)
enum EdgeAAMode
{
    EdgeAA_Inherit = 0
};

// src: PDB 1.10.155 (class template, the matrix data)
template <class Num>
class Matrix3x4Data;

// src: PDB 1.10.155 (explicit specialization for float: the rows, aligned to 16 bytes)
template <>
class Matrix3x4Data<float>
{
public:
    __declspec(align(16)) float M[3][4];
};

// src: PDB 1.10.155 (class template, base)
template <class Num>
class Matrix3x4 : public Matrix3x4Data<Num>
{
};

// src: PDB 1.10.155 (class template, the matrix data)
template <class Num>
class Matrix4x4Data;

// src: PDB 1.10.155 (explicit specialization for float: the rows, aligned to 16 bytes)
template <>
class Matrix4x4Data<float>
{
public:
    __declspec(align(16)) float M[4][4];
};

// src: PDB 1.10.155 (class template, base)
template <class Num>
class Matrix4x4 : public Matrix4x4Data<Num>
{
};
}

namespace GFx
{
class MovieImpl;

// src: PDB 1.10.155 (class Value: the script value, its layout, the display properties and the members the code uses)
class Value
{
public:
    // src: PDB 1.10.155 (class, its layout, the setters the code uses and the flag setter); the library forces each of these inline
    class DisplayInfo
    {
    public:
        enum Flags
        {
            V_x = 0x01,
            V_y = 0x02,
            V_rotation = 0x04,
            V_alpha = 0x20,
            V_visible = 0x40
        };

        __forceinline void SetX(double adX)
        {
            SetFlags(V_x);
            X = adX;
        }
        __forceinline void SetY(double adY)
        {
            SetFlags(V_y);
            Y = adY;
        }
        __forceinline void SetRotation(double adDegrees)
        {
            SetFlags(V_rotation);
            Rotation = adDegrees;
        }
        __forceinline void SetAlpha(double adAlpha)
        {
            SetFlags(V_alpha);
            Alpha = adAlpha;
        }
        __forceinline void SetVisible(bool abVisible)
        {
            SetFlags(V_visible);
            Visible = abVisible;
        }

    private:
        double X;
        double Y;
        double Rotation;
        double XScale;
        double YScale;
        double Alpha;
        double Z;
        double XRotation;
        double YRotation;
        double ZScale;
        double FOV;
        Render::Matrix3x4<float> ViewMatrix3D;
        Render::Matrix4x4<float> ProjectionMatrix3D;
        Render::EdgeAAMode EdgeAAMode;
        unsigned short VarsSet;
        bool Visible;

        __forceinline void SetFlags(unsigned int auiFlags) { VarsSet |= auiFlags; }
    };

protected:
    enum ValueTypeControl
    {
        VTC_ManagedBit = 0x40
    };

    // src: PDB 1.10.155 (class, base, the virtual destructor, ObjectRelease and the owning movie)
    class ObjectInterface : public NewOverrideBase<327>
    {
        friend class MovieImpl;

    public:
        virtual ~ObjectInterface() {}
        void ObjectRelease(Value* apValue, void* apData);

    protected:
        MovieImpl* pMovieRoot;
    };

public:
    enum ValueType
    {
        VT_Undefined = 0x00
    };

    ~Value()
    {
        if (IsManagedValue()) ReleaseManagedValue();
        Type = VT_Undefined;
    }

protected:
    union ValueUnion
    {
        double NValue;
        void* pData;
    };

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;

    __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
};

// src: PDB 1.10.155 (struct, members Key and mValue)
struct MemberValue
{
    String Key;
    Value mValue;
};

// src: PDB 1.10.155 (class, base)
class MemberValueSet : public ArrayCPP<MemberValue>
{
};
}
}

// The shared header BSFixedString.h declares no members yet: its destructor is written here.
namespace BSStringPool
{
class Entry;
}

// src: PDB 1.10.155 (class, member pData, the destructor and the assignment from a C string)
class BSFixedStringCS
{
public:
    ~BSFixedStringCS();
    BSFixedStringCS& operator<<(const char* apString);

private:
    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (class template over the shared allocator and base: the element type, the constructor with a first
// capacity, the destructor, operator[], GetLast, the one-argument Add, Clear, AddUninitialized, ConstructItems,
// DestructItems and InitialReserve)
template <class Elem, class Store>
class BSTArray : protected Store, public BSTArrayBase
{
public:
    typedef Elem value_type;

    BSTArray(unsigned int auiCapacity) { InitialReserve(auiCapacity); }

    ~BSTArray() { Clear(true); }

    Elem& operator[](unsigned int auiIndex) { return static_cast<Elem*>(this->QBuffer())[auiIndex]; }

    Elem& GetLast() { return (*this)[size - 1]; }

    // the member template that builds the new element in place from one argument
    template <class NewItem>
    unsigned int Add(NewItem aArg)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) ConstructItems(uiIndex, 1, aArg);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        if (this->QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<Store>(this), this->QAllocSize(), sizeof(Elem));
    }

    template <class NewItem>
    void ConstructItems(unsigned int auiFirst, unsigned int auiCount, NewItem aArg)
    {
        Elem* pItem = &(*this)[auiFirst];
        for (unsigned int uiDone = 0; uiDone < auiCount; ++uiDone)
        {
            new (pItem) Elem(aArg);
            ++pItem;
        }
    }

    void DestructItems(unsigned int auiFirst, unsigned int auiCount)
    {
        Elem* pItem = &(*this)[auiFirst];
        for (unsigned int uiDone = 0; uiDone < auiCount; ++uiDone)
        {
            pItem->~Elem();
            ++pItem;
        }
    }

    bool InitialReserve(unsigned int auiCapacity)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<Store>(this), auiCapacity, sizeof(Elem));
    }
};

// src: PDB 1.10.155 (enumeration)
enum POWER_ARMOR_HUD_VISIBILITY_RULE : int;

// src: PDB 1.10.155 (class, member ModeString)
class HUDModeType
{
private:
    BSFixedString ModeString;
};

// src: PDB 1.10.155 (class, members)
class HUDModes
{
private:
    BSTArray<HUDModeType, BSTArrayHeapAllocator> ValidHUDModesA;
    POWER_ARMOR_HUD_VISIBILITY_RULE ePowerArmorHUDVisibilityRule;
    bool bCanBeVisible;
};

// src: PDB 1.10.155 (struct; its members are left out)
struct HUDModeInitParams;

// src: PDB 1.10.155 (class, members)
class CountdownTimer
{
    unsigned __int64 StartTime;
    unsigned __int64 EndTime;
    bool IsActive;
};

// src: PDB 1.10.155 (class template, members)
template <class Num>
class NiRect
{
public:
    Num m_left;
    Num m_right;
    Num m_top;
    Num m_bottom;
};

// src: PDB 1.10.155 (class, members)
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

// src: PDB 1.10.155 (struct, members)
struct UIShaderColors
{
    NiRect<float> BackgroundQuad;
    NiColorA BackgroundColor;
    NiColorA ColorMultipliers;
    float ColorBrightness;
    int EnabledStates;
};

class BSGFxFunctionBase;
struct ApplyColorUpdateEvent;
enum HUDColorTypes : int;
enum BackgroundColorTypes : int;

// src: PDB 1.10.155 (class, member)
class UsesBSGFXFunctionHandler
{
private:
    BSTArray<std::unique_ptr<BSGFxFunctionBase>, BSTArrayHeapAllocator> pFunctionsA;
};

// src: PDB 1.10.155 (class, bases, GetMember)
class BSGFxObject : protected Scaleform::GFx::Value, public UsesBSGFXFunctionHandler
{
public:
    // src: PC_PDB_2019 0x1420f0dc0
    Scaleform::GFx::Value GetMember(const char* apMemberName) const;
};

// src: PDB 1.10.155 (class, base, the nested structs, the constructor from a value, the virtual destructor, the member
// template AddChild, members)
class BSGFxDisplayObject : public BSGFxObject
{
public:
    // src: PDB 1.10.155 (struct, members, the default constructor)
    struct DisplayObjectInit
    {
        // src: PC_PDB_2019 0x14210cf40
        DisplayObjectInit();

        Scaleform::GFx::Value::DisplayInfo initDisplayInfo;
        BSFixedStringCS symbolName;
        BSFixedStringCS instanceName;
        int depth;
        Scaleform::GFx::MemberValueSet initArgs;
    };

    // src: PC_PDB_2019 0x14210d1c0
    BSGFxDisplayObject(const Scaleform::GFx::Value& arFlashObject);
    // src: PC_PDB_2019 0x14210d590
    virtual ~BSGFxDisplayObject();

    // src: PC_PDB_2019 0x140b35e50 (the parameter names arArray and arInit); a child built from the init data, kept in
    // the array that owns it
    template <class ChildArray, class ChildInit>
    typename ChildArray::value_type::element_type& AddChild(ChildArray& arArray, const ChildInit& arInit)
    {
        arArray.Add(new typename ChildArray::value_type::element_type(*this, arInit));
        return *arArray.GetLast();
    }

private:
    BSGFxDisplayObject* const pParentDisplayObject;

    // src: PDB 1.10.155 (struct, members)
    struct InitialDisplayState
    {
        float OriginalWidth;
        float OriginalHeight;
    };

    InitialDisplayState InitialState;
};

// src: PDB 1.10.155 (class, bases, the constructor from a parent and init data, the virtual destructor, members)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    // src: PC_PDB_2019 0x1420f16d0
    virtual ~BSGFxShaderFXTarget();
    // src: PC_PDB_2019 0x1420f1ad0
    BSGFxShaderFXTarget(BSGFxDisplayObject& arParentObject, const BSGFxDisplayObject::DisplayObjectInit& arObjectInit);

private:
    UIShaderColors ShaderFX;

protected:
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjectsA;

private:
    HUDColorTypes eHUDColorType;
    BackgroundColorTypes eBackgroundColorType;
};

// src: PDB 1.10.155 (class, base, the constructor, EnableWidgetDisplay, SetDisplayWarningColor, members)
class HUDComponentBase : public BSGFxShaderFXTarget
{
public:
    // src: PC_PDB_2019 0x140a22a70
    HUDComponentBase(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName, const HUDModeInitParams& arInitParams);
    // HUDComponentBase::EnableWidgetDisplay (src: PDB 1.10.155): the shared map has no name at this address.
    void HUDComponentBase_EnableWidgetDisplay();

    enum FADE_STATE : int;

protected:
    // src: PC_PDB_2019 0x140a22e20
    void SetDisplayWarningColor(bool abDisplayWarningColor);

private:
    CountdownTimer FadeOutTimer;
    HUDModes ValidHUDModes;
    float fFadePerSecond;
    FADE_STATE eFadeState;
    bool bFlashElementsRegistered;
    bool bWidgetDisplayEnabled;
    bool DisplayWarningColor;
};

namespace nsHUDModes
{
// nsHUDModes::QDirectionalHitIndicatorsModesA (src: PDB 1.10.155): the shared map has no name at this address.
const HUDModeInitParams& nsHUDModes_QDirectionalHitIndicatorsModesA();
}

// HUDNamespace::iMaxDirectionalHitIndicators (src: PDB 1.10.155), the most hit indicators shown at once: the shared map
// has no name for the setting, so it is bound by its address.
extern SettingT<INISettingCollection> HUDNamespace_iMaxDirectionalHitIndicators;

// src: PDB 1.10.155 (class, base, the nested class of one indicator, the constructor, member)
class FlashDirectionalHitIndicators : public HUDComponentBase
{
public:
    FlashDirectionalHitIndicators(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName);

private:
    // src: PDB 1.10.155 (class, base, the constructor, member)
    class SingleDirectionalHitIndicator : public BSGFxShaderFXTarget
    {
    public:
        SingleDirectionalHitIndicator(BSGFxDisplayObject& arParentObject, const BSGFxDisplayObject::DisplayObjectInit& arObjectInit);

    private:
        BSGFxDisplayObject Arc_mc;
    };

    BSTArray<std::unique_ptr<SingleDirectionalHitIndicator>, BSTArrayHeapAllocator> DirectionalHitIndicatorsA;
};

// src: PC_PDB_2019 0x140b35430
FlashDirectionalHitIndicators::FlashDirectionalHitIndicators(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::nsHUDModes_QDirectionalHitIndicatorsModesA()),
      DirectionalHitIndicatorsA(HUDNamespace_iMaxDirectionalHitIndicators.uValue.i)
{
    HUDComponentBase_EnableWidgetDisplay();
    SetDisplayWarningColor(true);

    // one display object per indicator, hidden and unturned at the origin until a hit shows it
    BSGFxDisplayObject::DisplayObjectInit SubObjectsInit;
    SubObjectsInit.symbolName << "DirectionalHitIndicator";
    SubObjectsInit.initDisplayInfo.SetAlpha(100.0);
    SubObjectsInit.initDisplayInfo.SetVisible(false);
    SubObjectsInit.initDisplayInfo.SetRotation(0.0);
    SubObjectsInit.initDisplayInfo.SetX(0.0);
    SubObjectsInit.initDisplayInfo.SetY(0.0);

    for (unsigned int uiIndicator = 0; uiIndicator < static_cast<unsigned int>(HUDNamespace_iMaxDirectionalHitIndicators.uValue.i); ++uiIndicator)
    {
        AddChild(DirectionalHitIndicatorsA, SubObjectsInit);
        ShaderFXObjectsA.Add(DirectionalHitIndicatorsA.GetLast().get());
    }
}

// src: PC_PDB_2019 0x140b358f0 (the parameter names arParentObject and arObjectInit)
// @f4-second-body 0x140b358f0
FlashDirectionalHitIndicators::SingleDirectionalHitIndicator::SingleDirectionalHitIndicator(BSGFxDisplayObject& arParentObject,
                                                                                            const BSGFxDisplayObject::DisplayObjectInit& arObjectInit)
    : BSGFxShaderFXTarget(arParentObject, arObjectInit), Arc_mc(GetMember("Arc_mc"))
{
}
}   // namespace f4m_140b35430

// @f4 0x140b35e40
// BSGFxDisplayObject::AddChild<BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator,std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator> >,B   bsgfxdisplayobject.h:72
namespace f4m_140b35e50 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

namespace Scaleform {
namespace GFx {

// A movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateString  src: PC_PDB_2019 (bound name)
    void CreateString(class Value* value, const char* string);
};

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VTC_ManagedBit = 0x40,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;

protected:
    // Leaves the value unset, for the game's GFxValue, whose constructor does not initialise it.  src: reasoned
    // (the game's code stores nothing before passing a new GFxValue to GetChildElement)
    struct NoInit {};
    Value(NoInit) {}
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() : Scaleform::GFx::Value(NoInit()) {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds (0x38 bytes: the value and its display data).  src: PC_PDB_2019 (class name);
// size src: reasoned (BSTSmallArrayHeapAllocator<0x118> holds five)
class BSGFxObject : public GFxValue {
public:
    // The game's heap for its movie objects.  src: reasoned (the allocation in make_unique_ptr)
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

    // Makes a T from the argument and gives it to the pointer.  src: PC_PDB_2019 (bound name)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);

    // BSGFxObject::BSGFxObject  // src: PC_PDB_2019 (bound name)
    BSGFxObject(const Scaleform::GFx::Value& value);
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
    // BSGFxObject::GetMemberFloat  // src: PC_PDB_2019 0x1420f1020
    float GetMemberFloat(const char* name) const;
    // BSGFxObject::GetParentMovie  // src: PC_PDB_2019 (bound name)
    Scaleform::GFx::Movie& GetParentMovie();
    // BSGFxObject::Invoke  src: PC_PDB_2019 (bound name)
    bool Invoke(const char* name, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, uint32_t argCount);

    uint8_t displayData[0x18];
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    // How a display object is created inside its parent.  src: PC_PDB_2019 (struct name); size src: reasoned
    struct DisplayObjectInit {
        uint8_t pad00[0x110];
    };

    // BSGFxDisplayObject::BSGFxDisplayObject  src: PC_PDB_2019 (bound name)
    BSGFxDisplayObject(const Scaleform::GFx::Value& value);
    virtual ~BSGFxDisplayObject();

    // Makes a child display object from the init data and adds it to the array; returns the child.
    // src: PC_PDB_2019 (bound name)
    template <class Array, class Init>
    typename Array::value_type::element_type& AddChild(Array& children, const Init& init);
    // BSGFxDisplayObject::SetText  src: PC_PDB_2019 (bound name)
    bool SetText(const char* text);
    uint8_t pad40[0x10];
};

struct ApplyColorUpdateEvent;
template <class Event> class BSTEventSource;
enum BSEventNotifyControl {
    kContinue = 0,
};

// A receiver of one event type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// The HUD colours.  src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kPlayerSetColor = 3,
    kPowerArmorColorOnly = 4,
    kWarningColor = 5,
    kAltWarningColor = 6,
    kCustomColor = 7,
};

enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
    uint32_t Add(T&& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(static_cast<T&&>(item));
        return index;
    }
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef T value_type;

    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t currentCapacity = Allocator::capacity;
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(Allocator::data)[index]) T(item);
        }
        return index;
    }

    T& operator[](uint32_t index) { return static_cast<T*>(Allocator::data)[index]; }
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4: shaderFXObjects at +0x90)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    // BSGFxShaderFXTarget::BSGFxShaderFXTarget  // src: PC_PDB_2019 0x1420f1770
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    // src: PC_PDB_2019 (bound name)
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

// The HUD's hit direction indicators.  src: PC_PDB_2019 (class name)
class FlashDirectionalHitIndicators {
public:
    // One hit's indicator.  src: PC_PDB_2019 (class name); size src: reasoned (the allocation)
    class SingleDirectionalHitIndicator : public BSGFxShaderFXTarget {
    public:
        // src: PC_PDB_2019 (bound name)
        SingleDirectionalHitIndicator(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);

        uint8_t padB0[0x50];
    };
};

// src: PC_PDB_2019 0x140b35e50
template <>
FlashDirectionalHitIndicators::SingleDirectionalHitIndicator& BSGFxDisplayObject::AddChild<BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator> >, BSGFxDisplayObject::DisplayObjectInit>(
    BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator> >& children, const BSGFxDisplayObject::DisplayObjectInit& init)
{
    children.Add(new FlashDirectionalHitIndicators::SingleDirectionalHitIndicator(*this, init));
    return *children[children.size - 1];
}
}   // namespace f4m_140b35e50

// @f4 0x140b35fc0
// UsesBSGFXFunctionHandler::AddFunction<FlashHitIndicator>   bsgfxfunctionhandler.h:116
namespace f4m_140b35fd0 {
// src: PC_PDB_2019 0x140b35fd0 (Game/Interface/Menus/HUDFlashObjects.cpp)
// UsesBSGFXFunctionHandler::AddFunction<FlashHitIndicator>: wraps a member function of the owner as a named Flash
// callback and keeps it in the handler's function list.

extern char DAT_1438cc980[];          // the memory manager's storage (cbuffer)
extern unsigned int DAT_1438cce00;    // its initialisation fence (uiinitFence)

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

namespace Scaleform
{
    namespace GFx
    {
        // src: Scaleform SDK (GFx::Value)
        class Value
        {
        public:
            void* pObjectInterface;   // 00
            int Type;                 // 08
            void* mValue;             // 10
            void* DataAux;            // 18
        };

        // src: Scaleform SDK (GFx::FunctionHandler)
        class FunctionHandler
        {
        public:
            struct Params;
        };
    }
}

// src: PC_PDB_2019
class BSFixedStringCS
{
public:
    void* pData;   // 00 BSStringPool::Entry*
};

class UsesBSGFXFunctionHandler;

// src: PC_PDB_2019 (BSGFxFunctionBase, reduced)
class BSGFxFunctionBase
{
public:
    BSGFxFunctionBase(UsesBSGFXFunctionHandler& arHandler, const BSFixedStringCS& arName,
                      const Scaleform::GFx::Value& arObject);
    virtual ~BSGFxFunctionBase();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& arParams) = 0;

    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory);

    char unk08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSTFunction<T>: calls a member function of its owner)
template <class T>
class BSTFunction : public BSGFxFunctionBase
{
public:
    typedef void (T::*Function)(const Scaleform::GFx::FunctionHandler::Params&);

    BSTFunction(T* apOwner, Function apFunction, const BSFixedStringCS& arName) :
        BSGFxFunctionBase(*static_cast<UsesBSGFXFunctionHandler*>(apOwner), arName, apOwner->kFlashObject),
        pFunction(apFunction),
        pOwner(apOwner)
    {
    }
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& arParams);

    Function pFunction;   // 20
    T* pOwner;            // 30
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T>
class BSTHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    template <class A>
    void Add(A aArg)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF)
            new (&static_cast<T*>(data)[index]) T(aArg);
    }
};

// src: PC_PDB_2019
class UsesBSGFXFunctionHandler
{
public:
    template <class T>
    void AddFunction(T& arOwner, void (T::*apFunction)(const Scaleform::GFx::FunctionHandler::Params&),
                     const BSFixedStringCS& arFuncName);

    BSTHeapArray<std::unique_ptr<BSGFxFunctionBase> > pFunctionsA;   // 00
};

// src: PC_PDB_2019 (HUD component base: a Flash object that handles Flash callbacks)
class BSGFxObject
{
public:
    virtual ~BSGFxObject();

    Scaleform::GFx::Value kFlashObject;   // 08
};

class HUDComponentBase : public BSGFxObject, public UsesBSGFXFunctionHandler
{
public:
};

class FlashHitIndicator : public HUDComponentBase
{
public:
};

template <class T>
void UsesBSGFXFunctionHandler::AddFunction(T& arOwner, void (T::*apFunction)(const Scaleform::GFx::FunctionHandler::Params&),
                                           const BSFixedStringCS& arFuncName)
{
    BSGFxFunctionBase* pFunction = new BSTFunction<T>(&arOwner, apFunction, arFuncName);
    pFunctionsA.Add(pFunction);
}

template void UsesBSGFXFunctionHandler::AddFunction<FlashHitIndicator>(
    FlashHitIndicator& arOwner, void (FlashHitIndicator::*apFunction)(const Scaleform::GFx::FunctionHandler::Params&),
    const BSFixedStringCS& arFuncName);
}   // namespace f4m_140b35fd0

// @f4 0x140b36660
// BSTValueEventSink<ConditionBoyEvent>::~BSTValueEventSink<ConditionBoyEvent>   bstvalueevent.h:201
namespace f4m_140b36670 {
// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { lock->Lock(); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional() { Reset(); }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class ConditionBoyEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_op_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_op_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

template <>
struct BSTValueEventValue<ConditionBoyEvent> {
    typedef uint64_t Type;  // src: reasoned (8 bytes, nothing to destroy)
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Sends events of one type to its sinks.  src: RTTI
template <class Event>
class BSTEventSource {
public:
    // BSTEventSource<ConditionBoyEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink(BSTEventSink<Event>* sink);
};

namespace BSTGlobalEvent {
// A global event source: an event source that goes away with the data model.  src: modding community (Buffout 4 PDB)
template <class Event>
class EventSource {
public:
    uint8_t pad00[0x10];
    BSTEventSource<Event> source;  // src: reasoned (+0x10)
};
}

// The global source of ConditionBoyEvent, when it exists.  src: reasoned
extern BSTGlobalEvent::EventSource<ConditionBoyEvent>* DAT_145a64378;

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTOptional<typename BSTValueEventValue<Event>::Type> optionalValue;
        bool eventReceived;
    };

    ~BSTValueEventSink();

    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// Stops listening to the global source; the held value goes with the object.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSink<ConditionBoyEvent>::~BSTValueEventSink()
{
    if (DAT_145a64378) {
        DAT_145a64378->source.BSTEventSource_UnregisterSink(this);
    }
}
}   // namespace f4m_140b36670

// @f4 0x142a84380
// `dynamic initializer for 'uVaultBoyConditionDisplayTime''   hudflashobjects.cpp:20
namespace f4m_142a84390 {
// src: PC_PDB_2019 0x142a84390: uVaultBoyConditionDisplayTime. One definition, two functions: its dynamic initializer 0x142a84390 and its atexit
// destructor 0x142bcc5d0.
SettingT<INISettingCollection> uVaultBoyConditionDisplayTime("uVaultBoyConditionDisplayTime:Interface", 5000u);
}   // namespace f4m_142a84390

// @f4 0x142bcc5c0
// `dynamic atexit destructor for 'uVaultBoyConditionDisplayTime''
namespace f4m_142bcc5d0 {
// src: PC_PDB_2019 0x142a84390: uVaultBoyConditionDisplayTime. One definition, two functions: its dynamic initializer 0x142a84390 and its atexit
// destructor 0x142bcc5d0.
SettingT<INISettingCollection> uVaultBoyConditionDisplayTime("uVaultBoyConditionDisplayTime:Interface", 5000u);
}   // namespace f4m_142bcc5d0
