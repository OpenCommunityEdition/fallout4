#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <memory>
#include <new>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140b04c60
// nsButtonBarMenu::ShowMenu   buttonbarmenu.cpp:33
namespace f4m_140b04c70 {
extern void* DAT_1458d0ac8;

void* InterfaceStrings_QButtonBarMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void nsButtonBarMenu_ShowMenu()
{
    void* value = DAT_1458d0ac8;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QButtonBarMenu(), 1);
}
}   // namespace f4m_140b04c70

// @f4 0x140b04c90
// nsButtonBarMenu::HideMenu   buttonbarmenu.cpp:38
namespace f4m_140b04ca0 {
extern void* DAT_1458d0ac8;

void* InterfaceStrings_QButtonBarMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void nsButtonBarMenu_HideMenu()
{
    void* value = DAT_1458d0ac8;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QButtonBarMenu(), 3);
}
}   // namespace f4m_140b04ca0

// @f4 0x140b04cc0
// nsButtonBarMenu::SetButtonHintData   buttonbarmenu.cpp:43
namespace f4m_140b04cd0 {
extern void* DAT_145a67030;
extern char DAT_145a67040;
extern char* DAT_1458cec18;

void* BSTGlobalEvent_EventSource_ctor(char* registry, char* base);
void BSTEventSource_Notify(void* target, void* value);

struct ValueHolder_140b04cd0 {
    void* value;
    uint32_t flags;
};

void nsButtonBarMenu_SetButtonHintData(void* value)
{
    ValueHolder_140b04cd0 holder;
    holder.value = value;
    holder.flags = 0;

    void* instance = DAT_145a67030;

    if (instance == 0)
    {
        instance = BSTGlobalEvent_EventSource_ctor(&DAT_145a67040, DAT_1458cec18 + 0x10);
        DAT_145a67030 = instance;
    }

    BSTEventSource_Notify((char*)instance + 0x10, &holder);
}
}   // namespace f4m_140b04cd0

// @f4 0x140b04d20
// nsButtonBarMenu::HideButtons   buttonbarmenu.cpp:48
namespace f4m_140b04d30 {
extern "C" void* DAT_145a67030;
extern "C" void* DAT_1458cec18;
extern "C" char DAT_145a67040;
extern "C" void* BSTGlobalEvent_EventSource_ctor(void* a, void* b);
extern "C" void BSTEventSource_Notify(void* a, void* b);

struct Cls_140b04d30 {
    void* ptr;
    uint32_t flag;
};

extern "C" void nsButtonBarMenu_HideButtons(void* self)
{
    void* p = DAT_145a67030;
    Cls_140b04d30 local;
    local.ptr = self;
    local.flag = 1;
    if (p == nullptr) {
        p = BSTGlobalEvent_EventSource_ctor(&DAT_145a67040, static_cast<uint8_t*>(DAT_1458cec18) + 0x10);
        DAT_145a67030 = p;
    }
    BSTEventSource_Notify(static_cast<uint8_t*>(p) + 0x10, &local);
}
}   // namespace f4m_140b04d30

// @f4 0x140b04d80
// ButtonHintData::ReadValues   buttonbarmenu.cpp:274
namespace f4m_140b04d90 {
struct Object;

struct Member40_Object
{
	char data[0x51];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
	unsigned char u91;
	unsigned char u92;
	unsigned char u93;
	unsigned char u94;
};

extern char DAT_142d1ad68[];
extern char DAT_142d1ae18[];
extern char DAT_142d1ae28[];
extern char DAT_142d1ae40[];
extern char DAT_142d1ae50[];
unsigned __int64 BSGFxObject_GetMemberString(Object*, void*);
unsigned __int64 BSFixedStringCS_op_shift_left(void*, unsigned __int64);
unsigned char BSGFxObject_GetMemberBool(Object*, void*);

void ButtonHintData_ReadValues(Object* apThis)
{
	unsigned __int64 r0 = BSGFxObject_GetMemberString(apThis, DAT_142d1ad68);
	unsigned __int64 r1 = BSFixedStringCS_op_shift_left(&apThis->k40, r0);
	unsigned __int64 v0 = r1;
	unsigned char r2 = BSGFxObject_GetMemberBool(apThis, DAT_142d1ae18);
	apThis->u91 = (unsigned char)r2;
	unsigned __int64 v1 = r2;
	unsigned char r3 = BSGFxObject_GetMemberBool(apThis, DAT_142d1ae28);
	apThis->u92 = (unsigned char)r3;
	unsigned __int64 v2 = r3;
	unsigned char r4 = BSGFxObject_GetMemberBool(apThis, DAT_142d1ae40);
	apThis->u93 = (unsigned char)r4;
	unsigned __int64 v3 = r4;
	unsigned char r5 = BSGFxObject_GetMemberBool(apThis, DAT_142d1ae50);
	unsigned __int64 v4 = r5;
	apThis->u94 = (unsigned char)v4;
}
}   // namespace f4m_140b04d90

// @f4 0x140b04e10
// ButtonHintData::ButtonHintData   buttonbarmenu.cpp:225
namespace f4m_140b04e20 {
void BSGFxObject_ctor();
char* BSGFxObject_GetMemberString(char*, const char*);
void BSFixedStringCS_ctor(char*, char*);
uint32_t BSGFxObject_GetMemberUInt(char*, const char*);
void BSFixedStringCS_ctor_2(char*);
uint8_t BSGFxObject_GetMemberBool(char*, const char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* ButtonHintData_ctor(char* arg0)
{
    BSGFxObject_ctor();
    char* result2 = BSGFxObject_GetMemberString(arg0, "PCKey");
    BSFixedStringCS_ctor((arg0 + 0x38), result2);
    char* result4 = BSGFxObject_GetMemberString(arg0, "ButtonText");
    BSFixedStringCS_ctor((arg0 + 0x40), result4);
    char* result6 = BSGFxObject_GetMemberString(arg0, "XenonButton");
    BSFixedStringCS_ctor((arg0 + 0x48), result6);
    char* result8 = BSGFxObject_GetMemberString(arg0, "PSNButton");
    BSFixedStringCS_ctor((arg0 + 0x50), result8);
    char* result10 = BSGFxObject_GetMemberString(arg0, "SecondaryPCKey");
    BSFixedStringCS_ctor((arg0 + 0x58), result10);
    char* result12 = BSGFxObject_GetMemberString(arg0, "SecondaryXenonButton");
    BSFixedStringCS_ctor((arg0 + 0x60), result12);
    char* result14 = BSGFxObject_GetMemberString(arg0, "SecondaryPSNButton");
    BSFixedStringCS_ctor((arg0 + 0x68), result14);
    uint32_t result16 = BSGFxObject_GetMemberUInt(arg0, "Justification");
    *reinterpret_cast<uint32_t*>((arg0 + 0x70)) = result16;
    BSFixedStringCS_ctor_2((arg0 + 0x78));
    BSFixedStringCS_ctor_2((arg0 + 0x80));
    char* result19 = BSGFxObject_GetMemberString(arg0, "DynamicMovieClipName");
    BSFixedStringCS_ctor((arg0 + 0x88), result19);
    uint8_t result21 = BSGFxObject_GetMemberBool(arg0, "hasSecondaryButton");
    *reinterpret_cast<uint8_t*>((arg0 + 0x90)) = result21;
    uint8_t result22 = BSGFxObject_GetMemberBool(arg0, "ButtonDisabled");
    *reinterpret_cast<uint8_t*>((arg0 + 0x91)) = result22;
    uint8_t result23 = BSGFxObject_GetMemberBool(arg0, "SecondaryButtonDisabled");
    *reinterpret_cast<uint8_t*>((arg0 + 0x92)) = result23;
    uint8_t result24 = BSGFxObject_GetMemberBool(arg0, "ButtonVisible");
    *reinterpret_cast<uint8_t*>((arg0 + 0x93)) = result24;
    uint8_t result25 = BSGFxObject_GetMemberBool(arg0, "ButtonFlashing");
    *reinterpret_cast<uint8_t*>((arg0 + 0x94)) = result25;
    return arg0;
}
}   // namespace f4m_140b04e20

// @f4 0x140b04fa0
// ButtonHintData::ImportValues   buttonbarmenu.cpp:283
namespace f4m_140b04fb0 {
struct ButtonInfo_140b04fb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* text;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint8_t unk90;
    uint8_t buttonDisabled;
    uint8_t secondaryDisabled;
    uint8_t buttonVisible;
    uint8_t buttonFlashing;
};

void BSFixedStringCS_op_assign(void** dest, void** source);
const char* BSFixedStringCS_QString(void** text);
void BSGFxObject_SetMemberString(ButtonInfo_140b04fb0* info, const char* name, const char* value);
void BSGFxObject_SetMemberBool(ButtonInfo_140b04fb0* info, const char* name, uint8_t value);

void ButtonHintData_ImportValues(ButtonInfo_140b04fb0* dest, ButtonInfo_140b04fb0* source)
{
    BSFixedStringCS_op_assign(&dest->text, &source->text);
    BSGFxObject_SetMemberString(dest, "ButtonText", BSFixedStringCS_QString(&dest->text));
    dest->buttonDisabled = source->buttonDisabled;
    BSGFxObject_SetMemberBool(dest, "ButtonDisabled", dest->buttonDisabled);
    dest->secondaryDisabled = source->secondaryDisabled;
    BSGFxObject_SetMemberBool(dest, "SecondaryButtonDisabled", dest->secondaryDisabled);
    dest->buttonVisible = source->buttonVisible;
    BSGFxObject_SetMemberBool(dest, "ButtonVisible", dest->buttonVisible);
    dest->buttonFlashing = source->buttonFlashing;
    BSGFxObject_SetMemberBool(dest, "ButtonFlashing", dest->buttonFlashing);
}
}   // namespace f4m_140b04fb0

// @f4 0x140b05070
// ButtonHintData::SetButtonText   buttonbarmenu.cpp:292
namespace f4m_140b05080 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
};

extern char DAT_142d1ad68[];
unsigned __int64 BSFixedStringCS_op_assign(void*);
unsigned __int64 BSFixedStringCS_QString(void*);
void BSGFxObject_SetMemberString(Object*, void*, unsigned __int64);

