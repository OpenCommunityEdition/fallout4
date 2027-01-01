#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include <string.h>
#include "BSTArray_inst.h"
#include <new>
#include "TESObjectREFR.h"
#include <cstdint>
#include <BSTArray.h>
#include <cstddef>
#include "BSScrapArray.h"
#include "BSExtraData.h"
#include "BSSpinLock.h"
#include <float.h>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140b19a60
// ExamineMenu::VirtualKeyboardUserCancelled   examinemenu.cpp:846
namespace f4m_140b19a70 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void ExamineMenu_OnVirtualKeyboardCancel(void* apThis);

void ExamineMenu_VirtualKeyboardUserCancelled(void* apThis)
{
	if (apThis)
		ExamineMenu_OnVirtualKeyboardCancel(apThis);
}
}   // namespace f4m_140b19a70

// @f4 0x140b19bf0
// ExamineMenu::ModdedItemHasKeyword   examinemenu.cpp:2709
namespace f4m_140b19c00 {
char* BGSKeywordForm_GetFormAsKeywordForm(char*);
extern char* nsUIUtils_pModdedObject;
extern char* nsUIUtils_pModdedInstanceData;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ExamineMenu_ModdedItemHasKeyword(char* arg0)
{
    char* value1 = nsUIUtils_pModdedObject;
    char* result2 = BGSKeywordForm_GetFormAsKeywordForm(value1);
    if (result2 != 0) {
        char* value3 = nsUIUtils_pModdedInstanceData;
        char* value4 = *reinterpret_cast<char**>((result2 + 0x8));
        (*reinterpret_cast<void (***)(char*, char*, char*)>((result2 + 0x8)))[1]((result2 + 0x8), arg0, value3);
    }
}
}   // namespace f4m_140b19c00

// @f4 0x140b1b230
// ExamineMenu::GetCurrentObj   examinemenu.cpp:2347
namespace f4m_140b1b240 {
struct LazyOwner;

struct LazyOwnerVtable {
    void* slot00;
    void* slot08;
    void* slot10;
    void* slot18;
    void* slot20;
    void* slot28;
    void* slot30;
    void* slot38;
    void* slot40;
    void* slot48;
    void* slot50;
    void* slot58;
    void* slot60;
    void* slot68;
    void* slot70;
    void* slot78;
    void* slot80;
    void* slot88;
    void* slot90;
    void* slot98;
    void* slotA0;
    void* slotA8;
    void* slotB0;
    void* slotB8;
    void* slotC0;
    void* slotC8;
    void* slotD0;
    void* slotD8;
    void* slotE0;
    void* slotE8;
    void* slotF0;
    void* slotF8;
    void* slot100;
    void* slot108;
    void* slot110;
    void* slot118;
    void* slot120;
    void* slot128;
    void* slot130;
    void* slot138;
    void* slot140;
    void* slot148;
    void (*unk150)(LazyOwner* self);
};

struct LazyOwner {
    LazyOwnerVtable* vtable;
    char pad08[0x540 - 0x08];
    void* unk540;
    void* unk548;
};

void* ExamineMenu_GetCurrentObj(LazyOwner* owner)
{
    LazyOwner* self = owner;
    if (self->unk548 == 0) {
        self->vtable->unk150(self);
    }
    void* value = self->unk548;
    if (value == 0 || &self->unk548 == 0) {
        return 0;
    }
    return value;
}
}   // namespace f4m_140b1b240

// @f4 0x140b1cc70
// ExamineMenu::ResetHighlight   examinemenu.cpp:4595
namespace f4m_140b1cc80 {
void VatsEffectControl_ClearTargets();

void ExamineMenu_ResetHighlight(void)
{
    VatsEffectControl_ClearTargets();
    return;
}
}   // namespace f4m_140b1cc80

// @f4 0x140b1d0b0
// ExamineMenu::StartModifyMode   examinemenu.cpp:2255
namespace f4m_140b1d0c0 {
extern "C" void ExamineMenu_SetInspectModeState(void* self, int flag);
extern "C" void UIUtils_PlayMenuSound(const char* name);

extern "C" void ExamineMenu_StartModifyMode(void* self)
{
    void** vtable = *reinterpret_cast<void***>(self);
    void* result = reinterpret_cast<void* (*)(void*)>(vtable[0x1E])(self);
    if (result != nullptr) {
        uint8_t value = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 0x1A);
        if (value == 0x2B || value == 0x1D) {
            ExamineMenu_SetInspectModeState(self, 1);
        }
    }
    UIUtils_PlayMenuSound("UIMenuOKSDC");
}
}   // namespace f4m_140b1d0c0

