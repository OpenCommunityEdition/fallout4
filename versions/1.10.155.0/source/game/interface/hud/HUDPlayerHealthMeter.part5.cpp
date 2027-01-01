#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>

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