void ButtonHintData_SetButtonText(Object* apThis)
{
	unsigned __int64 r0 = BSFixedStringCS_op_assign(&apThis->k40);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = BSFixedStringCS_QString(&apThis->k40);
	BSGFxObject_SetMemberString(apThis, DAT_142d1ad68, r1);
}
}   // namespace f4m_140b05080

// @f4 0x140b050c0
// ButtonHintData::SetButtonDisabled   buttonbarmenu.cpp:298
namespace f4m_140b050d0 {
void BSGFxObject_SetMemberBool(char*, const char*, uint8_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ButtonHintData_SetButtonDisabled(char* p0, uint8_t p1)
{
    *reinterpret_cast<uint8_t*>((p0 + 0x91)) = p1;
    BSGFxObject_SetMemberBool(p0, "ButtonDisabled", p1);
}
}   // namespace f4m_140b050d0

// @f4 0x140b050e0
// ButtonHintData::SetSecondaryButtonDisabled   buttonbarmenu.cpp:304
namespace f4m_140b050f0 {
void BSGFxObject_SetMemberBool(char*, const char*, uint8_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ButtonHintData_SetSecondaryButtonDisabled(char* p0, uint8_t p1)
{
    *reinterpret_cast<uint8_t*>((p0 + 0x92)) = p1;
    BSGFxObject_SetMemberBool(p0, "SecondaryButtonDisabled", p1);
}
}   // namespace f4m_140b050f0

// @f4 0x140b05100
// ButtonHintData::SetButtonVisible   buttonbarmenu.cpp:310
namespace f4m_140b05110 {
void BSGFxObject_SetMemberBool(char*, const char*, uint8_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ButtonHintData_SetButtonVisible(char* p0, uint8_t p1)
{
    *reinterpret_cast<uint8_t*>((p0 + 0x93)) = p1;
    BSGFxObject_SetMemberBool(p0, "ButtonVisible", p1);
}
}   // namespace f4m_140b05110

// @f4 0x140b05120
// ButtonHintData::SetButtonFlashing   buttonbarmenu.cpp:316
namespace f4m_140b05130 {
// ButtonHintData_SetButtonFlashing: sets the button-flashing state and forwards it to the movie's
// "ButtonFlashing" property.

struct FlashingWidget
{
    void ButtonHintData_SetButtonFlashing(bool a_flashing);
    void BSGFxObject_SetMemberBool(const char* a_property, bool a_value);

    unsigned char pad00[0x94];
    bool flashing;
};

void FlashingWidget::ButtonHintData_SetButtonFlashing(bool a_flashing)
{
    flashing = a_flashing;
    BSGFxObject_SetMemberBool("ButtonFlashing", a_flashing);
}
}   // namespace f4m_140b05130

// @f4 0x140b05380
// ButtonHintDataWithClone::onAnnounceDataChange   buttonbarmenu.cpp:332
namespace f4m_140b05390 {
void ButtonHintData_ReadValues(char*);
void ButtonHintData_ImportValues(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ButtonHintDataWithClone_onAnnounceDataChange(char* p0)
{
    ButtonHintData_ReadValues(p0);
    ButtonHintData_ImportValues((p0 + 0x98), p0);
}
}   // namespace f4m_140b05390

// @f4 0x140b053b0
// ButtonHintDataWithClone::onTextClick   buttonbarmenu.cpp:338
namespace f4m_140b053c0 {
namespace Scaleform { namespace GFx {
class Value;
class FunctionHandler
{
public:
    struct Params;
};
} }

class BSGFxObject
{
public:
    bool Invoke(const char* methodName, Scaleform::GFx::Value* result);
};

class ButtonHintDataWithClone : public BSGFxObject
{
public:
    void ButtonHintDataWithClone_onTextClick(const Scaleform::GFx::FunctionHandler::Params& params);
};

// Handler registered under the name "onTextClick": passes the click on to the movie object.
void ButtonHintDataWithClone::ButtonHintDataWithClone_onTextClick(const Scaleform::GFx::FunctionHandler::Params&)
{
    Invoke("onTextClick", nullptr);
}
}   // namespace f4m_140b053c0

// @f4 0x140b056c0
// ButtonHintDataVector::ButtonHintDataVector   buttonbarmenu.cpp:346
namespace f4m_140b056d0 {
struct Localm28;
struct Object;

struct Localm28
{
	char pad00[0x20];
};

struct Member58_Object
{
	char data[0x10];
};

struct Member68_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned int u40;
	char pad44[0x14];
	Member58_Object k58;
	Member68_Object k68;
};

extern char DAT_142d1aee8[];
unsigned __int64 BSGFxObject_BSGFxObjectInit_ctor(void*, void*, unsigned int, unsigned int);
void BSGFxObject_ctor_2(Object*, unsigned __int64, unsigned __int64);
void BSFixedStringCS_dtor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);

Object* ButtonHintDataVector_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	Localm28 kLocalm28;
	unsigned __int64 r0 = BSGFxObject_BSGFxObjectInit_ctor(&kLocalm28, DAT_142d1aee8, 0, 0);
	BSGFxObject_ctor_2(apThis, auiArg1, r0);
	BSFixedStringCS_dtor(&kLocalm28);
	apThis->u38 = 0;
	apThis->u40 = 0;
	BSTArrayHeapAllocator_ctor(&apThis->k58);
	BSTArrayBase_ctor(&apThis->k68);
	return apThis;
}
}   // namespace f4m_140b056d0

// @f4 0x140b05a10
// ButtonHintDataVector::ClearSourceButtons   buttonbarmenu.cpp:366
namespace f4m_140b05a20 {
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

// A Scaleform object the game holds.  src: modding community (Buffout 4 PDB)
class BSGFxObject : public Scaleform::GFx::Value {
public:
    // BSGFxObject::Invoke  // src: modding community (Buffout 4 PDB)
    bool BSGFxObject_Invoke(const char* name, Scaleform::GFx::Value* result, Scaleform::GFx::Value* args, uint32_t count);
    // BSGFxObject::ClearElements  // src: modding community (Buffout 4 PDB)
    void BSGFxObject_ClearElements();
};

// One button hint.  src: modding community (Buffout 4 PDB)
struct ButtonHintDataWithClone;

// The button hints of a menu: a movie array of buttons.  src: modding community (Buffout 4 PDB)
class ButtonHintDataVector : public BSGFxObject {
public:
    // The hints, each owned by the array.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct HintArray {
        // BSTArray<std::unique_ptr<ButtonHintDataWithClone>,BSTArrayHeapAllocator>::Clear  // src: modding community (Buffout 4 PDB)
        void BSTArray_Clear(bool freeMemory);

        uint8_t storage[0x18];
    };

    // ButtonHintDataVector::ClearSourceButtons  // src: modding community (Buffout 4 PDB)
    void ClearSourceButtons();

    uint8_t pad020[0x18];  // src: reasoned (the source buttons start at +0x38)
    Scaleform::GFx::Value sourceButtons;
    HintArray hints;  // src: reasoned (+0x58)
};

// Forgets the source buttons and every hint, then empties the movie array.
void ButtonHintDataVector::ClearSourceButtons()
{
    sourceButtons.SetUndefined();
    hints.BSTArray_Clear(false);
    BSGFxObject_ClearElements();
}
}   // namespace f4m_140b05a20

// @f4 0x140b05a70
// ButtonBarMenu::ButtonBarMenu   buttonbarmenu.cpp:57
namespace f4m_140b05a80 {
class ButtonBarMenuUpdateEvent;
class BSGFxShaderFXTarget;
class BSGFxDisplayObject;

extern "C" {
extern void* DAT_1458de410;
extern void* DAT_1458cec18;
extern void* DAT_145a67030;
extern char DAT_145a67040[0x68];
}

void GameMenuBase_ctor(void* menu);
void BSTValueEventSink_ctor(void* sink);
bool BSScaleformManager_LoadMovie(void* scaleformMgr, void* menu, void* moviePtr, const char* menuName, const char* rootPath, uint32_t scaleMode, float backgroundAlpha);
void BSGFxObject_make_unique_ptr(void* targetPtr, void* movie);
void BSGFxObject_make_unique_ptr_2(void* filterHolderPtr, void* menuObj);
void GameMenuBase_SetUpButtonBar(void* menu, void* filterHolder, const char* path, uint32_t colorType);
void BSGFxObject_make_unique_ptr_3(void* targetPtr, void* filterHolder, const char* path);
void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(void* shaderFXTarget, uint32_t colorType, float alpha);
void* BSGFxDisplayObjectScopedUpdate_ctor(void* displayInfo, void* displayObject);
void BSGFxDisplayObjectScopedUpdate_SetVisible(void* displayInfo, bool visible);
void BSGFxDisplayObjectScopedUpdate_dtor(void* displayInfo);
void BSGFxObject_make_unique_ptr_4(void* textFieldPtr, void* parentTarget, const char* path);
void BSGFxDisplayObject_SetText(void* textField, const char* text);
void* BSTGlobalEvent_EventSource_ctor(void* storage, void* globalEvent);
void BSTEventSource_RegisterSink(void* eventSource, void* eventSink);

struct BSDisplayInfo {
    uint8_t data[0x1c8];
};

struct SaveLoadMessageSink {
    SaveLoadMessageSink() {
        BSTValueEventSink_ctor(this);
    }

    uint8_t data[0x30];
};

struct BSTArrayShaderFXTarget {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void PushBack(BSGFxShaderFXTarget* const& item) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(BSGFxShaderFXTarget*));
        BSGFxShaderFXTarget** slot = static_cast<BSGFxShaderFXTarget**>(allocator.data) + index;
        if (slot) {
            *slot = item;
        }
    }
};

class __declspec(novtable) GameMenuBase {
public:
    GameMenuBase() {
        GameMenuBase_ctor(this);
    }
    virtual void HandleSWFFunction();
    uint64_t refCountPad;
};