// @f4 0x140b1d830
// ExamineMenu::RevertToInventoryItem   examinemenu.cpp:2367
namespace f4m_140b1d840 {
void Inventory3DManager_StoreModelPosition(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ExamineMenu_RevertToInventoryItem(char* p0)
{
    Inventory3DManager_StoreModelPosition((p0 + 0x110));
    char* v2 = *reinterpret_cast<char**>(p0);
    (*reinterpret_cast<void (***)(char*)>(p0))[42](p0);
    char* v4 = *reinterpret_cast<char**>(p0);
    (*reinterpret_cast<void (***)(char*)>(p0))[29](p0);
    char* v6 = *reinterpret_cast<char**>(p0);
    (*reinterpret_cast<void (***)(char*, uint32_t)>(p0))[46](p0, 0);
}
}   // namespace f4m_140b1d840

// @f4 0x140b1d880
// ExamineMenu::GetCurrentName   examinemenu.cpp:4601
namespace f4m_140b1d890 {
char* BGSInventoryItem_GetDisplayFullName(char*, uint32_t);
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* ExamineMenu_GetCurrentName(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x548));
    if (value1 == 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*)>(arg0))[42](arg0);
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x548));
        if (value4 != 0) {
            if ((arg0 + 0x548) != 0) {
                return BGSInventoryItem_GetDisplayFullName((arg0 + 0x548), 0);
            }
            return DAT_142c4bb83;
        }
        return DAT_142c4bb83;
    }
    if ((arg0 + 0x548) != 0) {
        return BGSInventoryItem_GetDisplayFullName((arg0 + 0x548), 0);
    }
    return DAT_142c4bb83;
}
}   // namespace f4m_140b1d890

// @f4 0x140b1eb90
// ExamineMenu::CheckRequirements   examinemenu.cpp:3865
namespace f4m_140b1eba0 {
// Requires the event's object; calls this object's virtual 0x218 hook, checks the object's +0x58 member against the
// global key (when set), clears the global pair and forwards to BGSConstructibleObject_ListHasRequiredItems with this object's +0x250 member.

struct Member58
{
	bool TESCondition_IsTrue(uint64_t a_first, uint64_t a_second);

	uint64_t value;  // 00
};

struct Object08
{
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
	Member58 unk58;  // 58
};

struct Target10
{
	bool BGSConstructibleObject_ListHasRequiredItems(void* a_member, uint64_t a_arg3, uint64_t a_arg4);
};

struct Event
{
	uint64_t unk00;    // 00
	Object08* object;  // 08
	Target10* target;  // 10
};

extern uint64_t pPlayer;
extern uint64_t nsUIUtils_pModdedObject;
extern uint64_t nsUIUtils_pModdedInstanceData;

class Handler140b1eba0
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void Unk32();
	virtual void Unk33();
	virtual void Unk34();
	virtual void Unk35();
	virtual void Unk36();
	virtual void Unk37();
	virtual void Unk38();
	virtual void Unk39();
	virtual void Unk3A();
	virtual void Unk3B();
	virtual void Unk3C();
	virtual void Unk3D();
	virtual void Unk3E();
	virtual void Unk3F();
	virtual void Unk40();
	virtual void Unk41();
	virtual void Unk42();
	virtual void Unk218();  // slot 0x43

	bool ExamineMenu_CheckRequirements(Event* a_event);
};

bool Handler140b1eba0::ExamineMenu_CheckRequirements(Event* a_event)
{
	if (a_event->object) {
		Unk218();
		Member58* member = &a_event->object->unk58;
		if (!member->value || member->TESCondition_IsTrue(pPlayer, pPlayer)) {
			nsUIUtils_pModdedObject = 0;
			nsUIUtils_pModdedInstanceData = 0;
			return a_event->target->BGSConstructibleObject_ListHasRequiredItems(reinterpret_cast<char*>(this) + 0x250, 0, 0);
		}
	}
	return false;
}
}   // namespace f4m_140b1eba0

// @f4 0x140b1f5a0
// ExamineMenu::GetBuildConfirmButtonLabel   examinemenu.cpp:3926
namespace f4m_140b1f5b0 {
extern void* DAT_14377d650;

void* ExamineMenu_GetBuildConfirmButtonLabel()
{
    return DAT_14377d650;
}
}   // namespace f4m_140b1f5b0

