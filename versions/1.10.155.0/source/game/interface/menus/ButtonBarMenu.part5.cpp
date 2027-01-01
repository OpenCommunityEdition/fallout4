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