class __declspec(novtable) BSInputEventUser {
public:
    virtual void HandleInputEvent();
    uint8_t inputEventHandlingEnabled;
    uint8_t pad19[7];
    uint8_t menuObj[0x20];
    void* uiMovie;
    uint64_t customRendererName;
    uint64_t menuName;
    uint32_t menuFlags;
    uint32_t pad5c;
    uint32_t pad60;
    uint8_t depthPriority;
    uint8_t pad65[0xb];
    BSTArrayShaderFXTarget shaderFXObjects;
    BSGFxShaderFXTarget* filterHolder;
    BSGFxShaderFXTarget* buttonHintBar;
    uint8_t pad98[0x48];
};

template <class T>
class __declspec(novtable) BSTEventSink {
public:
    virtual void ProcessEvent();
};

class ButtonBarMenu : public GameMenuBase, public BSInputEventUser, public BSTEventSink<ButtonBarMenuUpdateEvent> {
public:
    ButtonBarMenu();

    void* codeObject;
    BSGFxShaderFXTarget* messageHolder;
    BSGFxDisplayObject* messageTextField;
    SaveLoadMessageSink saveLoadMessageSink;
    bool showingMessage;
};

// src: RTTI
ButtonBarMenu::ButtonBarMenu()
    : codeObject(0),
      messageHolder(0),
      messageTextField(0),
      saveLoadMessageSink()
{
    menuFlags |= 0x80c900;
    showingMessage = false;
    depthPriority = 0x10;
    BSScaleformManager_LoadMovie(DAT_1458de410, this, &uiMovie, "ButtonBarMenu", "root1", 2, 0.0f);
    BSGFxObject_make_unique_ptr(&codeObject, uiMovie);
    BSGFxObject_make_unique_ptr_2(&filterHolder, menuObj);
    BSGFxShaderFXTarget* holder = filterHolder;
    GameMenuBase_SetUpButtonBar(this, holder, "ButtonBarHolder_mc.ButtonHintBar_mc", 2);
    BSGFxObject_make_unique_ptr_3(&messageHolder, holder, "PromptMenuPanel_mc.MessageHolder_mc");

    BSGFxShaderFXTarget* msgHolder = messageHolder;
    shaderFXObjects.PushBack(msgHolder);

    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(msgHolder, 2, 1.0f);

    BSDisplayInfo displayInfo;
    BSGFxDisplayObjectScopedUpdate_SetVisible(BSGFxDisplayObjectScopedUpdate_ctor(&displayInfo, msgHolder), false);
    BSGFxDisplayObjectScopedUpdate_dtor(&displayInfo);

    BSGFxObject_make_unique_ptr_4(&messageTextField, msgHolder, "textField");
    BSGFxDisplayObject_SetText(messageTextField, 0);

    void* eventSource = DAT_145a67030;
    if (!eventSource) {
        eventSource = BSTGlobalEvent_EventSource_ctor(&DAT_145a67040, static_cast<char*>(DAT_1458cec18) + 0x10);
        DAT_145a67030 = eventSource;
    }
    BSTEventSource_RegisterSink(static_cast<char*>(eventSource) + 0x10, static_cast<BSTEventSink<ButtonBarMenuUpdateEvent>*>(this));
}
}   // namespace f4m_140b05a80

// @f4 0x140b05dd0
// ButtonBarMenu::SetButtonHintData   buttonbarmenu.cpp:89
namespace f4m_140b05de0 {
uint64_t BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(uint64_t, uint32_t, float);
uint64_t ButtonHintDataVector_SetSourceButtons(uint64_t, uint64_t);
uint64_t BSGFxObject_Invoke(uint64_t, uint64_t, uint32_t, uint64_t, uint32_t);
uint64_t Value_ObjectInterface_ObjectRelease(uint64_t, uint64_t, uint64_t);
uint64_t Value_ObjectInterface_ObjectAddRef(uint64_t, uint64_t, uint64_t);

extern float DAT_142c48d60;
extern unsigned char DAT_142d132c8[];

void ButtonBarMenu_SetButtonHintData(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint64_t value3;
        uint64_t value4;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe8);
    const float value2 = DAT_142c48d60;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0xa8);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x90);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(value4, value3, value2);
    ButtonHintDataVector_SetSourceButtons(value1, arg2 + 0xb0);
    localState1.value1 = 0;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
    localState1.value2 = value8;
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
    localState1.value3 = value10;
    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    localState1.value4 = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
    if ((static_cast<uint8_t>((value14 >> 6)) & 1) == 0) {
        const uint64_t value15 = *reinterpret_cast<const uint64_t*>(arg1 + 0x90);
        const uint64_t callResult3 = BSGFxObject_Invoke((value15 + 8), reinterpret_cast<uintptr_t>(DAT_142d132c8), 0, reinterpret_cast<uintptr_t>(&localState1), 1);
        const uint32_t value17 = localState1.value2;
        *reinterpret_cast<uint32_t*>(arg1 + 0x58) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x58) | 0x404);
        if ((static_cast<uint8_t>((value17 >> 6)) & 1) == 0) {
            return;
        }
        const uint64_t value19 = localState1.value3;
        const uint64_t value20 = localState1.value1;
        const uint64_t callResult4 = Value_ObjectInterface_ObjectRelease(value20, reinterpret_cast<uintptr_t>(&localState1), value19);
        return;
    }
    const uint64_t value15 = *reinterpret_cast<const uint64_t*>(value1);
    localState1.value1 = value15;
    const uint64_t callResult3 = Value_ObjectInterface_ObjectAddRef(value15, reinterpret_cast<uintptr_t>(&localState1), value10);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg1 + 0x90);
    const uint64_t callResult4 = BSGFxObject_Invoke((value18 + 8), reinterpret_cast<uintptr_t>(DAT_142d132c8), 0, reinterpret_cast<uintptr_t>(&localState1), 1);
    const uint32_t value20 = localState1.value2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x58) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x58) | 0x404);
    if ((static_cast<uint8_t>((value20 >> 6)) & 1) == 0) {
        return;
    }
    const uint64_t value22 = localState1.value3;
    const uint64_t value23 = localState1.value1;
    Value_ObjectInterface_ObjectRelease(value23, reinterpret_cast<uintptr_t>(&localState1), value22);
    return;
}
}   // namespace f4m_140b05de0

// @f4 0x140b05ec0
// ButtonBarMenu::HideButtons   buttonbarmenu.cpp:102
namespace f4m_140b05ed0 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectAddRef(Value* apVal, void* apData) throw();
        void ObjectRelease(Value* apVal, void* apData) throw();
    };
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    void* mValue;
    void* mExtra;

    bool IsManaged() const { return (Type >> 6) & 1; }
    Value(const Value& other)
        : pObjectInterface(0), Type(other.Type), mValue(other.mValue), mExtra(other.mExtra) {
        if (IsManaged()) {
            pObjectInterface = other.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue);
        }
    }
    ~Value() {
        if (IsManaged())
            pObjectInterface->ObjectRelease(this, mValue);
    }
    void SetUndefined() {
        if (IsManaged()) {
            pObjectInterface->ObjectRelease(this, mValue);
            pObjectInterface = 0;
        }
        Type = 0;
    }
    bool operator==(const Value& other) const throw();
};
}
}

class ButtonHintDataWithClone;

template <class T, class Allocator>
class BSTArray {
public:
    void Clear(bool freeMem) throw();
};

class BSGFxObject : public Scaleform::GFx::Value {
public:
    void* unknown20;
    void* unknown28;
    void* unknown30;
    Scaleform::GFx::Value SourceButtons;
    BSTArray<std::unique_ptr<ButtonHintDataWithClone>, BSTArrayHeapAllocator> hints;

    bool Invoke(const char* name, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, unsigned count) throw();
    void ClearElements() throw();
};

struct ButtonHintBar {
    char unused[0xb0];
    Scaleform::GFx::Value SourceButtons;
};

struct MovieHolder {
    void* header;
    BSGFxObject root;
};

struct GameMenuBase {
    char unused[0x58];
    unsigned int flags;
    char unused2[0x34];
    struct MovieHolder* movie;
};

struct ButtonBarMenu : GameMenuBase {
    char unused3[0x50];
    BSGFxObject* spButtonHintDataVector;
    char unused4[0x40];
    bool QueueCollectGarbage;
    void HideButtons(const ButtonHintBar& arSourceButtonBar);
};

// src: PC_PDB_2019 0x140b05ed0
void ButtonBarMenu::HideButtons(const ButtonHintBar& arSourceButtonBar) {
    BSGFxObject* hintObject = spButtonHintDataVector;
    if (hintObject->SourceButtons == arSourceButtonBar.SourceButtons) {
        hintObject->SourceButtons.SetUndefined();
        hintObject->hints.Clear(false);
        hintObject->ClearElements();
        Scaleform::GFx::Value gfxParamsA(*hintObject);
        movie->root.Invoke("SetButtonHintData", 0, &gfxParamsA, 1);
        flags &= 0xfffffbfb;
        QueueCollectGarbage = true;
    }
}
}   // namespace f4m_140b05ed0

// @f4 0x140b05fe0
// ButtonBarMenu::ShouldHandleEvent   buttonbarmenu.cpp:202
namespace f4m_140b05ff0 {
struct A2
{
    uint8_t  m_auGap00[8];
    uint32_t m_uField8;
    uint8_t  m_auGap0c[4];
    uint32_t m_uField10;
};

struct Self
{
    uint8_t m_auGap00[0x48];
    uint8_t m_uFlags48;
};

extern "C" bool IMenu_ShouldHandleEvent(void* self, A2* a2);

bool ButtonBarMenu_ShouldHandleEvent(Self* self, A2* a2)
{
    return (self->m_uFlags48 & 4) > 0
        && (IMenu_ShouldHandleEvent(self, a2)
            || (a2->m_uField8 == 1 && a2->m_uField10 == 1));
}
}   // namespace f4m_140b05ff0

// @f4 0x140b06020
// ButtonBarMenu::ProcessMessage   buttonbarmenu.cpp:118
namespace f4m_140b06030 {
struct Event_140b06030
{
    uint8_t  unk00[0x10];
    uint32_t type; // 0x10
};

struct Object_140b06030;
int IMenu_ProcessMessage(Object_140b06030* object, const Event_140b06030* event);

struct Object_140b06030
{
    int ButtonBarMenu_ProcessMessage(const Event_140b06030* event);