// @f4 0x140b1f5b0
// ExamineMenu::GetBuildConfirmQuestion   examinemenu.cpp:3934
namespace f4m_140b1f5c0 {
char* TESFullName_GetFullName(char*);
void BSsprintf_f(char*, uint32_t, const char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ExamineMenu_GetBuildConfirmQuestion(char* arg0, char* arg1, uint32_t arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[25](arg0);
    char* value3 = *reinterpret_cast<char**>((result2 + 0x8));
    if (value3 != 0) {
        char* value4 = *reinterpret_cast<char**>(arg0);
        char* result5 = (*reinterpret_cast<char* (***)(char*)>(arg0))[25](arg0);
        char* value6 = *reinterpret_cast<char**>((result5 + 0x8));
        char* value7 = *reinterpret_cast<char**>((value6 + 0x60));
        char* result8 = TESFullName_GetFullName(value7);
        BSsprintf_f(arg1, arg2, "$$Make %s?", result8);
    }
}
}   // namespace f4m_140b1f5c0

// @f4 0x140b1f620
// ExamineMenu::GetCanRepairSelectedItem   examinemenu.cpp:3944
namespace f4m_140b1f630 {
class CookingMenu;

bool ExamineMenu_GetCanRepairSelectedItem(const CookingMenu*)
{
    return false;
}
}   // namespace f4m_140b1f630

// @f4 0x140b1f910
// ExamineMenu::GetMenuName   examinemenu.cpp:4020
namespace f4m_140b1f920 {
struct Arg;
struct Result;
Result* InterfaceStrings_QExamineMenu(Arg* arg);
void BSFixedString_QString(Result* result);

// Passes what the first helper finds for the argument to the second.
void ExamineMenu_GetMenuName(Arg* arg)
{
    BSFixedString_QString(InterfaceStrings_QExamineMenu(arg));
}
}   // namespace f4m_140b1f920

// @f4 0x140b1f990
// ExamineMenu::OnSwitchBaseItem   examinemenu.cpp:4029
namespace f4m_140b1f9a0 {
class CookingMenu;

// src: RTTI (slot 55 of CookingMenu's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ExamineMenu_OnSwitchBaseItem(CookingMenu* object)
{
}
}   // namespace f4m_140b1f9a0

// @f4 0x140b1f9a0
// ExamineMenu::PopulateInventoryItemObj   examinemenu.cpp:4117
namespace f4m_140b1f9b0 {
void InventoryUserUIUtils_PopulateMenuObj(uint32_t*, void*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ExamineMenu_PopulateInventoryItemObj(void* p0, char* p1, void* p2, void* p3)
{
    uint32_t l38;
    uint32_t v1 = *reinterpret_cast<uint32_t*>(p1);
    l38 = v1;
    InventoryUserUIUtils_PopulateMenuObj(&l38, p2, p3);
}
}   // namespace f4m_140b1f9b0

// @f4 0x140b1fee0
// ExamineMenu::RepairSelectedItem   examinemenu.cpp:1402
namespace f4m_140b1fef0 {
class CookingMenu;

// src: RTTI (slot 58 of CookingMenu's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ExamineMenu_RepairSelectedItem(CookingMenu* object)
{
}
}   // namespace f4m_140b1fef0

// @f4 0x140b200d0
// ExamineMenu::SetMouseRotation   examinemenu.cpp:4630
namespace f4m_140b200e0 {
// The part at 0x110 with its two modes.
struct FUN_140b200e0_Part
{
    void Inventory3DManager_StartMouseRotation();
    void Inventory3DManager_StopMouseRotation();
    uint8_t data[8];
};

// Reasoned: switches the part at 0x110 on or off.
struct FUN_140b200e0_Owner
{
    void ExamineMenu_SetMouseRotation(bool on);