    uint8_t unk00[0x58];
    uint8_t flags; // 0x58
};

int Object_140b06030::ButtonBarMenu_ProcessMessage(const Event_140b06030* event)
{
    switch (event->type)
    {
    case 1:
    case 3:
        return 0;
    case 5:
        if ((flags & 4) > 0)
        {
            IMenu_ProcessMessage(this, event);
        }
        break;
    case 11:
        return IMenu_ProcessMessage(this, event);
    }
    return 2;
}
}   // namespace f4m_140b06030

// @f4 0x140b062b0
// ButtonBarMenu::ProcessEvent   buttonbarmenu.cpp:187
namespace f4m_140b062c0 {
struct Owner_140b062c0;
void ButtonBarMenu_SetButtonHintData(Owner_140b062c0* owner, void* data); // kind 0
void ButtonBarMenu_HideButtons(Owner_140b062c0* owner, void* data); // kind 1


struct Event_140b062c0
{
    void*    data; // 0x00
    uint32_t kind; // 0x08
};

// The owner's event sink, embedded at 0xe0.
struct Sink_140b062c0
{
    int ButtonBarMenu_ProcessEvent(const Event_140b062c0* event);

    Owner_140b062c0* Owner() { return (Owner_140b062c0*)((char*)this - 0xe0); }
};

int Sink_140b062c0::ButtonBarMenu_ProcessEvent(const Event_140b062c0* event)
{
    switch (event->kind)
    {
    case 0:
        ButtonBarMenu_SetButtonHintData(Owner(), event->data);
        break;
    case 1:
        ButtonBarMenu_HideButtons(Owner(), event->data);
        break;
    }
    return 0;
}
}   // namespace f4m_140b062c0

// @f4 0x140b06310
// <lambda_3224a76e65f90c210d0074cd86969e93>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b06320 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3224a76e_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b06320

// @f4 0x140b06390
// <lambda_77af5f3ff79ce4d197b49c000f0d24f9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b063a0 {
struct TrackedObject;
struct ObjectTracker;

// Singleton holding the tracker at 0x200.
struct TrackerOwner
{
    uint8_t pad000[0x200];
    uint8_t tracker[8];  // 0x200
};

extern TrackerOwner* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* tracker, TrackedObject* object, uint32_t value);

// Visitor that hands every object to the global tracker with a fixed value.
struct TrackObjectVisitor
{
    uint32_t value;

    bool lambda_77af5f3f_op_call(TrackedObject* const& object);
};

// Tracks one object (if any); never stops the walk.
bool TrackObjectVisitor::lambda_77af5f3f_op_call(TrackedObject* const& object)
{
    if (object)
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->tracker, object, value);
    return false;
}
}   // namespace f4m_140b063a0

// @f4 0x140b06420
// <lambda_73d131a8095a235f2b91257a5e5f9dcf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b06430 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_73d131a8_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b06430

// @f4 0x140b06470
// <lambda_73d131a8095a235f2b91257a5e5f9dcf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b06480 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_73d131a8(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b06480

// @f4 0x140b064f0
// <lambda_9399ab74ecb21d3c77d35445328e1185>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b06500 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_9399ab74_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b06500

// @f4 0x140b06510
// <lambda_9399ab74ecb21d3c77d35445328e1185>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b06520 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_9399ab74(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b06520

// @f4 0x140b06540
// BSTArray<std::unique_ptr<BSGFxFunctionBase,std::default_delete<BSGFxFunctionBase> >,BSTArrayHeapAllocator>::Add<BSTFunction<ButtonHintDataWithClone> *>   bstarray.inl:629
namespace f4m_140b06550 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140b06550

// @f4 0x140b065a0
// BSTArray<std::unique_ptr<ButtonHintDataWithClone,std::default_delete<ButtonHintDataWithClone> >,BSTArrayHeapAllocator>::Add<ButtonHintDataWithClone *>   bstarray.inl:629
namespace f4m_140b065b0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140b065b0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_2(PointerArray_140b065b0* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140b065b0

// @f4 0x140b06600
// UsesBSGFXFunctionHandler::AddFunction<ButtonHintDataWithClone>   bsgfxfunctionhandler.h:116
namespace f4m_140b06610 {
namespace Scaleform { namespace GFx {
class Value
{
public:
    void* pObjectInterface;
    uint32_t Type;
    void* mValue;
    uint64_t DataAux;
};
class FunctionHandler { public: struct Params; };
} }

class BSFixedStringCS
{
public:
    void* pData;
};

extern char DAT_1438cc980;      // the memory manager
extern unsigned int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, unsigned int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSGFxObject
{
public:
    Scaleform::GFx::Value value;
};

class BSGFxFunctionBase;

class UsesBSGFXFunctionHandler : public BSTArrayHeapAllocator
{
public:
    template <class T>
    void AddFunction(T& arOwner, void (T::*pMemberFunc)(const Scaleform::GFx::FunctionHandler::Params&), const BSFixedStringCS& arFuncName);

    BSTArrayBase base;      // 0x10
};

class BSGFxFunctionBase
{
public:
    BSGFxFunctionBase(UsesBSGFXFunctionHandler& arOwner, const BSFixedStringCS& arFuncName, const Scaleform::GFx::Value& arFlashObject) throw();
    virtual void Call(void* params);

    char pad[0x18];
};

class ButtonHintData : public BSGFxObject, public UsesBSGFXFunctionHandler
{
public:
    char pad[0x78];
};

class ButtonHintDataWithClone : public ButtonHintData
{
public:
    void Dummy(const Scaleform::GFx::FunctionHandler::Params& params);
    ButtonHintData ClonedButton;
};

template <class T>
class BSTFunction : public BSGFxFunctionBase
{
public:
    typedef void (T::*Fn)(const Scaleform::GFx::FunctionHandler::Params&);

    BSTFunction(T* apOwner, Fn aFunc, const BSFixedStringCS& arFuncName)
        : BSGFxFunctionBase(*apOwner, arFuncName, apOwner->value), pFunc(aFunc), pOwner(apOwner)
    {
    }

    virtual void Call(void* params);

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    Fn pFunc;       // 0x20
    T* pOwner;      // 0x30
};

// src: PC_PDB_2019 0x140b06610
template <>
void UsesBSGFXFunctionHandler::AddFunction<ButtonHintDataWithClone>(ButtonHintDataWithClone& arOwner,
    void (ButtonHintDataWithClone::*pMemberFunc)(const Scaleform::GFx::FunctionHandler::Params&),
    const BSFixedStringCS& arFuncName)
{
    BSGFxFunctionBase* pFunc;
    {
        pFunc = new BSTFunction<ButtonHintDataWithClone>(&arOwner, pMemberFunc, arFuncName);
    }
    uint32_t index = base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, 8);
    if (index != 0xffffffff)
    {
        BSGFxFunctionBase** slot = (BSGFxFunctionBase**)data + index;
        if (slot)
            *slot = pFunc;
    }
}
}   // namespace f4m_140b06610

// @f4 0x140b06700
// UsesBSGFXFunctionHandler::AddFunction<ButtonHintDataWithClone>   bsgfxfunctionhandler.h:122
namespace f4m_140b06710 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

// First base of the hint data: 0x20 bytes with its own vtable.
struct HintPrimaryBase140b06710 {
    virtual void Unk00();
    uint8_t unk08[0x18];
};

// Second base of the hint at +0x20; the callback base keeps a pointer to it.
struct HintCallbackTarget140b06710 {
    uint64_t unk00;
};

// src: RTTI
class ButtonHintDataWithClone : public HintPrimaryBase140b06710, public HintCallbackTarget140b06710 {
};

// Shared part of every bound callback; built by its own constructor.
struct FunctionBase140b06710 {
    uint8_t unk08[0x18];
};

void BSGFxFunctionBase_ctor(void* function, HintCallbackTarget140b06710* target, void* arg1, void* arg2);

// A member function of an object, called back later.  src: RTTI (class key)
template <class T>
class BSTFunction : public FunctionBase140b06710 {
public:
    typedef void (T::*Method)();

    BSTFunction(T* object, Method method) : method(method), object(object) {}
    virtual void Invoke();

    Method method;
    T* object;
};

typedef BSTFunction<ButtonHintDataWithClone> HintFunction140b06710;

// Builds the shared part with its constructor, then the bound method on top of it.
inline HintFunction140b06710* ConstructHintFunction140b06710(void* memory, ButtonHintDataWithClone* hint, HintFunction140b06710::Method method, void* arg1, void* arg2)
{
    BSGFxFunctionBase_ctor(memory, hint, arg1, arg2);
    return new (memory) HintFunction140b06710(hint, method);
}

// Array of the hint's bound callbacks.
struct HintFunctionArray140b06710 : BSTArrayHeapAllocator, BSTArrayBase {
    // Appends one callback pointer.
    void PushBack(HintFunction140b06710* function)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(HintFunction140b06710*));
        if (index != 0xFFFFFFFF)
            new (static_cast<HintFunction140b06710**>(data) + index) HintFunction140b06710*(function);
    }

    void UsesBSGFXFunctionHandler_AddFunction(ButtonHintDataWithClone* hint, HintFunction140b06710::Method method, void* arg1, void* arg2);
};

// Binds a method of the hint into a new callback and appends it to the array (a null entry when allocation fails).
void HintFunctionArray140b06710::UsesBSGFXFunctionHandler_AddFunction(ButtonHintDataWithClone* hint, HintFunction140b06710::Method method, void* arg1, void* arg2)
{
    void* memory = MemoryManager_Allocate(GetMemoryManager(), sizeof(HintFunction140b06710), 0, false);
    HintFunction140b06710* function = memory ? ConstructHintFunction140b06710(memory, hint, method, arg1, arg2) : 0;
    PushBack(function);
}
}   // namespace f4m_140b06710

// @f4 0x140b068a0
// Find<BSTEventSink<ButtonBarMenuUpdateEvent> *,ArrayEqualFunctor<BSTEventSink<ButtonBarMenuUpdateEvent> *,BSTEventSink<ButtonBarMenuUpdateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ButtonBarMenuUpdat   bstarrayalg.h:197
namespace f4m_140b068b0 {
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
}   // namespace f4m_140b068b0

// @f4 0x140b068f0
// Find<BSTEventSink<ButtonBarMenuUpdateEvent> *,BSTArrayHeapAllocator,BSTEventSink<ButtonBarMenuUpdateEvent> *>   bstarrayalg.h:220
namespace f4m_140b06900 {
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
}   // namespace f4m_140b06900

// @f4 0x140b06940
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140b06950 {
struct GlobalEventRegistry;
struct ButtonBarMenuUpdateEventSource
{
    ButtonBarMenuUpdateEventSource* BSTGlobalEvent_EventSource_ctor(GlobalEventRegistry* registry);
};

extern ButtonBarMenuUpdateEventSource* DAT_145a67030;
extern ButtonBarMenuUpdateEventSource DAT_145a67040;

void BSTSingletonSDM_InitSDM(GlobalEventRegistry* registry)
{
    if (!DAT_145a67030)
        DAT_145a67030 = DAT_145a67040.BSTGlobalEvent_EventSource_ctor(registry);
}
}   // namespace f4m_140b06950

// @f4 0x140b06970
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent> > > >::InitSDM<BSTGlobalEvent   bstsingleton.h:111
namespace f4m_140b06980 {
extern unsigned char DAT_145a67040[];
extern void* DAT_145a67030;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM(void* apArg1)
{
    if (DAT_145a67030 == 0)
    {
        DAT_145a67030 = BSTGlobalEvent_EventSource_ctor(DAT_145a67040, apArg1);
    }
}
}   // namespace f4m_140b06980