    uint8_t            unk000[0x110];
    FUN_140b200e0_Part part; // 0x110
};

void FUN_140b200e0_Owner::ExamineMenu_SetMouseRotation(bool on)
{
    if (on)
        part.Inventory3DManager_StartMouseRotation();
    else
        part.Inventory3DManager_StopMouseRotation();
}
}   // namespace f4m_140b200e0

// @f4 0x140b200f0
// ExamineMenu::ToggleItemEquipped   examinemenu.cpp:4155
namespace f4m_140b20100 {
class CookingMenu;

// src: RTTI (slot 61 of CookingMenu's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ExamineMenu_ToggleItemEquipped(CookingMenu* object)
{
}
}   // namespace f4m_140b20100

// @f4 0x140b20a50
// ExamineMenu::GetRankSuffix   examinemenu.cpp:4726
namespace f4m_140b20a60 {
extern void Attachment_Mod_GetRankSuffix(unsigned int value);
void ExamineMenu_GetRankSuffix(const void* context, unsigned int value)
{
    Attachment_Mod_GetRankSuffix(value);
}
}   // namespace f4m_140b20a60

// @f4 0x140b300e0
// `anonymous namespace'::ExitCallback::`scalar deleting destructor'
namespace f4m_140b300f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVICallback@ExamineConfirmMenu@@)
class ExamineConfirmMenu {
public:
    class ICallback {
    public:
        virtual ~ICallback() {}
    };
};

// src: RTTI (.?AVExitCallback@?A0xe745e2a6@@; in an anonymous namespace in the original)
class ExitCallback : public ExamineConfirmMenu::ICallback {
public:
    virtual ~ExitCallback() {}
};

// src: RTTI (slot 0 of ExitCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ExitCallback* object, unsigned int flags)
{
    object->ExitCallback::~ExitCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b300f0

// @f4 0x140b30290
// `anonymous namespace'::InspectModeRepeatHandler::`scalar deleting destructor'
namespace f4m_140b302a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AUInspectModeRepeatHandler@?A0xe745e2a6@@; in an anonymous namespace in the original)
struct InspectModeRepeatHandler : public BSInputEventUser {
public:
    virtual ~InspectModeRepeatHandler() {}
};

// src: RTTI (slot 0 of InspectModeRepeatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(InspectModeRepeatHandler* object, unsigned int flags)
{
    object->InspectModeRepeatHandler::~InspectModeRepeatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b302a0

// @f4 0x140b302e0
// `anonymous namespace'::ModConfirmCallback::`scalar deleting destructor'
namespace f4m_140b302f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVICallback@ExamineConfirmMenu@@)
class ExamineConfirmMenu {
public:
    class ICallback {
    public:
        virtual ~ICallback() {}
    };
};

// src: RTTI (.?AVModConfirmCallback@?A0xe745e2a6@@; in an anonymous namespace in the original)
class ModConfirmCallback : public ExamineConfirmMenu::ICallback {
public:
    virtual ~ModConfirmCallback() {}
};

// src: RTTI (slot 0 of ModConfirmCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModConfirmCallback* object, unsigned int flags)
{
    object->ModConfirmCallback::~ModConfirmCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b302f0

// @f4 0x140b30390
// `anonymous namespace'::ScrapItemCallback::`scalar deleting destructor'
namespace f4m_140b303a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVICallback@ExamineConfirmMenu@@)
class ExamineConfirmMenu {
public:
    class ICallback {
    public:
        virtual ~ICallback() {}
    };
};

// src: RTTI (.?AVScrapItemCallback@?A0xe745e2a6@@; in an anonymous namespace in the original)
class ScrapItemCallback : public ExamineConfirmMenu::ICallback {
public:
    virtual ~ScrapItemCallback() {}
};

// src: RTTI (slot 0 of ScrapItemCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ScrapItemCallback* object, unsigned int flags)
{
    object->ScrapItemCallback::~ScrapItemCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b303a0

// @f4 0x140b30ed0
// `anonymous namespace'::ExitCallback::OnAccept   examinemenu.cpp:389
namespace f4m_140b30ee0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ExitCallback_OnAccept(char* p0)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x8));
    *reinterpret_cast<uint8_t*>((v1 + 0x2F1)) = 0x1;
}
}   // namespace f4m_140b30ee0

// @f4 0x140b30ee0
// `anonymous namespace'::ModConfirmCallback::OnAccept   examinemenu.cpp:403
namespace f4m_140b30ef0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ModConfirmCallback_OnAccept(char* p0)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x8));
    char* v2 = *reinterpret_cast<char**>(v1);
    (*reinterpret_cast<void (***)(char*, uint32_t)>(v1))[23](v1, 0);
}
}   // namespace f4m_140b30ef0

// @f4 0x140b30ef0
// `anonymous namespace'::ScrapItemCallback::OnAccept   examinemenu.cpp:373
namespace f4m_140b30f00 {
void ExamineMenu_ScrapCurrentItem(void*, uint32_t);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls ExamineMenu_ScrapCurrentItem).
void ScrapItemCallback_OnAccept(void* p0)
{
    ExamineMenu_ScrapCurrentItem(*reinterpret_cast<void**>(static_cast<char*>(p0) + 0x8), *reinterpret_cast<uint32_t*>(static_cast<char*>(p0) + 0x10));
}
}   // namespace f4m_140b30f00

// @f4 0x142bcbfa0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcbfb0 {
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
void DestroyNiPtrArray_142bcbfb0() {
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
}   // namespace f4m_142bcbfb0