// @f4 0x140b069a0
// IsInArray<BSTEventSink<ButtonBarMenuUpdateEvent> *,ArrayEqualFunctor<BSTEventSink<ButtonBarMenuUpdateEvent> *,BSTEventSink<ButtonBarMenuUpdateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ButtonBarMenu   bstarrayalg.h:305
namespace f4m_140b069b0 {
struct BSTEventSinkButtonBarMenuUpdateEvent;  // BSTEventSink<ButtonBarMenuUpdateEvent>

// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkButtonBarMenuUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ButtonBarMenuUpdateEvent>*, BSTEventSink<ButtonBarMenuUpdateEvent>*>: tells whether two items are the same.
struct BSTEventSinkButtonBarMenuUpdateEventEqualFunctor {
    bool operator()(const BSTEventSinkButtonBarMenuUpdateEvent* a, const BSTEventSinkButtonBarMenuUpdateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkButtonBarMenuUpdateEventPtrArray& array, BSTEventSinkButtonBarMenuUpdateEvent*& key, BSTEventSinkButtonBarMenuUpdateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkButtonBarMenuUpdateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b069b0

// @f4 0x140b06a00
// IsInArray<BSTEventSink<ButtonBarMenuUpdateEvent> *,BSTArrayHeapAllocator,BSTEventSink<ButtonBarMenuUpdateEvent> *>   bstarrayalg.h:310
namespace f4m_140b06a10 {
struct BSTEventSinkButtonBarMenuUpdateEvent;  // BSTEventSink<ButtonBarMenuUpdateEvent>

// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkButtonBarMenuUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkButtonBarMenuUpdateEventPtrArray& array, BSTEventSinkButtonBarMenuUpdateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkButtonBarMenuUpdateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b06a10

// @f4 0x140b06a60
// BSTGlobalEvent::Notify<BSTValueRequestEvent<SaveLoadMessageStringEvent> >   bstglobalevent.h:86
namespace f4m_140b06a70 {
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

extern Owner* DAT_145a64360;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a649b0;
Owner* BSTGlobalEvent_EventSource_ctor_2(Pool* pool, Part* part);
void BSTEventSource_Notify_2(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify(Item* item)
{
    if (!DAT_145a64360)
        DAT_145a64360 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a649b0, &DAT_1458cec18->part);
    BSTEventSource_Notify_2(&DAT_145a64360->part, item);
}
}   // namespace f4m_140b06a70

// @f4 0x140b06ab0
// BSTGlobalEvent::Notify<ButtonBarMenuUpdateEvent>   bstglobalevent.h:86
namespace f4m_140b06ac0 {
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

extern Owner* DAT_145a67030;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a67040;
Owner* BSTGlobalEvent_EventSource_ctor(Pool* pool, Part* part);
void BSTEventSource_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_2(Item* item)
{
    if (!DAT_145a67030)
        DAT_145a67030 = BSTGlobalEvent_EventSource_ctor(&DAT_145a67040, &DAT_1458cec18->part);
    BSTEventSource_Notify(&DAT_145a67030->part, item);
}
}   // namespace f4m_140b06ac0

// @f4 0x140b06b00
// BSTGlobalEvent::RegisterSink<ButtonBarMenuUpdateEvent>   bstglobalevent.h:58
namespace f4m_140b06b10 {
struct BSTEventSink;

struct BSTEventSource {
    void RegisterSink(BSTEventSink* sink);
};

struct EventHolder {
    uint8_t header[0x10];
    BSTEventSource source;
};

extern EventHolder* DAT_145a67030;
extern EventHolder DAT_145a67040;
// The object whose member at +0x10 is handed to the holder when it is first created.
struct HolderOwner {
    uint8_t header[0x10];
    uint8_t member;
};

extern HolderOwner* DAT_1458cec18;

EventHolder* BSTGlobalEvent_EventSource_ctor(EventHolder* holder, void* arg);

void BSTGlobalEvent_RegisterSink(BSTEventSink* sink)
{
    if (!DAT_145a67030) {
        DAT_145a67030 = BSTGlobalEvent_EventSource_ctor(&DAT_145a67040, &DAT_1458cec18->member);
    }
    DAT_145a67030->source.RegisterSink(sink);
}
}   // namespace f4m_140b06b10

// @f4 0x140b06cc0
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,BSGFxShaderFXTarget,char const [36]>   bsgfxobject.h:91
namespace f4m_140b06cd0 {
struct Object {
    virtual void* Destroy(unsigned int flags);
};

Object* BSGFxShaderFXTarget_ctor(void* memory, void* source, void* argument);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void BSGFxObject_make_unique_ptr_3(Object** slot, char* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    Object* created;
    if (memory) {
        if (source)
            source += 8;
        created = BSGFxShaderFXTarget_ctor(memory, source, argument);
    } else {
        created = 0;
    }
    void* self = &slot;
    if (slot != self) {
        if (created != *slot) {
            if (*slot)
                (*slot)->Destroy(1);
            *slot = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace f4m_140b06cd0

// @f4 0x140b06f00
// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b06f10 {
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
}   // namespace f4m_140b06f10

// @f4 0x140b06f20
// BSTArray<std::unique_ptr<ButtonHintDataWithClone,std::default_delete<ButtonHintDataWithClone> >,BSTArrayHeapAllocator>::BSTArray<std::unique_ptr<ButtonHintDataWithClone,std::default_delete<ButtonHintD   bstarray.inl:43
namespace f4m_140b06f30 {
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
}   // namespace f4m_140b06f30

// @f4 0x140b06fa0
// BSTEventSource<ButtonBarMenuUpdateEvent>::BSTEventSource<ButtonBarMenuUpdateEvent>   bstevent.h:126
namespace f4m_140b06fb0 {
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
struct LockedLists140B06FB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140B06FB0();
};

// Starts unlocked with empty lists.
LockedLists140B06FB0::LockedLists140B06FB0() : flag(false)
{
}
}   // namespace f4m_140b06fb0

// @f4 0x140b07010
// BSTFunction<ButtonHintDataWithClone>::BSTFunction<ButtonHintDataWithClone>   bsgfxfunctionhandler.h:88
namespace f4m_140b07020 {
extern uint8_t DAT_142d1ae68[];
void BSGFxFunctionBase_ctor(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t *
BSTFunction_ctor(uint64_t *argument1,int64_t argument2,uint64_t *argument3,uint64_t argument4,
             uint64_t argument5)

{
  int64_t value1;
  
  value1 = argument2;
  if (argument2 != 0) {
    value1 = argument2 + 0x20;
  }
  BSGFxFunctionBase_ctor((uint64_t)(argument1),(uint64_t)(value1),(uint64_t)(argument4),(uint64_t)(argument5));
  *argument1 = (uint64_t)DAT_142d1ae68;
  argument1[4] = *argument3;
  argument1[5] = argument3[1];
  argument1[6] = argument2;
  return argument1;
}
}   // namespace f4m_140b07020

// @f4 0x140b07080
// BSTOptional<SaveLoadMessageStringData>::BSTOptional<SaveLoadMessageStringData>   bstoptional.h:142
namespace f4m_140b07090 {
// Copy helpers for the two interned name handles the record carries.
// src: reasoned name
extern "C" void BSFixedStringCS_ctor_3(void* destination, const void* source);
extern "C" void BSFixedString_ctor(void* destination, const void* source);

// A cached pair of interned engine names, guarded by a validity flag.
// src: reasoned name
struct NameRecord
{
    uint8_t m_auFirst[8];   // 0x00
    uint8_t m_auSecond[8];  // 0x08
    bool m_bValid;          // 0x10
};

// src: reasoned name — copies the names of a valid record into an empty one.
NameRecord* BSTOptional_ctor(NameRecord* self, const NameRecord* other)
{
    self->m_bValid = false;

    if (other->m_bValid)
    {
        BSFixedStringCS_ctor_3(self->m_auFirst, other->m_auFirst);
        BSFixedString_ctor(self->m_auSecond, other->m_auSecond);
        self->m_bValid = true;
    }

    return self;
}
}   // namespace f4m_140b07090

// @f4 0x140b07130
// BSTValueEventSink<SaveLoadMessageStringEvent>::BSTValueEventSink<SaveLoadMessageStringEvent>   bstvalueevent.h:192
namespace f4m_140b07140 {
// vtable of BSTValueEventSink<SaveLoadMessageStringEvent> (src: RTTI)
extern const void* const DAT_142d1abb0[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140b07140 {
    const void* const* vtable;
    SinkVtableSlot140b07140() : vtable(DAT_142d1abb0) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140b07140 {
    bool value;
    SinkFlag140b07140() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140b07140 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140b07140() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<SaveLoadMessageStringEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_SaveLoadMessageStringEvent {
public: // members
    BSTValueEventSink_SaveLoadMessageStringEvent();

    SinkVtableSlot140b07140 vtable;
    uint8_t value[16];
    SinkFlag140b07140 hasValue;
    uint8_t pad19[7];
    SinkFlag140b07140 pending;
    uint8_t pad21[7];
    SinkLock140b07140 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a64380;
extern char* DAT_145a64360;
extern uint8_t DAT_145a64b70[];
extern uint8_t DAT_145a649b0[];
extern char* DAT_1458cec18;
char* BSTGlobalEvent_EventSource_ctor_3(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_RegisterSink_2(void* source, BSTValueEventSink_SaveLoadMessageStringEvent* sink);
void BSTEventSource_Notify_2(void* source, BSTValueEventSink_SaveLoadMessageStringEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<SaveLoadMessageStringEvent> (registers with the value event source)
BSTValueEventSink_SaveLoadMessageStringEvent::BSTValueEventSink_SaveLoadMessageStringEvent()
{
    char* source = DAT_145a64380;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_3(DAT_145a64b70, DAT_1458cec18 + 0x10);
        DAT_145a64380 = source;
    }
    BSTEventSource_RegisterSink_2(source + 0x10, this);
    BSTValueEventSink_SaveLoadMessageStringEvent* self = this;
    char* requests = DAT_145a64360;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_2(DAT_145a649b0, DAT_1458cec18 + 0x10);
        DAT_145a64360 = requests;
    }
    BSTEventSource_Notify_2(requests + 0x10, &self);
}
}   // namespace f4m_140b07140

// @f4 0x140b072a0
// TMenuFactory<ButtonBarMenu,&g_pButtonBarMenuNameA>::TMenuFactory<ButtonBarMenu,&g_pButtonBarMenuNameA>   tmenufactory.h:39
namespace f4m_140b072b0 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the ButtonBarMenu creator with the UI, creating the UI on first use.  src: STRING "ButtonBarMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "ButtonBarMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_140b072b0

// @f4 0x140b07370
// BSTValueEventSink<SaveLoadMessageStringEvent>::BSTEventValueData::BSTEventValueData
namespace f4m_140b07380 {
extern "C" void BSFixedStringCS_ctor_3(void* self);
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct BSFixedString_140b07380 {
    void* unk00;
};

struct Obj_140b07380 {
    uint8_t unk00[8];
    BSFixedString_140b07380 str;
    uint8_t hasStr;
    uint8_t unk11[7];
    uint8_t flag18;
};

extern "C" Obj_140b07380* BSTValueEventSink_BSTEventValueData_ctor(Obj_140b07380* self, Obj_140b07380* other)
{
    self->hasStr = 0;
    if (other->hasStr != 0) {
        BSFixedStringCS_ctor_3(self);
        BSFixedString_ctor(&self->str, &other->str);
        self->hasStr = 1;
    }
    self->flag18 = other->flag18;
    return self;
}
}   // namespace f4m_140b07380

// @f4 0x140b073f0
// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b07400 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140b07400

// @f4 0x140b07430
// BSTArray<std::unique_ptr<ButtonHintDataWithClone,std::default_delete<ButtonHintDataWithClone> >,BSTArrayHeapAllocator>::~BSTArray<std::unique_ptr<ButtonHintDataWithClone,std::default_delete<ButtonHint   bstarray.inl:155
namespace f4m_140b07440 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_2(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_140b07440

// @f4 0x140b074b0
// BSTEventSink<SaveLoadMessageStringEvent>::~BSTEventSink<SaveLoadMessageStringEvent>   bstevent.h:109
namespace f4m_140b074c0 {
// Object whose vtable is installed here (src: RTTI BSTEventSink<SaveLoadMessageStringEvent>).
struct BSTEventSink_SaveLoadMessageStringEvent {
    const void* const* vtable;
};

// vtable of BSTEventSink<SaveLoadMessageStringEvent> (src: RTTI .?AV?$BSTEventSink@VSaveLoadMessageStringEvent@@@@)
extern const void* const DAT_142d1ab98[];

// src: RTTI (constructor of BSTEventSink<SaveLoadMessageStringEvent> with nothing to do but install its vtable)
void ConstructBSTEventSink_SaveLoadMessageStringEvent(BSTEventSink_SaveLoadMessageStringEvent* object)
{
    object->vtable = DAT_142d1ab98;
}
}   // namespace f4m_140b074c0

// @f4 0x140b074c0
// BSTEventSource<ButtonBarMenuUpdateEvent>::~BSTEventSource<ButtonBarMenuUpdateEvent>
namespace f4m_140b074d0 {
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
}   // namespace f4m_140b074d0

// @f4 0x140b07600
// BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>::~EventSource<ButtonBarMenuUpdateEvent>
namespace f4m_140b07610 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a67030;

struct EventSource140b07610 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140b07610::BSTGlobalEvent_EventSource_dtor()
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a67030 = NULL;
}
}   // namespace f4m_140b07610

// @f4 0x140b07630
// std::unique_ptr<ButtonHintDataVector,std::default_delete<ButtonHintDataVector> >::~unique_ptr<ButtonHintDataVector,std::default_delete<ButtonHintDataVector> >   memory:1398
namespace f4m_140b07640 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void ButtonHintDataVector_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_unique_ptr_dtor(void* apArg1)
{
    void* arg1 = *(void**)apArg1;
    if (arg1 != 0)
    {
        ButtonHintDataVector_dtor(arg1);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, arg1, 0);
    }
}
}   // namespace f4m_140b07640

// @f4 0x140b07680
// std::unique_ptr<ButtonHintDataWithClone,std::default_delete<ButtonHintDataWithClone> >::~unique_ptr<ButtonHintDataWithClone,std::default_delete<ButtonHintDataWithClone> >   memory:1398
namespace f4m_140b07690 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void ButtonHintData_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void std_unique_ptr_dtor_2(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        ButtonHintData_dtor((value1 + 0x98));
        ButtonHintData_dtor(value1);
        int value4 = DAT_1438cce00;
        if (value4 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value1, false);
    }
}
}   // namespace f4m_140b07690

// @f4 0x140b076e0
// BSTValueEventSink<SaveLoadMessageStringEvent>::BSTEventValueData::~BSTEventValueData
namespace f4m_140b076f0 {
class BSFixedString
{
public:
	~BSFixedString();
	void* pData;
};
void BSFixedStringCS_dtor(void* apThis);

void BSTValueEventSink_BSTEventValueData_dtor(char* apThis)
{
	if (*reinterpret_cast<bool*>(apThis + 0x10))
	{
		reinterpret_cast<BSFixedString*>(apThis + 8)->~BSFixedString();
		BSFixedStringCS_dtor(apThis);
		*reinterpret_cast<bool*>(apThis + 0x10) = false;
	}
}
}   // namespace f4m_140b076f0

// @f4 0x140b07710
// ButtonHintDataVector::~ButtonHintDataVector
namespace f4m_140b07720 {
uint64_t BSTArray_Clear(uint64_t, uint8_t);
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
uint64_t BSTArray_dtor_3(uint64_t);
uint64_t Value_ObjectInterface_ObjectRelease(uint64_t, uint64_t, uint64_t);

void ButtonHintDataVector_dtor(uint64_t arg1)
{
    BSTArray_Clear((arg1 + 0x58), 1);
    BSTArrayBase_dtor(arg1 + 0x68);
    BSTArrayHeapAllocator_dtor(arg1 + 0x58);
    const uint32_t value471 = *reinterpret_cast<const uint32_t*>(arg1 + 0x40);
    if (!((static_cast<uint8_t>((value471 >> 6)) & 1) == 0)) {
        const uint64_t value591 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
        Value_ObjectInterface_ObjectRelease(value631, arg1 + 0x38, value591);
        *reinterpret_cast<uint64_t*>(arg1 + 0x38) = static_cast<uint64_t>(0);
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = 0;
    BSTArray_dtor_3(arg1 + 0x20);
    const uint32_t value921 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    if (!((static_cast<uint8_t>((value921 >> 6)) & 1) == 0)) {
        const uint64_t value1021 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint64_t value1061 = *reinterpret_cast<const uint64_t*>(arg1);
        Value_ObjectInterface_ObjectRelease(value1061, arg1, value1021);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
}
}   // namespace f4m_140b07720

// @f4 0x140b077a0
// ButtonHintDataWithClone::~ButtonHintDataWithClone
namespace f4m_140b077b0 {
// ButtonHintDataWithClone_dtor: runs ButtonHintData_dtor on its part at +0x98, then ButtonHintData_dtor on itself.
// src: reasoned (name unknown)
struct Inner_140b077b0 {
    uint64_t unk00;  // 00

    void ButtonHintData_dtor();
};

struct Object_140b077b0 {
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
    Inner_140b077b0 part;  // 98

    void ButtonHintData_dtor();
    void ButtonHintDataWithClone_dtor();
};

void Object_140b077b0::ButtonHintDataWithClone_dtor()
{
    part.ButtonHintData_dtor();
    ButtonHintData_dtor();
}
}   // namespace f4m_140b077b0

// @f4 0x140b077d0
// BSTOptional<SaveLoadMessageStringData>::operator=   bstoptional.h:200
namespace f4m_140b077e0 {
void BSFixedString_dtor(char*);
void BSFixedStringCS_dtor(char*);
void BSFixedStringCS_ctor_3();
void BSFixedString_ctor(char*, char*);
void BSFixedStringCS_op_assign();
void BSFixedString_op_assign(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTOptional_op_assign(char* arg0, char* arg1)
{
    if (arg1 != arg0) {
        uint8_t value1 = *reinterpret_cast<uint8_t*>((arg1 + 0x10));
        if (value1 != 0) {
            uint8_t value5 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
            if (value5 != 0) {
                BSFixedStringCS_op_assign();
                BSFixedString_op_assign((arg0 + 0x8), (arg1 + 0x8));
                return arg0;
            }
            BSFixedStringCS_ctor_3();
            BSFixedString_ctor((arg0 + 0x8), (arg1 + 0x8));
            *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 1;
            return arg0;
        }
        uint8_t value2 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
        if (value2 != 0) {
            BSFixedString_dtor((arg0 + 0x8));
            BSFixedStringCS_dtor(arg0);
            *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
        }
        return arg0;
    }
    return arg0;
}
}   // namespace f4m_140b077e0

// @f4 0x140b07860
// std::unique_ptr<ButtonHintDataVector,std::default_delete<ButtonHintDataVector> >::operator=   memory:1381
namespace f4m_140b07870 {
void std_unique_ptr_reset(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* std_unique_ptr_op_assign(char* arg0, char* arg1)
{
    if (arg0 != arg1) {
        char* value1 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(arg1) = 0;
        std_unique_ptr_reset(arg0, value1);
    }
    return arg0;
}
}   // namespace f4m_140b07870

// @f4 0x140b07ac0
// std::default_delete<ButtonHintDataVector>::operator()   memory:1149
namespace f4m_140b07ad0 {
struct OwnedObject;

// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
void ButtonHintDataVector_dtor(OwnedObject*);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void std_default_delete_op_call(void* unused, void* object)
{
    if (object == nullptr)
        return;

    ButtonHintDataVector_dtor((OwnedObject*)object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_140b07ad0

// @f4 0x140b07b10
// std::default_delete<ButtonHintDataWithClone>::operator()   memory:1149
namespace f4m_140b07b20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void ButtonHintData_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void std_default_delete_op_call_2(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        ButtonHintData_dtor((arg1 + 0x98));
        ButtonHintData_dtor(arg1);
        int value3 = DAT_1438cce00;
        if (value3 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(arg1, false);
    }
}
}   // namespace f4m_140b07b20

// @f4 0x140b07b80
// BSTEventSink<ButtonBarMenuUpdateEvent>::`scalar deleting destructor'
namespace f4m_140b07b90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ButtonBarMenuUpdateEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VButtonBarMenuUpdateEvent@@@@)
template <>
class BSTEventSink<ButtonBarMenuUpdateEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ButtonBarMenuUpdateEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ButtonBarMenuUpdateEvent>* object, unsigned int flags)
{
    object->BSTEventSink<ButtonBarMenuUpdateEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b07b90

// @f4 0x140b07bd0
// BSTEventSink<SaveLoadMessageStringEvent>::`scalar deleting destructor'
namespace f4m_140b07be0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class SaveLoadMessageStringEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VSaveLoadMessageStringEvent@@@@)
template <>
class BSTEventSink<SaveLoadMessageStringEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<SaveLoadMessageStringEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<SaveLoadMessageStringEvent>* object, unsigned int flags)
{
    object->BSTEventSink<SaveLoadMessageStringEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b07be0

// @f4 0x140b07c20
// BSTFunction<ButtonHintDataWithClone>::`scalar deleting destructor'
namespace f4m_140b07c30 {
extern const void* const DAT_142d1ae68[];
void BSGFxFunctionBase_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTFunctionOfButtonHintDataWithClone; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTFunctionOfButtonHintDataWithClone(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d1ae68;
    BSGFxFunctionBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140b07c30

// @f4 0x140b07d30
// BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>::`scalar deleting destructor'
namespace f4m_140b07d40 {
extern void* DAT_145a67030;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfButtonBarMenuUpdateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfButtonBarMenuUpdateEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a67030 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140b07d40

// @f4 0x140b07da0
// std::unique_ptr<ButtonHintDataWithClone,std::default_delete<ButtonHintDataWithClone> >::`scalar deleting destructor'
namespace f4m_140b07db0 {
struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state) throw();  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned) throw();

	static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;  // the MemoryManager singleton
extern int32_t DAT_1438cce00;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
	return DAT_1438cc980;
}

struct PartList
{
	~PartList() { ButtonHintData_dtor(); }

	void ButtonHintData_dtor() throw();  // release

	uint8_t storage[0x98];
};

struct PartSet
{
	static void operator delete(void* a_block) { MemoryManager::GetSingleton().Deallocate(a_block, false); }

	PartList first;   // 00
	PartList second;  // 98
};

// src: reasoned - scalar deleting destructor: frees the owned part set, then itself when bit 0 of a_flags is set.
struct PartSetOwner
{
	~PartSetOwner() { delete parts; }

	PartSetOwner* std_unique_ptr_scalar_deleting_destructor(uint32_t a_flags);

	PartSet* parts;  // 00
};

PartSetOwner* PartSetOwner::std_unique_ptr_scalar_deleting_destructor(uint32_t a_flags)
{
	this->~PartSetOwner();
	if (a_flags & 1)
		MemoryManager::GetSingleton().Deallocate(this, false);
	return this;
}
}   // namespace f4m_140b07db0

// @f4 0x140b07e50
// ButtonBarMenu::`scalar deleting destructor'
namespace f4m_140b07e60 {
extern "C" void ButtonBarMenu_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *ButtonBarMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::ButtonBarMenu_scalar_deleting_destructor(unsigned int flag)
{
    ButtonBarMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140b07e60

// @f4 0x140b07e90
// ButtonHintDataVector::`scalar deleting destructor'
namespace f4m_140b07ea0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void ButtonHintDataVector_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ButtonHintDataVector_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ButtonHintDataVector_dtor(apArg1, apArg2);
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
}   // namespace f4m_140b07ea0

// @f4 0x140b07ef0
// ButtonHintDataWithClone::`scalar deleting destructor'
namespace f4m_140b07f00 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member98
{
	char data[0x8];
};

struct Object
{
	char pad00[0x98];
	Member98 k98;
};
void ButtonHintData_dtor(void* apThis);

Object* ButtonHintDataWithClone_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	ButtonHintData_dtor(&apThis->k98);
	ButtonHintData_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140b07f00

// @f4 0x140b07f60
// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b07f70 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140b07f70

// @f4 0x140b07fc0
// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b07fd0 {
struct BSTEventSinkButtonBarMenuUpdateEvent;  // BSTEventSink<ButtonBarMenuUpdateEvent>

// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkButtonBarMenuUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkButtonBarMenuUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkButtonBarMenuUpdateEvent*));
}
}   // namespace f4m_140b07fd0

// @f4 0x140b08000
// BSTArray<std::unique_ptr<ButtonHintDataWithClone,std::default_delete<ButtonHintDataWithClone> >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b08010 {
struct Std_unique_ptrButtonHintDataWithClone;  // std::unique_ptr<ButtonHintDataWithClone>

// BSTArray<std::unique_ptr<ButtonHintDataWithClone>, BSTArrayHeapAllocator>
struct Std_unique_ptrButtonHintDataWithCloneArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Std_unique_ptrButtonHintDataWithCloneArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(std::unique_ptr<ButtonHintDataWithClone>) */);
}
}   // namespace f4m_140b08010

// @f4 0x140b08050
// BSTFunction<ButtonHintDataWithClone>::CallFlashFunction   bsgfxfunctionhandler.h:98
namespace f4m_140b08060 {
struct VirtualTable_140b08060
{
    void* unk00;   
    void* unk08;   
    void* unk10;   
    void* unk18;   
    void* unk20;   
    int32_t unk28;   
    void* unk30;   
};

void BSTFunction_CallFlashFunction(void* self)
{
    VirtualTable_140b08060* vtable = static_cast<VirtualTable_140b08060*>(self);
    void (*func)(void*) = static_cast<void (*)(void*)>(vtable->unk20);
    func(static_cast<char*>(vtable->unk30) + vtable->unk28);
}
}   // namespace f4m_140b08060

// @f4 0x140b08060
// IMenu::CheckFlags   imenu.h:84
namespace f4m_140b08070 {
// The object whose mask word sits at 0x58.
struct UnkMaskHolder
{
    uint64_t unk000; // 000
    uint64_t unk008; // 008
    uint64_t unk010; // 010
    uint64_t unk018; // 018
    uint64_t unk020; // 020
    uint64_t unk028; // 028
    uint64_t unk030; // 030
    uint64_t unk038; // 038
    uint64_t unk040; // 040
    uint64_t unk048; // 048
    uint64_t unk050; // 050

    uint32_t unk058; // 058
};

// Whether any of the given bits is set in the object's mask word.
bool IMenu_CheckFlags(UnkMaskHolder* holder, uint32_t mask)
{
    return (holder->unk058 & mask) > 0;
}
}   // namespace f4m_140b08070

// @f4 0x140b08070
// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b08080 {
struct BSTEventSinkButtonBarMenuUpdateEvent;  // BSTEventSink<ButtonBarMenuUpdateEvent>

// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkButtonBarMenuUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkButtonBarMenuUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b08080

// @f4 0x140b080a0
// BSTArray<std::unique_ptr<ButtonHintDataWithClone,std::default_delete<ButtonHintDataWithClone> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b080b0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void ButtonHintData_dtor(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_Clear(int64_t *argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  int64_t *value3;
  
  value3 = (int64_t *)*argument1;
  if (value3 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *value3;
        if (value1 != 0) {
          ButtonHintData_dtor((uint64_t)(value1 + 0x98));
          ButtonHintData_dtor((uint64_t)(value1));
          if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
          }
          MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
        }
        value3 = value3 + 1;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_140b080b0

// @f4 0x140b082f0
// BSTArray<std::unique_ptr<ButtonHintDataWithClone,std::default_delete<ButtonHintDataWithClone> >,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b08300 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void*, int*);
extern "C" void ButtonHintData_dtor(void* object);

void MemoryManager_Deallocate(void*, void*, bool);

struct Object_140b08300
{
    uint64_t unk00;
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
};

struct Container_140b08300
{
    Object_140b08300** objects;
};

void BSTArray_DestructItems(Container_140b08300* container, uint32_t index, uint32_t count)
{
    Object_140b08300** slot = &container->objects[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        Object_140b08300* object = *slot;
        if (object != 0)
        {
            ButtonHintData_dtor(&object->unk98);
            ButtonHintData_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, object, false);
        }
        ++slot;
    }
}
}   // namespace f4m_140b08300

// @f4 0x140b083b0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140b083c0 {
// BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent();
};

extern BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent* g_145a67030;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceButtonBarMenuUpdateEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceButtonBarMenuUpdateEventSDM::KillSDM()
{
    if (g_145a67030) {
        g_145a67030->~BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent();
        g_145a67030 = nullptr;
    }
}
}   // namespace f4m_140b083c0

// @f4 0x140b083e0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140b083f0 {
// BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent();
};

extern BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent* g_145a67030;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>>>>
struct BSTGlobalEvent_EventSourceButtonBarMenuUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceButtonBarMenuUpdateEventSDMBase::KillSDM()
{
    if (g_145a67030) {
        g_145a67030->~BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent();
        g_145a67030 = nullptr;
    }
}
}   // namespace f4m_140b083f0

// @f4 0x140b08410
// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140b08420 {
struct BSTEventSinkButtonBarMenuUpdateEvent;  // BSTEventSink<ButtonBarMenuUpdateEvent>

// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkButtonBarMenuUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkButtonBarMenuUpdateEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkButtonBarMenuUpdateEvent*));
}
}   // namespace f4m_140b08420

// @f4 0x140b08440
// BSTEventSource<BSTValueRequestEvent<SaveLoadMessageStringEvent> >::Notify   bstevent.h:207
namespace f4m_140b08450 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b08450Functor {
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
        Unknown140b08450Functor functor;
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

class UnknownEvent140b08450;
class Unknown140b08450;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140b08450 {
public:
    virtual ~UnknownSink140b08450();
    virtual int ProcessEvent(const UnknownEvent140b08450* event, Unknown140b08450* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140b08450 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140b08450*> sinks;
    BSTArray<UnknownSink140b08450*> pendingRegisters;
    BSTArray<UnknownSink140b08450*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140b08450* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140b08450::BSTEventSource_Notify_2(const UnknownEvent140b08450* event)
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
}   // namespace f4m_140b08450

// @f4 0x140b08740
// BSTEventSource<ButtonBarMenuUpdateEvent>::Notify   bstevent.h:207
namespace f4m_140b08750 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b08750Functor {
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
        Unknown140b08750Functor functor;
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

class UnknownEvent140b08750;
class Unknown140b08750;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140b08750 {
public:
    virtual ~UnknownSink140b08750();
    virtual int ProcessEvent(const UnknownEvent140b08750* event, Unknown140b08750* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140b08750 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140b08750*> sinks;
    BSTArray<UnknownSink140b08750*> pendingRegisters;
    BSTArray<UnknownSink140b08750*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140b08750* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140b08750::BSTEventSource_Notify(const UnknownEvent140b08750* event)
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
}   // namespace f4m_140b08750

// @f4 0x140b08a40
// IMenu::OnButtonEventRelease   imenu.h:122
namespace f4m_140b08a50 {
class ButtonBarMenu;

bool IMenu_OnButtonEventRelease(const ButtonBarMenu*)
{
    return false;
}
}   // namespace f4m_140b08a50

// @f4 0x140b08ac0
// IMenu::PreDisplay   imenu.h:77
namespace f4m_140b08ad0 {
class ButtonBarMenu;

// src: RTTI (slot 5 of ButtonBarMenu's vtable, shared with 36 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void IMenu_PreDisplay(ButtonBarMenu* object)
{
}
}   // namespace f4m_140b08ad0

// @f4 0x140b08ad0
// BSTValueEventSink<SaveLoadMessageStringEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140b08ae0 {
void BSTValueEventSink_OnEventReceived();

int BSTValueEventSink_ProcessEvent()
{
    BSTValueEventSink_OnEventReceived();
    return 0;
}
}   // namespace f4m_140b08ae0

// @f4 0x140b08ae0
// BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140b08af0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a67030;
void BSTEventSource_UnregisterSink(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_ProcessEvent(void* source, void*, void* target) {
    BSTEventSource_UnregisterSink(target, source);
    if (DAT_145a67030) {
        DAT_145a67030->Destroy(false);
        DAT_145a67030 = nullptr;
    }
    return 0;
}
}   // namespace f4m_140b08af0

// @f4 0x140b08c10
// BSTEventSource<ButtonBarMenuUpdateEvent>::RegisterSink   bstevent.h:131
namespace f4m_140b08c20 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::RegisterSink  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b08c20

// @f4 0x140b08dc0
// BSTEventSource<SaveLoadMessageStringEvent>::RegisterSink   bstevent.h:131
namespace f4m_140b08dd0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_2(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_140b08dd0

// @f4 0x140b08f70
// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140b08f80 {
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
}   // namespace f4m_140b08f80

// @f4 0x140b09000
// Scaleform::GFx::Value::SetUndefined   gfx_player.h:944
namespace f4m_140b09010 {
extern "C" void Value_ObjectInterface_ObjectRelease(void* ptr, void* self, void* arg);

struct FUN_140b09010_Struct {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

extern "C" void GFx_Value_SetUndefined(FUN_140b09010_Struct* self)
{
    uint32_t bits = self->unk08;
    uint8_t shifted = static_cast<uint8_t>(bits >> 6);
    if ((shifted & 1) != 0) {
        void* ptr = self->unk00;
        void* arg = self->unk10;
        Value_ObjectInterface_ObjectRelease(ptr, self, arg);
        self->unk00 = nullptr;
        self->unk08 = 0;
    } else {
        self->unk08 = 0;
    }
}
}   // namespace f4m_140b09010

// @f4 0x140b09040
// BSTEventSource<ButtonBarMenuUpdateEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140b09050 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_2(BSTEventSink* sink) {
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
}   // namespace f4m_140b09050

// @f4 0x140b091e0
// BSTEventSource<SaveLoadMessageStringEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140b091f0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_2(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_3(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_3(BSTEventSink* sink) {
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
            BSTArray_RemoveFast_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b091f0

// @f4 0x140b09380
// std::unique_ptr<ButtonHintDataVector,std::default_delete<ButtonHintDataVector> >::_Delete   memory:1442
namespace f4m_140b09390 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void ButtonHintDataVector_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_unique_ptr_Delete(void* apArg1)
{
    void* arg1 = *(void**)apArg1;
    if (arg1 != 0)
    {
        ButtonHintDataVector_dtor(arg1);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, arg1, 0);
    }
}
}   // namespace f4m_140b09390

// @f4 0x140b093d0
// std::unique_ptr<ButtonHintDataWithClone,std::default_delete<ButtonHintDataWithClone> >::_Delete   memory:1442
namespace f4m_140b093e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void ButtonHintData_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void std_unique_ptr_Delete_2(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        ButtonHintData_dtor((value1 + 0x98));
        ButtonHintData_dtor(value1);
        int value4 = DAT_1438cce00;
        if (value4 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value1, false);
    }
}
}   // namespace f4m_140b093e0

// @f4 0x140b09500
// std::unique_ptr<ButtonHintDataVector,std::default_delete<ButtonHintDataVector> >::reset   memory:1432
namespace f4m_140b09510 {
extern "C" void ButtonHintDataVector_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_140b09510_Struct
{
    void* unk00;
};

extern "C" void std_unique_ptr_reset(FUN_140b09510_Struct* self, void* param_rdx)
{
    void* rbx = self->unk00;
    if (param_rdx == rbx) {
        return;
    }
    if (rbx != nullptr) {
        ButtonHintDataVector_dtor(rbx);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
    }
    self->unk00 = param_rdx;
}
}   // namespace f4m_140b09510

// @f4 0x142a82b30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a82b40 {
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
}   // namespace f4m_142a82b40

// @f4 0x142a82b60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a82b70 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a82b70

// @f4 0x142a82b70
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a82b80 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a82b80()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a82b80

// @f4 0x142a82bc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a82bd0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a82bd0

// @f4 0x142a82bd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a82be0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a82be0

// @f4 0x142a82be0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a82bf0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a82bf0

// @f4 0x142a82bf0
// `dynamic initializer for 'g_ButtonBarMenuFactory''   buttonbarmenu.cpp:27
namespace f4m_142a82c00 {
// src: reasoned
extern void* DAT_1458d0898;
// src: reasoned
extern uint8_t DAT_145a66dd0[];

// src: reasoned
extern void* UI_ctor(void* storage);
// src: reasoned
extern void* TMenuFactory_CreateMenu();
// src: reasoned
extern void UI_RegisterMenu(void* uiManager, const char* menuName, void* (*creator)(), void* arg);

// src: string in executable
void RegisterButtonBarMenu() {
    void* uiManager = DAT_1458d0898;
    if (!uiManager) {
        uiManager = UI_ctor(DAT_145a66dd0);
        DAT_1458d0898 = uiManager;
    }
    UI_RegisterMenu(uiManager, "ButtonBarMenu", TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a82c00

// @f4 0x142bcba30
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcba40 {
extern unsigned char DAT_1458cd038[];

struct AtomicRefCountEntry {
    void* data;
    volatile long refCount;
    long pad;
};

// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'' // src: PDB 1.10.155
void destroy_HandleEntries()
{
    int i = 0x1FFFFF;
    unsigned char* entryPtr = DAT_1458cd038;
    const int kEntryStride = 0x10;

    for (; i >= 0; --i) {
        entryPtr -= kEntryStride;

        // Load the entry pointer (8 bytes at entryPtr)
        AtomicRefCountEntry* entry = *reinterpret_cast<AtomicRefCountEntry**>(entryPtr);

        if (entry != nullptr) {
            // Atomic decrement of the reference count at offset +8
            int newRefCount = _InterlockedDecrement(&entry->refCount);

            // If low 10 bits are zero (multiple of 1024), call cleanup
            if ((newRefCount & 0x3FF) == 0) {
                // Get vtable pointer and call the function at offset +8
                void** vtable = *reinterpret_cast<void***>(entry);
                void (*cleanupFunc)(void*) = reinterpret_cast<void (*)(void*)>(vtable[1]);
                cleanupFunc(entry);
            }
        }
    }
}
}   // namespace f4m_142bcba40

// @f4 0x142bcba90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcbaa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bcbaa0

// @f4 0x142bcbaa0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcbab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bcbab0
