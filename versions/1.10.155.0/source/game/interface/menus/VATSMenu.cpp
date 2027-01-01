#include "f4_common.h"
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include <type_traits>
#include "Setting.h"
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <new>
#include <memory>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <cstring>
#include "NiPointer.h"

// @f4 0x140bd38e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bd38f0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140bd38f0

// @f4 0x140bd3930
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bd3940 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140bd3940 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140bd3940 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140bd3940* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140bd3940* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140bd3940** item)
{
    EntryManager140bd3940* manager = DAT_1458cd0a0;
    Entry140bd3940* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140bd3940

// @f4 0x140bd39a0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140bd39b0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140bd39b0

// @f4 0x140bd3a00
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140bd3a10 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140bd3a10;

class Checker_140bd3a10 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140bd3a10* a_item);  // 20
};

struct Callback_140bd3a10 {
    bool*              result;   // 00
    Checker_140bd3a10* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_140bd3a10* a_item);
};

uint32_t Callback_140bd3a10::lambda_8070c6ed_op_call(void* a_key, Item_140bd3a10* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140bd3a10

// @f4 0x140bd3bd0
// VATSMenu::~VATSMenu   vatsmenu.cpp:3750
namespace f4m_140bd3be0 {
char* HUDMode_QVATS();
void SendHUDMessage_PopHudMode(char*);
void ControlMap_PopInputContext(char*, uint32_t);
void BSTEventSource_UnregisterSink(char*, char*);
void GameMenuBase_dtor(char*);
extern char DAT_142cb9d28[];
extern char DAT_142d27598[];
extern char DAT_142d27648[];
extern char DAT_142d27698[];
extern char* DAT_1458d0898;
extern char* DAT_1459da210;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void VATSMenu_dtor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d27598;
    *reinterpret_cast<char**>((arg0 + 0x10)) = DAT_142d27648;
    *reinterpret_cast<char**>((arg0 + 0xE0)) = DAT_142d27698;
    char* result1 = HUDMode_QVATS();
    SendHUDMessage_PopHudMode(result1);
    char* value3 = DAT_1459da210;
    ControlMap_PopInputContext(value3, 0xE);
    char* value5 = DAT_1458d0898;
    if (value5 != 0) {
        BSTEventSource_UnregisterSink((value5 + 0x18), (arg0 + 0xE0));
    }
    char* value8 = *reinterpret_cast<char**>((arg0 + 0xE8));
    if (value8 != 0) {
        char* value9 = *reinterpret_cast<char**>(value8);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value8))[0](value8, 1);
    }
    *reinterpret_cast<char**>((arg0 + 0xE0)) = DAT_142cb9d28;
    GameMenuBase_dtor(arg0);
}
}   // namespace f4m_140bd3be0

// @f4 0x140bd3d20
// VATSMenu::ShouldHandleEvent   vatsmenu.cpp:3850
namespace f4m_140bd3d30 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void VATSMenu_ShouldHandleEvent(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0xD8));
    char* value2 = *reinterpret_cast<char**>((value1 + 0xB0));
    (*reinterpret_cast<void (***)(char*)>((value1 + 0xB0)))[1]((value1 + 0xB0));
}
}   // namespace f4m_140bd3d30

// @f4 0x140bd3e50
// VATSMenu::HandleEvent   vatsmenu.cpp:3889
namespace f4m_140bd3e60 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void VATSMenu_HandleEvent(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0xD8));
    char* value2 = *reinterpret_cast<char**>((value1 + 0xB0));
    (*reinterpret_cast<void (***)(char*)>((value1 + 0xB0)))[5]((value1 + 0xB0));
}
}   // namespace f4m_140bd3e60

// @f4 0x140bd3e70
// VATSMenu::HandleEvent   vatsmenu.cpp:3894
namespace f4m_140bd3e80 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void VATSMenu_HandleEvent_2(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0xD8));
    char* value2 = *reinterpret_cast<char**>((value1 + 0xB0));
    (*reinterpret_cast<void (***)(char*)>((value1 + 0xB0)))[4]((value1 + 0xB0));
}
}   // namespace f4m_140bd3e80

// @f4 0x140bd3e90
// VATSMenu::ProcessEvent   vatsmenu.cpp:3900
namespace f4m_140bd3ea0 {
struct Target_140bd3ea0
{
    void* unk00;   
    bool unk08;    
};

struct Panel_140bd3ea0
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
    uint64_t unkA0;   
    uint64_t unkA8;   
    uint64_t unkB0;   
    uint64_t unkB8;   
    uint64_t unkC0;   
    uint64_t unkC8;   
    uint64_t unkD0;   
    uint64_t unkD8;   
    uint64_t unkE0;   
    uint64_t unkE8;   
    uint64_t unkF0;   
    uint64_t unkF8;   
    uint64_t unk100;  
    uint64_t unk108;  
    uint64_t unk110;  
    uint64_t unk118;  
    uint64_t unk120;  
    uint64_t unk128;  
    uint64_t unk130;  
    uint64_t unk138;  
    uint64_t unk140;  
    uint64_t unk148;  
    uint64_t unk150;  
    uint64_t unk158;  
    uint64_t unk160;  
    uint64_t unk168;  
    uint64_t unk170;  
    uint64_t unk178;  
    uint64_t unk180;  
    uint64_t unk188;  
    uint64_t unk190;  
    uint64_t unk198;  
    uint64_t unk1A0;  
    uint64_t unk1A8;  
    uint64_t unk1B0;  
    uint64_t unk1B8;  
    uint64_t unk1C0;  
    uint64_t unk1C8;  
    uint64_t unk1D0;  
    uint64_t unk1D8;  
    uint64_t unk1E0;  
    uint64_t unk1E8;  
    uint64_t unk1F0;  
    uint64_t unk1F8;  
    uint64_t unk200;  
    uint64_t unk208;  
    uint64_t unk210;  
    uint64_t unk218;  
    uint64_t unk220;  
    uint64_t unk228;  
    uint64_t unk230;  
    uint64_t unk238;  
    uint64_t unk240;  
    uint64_t unk248;  
    uint64_t unk250;  
    uint64_t unk258;  
    uint64_t unk260;  
    uint64_t unk268;  
    uint64_t unk270;  
    uint64_t unk278;  
    uint64_t unk280;  
};

struct Context_140bd3ea0
{
    void* unk00;             
    Panel_140bd3ea0* panel;  
};

struct Singleton_140bd3ea0
{
    void* unk00;   
};

struct GlobalState_140bd3ea0
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint32_t mode;   
};

struct ButtonElement_140bd3ea0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48(bool enabled) = 0;
};

extern GlobalState_140bd3ea0* DAT_1458e2a30;
extern void* DAT_1459da210;
extern float DAT_142c4b7a8;

Singleton_140bd3ea0* InterfaceStrings_QPauseMenu();
void* HUDMode_QVATS();
void SendHUDMessage_PopHudMode(void* object);
void SendHUDMessage_PushHudMode(void* object);
ButtonElement_140bd3ea0* BSGFxObject_GetParentMovie(void* area);
void BSGFxObject_Invoke(void* area, const char* name, int flags);
void BSGFxDisplayObjectScopedUpdate_SetAlpha(void* area, float value);
void ControlMap_PopInputContext(void* object, uint32_t index);
void ControlMap_PushInputContext(void* object, uint32_t index);

int VATSMenu_ProcessEvent(Context_140bd3ea0* context, Target_140bd3ea0* target)
{
    if (target->unk00 != InterfaceStrings_QPauseMenu()->unk00)
        return 0;

    if (target->unk08)
    {
        SendHUDMessage_PopHudMode(HUDMode_QVATS());
        ButtonElement_140bd3ea0* element = BSGFxObject_GetParentMovie(&context->panel->unk08);
        element->unk48(false);
        BSGFxObject_Invoke(&context->panel->unk08, "HideButtonHelp", 0);
        BSGFxDisplayObjectScopedUpdate_SetAlpha(&context->panel->unk280, 0.0f);
        ControlMap_PopInputContext(DAT_1459da210, 13 + (DAT_1458e2a30->mode == 1));
    }
    else
    {
        bool active = DAT_1458e2a30->mode == 1;
        SendHUDMessage_PushHudMode(HUDMode_QVATS());
        ButtonElement_140bd3ea0* element = BSGFxObject_GetParentMovie(&context->panel->unk08);
        element->unk48(true);
        BSGFxObject_Invoke(&context->panel->unk08, "ShowButtonHelp", 0);
        Panel_140bd3ea0* panel = context->panel;
        float intensity;
        if (!active)
            intensity = DAT_142c4b7a8;
        else
            intensity = 0.0f;
        BSGFxDisplayObjectScopedUpdate_SetAlpha(&panel->unk280, intensity);
        ControlMap_PushInputContext(DAT_1459da210, 13 + (active != 0));
    }
    return 0;
}
}   // namespace f4m_140bd3ea0

// @f4 0x140bd4240
// VATSMenu::AdvanceMovie   vatsmenu.cpp:3827
namespace f4m_140bd4250 {
struct MenuMovieController;
struct VATSMenu {
    char base[0xE8];
    MenuMovieController* movieController;
};

void IMenu_AdvanceMovie(VATSMenu* menu, float elapsed, unsigned int time);
void VATSMenuPrivate_VatsMenuObj_Update(MenuMovieController* controller, float elapsed);

void VATSMenu_AdvanceMovie(VATSMenu* menu, float elapsed, unsigned int time) {
    IMenu_AdvanceMovie(menu, elapsed, time);
    VATSMenuPrivate_VatsMenuObj_Update(menu->movieController, elapsed);
}
}   // namespace f4m_140bd4250

// @f4 0x140bd4280
// VATSMenu::PreDisplay   vatsmenu.cpp:3960
namespace f4m_140bd4290 {
// VATSMenu_PreDisplay: passes the call on to the object held at +0xE8.
// src: reasoned (name unknown)
struct Inner_140bd4290 {
    uint64_t unk00;  // 00

    void VATSMenuPrivate_VatsMenuObj_PreDisplay();
};

struct Object_140bd4290 {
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    Inner_140bd4290* inner;  // E8

    void VATSMenu_PreDisplay();
};

void Object_140bd4290::VATSMenu_PreDisplay()
{
    inner->VATSMenuPrivate_VatsMenuObj_PreDisplay();
}
}   // namespace f4m_140bd4290

// @f4 0x140bd42a0
// VATSMenu::OpenMenu   vatsmenu.cpp:3930
namespace f4m_140bd42b0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct ArrObj_bd42b0 {
    uint8_t unk00[0x40];
    uint32_t* items;
    uint64_t unk48;
    uint32_t count;
};

struct LockObj_bd42b0 {
    uint8_t unk00[8];
    uint8_t list1[0x18];
    uint8_t list2[0x30];
    BSSpinLock lock;
};

extern uint32_t DAT_145a68fb8;
extern ArrObj_bd42b0* DAT_1458cee98;
extern LockObj_bd42b0* DAT_1458d32f0;

extern "C" uint8_t __fastcall VATSMenuPrivate_IsValidVATSTarget(uint32_t* pId, uint8_t flag);
extern "C" void __fastcall BSTArray_ForEach(void* list, uint8_t*** pppFound);
extern "C" void __fastcall VATSMenuPrivate_CollectPotentialTargets(uint8_t flag);
extern "C" void __fastcall UIUtils_PlayMenuSound(const char* msg);

void __fastcall target_140bd42b0() {
    if (DAT_145a68fb8 != 0) {
        return;
    }
    uint8_t found = 0;
    ArrObj_bd42b0* arr = DAT_1458cee98;
    bool keepGoing = true;
    for (uint32_t i = 0; i < arr->count; ++i) {
        if (!keepGoing) {
            break;
        }
        uint32_t id = arr->items[i];
        found = VATSMenuPrivate_IsValidVATSTarget(&id, 1);
        keepGoing = (found == 0);
    }
    if (!found) {
        LockObj_bd42b0* obj = DAT_1458d32f0;
        uint8_t* pFound = &found;
        {
            LockGuard guard(&obj->lock);
            uint8_t** ppFound = &pFound;
            BSTArray_ForEach(obj->list1, &ppFound);
            BSTArray_ForEach(obj->list2, &ppFound);
        }
    }
    if (found) {
        VATSMenuPrivate_CollectPotentialTargets(1);
    } else {
        UIUtils_PlayMenuSound("UIVATSNoTarget");
    }
}
}   // namespace f4m_140bd42b0

// @f4 0x140bd43d0
// <lambda_de9531334db770be8591b254b45eeab2>::operator()   aiprocess.h:1380
namespace f4m_140bd43e0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_de953133_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140bd43e0

// @f4 0x140bd4400
// <lambda_258e8d822c1de9f7ef607f3a90cf2e82>::operator()   aiprocess.h:1395
namespace f4m_140bd4410 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_258e8d82_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140bd4410

// @f4 0x140bd4520
// VATSMenuPrivate::StaticUpdate   vatsmenu.cpp:503
namespace f4m_140bd4530 {
struct Object_140bd4530;

struct Object_140bd4530
{
    uint8_t pad0[0xd48];
    float md48; // +0xd48
    int md4c; // +0xd4c
};

extern "C" {
extern int DAT_145a68fb8;
extern unsigned char VATSMenuPrivate_bPlayCriticalAvailable;
extern unsigned char VATSMenuPrivate_PotentialTargets[];
extern void* DAT_1458d0898;
extern void* DAT_1458d0ac8;
extern Object_140bd4530* pPlayer_f;
extern float DAT_14372fae8;
extern const char DAT_142d27a78[];
unsigned char VATSMenuPrivate_ProcessPotentialTargets();
unsigned char VATSMenuPrivate_CanShowMenu();
void* BSTArray_ForEach_2(void*, void*);
void* BSTArray_Clear(void*, uint8_t);
void* UIUtils_PlayMenuSound(const char*);
unsigned char UI_GetMenuOpen(void*, void*);
void* InterfaceStrings_QVATSMenu();
void* UIMessageQueue_AddMessage(void*, void*, int);
}

void* VATSMenuPrivate_StaticUpdate()
{
    unsigned char tmp;
    void* tmp2;
    void* value;
    void* result;
    unsigned char result2;
    void* value14;
    unsigned char result3;
    unsigned char result4;
    void* result5;
    void* value7;
    void* result6;
    void* result7;
    void* result8;
    void* result9;
    if (DAT_145a68fb8 != 0)
    {
        value = DAT_1458d0898;
        result = InterfaceStrings_QVATSMenu();
        result2 = UI_GetMenuOpen(value, result);
        value14 = value;
        if (result2 == 0)
        {
            result3 = VATSMenuPrivate_CanShowMenu();
            void* value13;
            if (result3 != 0)
            {
                result4 = VATSMenuPrivate_ProcessPotentialTargets();
                if (result4 != 0)
                {
                    goto L_a8;
                }
                tmp = result4;
                tmp2 = &tmp;
                result5 = BSTArray_ForEach_2(VATSMenuPrivate_PotentialTargets, &tmp2);
                if (tmp == 0)
                {
                    goto L_8c;
                }
                value7 = DAT_1458d0ac8;
                result6 = InterfaceStrings_QVATSMenu();
                result7 = UIMessageQueue_AddMessage(value7, result6, 1);
                value13 = value7;
            }
            else
            {
                L_8c: ;
                result8 = BSTArray_Clear(VATSMenuPrivate_PotentialTargets, 1);
                result9 = UIUtils_PlayMenuSound(DAT_142d27a78);
                value13 = value;
            }
            value14 = value13;
        }
        L_a8: ;
    }
    if (pPlayer_f != 0)
    {
        if (DAT_14372fae8 > pPlayer_f->md48)
        {
            VATSMenuPrivate_bPlayCriticalAvailable = (pPlayer_f->md4c == 0 ? 1 : VATSMenuPrivate_bPlayCriticalAvailable);
        }
    }
    return pPlayer_f;
}
}   // namespace f4m_140bd4530

// @f4 0x140bd48a0
// VATSMenuPrivate::IsValidVATSTarget   vatsmenu.cpp:292
namespace f4m_140bd48b0 {
// addr: 0x140bd48b0
// src: Fallout4 PC_PDB_2019 0x140bd48b0 (class layouts and signatures from the game symbols)
template <int A, int B>
class BSUntypedPointerHandle_140bd48b0 {
public:
    uint32_t handle;
};

template <class T, class H>
class BSPointerHandle_140bd48b0 : public H {
public:
    ~BSPointerHandle_140bd48b0() {}
};

class TESObjectREFR_140bd48b0;
class Actor_140bd48b0;

struct SmartPtr_140bd48b0 {
    TESObjectREFR_140bd48b0* ptr;
};

bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, SmartPtr_140bd48b0& out);

class Actor_140bd48b0 {
public:
    BSPointerHandle_140bd48b0<Actor_140bd48b0, BSUntypedPointerHandle_140bd48b0<21, 5> > Actor_GetActorHandle();
};

// The handle reference counter embedded in every form at +0x20.
class HandleRefObject_140bd48b0 {
public:
    void* vfptr;
    volatile long refs;

    void Release(long delta) {
        long count = _InterlockedExchangeAdd(&refs, delta) - 1;
        if ((count & 0x3ff) == 0)
            ((void (__cdecl *)(HandleRefObject_140bd48b0*))(((void**)vfptr)[1]))(this);
    }
};

// A normal intrusive reference-counted object.
class RefCountedObject_140bd48b0 {
public:
    void* vfptr;
    volatile long refs;

    void AddRef() { _InterlockedIncrement(&refs); }

    void Release(long delta) {
        long count = _InterlockedExchangeAdd(&refs, delta) - 1;
        if (count == 0)
            ((void (__cdecl *)(RefCountedObject_140bd48b0*))(((void**)vfptr)[1]))(this);
    }

    bool HasFlag42() const {
        return ((*(const uint64_t*)((const char*)this + 0x108) >> 42) & 1) != 0;
    }
};

namespace VATSMenuPrivate {

bool VATSMenuPrivate_IsValidVATSTarget(const BSPointerHandle_140bd48b0<Actor_140bd48b0, BSUntypedPointerHandle_140bd48b0<21, 5> >& ahREFR, bool abCheckAccumulated);
bool VATSMenuPrivate_IsValidVATSTarget_2(const BSPointerHandle_140bd48b0<TESObjectREFR_140bd48b0, BSUntypedPointerHandle_140bd48b0<21, 5> >& ahREFR, bool abCheckAccumulated);

} // namespace VATSMenuPrivate

// src: PC_PDB_2019 0x140bd48b0 (VATSMenuPrivate::IsValidVATSTarget)

bool VATSMenuPrivate::VATSMenuPrivate_IsValidVATSTarget_2(const BSPointerHandle_140bd48b0<TESObjectREFR_140bd48b0, BSUntypedPointerHandle_140bd48b0<21, 5> >& ahREFR,
                       bool abCheckAccumulated)
{
    Actor_140bd48b0* pActor = 0;
    bool result = false;
    long refDelta = -1;
    SmartPtr_140bd48b0 sptarget;
    sptarget.ptr = 0;
    BSPointerHandleManagerInterface_GetSmartPointer((const uint32_t*)&ahREFR, sptarget);
    TESObjectREFR_140bd48b0* pRefr = sptarget.ptr;
    if (pRefr) {
        void* pB8 = *(void**)((char*)pRefr + 0xb8);
        if (pB8 && *(uint8_t*)((char*)pB8 + 0x44) == 8) {
            pActor = (*(uint8_t*)((char*)pRefr + 0x1a) == 0x41) ? (Actor_140bd48b0*)pRefr : 0;
            if (pActor) {
                result = VATSMenuPrivate::VATSMenuPrivate_IsValidVATSTarget(pActor->Actor_GetActorHandle(), abCheckAccumulated);
            } else {
                typedef RefCountedObject_140bd48b0* (__cdecl *VirtualFn)(TESObjectREFR_140bd48b0*);
                RefCountedObject_140bd48b0* child = ((VirtualFn*)(*(void**)pRefr))[0x460 / 8](pRefr);
                if (child)
                    child->AddRef();
                if (child && (!abCheckAccumulated || child->HasFlag42())) {
                    pRefr = sptarget.ptr;
                    result = true;
                } else {
                    if (child)
                        pRefr = sptarget.ptr;
                    result = false;
                }
                if (child) {
                    child->Release(refDelta);
                    pRefr = sptarget.ptr;
                }
            }
        }
        ((HandleRefObject_140bd48b0*)((char*)pRefr + 0x20))->Release(refDelta);
    }
    return result;
}
}   // namespace f4m_140bd48b0

// @f4 0x140bd5180
// <lambda_08706dcb680634e3d50a209e08f79bda>::operator()   vatsmenu.cpp:404
namespace f4m_140bd5190 {
extern "C" bool VATSMenuPrivate_IsValidVATSTarget(void* self, uint8_t value);
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_2(void* self, void** out);
extern "C" void lambda_4aff7326_op_call(void* self, void* ptr);

struct Cls_140bd5190 {
    void* unk00;
    void* unk08;
};

struct RefCounted_140bd5190 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int lambda_08706dcb_op_call(Cls_140bd5190* self, void* arg)
{
    uint8_t value = *static_cast<uint8_t*>(*reinterpret_cast<void**>(self));
    if (VATSMenuPrivate_IsValidVATSTarget(arg, value)) {
        void* result = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_2(arg, &result);
        void* ptr = result;
        if (ptr != nullptr) {
            lambda_4aff7326_op_call(self->unk08, ptr);
            RefCounted_140bd5190* rc = reinterpret_cast<RefCounted_140bd5190*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
            long old = _InterlockedExchangeAdd(&rc->refCount, -1);
            long val = old - 1;
            if ((val & 0x3ff) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140bd5190

// @f4 0x140bd5220
// <lambda_e70009a0b094aa997c22ef26eaf06138>::operator()   vatsmenu.cpp:415
namespace f4m_140bd5230 {
struct Object;
struct Arg1;
class Type2_0;
struct Local10;
struct Type4_0;

struct Object
{
	Type4_0* p0;
	unsigned __int64 u8;
};

struct Arg1
{
	Type2_0* p0;
};

class Type2_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177();
	virtual void V178();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void V183();
	virtual void V184();
	virtual void V185();
	virtual void V186();
	virtual void V187();
	virtual void V188();
	virtual void V189();
	virtual void V190();
	virtual void V191();
	virtual void V192();
	virtual void V193();
	virtual void V194();
	virtual void V195();
	virtual void V196();
	virtual void V197();
	virtual void V198();
	virtual unsigned char V199();
};

struct Local10
{
	char pad00[0x8];
};

struct Type4_0
{
	unsigned char u0;
};

unsigned __int64 TESObjectREFR_GetHandle(Type2_0*, void*);
unsigned char VATSMenuPrivate_IsValidVATSTarget_2(unsigned __int64, unsigned int);
void lambda_4aff7326_op_call(unsigned __int64, Type2_0*);

unsigned int lambda_e70009a0_op_call(Object* apThis, Arg1* apArg1)
{
	Local10 kLocal10;
	Type2_0* v0 = apArg1->p0;
	if (v0)
	{
	unsigned char r0 = v0->V199();
	if ((unsigned char)r0)
	{
	Type4_0* v1 = apThis->p0;
	unsigned __int64 r1 = TESObjectREFR_GetHandle(apArg1->p0, &kLocal10);
	unsigned char r2 = VATSMenuPrivate_IsValidVATSTarget_2(r1, v1->u0);
	if ((unsigned char)r2)
	{
	lambda_4aff7326_op_call(apThis->u8, apArg1->p0);
	}
	}
	}
	return 1;
}
}   // namespace f4m_140bd5230

// @f4 0x140bd5290
// VATSMenuPrivate::ProcessPotentialTargets   vatsmenu.cpp:425
namespace f4m_140bd52a0 {
struct Entry_FUN_140bd52a0 {
    void* field0;
    void* field8;
    void* field10;
    void* field18;
};

struct Visitor_FUN_140bd52a0 {
    uint8_t* result;
};

extern Entry_FUN_140bd52a0* VATSMenuPrivate_PotentialTargets;
extern uint32_t DAT_145a68fb8;

int lambda_cd0547c1_op_call(Visitor_FUN_140bd52a0* visitor, Entry_FUN_140bd52a0* entry);

uint8_t VATSMenuPrivate_ProcessPotentialTargets()
{
    uint8_t result = 0;
    Visitor_FUN_140bd52a0 visitor;
    visitor.result = &result;
    Entry_FUN_140bd52a0* data = VATSMenuPrivate_PotentialTargets;
    uint32_t size = DAT_145a68fb8;
    Entry_FUN_140bd52a0* it = size == 0 ? 0 : data;
    Entry_FUN_140bd52a0* end = size == 0 ? 0 : data + size;
    if (it != end) {
        do {
            if (lambda_cd0547c1_op_call(&visitor, it) != 1)
                break;
            ++it;
        } while (it != end);
        return result;
    }
    return 0;
}
}   // namespace f4m_140bd52a0

// @f4 0x140bd5620
// VATSMenuPrivate::CanShowMenu   vatsmenu.cpp:495
namespace f4m_140bd5630 {
class ActorState
{
public:
    virtual ~ActorState();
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual int GetSitSleepState() const;

    bool IsSwimming() const
    {
        return DoGetMoveModeBits(0x400);
    }

protected:
    bool DoGetMoveModeBits(unsigned short ausBits) const;
};

class Actor
{
public:
    unsigned char pad0[0x128];
    ActorState state;

    bool IsOnMount() const;
};

class BSInputEnableManager
{
public:
    bool UserEventEnabled(unsigned int auiMask) const;
    bool OtherEventEnabled(unsigned int auiMask) const;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

extern NiPointer<Actor> pPlayer_f;
extern BSInputEnableManager* DAT_1458d0780;

namespace VATSMenuPrivate
{
// src: PC_PDB_2019 0x140bd5630
bool CanShowMenu()
{
    return pPlayer_f &&
        pPlayer_f->state.GetSitSleepState() == 0 &&
        !pPlayer_f->IsOnMount() &&
        !pPlayer_f->state.IsSwimming() &&
        DAT_1458d0780->UserEventEnabled(0x800) &&
        DAT_1458d0780->OtherEventEnabled(0x10);
}
}
}   // namespace f4m_140bd5630

// @f4 0x140bd56c0
// <lambda_518534b998ce1e85f4f66caf8692cad4>::operator()   vatsmenu.cpp:517
namespace f4m_140bd56d0 {
// The object whose flag gates the check.
struct Node
{
    unsigned char m_pad000[0x1c];  // 0x00
    bool m_flag1c;                 // 0x1c
};

extern "C" bool VATSMenuPrivate_IsValidVATSTarget_2(Node* node, bool arg);

// Writes whether the flag is set and the check passes, then reports whether the
// byte it wrote ended up clear.
int lambda_518534b9_op_call(bool** out, Node* node)
{
    *reinterpret_cast<char*>(*out) =
        (node->m_flag1c && VATSMenuPrivate_IsValidVATSTarget_2(node, true)) ? 1 : 0;
    int result = *reinterpret_cast<char*>(*out) == 0;
    return result;
}
}   // namespace f4m_140bd56d0

// @f4 0x140bd57c0
// VATSMenuPrivate::GameState::Capture   vatsmenu.cpp:3629
namespace f4m_140bd57d0 {
// src: PC_PDB_2019 0x140bd57d0 (function name)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method, virtual function and template argument names, the
// layouts of the stand-in types; untouched ranges are gaps named by their offset)

class ActorCause;
class ActorValueInfo;
class BGSAnimationSequencer;
class BGSDialogueBranch;
class BGSEquipIndex;
class BGSEquipSlot;
class BGSLocation;
class BGSObjectInstance;
class BGSOutfit;
class BGSScene;
class BSFaceGenNiNode;
class DialogueResponse;
class ExtraDataList;
class InputEvent;
class MagicCaster;
class MagicTarget;
class PlayerCamera;
class TargetEntry;
class TESActorBase;
class TESBoundObject;
class TESPackage;
class TESTopicInfo;
class TrapData;
class TrapEntry;
class OtherEventEnabledEvent;
class UserEventEnabledEvent;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct IdleInputEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace MagicSystem
{
    enum CastingSource {};
}
enum BIPED_OBJECT {};
enum IO_TASK_PRIORITY {};
enum ITEM_REMOVE_REASON {};
enum RESET_3D_FLAGS {};
template <class TObject> struct BSTSmartPointerIntrusiveRefCount;
template <class TObject, template <class> class TRefCount> class BSTSmartPointer;

// src: PDB 1.10.155 (class, the nested class Stack, member; the size, 0x10)
class BGSInventoryItem
{
public:
    class Stack;

private:
    TESBoundObject* pObject;
    unsigned char unknown008[0x8];
};

// src: PDB 1.10.155 (class template, member, the conversion and operator->)
template <class TObject>
class NiPointer
{
public:
    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }

protected:
    TObject* m_pObject;
};

// src: PDB 1.10.155 (class template, member, GetBit)
template <class TFlagBits, class TFlagOwner>
class NiTFlags
{
public:
    bool GetBit(TFlagBits aMask) const { return (Flags & aMask) != 0; }

private:
    TFlagBits Flags;
};

// src: PDB 1.10.155 (base; the size, 0x10)
// src: PDB 1.10.155 (base; the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (base, APP_CULLED_MASK, member, GetAppCulled and GetBit; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    bool GetAppCulled() const { return GetBit(APP_CULLED_MASK); }

protected:
    static const unsigned __int64 APP_CULLED_MASK = 1;

    bool GetBit(unsigned __int64 uMask) const { return m_uFlags.GetBit(uMask); }

    unsigned char unknown028[0xe0];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;  // 108
    unsigned char unknown110[0x10];
};

// src: PDB 1.10.155 (base; the size, 0x140)
class NiNode : public NiAVObject
{
public:
    unsigned char unknown120[0x20];
};

extern NiPointer<NiNode> ScreenSplatter_spRoot;  // ScreenSplatter::spRoot (src: PDB 1.10.155; no shared-map name)

// src: PDB 1.10.155 (class, GetCurrentRoot). Its static spRoot has no shared-map name: GetCurrentRoot reads it through its
// address (the human form's failed test is kept).
class ScreenSplatter
{
public:
    static NiNode* GetCurrentRoot() { return ScreenSplatter_spRoot; }
};

// src: PDB 1.10.155 (class, the virtual functions up to GetBaseActorValue in the PDB's order)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
};

// src: PDB 1.10.155 (class, the first eight bases, the destructor, GetBaseActorValue and the new virtual functions up to
// Is3rdPersonVisible in the PDB's order; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    struct RemoveItemData;

    virtual float GetBaseActorValue(const ActorValueInfo&) const;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation*);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo*);
    virtual void AddDynamicIdleCRC(unsigned int);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int*, unsigned int) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene*);
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch*);
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause*);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3&);
    virtual void UpdateRefLight(float);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData&);
    virtual void AddWornOutfitImpl(BGSOutfit*, bool);
    virtual bool AddWornItem(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, bool,
        BGSEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject*, bool);
    virtual void SendContainerChangedEvent(const TESObjectREFR*, const TESObjectREFR*, const TESBoundObject*, int,
        unsigned int, unsigned short) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>,
        int, TESObjectREFR*, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject*);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject*, bool);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool) const;
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;

protected:
    virtual ~TESObjectREFR();

    unsigned char unknown060[0xb0];
};

// src: PDB 1.10.155 (class, the first base, the destructor, GetBaseActorValue; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    virtual ~Actor();
    virtual float GetBaseActorValue(const ActorValueInfo&) const;

    unsigned char unknown110[0x380];
};

// src: PDB 1.10.155 (class, the first base, the destructor, Is3rdPersonVisible; the size, 0xE10)
class PlayerCharacter : public Actor
{
public:
    virtual ~PlayerCharacter();
    virtual bool Is3rdPersonVisible() const;

    unsigned char unknown490[0x980];
};

extern NiPointer<PlayerCharacter> pPlayer_f;  // pPlayer (src: PDB 1.10.155; no shared-map name)

// src: PDB 1.10.155 (class template, the destructor, QInstance)
template <class TSingleton>
class BSTSingletonImplicit
{
public:
    static TSingleton& QInstance();

protected:
    ~BSTSingletonImplicit();
};

// src: PDB 1.10.155 (class, base, member, the destructor, QAP_RATE_MULT; the size, 0x478)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    ~ActorValue();

    static const ActorValueInfo& QAP_RATE_MULT() { return *QInstance().pAP_RATE_MULT; }

private:
    unsigned char unknown000[0x2b0];
    ActorValueInfo* pAP_RATE_MULT;  // 2b0
    unsigned char unknown2b8[0x1c0];
};

// The function-local static the shared map does not name (src: PDB 1.10.155 for its name)
extern PlayerCamera* DAT_1458ceb28;  // QInstancePtr's pinstanceS, PlayerCamera's singleton

// src: PDB 1.10.155 (struct template: the singleton's static storage)
template <class TObject>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (struct template BSTSDMTraits: the singleton's type and its storage operations; both typedef names are
// ours)
template <class TObject, class TOperations>
struct BSTSDMTraits
{
    typedef TObject ObjectType;
    typedef TOperations OperationsType;
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase: its traits base, its private storage-operations base, the
// destructor, QInstance and QInstancePtr). QInstancePtr's function-local static pinstanceS has no shared-map name for the one
// instance this text uses: QInstancePtr returns it through its address (the human form's failed test is kept).
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::OperationsType
{
    typedef typename TTraits::ObjectType ObjectType;

    static ObjectType& QInstance() { return *QInstancePtr(); }

protected:
    ~BSTSingletonSDMBase();

private:
    // PlayerCamera's pinstanceS
    static ObjectType*& QInstancePtr() { return DAT_1458ceb28; }
};

// src: PDB 1.10.155 (struct template BSTSingletonSDM: the singleton base, the destructor, QInstance)
template <class TObject, template <class> class TOperations>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<TObject, TOperations<TObject> > >
{
    static TObject& QInstance() { return BSTSingletonSDMBase<BSTSDMTraits<TObject, TOperations<TObject> > >::QInstance(); }

protected:
    ~BSTSingletonSDM();
};

// src: PDB 1.10.155 (class, the destructor; the size, 0x38)
class TESCamera
{
public:
    virtual ~TESCamera();

    unsigned char unknown008[0x30];
};

// src: PDB 1.10.155 (class, PerformInputProcessing, member; the size, 0x10)
class BSInputEventReceiver
{
protected:
    virtual void PerformInputProcessing(const InputEvent*) = 0;

    unsigned int uiCurrInputTimeCount;
};

// src: PDB 1.10.155 (class, bases, members, the destructor, QWorldFOV; the size, 0x1B0)
class PlayerCamera : public TESCamera, public BSInputEventReceiver, public BSTSingletonSDM<PlayerCamera, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSink<IdleInputEvent>, public BSTEventSink<UserEventEnabledEvent>, public BSTEventSink<OtherEventEnabledEvent>
{
public:
    virtual ~PlayerCamera();

    float QWorldFOV() const { return fWorldFOV; }

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;  // 64
    unsigned char unknown068[0x100];
    float fWorldFOV;  // 168
    unsigned char unknown16c[0x44];
};

namespace VATSMenuPrivate
{
    // src: PDB 1.10.155 (class, members, the constructor, Capture)
    class GameState
    {
    public:
        GameState();

        void Capture();

    private:
        float fWorldFOV;
        float fActionPointRestoreMult;
        bool bCullFirstPerson;
        bool bCullBloodSplatter;
    };
}

void VATSMenuPrivate::GameState::Capture()
{
    bCullFirstPerson = pPlayer_f->Is3rdPersonVisible();
    bCullBloodSplatter = ScreenSplatter::GetCurrentRoot() ? ScreenSplatter::GetCurrentRoot()->GetAppCulled() : false;
    fWorldFOV = PlayerCamera::QInstance().QWorldFOV();
    fActionPointRestoreMult = pPlayer_f->GetBaseActorValue(ActorValue::QAP_RATE_MULT());
}
}   // namespace f4m_140bd57d0

// @f4 0x140bd5b20
// <lambda_6e54f413942cb7e9552eda5e45c6ab4e>::operator()   vatsmenu.cpp:676
namespace f4m_140bd5b30 {
struct State_140bd5b30
{
    uint32_t flags;                 
    uint32_t unk04;                 
    union
    {
        int32_t* pointer;           
        int32_t values[2];          
    } data;
    uint32_t state;                 
};

bool BSTSmallArrayHeapAllocatorCore_Allocate(State_140bd5b30* object, uint32_t first, uint32_t second, uint32_t third);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(State_140bd5b30* object, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth, uint32_t sixth);

int lambda_6e54f413_op_call(void* unused, State_140bd5b30* object)
{
    uint32_t state = object->state;
    bool accepted = true;
    if (state != 2)
    {
        uint32_t kind = object->flags & 0x7fffffff;
        if (kind < 2)
        {
            if (kind == 0)
                accepted = BSTSmallArrayHeapAllocatorCore_Allocate(object, 2, 4, 8);
            else
                accepted = BSTSmallArrayHeapAllocatorCore_Reallocate(object, 2, state, 0, 0, 4, 8);
        }
    }
    if (accepted)
        object->state = 2;

    *((object->flags & 0x80000000) ? object->data.values : object->data.pointer) = -1;
    ((object->flags & 0x80000000) ? object->data.values : object->data.pointer)[1] = -1;
    return 1;
}
}   // namespace f4m_140bd5b30

// @f4 0x140bd5be0
// VATSMenuPrivate::SetVATSCommandValues   vatsmenu.cpp:896
namespace f4m_140bd5bf0 {
// src: RTTI and matching handle specializations
class TESObjectREFR;
class NiAVObject;
class SpellItem;

extern const unsigned int BSUntypedPointerHandle_hNull;
extern const unsigned int DAT_143782d30;
extern const float DAT_143782d60;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_hNull) {}

private:
    unsigned int value;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned names for the reference count and its release operation
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

class NiAVObject : public NiRefObject {};

template <class T>
class NiPointer {
public:
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }
    operator T*() const { return pointer; }

    NiPointer& operator=(T* next)
    {
        T* previous = pointer;
        if (previous != next) {
            if (next)
                next->IncRefCount();
            pointer = next;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* pointer;
};

// src: reasoned partial declaration of the reference's 3D interface
class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();

    NiAVObject* Get3D() const { return operations->Get3D(this); }

private:
    struct VirtualFunctions {
        std::aligned_storage<0x460, 8>::type precedingOperations;
        NiAVObject* (*Get3D)(const TESObjectREFR*);
    };

    const VirtualFunctions* operations;
};

namespace ActionPoints {
enum Action : unsigned int;
}

namespace BGSBodyPartDefs {
enum LIMB_ENUM : unsigned int;
}

// src: reasoned partial body-part data layout
class BGSBodyPart {
public:
    BGSBodyPartDefs::LIMB_ENUM GetLimb() const
    {
        return static_cast<BGSBodyPartDefs::LIMB_ENUM>(limb);
    }

private:
    std::aligned_storage<0x110, 8>::type bodyPartDataPrefix;
    unsigned int damageData;
    unsigned char flags;
    unsigned char limb;
};

// src: PC_PDB_2019 0x140bd5bf0
struct BSIntrusiveRefCounted {
    unsigned int refCount;
};

class VATSCommand : public BSIntrusiveRefCounted {
public:
    ActionPoints::Action eAction;
    ObjectRefHandle hTarget;
    BGSBodyPartDefs::LIMB_ENUM eLimb;
    NiPointer<NiAVObject> spAimAtObj;
    __declspec(align(16)) std::aligned_storage<224, 8>::type hitData;
    SpellItem* pMeleeImpactEffect;
    float fActionPointCost;
    float fMinActionTime;
    float fActionExecuteDelay;
    float fFakeShotFrequency;
    float fDamageMult;
    unsigned int uiLoadedAmmoCount;
    unsigned char ucFireShots;
    bool bStranger : 1;
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
    bool bAttemptChain : 1;
    bool bAllowWarp : 1;
    bool bMeleeSneakAttack : 1;
};

// src: PC_PDB_2019 0x140fdfef0
class VATS {
public:
    static void InitializeCommand(VATSCommand& command, ObjectRefHandle target, ActionPoints::Action action);
};

namespace VATSMenuPrivate {

// src: PC_PDB_2019 0x140bd5bf0
struct ActionInfo {
    NiPointer<TESObjectREFR> spTarget;
    const BGSBodyPart* pPart;
    NiPointer<NiAVObject> spAimObj;
    ActionPoints::Action eAction;
    unsigned int uiNumRoundsToFire;
    unsigned int uiLoadedAmmoCount;
    float fActionPointCost;
    float fChanceToHit;
    float fDamageMult;
    bool bAttackSuccess;
    bool bCritical;
};

// src: PC_PDB_2019 0x140bd5bf0
void SetVATSCommandValues(VATSCommand& arCommand, const ActionInfo& arAction)
{
    const ObjectRefHandle& target =
        arAction.spTarget ? ObjectRefHandle(static_cast<const ObjectRefHandle&>(arAction.spTarget->GetHandle()))
                          : ObjectRefHandle();
    VATS::InitializeCommand(arCommand, target, arAction.eAction);

    arCommand.bExecuteAction = true;
    arCommand.ucFireShots = static_cast<unsigned char>(arAction.uiNumRoundsToFire);
    arCommand.fFakeShotFrequency = arCommand.ucFireShots == DAT_143782d30 ? DAT_143782d60 : 0.0f;
    arCommand.fDamageMult = arAction.fDamageMult;
    arCommand.fActionPointCost = arAction.fActionPointCost;
    arCommand.uiLoadedAmmoCount = arAction.uiLoadedAmmoCount;
    arCommand.bAttackChanceHit = arAction.bAttackSuccess;

    if (arAction.bCritical) {
        arCommand.bCriticalAttack = true;
        arCommand.bNextShotCausesCritical = true;
        arCommand.bAttackChanceHit = true;
    }

    if (arAction.pPart) {
        arCommand.eLimb = arAction.pPart->GetLimb();
        arCommand.spAimAtObj = arAction.spAimObj.get();
    } else if (arAction.spTarget) {
        arCommand.spAimAtObj = arAction.spTarget->Get3D();
    }
}
}
}   // namespace f4m_140bd5bf0

// @f4 0x140bd5d10
// VATSMenuPrivate::ASFunctionHandler::MapCodeObjectFunctions   vatsmenu.cpp:3575
namespace f4m_140bd5d20 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void VATSMenuPrivate_ASFunctionHandler_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "SelectPart", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "QueueAction", 2);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "StartPlayback", 3);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "CycleTarget", 5);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "ExecuteCritical", 6);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "CancelPlayback", 7);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "onCancel", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "CycleBodyPart", 4);
}
}   // namespace f4m_140bd5d20

// @f4 0x140bd5dd0
// VATSMenuPrivate::ASFunctionHandler::Call   vatsmenu.cpp:3588
namespace f4m_140bd5de0 {
extern "C" void VATSMenuPrivate_VatsMenuObj_SelectPart(void* self, uint32_t a);
extern "C" void VATSMenuPrivate_VatsMenuObj_CancelTargetSelect(void* self);
extern "C" void VATSMenuPrivate_VatsMenuObj_QueueAction(void* self);
extern "C" void VATSMenuPrivate_VatsMenuObj_StartPlayback(void* self);
extern "C" int VATSMenuPrivate_VatsMenuObj_FindNewPartSelection(void* self, uint32_t a);
extern "C" void VATSMenuPrivate_VatsMenuObj_SetMenuState(void* self, uint32_t a);
extern "C" void VATSMenuPrivate_VatsMenuObj_CycleTarget(void* self, bool a);
extern "C" void VATSMenuPrivate_VatsMenuObj_ExecuteCritical(void* self);
extern "C" void VATS_QuitVATSPlayback(void* self, bool a, uint32_t b, uint32_t c);
extern "C" float DAT_1436db8d0;
extern "C" float DAT_1436db8e8;
extern "C" float DAT_1458df584;
extern "C" float DAT_1458df588;
extern "C" void* DAT_1458e2a30;

struct Cls_140bd5de0 {
    uint8_t unk00[0x10];
    void* unk10;
};

struct Arg_140bd5de0 {
    uint8_t unk00[0x20];
    void* unk20;
    uint32_t unk28;
    uint32_t unk2c;
    int32_t unk30;
};

struct Node_140bd5de0 {
    uint8_t unk00[8];
    uint32_t unk08;
    uint8_t unk0c[4];
    uint32_t unk10;
};

extern "C" void VATSMenuPrivate_ASFunctionHandler_Call(Cls_140bd5de0* self, Arg_140bd5de0* arg)
{
    switch (arg->unk30) {
    case 0:
        if (arg->unk28 == 1) {
            Node_140bd5de0* node = static_cast<Node_140bd5de0*>(arg->unk20);
            if ((node->unk08 & 0x8fU) == 4U) {
                VATSMenuPrivate_VatsMenuObj_SelectPart(self->unk10, node->unk10);
            }
        }
        break;
    case 1:
        VATSMenuPrivate_VatsMenuObj_CancelTargetSelect(self->unk10);
        break;
    case 2:
        VATSMenuPrivate_VatsMenuObj_QueueAction(self->unk10);
        break;
    case 3:
        VATSMenuPrivate_VatsMenuObj_StartPlayback(self->unk10);
        break;
    case 4: {
        void* p = self->unk10;
        int r = VATSMenuPrivate_VatsMenuObj_FindNewPartSelection(p, 0);
        if (r != -1) {
            VATSMenuPrivate_VatsMenuObj_SelectPart(p, static_cast<uint32_t>(r));
            VATSMenuPrivate_VatsMenuObj_SetMenuState(p, 3);
            DAT_1458df584 = DAT_1436db8d0;
            DAT_1458df588 = DAT_1436db8e8;
        }
        break;
    }
    case 5:
        VATSMenuPrivate_VatsMenuObj_CycleTarget(self->unk10, true);
        break;
    case 6:
        VATSMenuPrivate_VatsMenuObj_ExecuteCritical(self->unk10);
        break;
    case 7: {
        void* p = self->unk10;
        if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x1238) == 5U) {
            VATS_QuitVATSPlayback(DAT_1458e2a30, true, 0, 0);
        }
        break;
    }
    default:
        break;
    }
}
}   // namespace f4m_140bd5de0

// @f4 0x140bd6cd0
// VATSMenuPrivate::VatsMenuObj::Update   vatsmenu.cpp:1355
namespace f4m_140bd6ce0 {
namespace VATSMenuPrivate { class VatsMenuObj; }

class PlayerCamera {
    friend class VATSMenuPrivate::VatsMenuObj;
    bool QCameraEquals(unsigned int uiCamera) const;
public:
    void UpdateCameraHeading();
};

extern PlayerCamera* DAT_1458ceb28;

class VatsEffectControl {
public:
    static void Update();
};

namespace VATSCamera {
struct StateOutput {
    uint32_t ui0; float f0x, f0y, f0z;
    uint32_t ui1; float f1x, f1y, f1z;
    uint32_t ui2; float f2x, f2y, f2z;
};

struct BaseCamera {
    void Update(float afTimeDelta);
    StateOutput kOutput;
};

struct Camera : BaseCamera {
    uint8_t aucPadding[0xc0 - sizeof(StateOutput)];
};
}

namespace VATSMenuPrivate {
class VatsMenuObj {
public:
    // src: PC_PDB_2019 0x140bd6ce0
    void Update(float afTimeDelta);
private:
    void UpdateState(float afTimeDelta);

    uint8_t aucPadding0[0x120];
    VATSCamera::Camera Camera;
    VATSCamera::StateOutput SavedCameraState;
    uint8_t aucPadding1[5600 - 0x120 - 0xc0 - 0x30];
};
}

void VATSMenuPrivate::VatsMenuObj::Update(float afTimeDelta)
{
    VatsEffectControl::Update();
    if (!DAT_1458ceb28->QCameraEquals(3))
        Camera.Update(afTimeDelta);
    UpdateState(afTimeDelta);
    VATSCamera::StateOutput& kSrc = Camera.kOutput;
    VATSCamera::StateOutput& kDst = SavedCameraState;
    {
        uint32_t u = kSrc.ui0;
        float z = kSrc.f0z, y = kSrc.f0y, x = kSrc.f0x;
        kDst.ui0 = u; kDst.f0x = x; kDst.f0y = y; kDst.f0z = z;
    }
    {
        uint32_t u = kSrc.ui1;
        float x = kSrc.f1x, y = kSrc.f1y, z = kSrc.f1z;
        kDst.ui1 = u; kDst.f1x = x; kDst.f1y = y; kDst.f1z = z;
    }
    {
        uint32_t u = kSrc.ui2;
        float x = kSrc.f2x, y = kSrc.f2y, z = kSrc.f2z;
        kDst.ui2 = u; kDst.f2x = x; kDst.f2y = y; kDst.f2z = z;
    }
    DAT_1458ceb28->UpdateCameraHeading();
}
}   // namespace f4m_140bd6ce0

// @f4 0x140bd6df0
// VATSMenuPrivate::VatsMenuObj::HandleMessage   vatsmenu.cpp:3100
namespace f4m_140bd6e00 {
// Scaleform key event: type 5 is a key press, keyCode follows the Windows arrow-key codes.
struct KeyEvent {
    int type;
    int unk04;
    int keyCode;
};

struct UIMessageData {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    KeyEvent* scaleformEvent;
};

class UIMessage {
public:
    virtual ~UIMessage();
    virtual UIMessageData* QData();
    virtual const UIMessageData* QDataConst();

    uint64_t menu;
    int type;
};

extern float DAT_1436db8d0;
extern float DAT_1436db8e8;
extern float DAT_1458df584;
extern float DAT_1458df588;

struct SelectionMenu {
    int VATSMenuPrivate_VatsMenuObj_FindNewPartSelection(int forward);
    void VATSMenuPrivate_VatsMenuObj_SelectPart(int index);
    void VATSMenuPrivate_VatsMenuObj_SetMenuState(int mode);
    void VATSMenuPrivate_VatsMenuObj_HandleMessage(UIMessage* message);

    int GetState() const { return *reinterpret_cast<const int*>(reinterpret_cast<const uint8_t*>(this) + 0x1238); }
};

// Moves the selection when an arrow key press arrives while the menu is in state 3 or 4.
void SelectionMenu::VATSMenuPrivate_VatsMenuObj_HandleMessage(UIMessage* message)
{
    if (message->QDataConst() && message->type == 5) {
        const UIMessageData* data = message->QDataConst();
        if (GetState() == 3 || GetState() == 4) {
            KeyEvent* key = data->scaleformEvent;
            if (key && key->type == 5) {
                int forward;
                switch (key->keyCode) {
                case 0x25:
                case 0x28:
                    forward = 1;
                    break;
                case 0x26:
                case 0x27:
                    forward = 0;
                    break;
                default:
                    return;
                }
                int index = VATSMenuPrivate_VatsMenuObj_FindNewPartSelection(forward);
                if (index != -1) {
                    VATSMenuPrivate_VatsMenuObj_SelectPart(index);
                    VATSMenuPrivate_VatsMenuObj_SetMenuState(3);
                    DAT_1458df584 = DAT_1436db8d0;
                    DAT_1458df588 = DAT_1436db8e8;
                }
            }
        }
    }
}
}   // namespace f4m_140bd6e00

// @f4 0x140bd9660
// VATSMenuPrivate::VatsMenuObj::StartPlayback   vatsmenu.cpp:2678
namespace f4m_140bd9670 {
struct Object;
struct RefCounted;

struct Object
{
    uint8_t pad0[0x1228];
    int field_1228;
};

struct RefCounted
{
    void** vtable;
    int refCount;
};

struct SmartPtr
{
    uint8_t pad0[0x20];
    RefCounted* ptr;
};

extern "C" __declspec(noalias) bool VATSMenuPrivate_VatsMenuObj_GetCurrentTarget(Object* a1, SmartPtr** a2);
extern "C" void VATSMenuPrivate_VatsMenuObj_SetMenuState(Object* a1, int state);

void VATSMenuPrivate_VatsMenuObj_StartPlayback(Object* __restrict a1)
{
    RefCounted* target = 0;
    {
        union { SmartPtr* sptarget; unsigned char pad_1[8]; }; sptarget = 0;

        if (VATSMenuPrivate_VatsMenuObj_GetCurrentTarget(a1, &sptarget) && a1->field_1228 != 0)
        {
            VATSMenuPrivate_VatsMenuObj_SetMenuState(a1, 5);
        }
        target = (RefCounted*)sptarget;
    }

    if (target != 0)
    {
        auto t1 = (uint8_t*)target;
        RefCounted* ref = (RefCounted*)(t1 + 0x20);
        long oldCount = _InterlockedExchangeAdd((long*)&ref->refCount, -1);
        if (((oldCount - 1) & 0x3ff) == 0)
        {
            void** vt = (void**)ref->vtable;
            return ((void (__stdcall*)(RefCounted*))vt[1])(ref);
        }
    }
}
}   // namespace f4m_140bd9670

// @f4 0x140bd96d0
// VATSMenuPrivate::VatsMenuObj::CycleBodyPart   vatsmenu.cpp:2697
namespace f4m_140bd96e0 {
extern "C" int VATSMenuPrivate_VatsMenuObj_FindNewPartSelection(void* self, int flag);
extern "C" void VATSMenuPrivate_VatsMenuObj_SelectPart(void* self, int index);
extern "C" void VATSMenuPrivate_VatsMenuObj_SetMenuState(void* self, int mode);
extern "C" float DAT_1436db8d0;
extern "C" float DAT_1436db8e8;
extern "C" float DAT_1458df584;
extern "C" float DAT_1458df588;

extern "C" void VATSMenuPrivate_VatsMenuObj_CycleBodyPart(void* self, uint8_t flag)
{
    int index = VATSMenuPrivate_VatsMenuObj_FindNewPartSelection(self, flag == 0 ? 1 : 0);
    if (index == -1) {
        return;
    }
    VATSMenuPrivate_VatsMenuObj_SelectPart(self, index);
    VATSMenuPrivate_VatsMenuObj_SetMenuState(self, 3);
    DAT_1458df584 = DAT_1436db8d0;
    DAT_1458df588 = DAT_1436db8e8;
}
}   // namespace f4m_140bd96e0

// @f4 0x140bd9730
// VATSMenuPrivate::VatsMenuObj::CycleTarget   vatsmenu.cpp:2687
namespace f4m_140bd9740 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace VATSMenuPrivate
{

class VatsMenuObj
{
public:
    void VATSMenuPrivate_VatsMenuObj_CycleTarget(bool forward);

    uint8_t unknown000[0x230];
    int32_t targetCount;
    uint8_t unknown234[0xFFC];
    int32_t selectedTarget;
};

}

void VATSMenuPrivate_VatsMenuObj_SetMenuState(void* object, int state);
void VATSMenuPrivate_VatsMenuObj_SelectTarget(void* object, unsigned int index);

void VATSMenuPrivate::VatsMenuObj::VATSMenuPrivate_VatsMenuObj_CycleTarget(bool forward)
{
    int32_t index = (forward ? 1 : -1) + selectedTarget;
    int32_t count = targetCount;
    if (count > 0)
    {
        if (index < 0)
            index = count - ((-1 - index) % count) - 1;
        else if (index >= count)
            index = index % count;
    }
    VATSMenuPrivate_VatsMenuObj_SetMenuState(this, 3);
    VATSMenuPrivate_VatsMenuObj_SelectTarget(this, (unsigned int)index);
}
}   // namespace f4m_140bd9740

// @f4 0x140bd97b0
// VATSMenuPrivate::VatsMenuObj::PlayCriticalEffects   vatsmenu.cpp:2709
namespace f4m_140bd97c0 {
void SendHUDMessage_ShowVATSCritAppliedAnimation();
char* ImageSpaceModifierInstanceForm_Trigger(char*, float, uint32_t);
extern char* DAT_1459dc3d0;
extern float DAT_142c48d60;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void VATSMenuPrivate_VatsMenuObj_PlayCriticalEffects()
{
    SendHUDMessage_ShowVATSCritAppliedAnimation();
    char* value2 = DAT_1459dc3d0;
    float value3 = DAT_142c48d60;
    char* result4 = ImageSpaceModifierInstanceForm_Trigger(value2, value3, 0);
    if (result4 != 0) {
        *reinterpret_cast<uint32_t*>((result4 + 0x24)) |= 0x8;
    }
}
}   // namespace f4m_140bd97c0

// @f4 0x140bd97f0
// VATSMenuPrivate::VatsMenuObj::ExecuteCritical   vatsmenu.cpp:2718
namespace f4m_140bd9800 {
struct VatsMenuObj {  // src: PDB 1.10.155
    char pad0[0x8];
    char gfObject[0x8];   // BSGFxObject subobject at offset 0x8
    char pad1[0x1228];
    int eStateIndex;      // offset 0x1238
};

struct PlayerObject {  // src: PDB 1.10.155
    char pad0[0xd48];
    float fVATSCriticalCharge;        // offset 0xd48
    unsigned int uiVATSCriticalCount; // offset 0xd4c
};

struct ImageSpaceModifierInstanceForm {  // src: PDB 1.10.155
    char pad0[0x24];
    unsigned int uiFlags;  // offset 0x24
};

extern "C" float DAT_14372fae8;
extern "C" const char DAT_142d27db0[];
extern "C" void* DAT_1458e2a30;
extern "C" void* DAT_1459dc3d0;
extern "C" PlayerObject* pPlayer_f;

extern "C" bool VATS_CanActivateCriticals(void* pVATS);  // VATS::CanActivateCriticals  // src: PDB 1.10.155
extern "C" bool VATS_ApplyCritical(void* pVATS);  // VATS::ApplyCritical  // src: PDB 1.10.155
extern "C" void SendHUDMessage_ShowVATSCritAppliedAnimation();             // SendHUDMessage::ShowVATSCritAppliedAnimation  // src: PDB 1.10.155
extern "C" ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm_Trigger(void* pForm, float strength, void* p);  // ImageSpaceModifierInstanceForm::Trigger  // src: PDB 1.10.155
extern "C" void BSGFxObject_Invoke(void* pObject, const char* pName, void* pArg);  // BSGFxObject::Invoke  // src: PDB 1.10.155

// VATSMenuPrivate::VatsMenuObj::ExecuteCritical  // src: PDB 1.10.155
extern "C" void VATSMenuPrivate_VatsMenuObj_ExecuteCritical(VatsMenuObj* thisPtr) {
    if (thisPtr->eStateIndex == 5 &&
        (!(DAT_14372fae8 > pPlayer_f->fVATSCriticalCharge) ||
         pPlayer_f->uiVATSCriticalCount > 0) &&
        VATS_CanActivateCriticals(DAT_1458e2a30) &&
        VATS_ApplyCritical(DAT_1458e2a30))
    {
        SendHUDMessage_ShowVATSCritAppliedAnimation();
        ImageSpaceModifierInstanceForm* pInstance = ImageSpaceModifierInstanceForm_Trigger(DAT_1459dc3d0, 1.0f, nullptr);
        if (pInstance != nullptr) {
            pInstance->uiFlags |= 8u;
        }
        if (DAT_14372fae8 > pPlayer_f->fVATSCriticalCharge &&
            pPlayer_f->uiVATSCriticalCount == 0)
        {
            BSGFxObject_Invoke(&thisPtr->gfObject, DAT_142d27db0, nullptr);
        }
    }
}
}   // namespace f4m_140bd9800

// @f4 0x140bd98f0
// VATSMenuPrivate::VatsMenuObj::CancelTargetSelect   vatsmenu.cpp:2739
namespace f4m_140bd9900 {
struct VatsMenuObj;
struct Object2;
struct Object3;

struct VatsMenuObj
{
    uint8_t pad0[0x6a0];
    unsigned char m6a0;
    uint8_t pad6a1[0xb87];
    int m1228;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0xb78];
    int mb88;
};

struct Object3
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0xa0];
    int mb0;
};

extern void* DAT_1458d0ac8;
extern void* DAT_1458e2a30;
extern char DAT_142d17440[];
void VATSMenuPrivate_VatsMenuObj_RefreshActions(VatsMenuObj*, unsigned char);
void BSTArray_DestructItems(Object2*, int, int);
void VATS_RemoveLastCommand(void*);
void UIUtils_PlayMenuSound(const char*);
void* InterfaceStrings_QVATSMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void VATSMenuPrivate_VatsMenuObj_CancelTargetSelect(VatsMenuObj* apThis)
{
    if (apThis->m1228 != 0)
    {
        Object2* sub = (Object2*)((uint8_t*)apThis + 0x6a0);
        void* value2;
        if ((sub->m0 & 0x80000000) != 0)
        {
            value2 = (uint8_t*)sub + 8;
        }
        else
        {
            value2 = *(void**)((uint8_t*)sub + 8);
        }
        Object3* sub2 = (Object3*)((uint8_t*)value2 + (((unsigned __int64)(unsigned int)(sub->mb88 - 1)) * 0xb8));
        void* value5;
        if (sub2->mb0 == 0)
        {
            value5 = 0;
        }
        else
        {
            void* value4;
            if ((sub2->m0 & 0x80000000) != 0)
            {
                value4 = (uint8_t*)sub2 + 8;
            }
            else
            {
                value4 = *(void**)((uint8_t*)sub2 + 8);
            }
            value5 = value4;
        }
        void* value7 = 0;
        if (sub2->mb0 != 0)
        {
            void* value6;
            if ((sub2->m0 & 0x80000000) != 0)
            {
                value6 = (uint8_t*)sub2 + 8;
            }
            else
            {
                value6 = *(void**)((uint8_t*)sub2 + 8);
            }
            value7 = (uint8_t*)value6 + (((unsigned __int64)(unsigned int)sub2->mb0) * 0x38);
        }
        if (value5 != value7)
        {
            void* cur = value5;
            do
            {
                VATS_RemoveLastCommand(DAT_1458e2a30);
                cur = (uint8_t*)cur + 0x38;
            } while (cur != value7);
        }
        BSTArray_DestructItems(sub, sub->mb88 - 1, 1);
        --sub->mb88;
        VATSMenuPrivate_VatsMenuObj_RefreshActions(apThis, 1);
        UIUtils_PlayMenuSound("UIMenuCancel");
        return;
    }
    void* value14 = DAT_1458d0ac8;
    void* result4 = InterfaceStrings_QVATSMenu();
    UIMessageQueue_AddMessage(value14, result4, 3);
}
}   // namespace f4m_140bd9900

// @f4 0x140bd9a10
// VATSMenuPrivate::VatsMenuObj::ProcessEvent   vatsmenu.cpp:3502
namespace f4m_140bd9a20 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

class ActorValueInfo;
class TBO_InstanceData;

// The weapon record; its bases are not modelled.  src: PC_PDB_2019 (TESObjectWEAP)
class TESObjectWEAP {
public:
    // The weapon's instance data.  src: PC_PDB_2019 (TESObjectWEAP::InstanceData, 312 bytes)
    struct InstanceData {
        void* vtable;
        uint32_t uiRefCount;
        void* pAttackSound;
        void* pAttackSound2D;
        void* pAttackLoop;
        void* pAttackFailSound;
        void* pIdleSound;
        void* pEquipSound;
        void* pUnEquipSound;
        void* pFastEquipSound;
        void* pBlockBashData;
        void* pImpactDataSet;
        void* pNPCAddAmmoList;
        void* pAmmo;
        void* pEquipSlot;
        void* pEffect;
        void* pKeywords;
        void* pAimModel;
        void* pZoomData;
        void* pRangedData;
        void* pEnchantments;
        void* pMaterialSwapA;
        void* pDamageTypesA;
        void* pActorValuesA;
        float fAttackSeconds;
        float fReloadSpeed;
        float fSpeed;
        float fReach;
        float fMinRange;
        float fMaxRange;
        float fAttackDelaySec;
        float fDamageToWeaponMult;
        float fOutOfRangeDamageMult;
        float fSecondaryDamage;
        float fCriticalChargeBonus;
        float fWeight;
        float fSoundLevelMult;
        float fAttackActionPointCost;
        float fFullPowerSeconds;
        float fMinPowerPerShot;
        float fColorRemappingIndex;
        float fCriticalDamageMult;
        int eStaggerValue;
        uint32_t uiValue;
        uint32_t uiFlags;
        int eSoundLevel;
        int eHitBehavior;
        ActorValueInfo* pSkill;
        ActorValueInfo* pResistance;
        uint16_t usAmmoCapacity;
        uint16_t usAttackDamage;
        uint16_t usRank;
        uint8_t cAccuracyBonus;
        char eType;
    };

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    InstanceData WeaponData;
};

// A form together with its instance data.  src: PC_PDB_2019 (BGSObjectInstanceT<TESObjectWEAP>)
template <class T>
struct BGSObjectInstanceT {
    T* pObject;
    TBO_InstanceData* pInstanceData;
};

// The first bases of a reference; not modelled.  src: PC_PDB_2019 (TESObjectREFR)
class Unknown140bd9a20Form {
public:
    virtual ~Unknown140bd9a20Form();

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
};

// The actor value interface of a reference.  src: PC_PDB_2019 (ActorValueOwner); order: modding community
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& akInfo);
    virtual float GetPermanentActorValue(const ActorValueInfo& akInfo);
    virtual float GetBaseActorValue(const ActorValueInfo& akInfo);
    virtual void SetBaseActorValue(const ActorValueInfo& akInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& akInfo, float afDelta);
    virtual void ModActorValue(int aeModifier, const ActorValueInfo& akInfo, float afDelta);
};

class TESObjectREFR : public Unknown140bd9a20Form, public ActorValueOwner {
};

class Actor : public TESObjectREFR {
public:
    const ActorValueInfo& GetActionCostActorValue() const;  // src: PC_PDB_2019 0x140df7770
};

// The player.
extern Actor* pPlayer_f;

// fVATSAPCostWeaponThrown.  src: image (the setting's key)
extern SettingT<GameSettingCollection> fVATSAPCostWeaponThrown_f;

// A reference-counted pointer.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    T* get() const { return m_pObject; }

    T* m_pObject;
};

class Projectile;

// Sent when a weapon fires.  src: PC_PDB_2019 (WeaponFiredEvent)
class WeaponFiredEvent {
public:
    const BGSObjectInstanceT<TESObjectWEAP>& rWeapon;
    const NiPointer<TESObjectREFR> spShooter;
    const void* rLaunchedProjectileA;
};

namespace VATSMenuPrivate {

// The VATS menu's event object.  src: PC_PDB_2019 (VATSMenuPrivate::VatsMenuObj)
class VatsMenuObj : public BSTEventSink<WeaponFiredEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const WeaponFiredEvent& arEvent, BSTEventSource<WeaponFiredEvent>*);
};

// Charges the player's action points for a thrown weapon (types 10 and 11) fired in VATS.
// src: PC_PDB_2019 0x140bd9a20
BSEventNotifyControl VatsMenuObj::ProcessEvent(const WeaponFiredEvent& arEvent, BSTEventSource<WeaponFiredEvent>*)
{
    Actor* pPlayer = pPlayer_f;
    if (arEvent.spShooter.get() == pPlayer) {
        TESObjectWEAP* pWeapon = arEvent.rWeapon.pObject;
        if (pWeapon && (pWeapon->WeaponData.eType == 10 || pWeapon->WeaponData.eType == 11)) {
            pPlayer->ModActorValue(2, pPlayer->GetActionCostActorValue(), -fVATSAPCostWeaponThrown_f.uValue.f);
        }
    }
    return BSEventNotify_Continue;
}

}
}   // namespace f4m_140bd9a20

// @f4 0x140bd9aa0
// VATSMenuPrivate::VatsMenuObj::ProcessEvent   vatsmenu.cpp:3513
namespace f4m_140bd9ab0 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

class ActorValueInfo;
class BGSKeyword;
class TBO_InstanceData;

// A form: the form ID lies at 0x14.  src: PC_PDB_2019 (TESForm)
class TESForm {
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1b;
    uint32_t unk1c;
};

// The keyword interface of a form.  src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase {
public:
    virtual void Unk00();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData);
};

// The base form component.  src: PC_PDB_2019 (BaseFormComponent)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// The keywords of a form.  src: PC_PDB_2019 (BGSKeywordForm)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

// The first bases of a reference past the form; not modelled.  src: PC_PDB_2019 (TESObjectREFR)
class Unknown140bd9ab0RefBase : public TESForm {
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

// The actor value interface of a reference.  src: PC_PDB_2019 (ActorValueOwner); order: modding community
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& akInfo);
    virtual float GetPermanentActorValue(const ActorValueInfo& akInfo);
    virtual float GetBaseActorValue(const ActorValueInfo& akInfo);
    virtual void SetBaseActorValue(const ActorValueInfo& akInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& akInfo, float afDelta);
    virtual void ModActorValue(int aeModifier, const ActorValueInfo& akInfo, float afDelta);
};

class TESObjectREFR : public Unknown140bd9ab0RefBase, public ActorValueOwner {
};

class Actor : public TESObjectREFR {
public:
    const ActorValueInfo& GetActionCostActorValue() const;  // src: PC_PDB_2019 0x140df7770
};

// The player.
extern Actor* pPlayer_f;

// The keyword of the items whose use costs action points in VATS.
extern BGSKeyword* DAT_1459dcb78;

// src: f4decomp_symbols.json (the setting's real name)
extern SettingT<GameSettingCollection> fVATSAPCostStimpak;

// Sent when an item moves between containers.  src: PC_PDB_2019 (TESContainerChangedEvent)
struct TESContainerChangedEvent {
    uint32_t uiOldContainerFormID;
    uint32_t uiNewContainerFormID;
    uint32_t uiBaseObjFormID;
    int32_t iItemCount;
    uint32_t uiReferenceFormID;
    uint16_t usUniqueID;
};

namespace VATSMenuPrivate {

// The VATS menu's event object.  src: PC_PDB_2019 (VATSMenuPrivate::VatsMenuObj); only this sink is modelled
class VatsMenuObj : public BSTEventSink<TESContainerChangedEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const TESContainerChangedEvent& arEvent, BSTEventSource<TESContainerChangedEvent>*);
};

// Charges the player's action points when an item with the keyword leaves the player's inventory without going to
// another container.
// src: PC_PDB_2019 0x140bd9ab0
BSEventNotifyControl VatsMenuObj::ProcessEvent(const TESContainerChangedEvent& arEvent, BSTEventSource<TESContainerChangedEvent>*)
{
    if (arEvent.uiOldContainerFormID == pPlayer_f->iFormID && arEvent.uiNewContainerFormID == 0) {
        BGSKeywordForm* pKeywords = BGSKeywordForm::GetFormAsKeywordForm(TESForm::GetFormByNumericID(arEvent.uiBaseObjFormID));
        if (pKeywords && pKeywords->HasKeyword(DAT_1459dcb78, nullptr)) {
            Actor* pPlayer = pPlayer_f;
            pPlayer->ModActorValue(2, pPlayer->GetActionCostActorValue(), -fVATSAPCostStimpak.uValue.f);
        }
    }
    return BSEventNotify_Continue;
}

}
}   // namespace f4m_140bd9ab0

// @f4 0x140bd9b50
// VATSMenuPrivate::VatsMenuObj::ShouldHandleEvent   vatsmenu.cpp:3337
namespace f4m_140bd9b60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual Object2* vf2();
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

extern int DAT_145a591e8;
extern int DAT_145a68ff8;
extern void* DAT_145a591e0;
extern void* DAT_145a68ff0;
Object3* UserEvents_QCursor(void*);
void* BSFixedString_ctor(void*, const char*);
void* atexit_f(void (*)());
void QLook_2_destroy_LookStr();
void QChangePart_2_destroy_ChangePartStr();

bool VATSMenuPrivate_VatsMenuObj_ShouldHandleEvent(void* apArg1, Object* apArg2)
{
    if ((DAT_145a591e8 & 1) == 0)
    {
        DAT_145a591e8 = DAT_145a591e8 | 1;
        BSFixedString_ctor(&DAT_145a591e0, "Look");
        atexit_f(QLook_2_destroy_LookStr);
    }
    Object2* result3 = (Object2*)apArg2->vf2();
    if ((void*)result3->m0 != (void*)DAT_145a591e0)
    {
        if ((DAT_145a68ff8 & 1) == 0)
        {
            DAT_145a68ff8 = DAT_145a68ff8 | 1;
            BSFixedString_ctor(&DAT_145a68ff0, "ChangePart");
            atexit_f(QChangePart_2_destroy_ChangePartStr);
        }
        Object2* result6 = (Object2*)apArg2->vf2();
        if ((void*)result6->m0 != (void*)DAT_145a68ff0)
        {
            Object3* result7 = (Object3*)UserEvents_QCursor(DAT_145a68ff0);
            Object2* result8 = (Object2*)apArg2->vf2();
            if ((void*)result8->m0 != (void*)result7->m0 && apArg2->m10 != 0)
            {
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_140bd9b60

// @f4 0x140bd9f40
// VATSMenuPrivate::VatsMenuObj::HandleEvent   vatsmenu.cpp:3341
namespace f4m_140bd9f50 {
void VATSMenuPrivate_VatsMenuObj_MousePickLimb(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void VATSMenuPrivate_VatsMenuObj_HandleEvent(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x1188));
    if (value1 != 5) {
        VATSMenuPrivate_VatsMenuObj_MousePickLimb((arg0 - 0xB0));
        *reinterpret_cast<uint32_t*>((arg1 + 0x24)) = 2;
        return;
    }
    *reinterpret_cast<uint32_t*>((arg1 + 0x24)) = 2;
}
}   // namespace f4m_140bd9f50

// @f4 0x140bda0c0
// VATSMenuPrivate::VatsMenuObj::AppendShaderFXInfos   vatsmenu.cpp:1335
namespace f4m_140bda0d0 {
extern "C" void BSGFxShaderFXTarget_AppendShaderFXInfos(void* self, void* a, void* b);

struct Cls_140bda0d0 {
    uint8_t unk00[0x280];
    uint32_t unk280;
    uint8_t unk284[4];
    void* unk288;
    uint8_t unk290[0x78];
    uint32_t unk308;
};

extern "C" void VATSMenuPrivate_VatsMenuObj_AppendShaderFXInfos(Cls_140bda0d0* self, void* a, void* b)
{
    BSGFxShaderFXTarget_AppendShaderFXInfos(self, a, b);
    uint32_t eax = self->unk308;
    void** rbx;
    if (eax == 0) {
        rbx = nullptr;
    } else if (self->unk280 & 0x80000000U) {
        rbx = &self->unk288;
    } else {
        rbx = static_cast<void**>(self->unk288);
    }
    void** rsi = nullptr;
    if (eax != 0) {
        void* base;
        if (self->unk280 & 0x80000000U) {
            base = &self->unk288;
        } else {
            base = self->unk288;
        }
        rsi = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(base) + static_cast<uint64_t>(eax) * 8);
    }
    if (rbx != rsi) {
        do {
            void* rcx = *rbx;
            void** vtbl = *static_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, void*, void*)>(vtbl[1])(rcx, a, b);
            ++rbx;
        } while (rbx != rsi);
    }
}
}   // namespace f4m_140bda0d0

// @f4 0x140bda180
// VATSMenuPrivate::VatsMenuObj::OnCritAnimationComplete   vatsmenu.cpp:1347
namespace f4m_140bda190 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Sub_140bda190 {
    uint8_t unk00[8];
    uint8_t flag8;
    uint8_t flag9;
    uint8_t unka[2];
    BSSpinLock lock;
};

struct Obj_140bda190 {
    uint8_t unk00[0x1578];
    Sub_140bda190 sub;
};

extern "C" void BSTValueEventSource_BroadcastEvent(Sub_140bda190* sub);

void VATSMenuPrivate_VatsMenuObj_OnCritAnimationComplete(Obj_140bda190* self) {
    Sub_140bda190* sub = &self->sub;
    LockGuard guard(&sub->lock);
    if (sub->flag9) {
        sub->flag8 = 0;
    } else {
        sub->flag8 = 0;
        sub->flag9 = 1;
    }
    BSTValueEventSource_BroadcastEvent(sub);
}
}   // namespace f4m_140bda190

// @f4 0x140bdb790
// VATSMenuPrivate::VatsMenuObj::GetCurrentTarget   vatsmenu.cpp:2946
namespace f4m_140bdb7a0 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&iRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long iRefCount;    // 0x08
};

class TESObjectREFR
{
public:
    char pad00[0x20];
    BSHandleRefObject kHandleRefObject;     // 0x20 (BSHandleRefObject base)
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->kHandleRefObject.IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->kHandleRefObject.DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pOld = m_pObject;
        T* pNew = arPointer.m_pObject;
        if (pOld != pNew)
        {
            if (pNew)
                pNew->kHandleRefObject.IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->kHandleRefObject.DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

template <class T>
class BSTArray_140bdb7a0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
};

namespace VATSMenuPrivate {

struct TargetHeading
{
    uint32_t uiTargetIndex;
    float fHeading;
};

class VatsMenuObj
{
public:
    char pad000[0x220];
    BSTArray_140bdb7a0<NiPointer<TESObjectREFR> > TargetsA;          // 0x220
    BSTArray_140bdb7a0<TargetHeading> TargetsByHeadingA;             // 0x238
    char pad250[0x1230 - 0x250];
    unsigned int uiHeadingTargetIndex;                               // 0x1230

private:
    bool GetCurrentTarget(NiPointer<TESObjectREFR>& aspTarget);
};

// src: PC_PDB_2019 0x140bdb7a0
bool VatsMenuObj::GetCurrentTarget(NiPointer<TESObjectREFR>& aspTarget)
{
    if (uiHeadingTargetIndex < TargetsByHeadingA.size)
        aspTarget = TargetsA[TargetsByHeadingA[uiHeadingTargetIndex].uiTargetIndex];
    else
        aspTarget = 0;
    return aspTarget.m_pObject != 0;
}

}
}   // namespace f4m_140bdb7a0

// @f4 0x140bde3b0
// VATSMenuPrivate::VatsMenuObj::UpdateOcclusionQueries   vatsmenu.cpp:2308
namespace f4m_140bde3c0 {
struct OcclusionQueryFunctor {
  OcclusionQueryFunctor() {}
};

struct PartEntry {
  virtual void Update(uint32_t index) = 0;
  virtual void Finish(uint32_t index) = 0;
  virtual void Reset(uint32_t index) = 0;
};

struct PartArray {
  PartEntry** data;
  uint32_t capacity;
  uint32_t size;
};

struct VatsMenuObj {
  uint8_t pad0[0x310];
  uint8_t parts[0x129c];
  float totalTimer;
  float queryTimer;
};

extern float DAT_143782d90;

void BSTArray_ForEach_3(void* rawArray, const OcclusionQueryFunctor&)
{
  PartArray* array = reinterpret_cast<PartArray*>(rawArray);
  for (uint32_t i = 0; i < array->size; ++i) {
    PartEntry* entry = array->data[i];
    if (!entry) {
      continue;
    }
    entry->Update(i);
    entry->Finish(i + 1);
    entry->Reset(i + 2);
    entry->Update(i + 3);
    entry->Finish(i + 4);
    entry->Reset(i + 5);
    entry->Update(i + 6);
    entry->Finish(i + 7);
    entry->Reset(i + 8);
    entry->Update(i + 9);
    entry->Finish(i + 10);
    entry->Reset(i + 11);
    entry->Update(i + 12);
    entry->Finish(i + 13);
    entry->Reset(i + 14);
    entry->Update(i + 15);
    entry->Finish(i + 16);
    entry->Reset(i + 17);
  }
}

void VATSMenuPrivate_VatsMenuObj_UpdateOcclusionQueries(VatsMenuObj* self, float deltaTime)
{
  self->totalTimer += deltaTime;
  self->queryTimer += deltaTime;
  if (self->queryTimer >= DAT_143782d90) {
    self->queryTimer = 0.0f;
    BSTArray_ForEach_3(&self->parts, OcclusionQueryFunctor());
  }
}
}   // namespace f4m_140bde3c0

// @f4 0x140bde400
// VATSMenuPrivate::VatsMenuObj::InitializeVATSPredictionCommand   vatsmenu.cpp:3442
namespace f4m_140bde410 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x1c];
    unsigned char m20; // +0x20
    uint8_t pad21[0x100];
    unsigned char m121; // +0x121
};

struct Object3
{
    uint8_t pad0[0xc4];
    int mc4; // +0xc4
};


void BSTSmartPointerIntrusiveRefCount_Release(void*);
unsigned char ActionPoints_IsAttackAction(int);
void VATSMenuPrivate_SetVATSCommandValues(void*, void*, void*, unsigned char);
void HitData_InitializeHitData(Object3*, void*);

void VATSMenuPrivate_VatsMenuObj_InitializeVATSPredictionCommand(void* apArg1, Object2* apArg2, Object* apArg3, unsigned char apArg4)
{
    void* tmp;
    VATSMenuPrivate_SetVATSCommandValues(apArg2, apArg3, apArg3, apArg4);
    if (ActionPoints_IsAttackAction(apArg3->m18) != 0)
    {
        if (apArg4 != 0)
        {
            apArg2->m121 |= -0x80;
        }
        tmp = apArg2;
        Object3* sub = (Object3*)&apArg2->m20;
        sub->mc4 |= 0x3000;
        if (apArg2 != 0)
        {
            _InterlockedIncrement((long*)&apArg2->m0);
        }
        HitData_InitializeHitData(sub, &tmp);
        BSTSmartPointerIntrusiveRefCount_Release(tmp);
    }
}
}   // namespace f4m_140bde410

// @f4 0x140bde490
// VATSMenuPrivate::VatsMenuObj::InitializeVATSPlaybackCommand   vatsmenu.cpp:3459
namespace f4m_140bde4a0 {
namespace BGSBodyPartDefs { enum LIMB_ENUM { Torso, LimbCount = 26 }; }
class ActorValueInfo {
public:
    char valueData[0x170];
    int eAVType;
};
class BGSBodyPart {
public:
    char nodeAndPartData[0x100];
    ActorValueInfo *pActorValue;
    char damageData[0xf];
    unsigned char ucToHitChance;
};
class BGSBodyPartData {
public:
    BGSBodyPart *GetBodyPart(BGSBodyPartDefs::LIMB_ENUM) const;
};
class Actor;
class TESObjectREFR : public TESForm {
public:
    Actor *AsActor();
};
class Actor : public TESObjectREFR {
public:
    BGSBodyPartData *GetBodyPartData() const;
};
inline Actor *TESObjectREFR::AsActor() { return cFormType == 0x41 ? static_cast<Actor*>(this) : 0; }
class VATSCommand;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
public:
    T *ptr;
    BSTSmartPointer(T *p) : ptr(p) { if (p) _InterlockedIncrement(&p->uiRefCount); }
    ~BSTSmartPointer();
};
extern void BSTSmartPointerIntrusiveRefCount_Release(VATSCommand*);
template<> inline BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer() { BSTSmartPointerIntrusiveRefCount_Release(ptr); }
class HitData {
public:
    char hitFields[0xe0];
    void InitializeHitData(const BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>&);
};
class VATSCommand {
public:
    long uiRefCount;
    unsigned eAction, hTarget;
    BGSBodyPartDefs::LIMB_ENUM eLimb;
    char aimFields[16];
    HitData hitData;
    char commandState[0x22];
    unsigned char bShotFired : 1, bCriticalAttack : 1, bSyncedAnim : 1, bAttemptChain : 1, bAllowWarp : 1;
};
namespace BSRandom { unsigned UnsignedInt(unsigned); }
class ActionPoints { public: enum Action {}; };
extern bool ActionPoints_IsMeleeAttackAction(ActionPoints::Action);
extern bool ActionPoints_IsAttackAction(ActionPoints::Action);

template<class T, unsigned Capacity> struct WeightedChooser {
    T values[Capacity];
    unsigned weights[Capacity], total, count;
    WeightedChooser() : total(0), count(0) {}
    void Add(T value, unsigned weight) {
        if (count < Capacity) {
            total += weight;
            weights[count] = weight;
            values[count] = value;
            ++count;
        }
    }
    T Choose(T fallback) const {
        unsigned roll = BSRandom::UnsignedInt(total);
        for (unsigned i = 0; i < count; ++i) {
            if (roll < weights[i])
                return values[i];
            roll -= weights[i];
        }
        return fallback;
    }
};
template<class T, unsigned N> struct BSTSmallArray {
    unsigned capacity;
    union { T local[N]; T *heap; } buffer;
    BSTArrayBase count;
    T &operator[](unsigned i) { return (capacity & 0x80000000 ? buffer.local : buffer.heap)[i]; }
};
namespace VATSMenuPrivate {
struct ActionInfo {
    TESObjectREFR *spTarget;
    const BGSBodyPart *pPart;
    void *spAimObj;
    ActionPoints::Action eAction;
};
void SetVATSCommandValues(VATSCommand&, const ActionInfo&);
class VatsMenuObj {
    char menuState[0x250];
    BSTSmallArray<bool,26> BodyPartTargetableA;
    void InitializeVATSPlaybackCommand(VATSCommand&, const ActionInfo&) throw();
};
// src: PC_PDB_2019 0x140bde4a0
void VatsMenuObj::InitializeVATSPlaybackCommand(VATSCommand &arCommand, const ActionInfo &arAction) throw() {
    using namespace BGSBodyPartDefs;
    SetVATSCommandValues(arCommand, arAction);
    if (ActionPoints_IsMeleeAttackAction(arAction.eAction)) {
        Actor *target = arAction.spTarget->AsActor();
        BGSBodyPartData *parts = target ? target->GetBodyPartData() : 0;
        LIMB_ENUM limb = Torso;
        if (parts) {
            WeightedChooser<LIMB_ENUM,LimbCount> limbChooser;
            for (unsigned i = 0; i < LimbCount; ++i) {
                if (BodyPartTargetableA[i]) {
                    BGSBodyPart *part = parts->GetBodyPart(static_cast<LIMB_ENUM>(i));
                    if (part && part->pActorValue && part->pActorValue->eAVType == 5)
                        limbChooser.Add(static_cast<LIMB_ENUM>(i), part->ucToHitChance);
                }
            }
            limb = limbChooser.Choose(Torso);
        }
        arCommand.bAllowWarp = true;
        arCommand.eLimb = limb;
    }
    if (ActionPoints_IsAttackAction(arAction.eAction))
        arCommand.hitData.InitializeHitData(&arCommand);
}
}
}   // namespace f4m_140bde4a0

// @f4 0x140bdeae0
// <lambda_576cd9ced85f7d22aaee724aa2f35380>::operator()   vatsmenu.cpp:1959
namespace f4m_140bdeaf0 {
struct RefCounted_140bdeaf0 {
    virtual void Unk00();
    virtual void Unk08();
    long refCount;
};

struct Holder_140bdeaf0 {
    RefCounted_140bdeaf0** ptr;
};

extern "C" bool lambda_576cd9ce_op_call(Holder_140bdeaf0* self, void* src)
{
    RefCounted_140bdeaf0** slot = self->ptr;
    RefCounted_140bdeaf0* incoming = *reinterpret_cast<RefCounted_140bdeaf0**>(reinterpret_cast<uint8_t*>(src) + 0x10);
    RefCounted_140bdeaf0* old = *slot;
    if (old != incoming) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *slot = incoming;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                old->Unk08();
            }
        }
    }
    return *self->ptr == nullptr;
}
}   // namespace f4m_140bdeaf0

// @f4 0x140bdeb80
// <lambda_4f0f5dedbf81ee8a9b4d04d19f6a670a>::operator()   vatsmenu.cpp:2091
namespace f4m_140bdeb90 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    float Length() const;

    float w;
};

extern const __m128 DirectX_g_XMInfinity;   // four +infinity floats (no map name)

inline float Length3(const NiPoint3A& arV)
{
    __m128 V = _mm_load_ps(&arV.x);
    __m128 V1 = _mm_mul_ps(V, V);
    __m128 vTemp = _mm_shuffle_ps(V1, V1, _MM_SHUFFLE(1, 2, 1, 2));
    V1 = _mm_add_ss(V1, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
    V1 = _mm_add_ss(V1, vTemp);
    __m128 vLen = _mm_sqrt_ps(_mm_shuffle_ps(V1, V1, _MM_SHUFFLE(0, 0, 0, 0)));
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(_mm_load_ps((const float*)&DirectX_g_XMInfinity), vLen), vLen));
}

inline float NiPoint3A::Length() const { return Length3(*this); }

class Actor
{
public:
    const NiPoint3& GetLocationOnActor() const;
};

extern Actor* pPlayer_f;   // the player
extern SettingT<GameSettingCollection> sVATSMsgRemoveMeleeCommand;

namespace SendHUDMessage
{
void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

// A VATS command (only the target location is modelled; name reasoned).
class VATSCommand
{
public:
    char cPad000[0xd0];
    NiPoint3 kTargetLocation;   // 0xd0
};

// An action group: a small array of commands (local storage of 21 pointers).
class VATSActionGroup
{
public:
    unsigned int GetSize() const { return uiSize; }
    VATSCommand* const& operator[](unsigned int auiIndex) const { return GetData()[auiIndex]; }
    VATSCommand* const* GetData() const { return (uiCapacityAndFlags & 0x80000000) ? kLocal : pHeap; }

    unsigned int uiCapacityAndFlags;   // 0x00 (bit 31: local storage)
    union
    {
        VATSCommand** pHeap;           // 0x08
        VATSCommand* kLocal[21];       // 0x08
    };
    unsigned int uiSize;               // 0xb0
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    int Find(const T& akItem) const
    {
        int iFound = -1;
        for (unsigned int i = 0; i < size && iFound == -1; ++i)
        {
            if (static_cast<const T*>(this->data)[i] == akItem)
                iFound = i;
        }
        return iFound;
    }
};

class VATSMenu
{
public:
    char cPad000[0x220];
    BSTArray<VATSCommand*> kSelectedCommands;   // 0x220
    char cPad238[0x1388];
    float fMeleeRange;            // 0x15c0
    char cPad15c4[0xb];
    bool bCheckMeleeRange;        // 0x15cf
};

// The closure of the VATSMenu.cpp lambda (captures the menu and a "removed any" flag by reference).
struct lambda_4f0f5dedbf81ee8a9b4d04d19f6a670a
{
    BSContainer::ForEachResult operator()(VATSActionGroup& arActionGroup, bool& arShouldRemove) const;

    VATSMenu* pThis;
    bool& rbRemovedAny;
};

// src: PC_PDB_2019 0x140bdeb90
BSContainer::ForEachResult lambda_4f0f5dedbf81ee8a9b4d04d19f6a670a::operator()(VATSActionGroup& arActionGroup, bool& arShouldRemove) const
{
    arShouldRemove = arActionGroup.GetSize() == 0 || pThis->kSelectedCommands.Find(arActionGroup[0]) == -1;
    if (!arShouldRemove && pThis->bCheckMeleeRange)
    {
        VATSCommand* pCommand = arActionGroup[0];
        const NiPoint3& kLocation = pPlayer_f->GetLocationOnActor();
        NiPoint3A kDelta;
        kDelta.x = kLocation.x - pCommand->kTargetLocation.x;
        kDelta.y = kLocation.y - pCommand->kTargetLocation.y;
        kDelta.z = kLocation.z - pCommand->kTargetLocation.z;
        if (kDelta.Length() > pThis->fMeleeRange)
        {
            SendHUDMessage::ShowHUDMessage(sVATSMsgRemoveMeleeCommand.uValue.str, 0, true, true);
            arShouldRemove = true;
        }
    }
    rbRemovedAny = rbRemovedAny || arShouldRemove;
    return BSContainer::kContinue;
}
}   // namespace f4m_140bdeb90

// @f4 0x140bded50
// <lambda_1d21f37da344e96f7548a5f0e8d636a0>::operator()   vatsmenu.cpp:2139
namespace f4m_140bded60 {
void BSTArray_ForEach_4(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_1d21f37d_op_call(char* arg0, char* arg1)
{
    struct Local20 {
        char* f0;
        void* f8;
    };
    Local20 out1;
    uint8_t out2;
    char* value1 = *reinterpret_cast<char**>(arg0);
    out1.f0 = arg1;
    out2 = 0x0;
    out1.f8 = &out2;
    BSTArray_ForEach_4((value1 + 0x6A0), &out1);
    uint8_t value3 = out2;
    return value3;
}
}   // namespace f4m_140bded60

// @f4 0x140bdedb0
// <lambda_60c89b6a8ac703f46f0ecb158ccf3a58>::operator()   vatsmenu.cpp:2149
namespace f4m_140bdedc0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x18];
    unsigned char m1c; // +0x1c
};

struct Object2
{
    Object3* m0; // +0x0
    Object4* m8; // +0x8
    Object7* m10; // +0x10
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    Object5* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x6a0];
    unsigned char m6a0; // +0x6a0
};

struct Object6
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};

struct Object7
{
    uint8_t pad0[0x220];
    unsigned char m220; // +0x220
};

struct Object8
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object9
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
unsigned char VATSMenuPrivate_IsValidVATSTarget_2(void*, int);
void* BSTArray_Add_3(void*, void*);
void* BSTArray_ForEach_4(void*, void*, int);

int lambda_60c89b6a_op_call(Object2* apArg1, Object* apArg2)
{
    void* tmp;
    unsigned char tmp2;
    StackObj20 tmp3;
    void* tmp4;
    Object8* value12;
    void* result;
    Object6* value6;
    int value2;
    Object4* __restrict value3;
    void* value4;
    void* result2;
    unsigned char result3;
    void* value11;
    void* value8;
    Object7* value9;
    void* result4;
    Object9* sub;
    long result5;
    void* result6;
    tmp = 0;
    result = BSPointerHandleManagerInterface_GetSmartPointer(apArg2, &tmp);
    value6 = (Object6*)tmp;
    if (apArg2->m1c == 0 && apArg2->m0 != apArg1->m0->m0)
    {
        if (tmp == 0)
        {
            return 1;
        }
        value2 = apArg1->m0->m0;
        tmp2 = 0;
        tmp3.m8 = &tmp2;
        value3 = apArg1->m8;
        tmp3.m0 = tmp;
        value4 = tmp;
        result2 = BSTArray_ForEach_4(&value3->m0->m6a0, &tmp3, value2);
        if (tmp2 == 0)
        {
            value12 = (Object8*)value4;
            goto L_ac;
        }
        value6 = (Object6*)value4;
    }
    result3 = VATSMenuPrivate_IsValidVATSTarget_2(apArg2, 0);
    value11 = value6;
    if (result3 != 0)
    {
        value8 = value6;
        if (value6 != 0)
        {
            _InterlockedIncrement((long*)&value6->m28);
            value8 = tmp;
        }
        value9 = apArg1->m10;
        tmp4 = value8;
        result4 = BSTArray_Add_3(&value9->m220, &tmp4);
        value11 = value8;
    }
    value12 = (Object8*)value11;
    L_ac: ;
    if (value12 != 0)
    {
        sub = (Object9*)&value12->m20;
        result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result5 - 1) & 0x3ff) == 0)
        {
            result6 = sub->vf1();
        }
    }
    return 1;
}
}   // namespace f4m_140bdedc0

// @f4 0x140bdeeb0
// <lambda_b157552f82fe636d6bf612c7075b88ee>::operator()   vatsmenu.cpp:2141
namespace f4m_140bdeec0 {
struct Element_140bdeec0
{
    uint64_t key;                       // 0x00
    char pad08[0x30];
};

struct Container_140bdeec0
{
    uint32_t capacityAndFlags;          // 0x00
    uint32_t pad04;
    Element_140bdeec0* heapData;        // 0x08 (inline storage when flag set)
    char pad10[0xb0 - 0x10];
    uint32_t count;                     // 0xb0
};

struct Finder_140bdeec0
{
    uint64_t key;                       // 0x00
    bool* found;                        // 0x08

    int lambda_b157552f_op_call(Container_140bdeec0* c);
};

int Finder_140bdeec0::lambda_b157552f_op_call(Container_140bdeec0* c)
{
    uint32_t i = 0;
    while (!*found && i < c->count)
    {
        Element_140bdeec0* data = (c->capacityAndFlags & 0x80000000) ? (Element_140bdeec0*)&c->heapData : c->heapData;
        *found = data[i].key == key;
        ++i;
    }
    return !*found;
}
}   // namespace f4m_140bdeec0

// @f4 0x140bdef40
// <lambda_eef387d645cbda73c6cac67e00eaf5b4>::operator()   vatsmenu.cpp:2209
namespace f4m_140bdef50 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();

class NiAVObject {
public:
    virtual ~NiAVObject() throw();
    virtual void DeleteThis();
    long refCount;
};

template <class T>
class NiPointer {
public:
    T* ptr;
    NiPointer(T* value) : ptr(value) {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~NiPointer() {
        if (ptr && !_InterlockedDecrement(&ptr->refCount))
            ptr->DeleteThis();
    }
};

class TESForm;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long IncRef() { return _InterlockedIncrement(&refCount); }
    long DecRef() { return _InterlockedDecrement(&refCount); }
    long refCount;
};

class VatsEffectTarget;
extern void* op_new(unsigned __int64) throw();
extern VatsEffectTarget* VatsEffectTarget_ctor(void*, NiAVObject*) throw();
extern void VatsEffectTarget_dtor(VatsEffectTarget*) throw();
extern void VatsEffectTarget_HighlightPart(VatsEffectTarget*, unsigned) throw();
extern void VatsEffectTarget_AddTargetObject(VatsEffectTarget*, const NiPointer<NiAVObject>&) throw();

class VatsEffectTarget {
    long refCount;
public:
    long IncRef() {
        return _InterlockedIncrement(&refCount);
    }
    long DecRef() {
        return _InterlockedDecrement(&refCount);
    }
    ~VatsEffectTarget() { VatsEffectTarget_dtor(this); }
    static __forceinline VatsEffectTarget* Create() {
        void* mem = op_new(0xa8);
        return mem ? VatsEffectTarget_ctor(mem, 0) : 0;
    }
    static void operator delete(void* object) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() {}
    BSTSmartPointer(T* value) : ptr(value) {
        if (ptr)
            ptr->IncRef();
    }
    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* newPtr = other.ptr;
        if (newPtr != ptr) {
            T* old = ptr;
            if (newPtr)
                newPtr->IncRef();
            ptr = newPtr;
            if (old && old->DecRef() == 0)
                delete old;
        }
        return *this;
    }
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && old->DecRef() == 0)
            delete old;
    }
};

class BGSBodyPart {
public:
    class Target {
    public:
        char pad[0x170];
        int kind;
    };
    char pad0[8];
    BSFixedString name;
    char pad1[0x40 - 0x10];
    char key[0x100 - 0x40];
    Target* pTarget;
    char pad2[0x115 - 0x108];
    unsigned char eLimb;
    char pad3[0x120 - 0x116];
    unsigned char ucPartNumber;
};

class PartInfo {
public:
    const BGSBodyPart* pPart;
    NiAVObject* spPartObj;
    BSTSmartPointer<VatsEffectTarget> spVatsEffectTarget;
    char rest[0x38 - 0x18];
};

template <unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
    void* QBuffer() {
        return capacityAndLocalFlag & 0x80000000u ? localStorage : heapStorage;
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->QBuffer())[i]; }
};

class VATSMenu {
public:
    char pad0[0x250];
    BSTArray<unsigned char, BSTSmallArrayHeapAllocator<0x48> > limbs;
    char pad1[0x310 - 0x250 - sizeof(BSTArray<unsigned char, BSTSmallArrayHeapAllocator<0x48> >)];
    BSTArray<PartInfo, BSTSmallArrayHeapAllocator<896> > parts;
    char pad2[0x15cf - 0x310 - sizeof(BSTArray<PartInfo, BSTSmallArrayHeapAllocator<896> >)];
    bool bFlag;
};

class TESObjectWEAP;

class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstance;
};
extern void BGSObjectInstance_ctor(BGSObjectInstance*, TESForm*, TBO_InstanceData*) throw();

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT() { BGSObjectInstance_ctor(this, 0, 0); }
};

class BGSEquipIndex {
public:
    BGSEquipIndex() : index(0xffffffff) {}
    unsigned index;
};

class Actor : public TESObjectREFR {
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const throw();
};

extern unsigned BSFixedString_QLength(const BSFixedString*) throw();
extern bool TESObjectREFR_GetDismembered(TESObjectREFR*, int) throw();
extern NiAVObject* BSUtilities_GetObjectByName(NiAVObject*, const BSFixedString&, bool, bool) throw();
extern unsigned BSTArray_Add_4(void*, const BGSBodyPart*, NiAVObject*) throw();
extern unsigned Find_f(void*, const void*, unsigned, unsigned char*) throw();

class lambda_eef387d645cbda73c6cac67e00eaf5b4 {
public:
    VATSMenu* pMenu;
    bool* pbFlag;
    Actor** ppActor;
    NiPointer<NiAVObject>* pspScene;
    bool operator()(const BGSBodyPart& arPart) const;
};

// src: PC_PDB_2019 0x140bdef50
bool lambda_eef387d645cbda73c6cac67e00eaf5b4::operator()(const BGSBodyPart& arPart) const {
    VATSMenu* menu = pMenu;
    if (menu->limbs[arPart.eLimb] && BSFixedString_QLength(&arPart.name)) {
        if ((arPart.pTarget && arPart.pTarget->kind == 5) || *pbFlag) {
            if (!TESObjectREFR_GetDismembered(*ppActor, arPart.eLimb)) {
                bool bOk = arPart.eLimb == 0x11
                    ? (*ppActor)->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>()).index != 0xffffffff
                    : true;
                if (bOk) {
                    unsigned idx;
                    unsigned char uiOut;
                    if (!pMenu->bFlag && !*pbFlag)
                        idx = Find_f(&pMenu->parts, arPart.key, 0, &uiOut);
                    else
                        idx = pMenu->parts.size == 0 ? 0xffffffff : 0;
                    if (idx < 0xffffffff && pMenu->parts[idx].spVatsEffectTarget.ptr) {
                        VatsEffectTarget_HighlightPart(pMenu->parts[idx].spVatsEffectTarget.ptr, arPart.ucPartNumber);
                    } else {
                        NiAVObject* pScene = pspScene->ptr;
                        NiAVObject* pObj = BSUtilities_GetObjectByName(pScene, arPart.name, true, true);
                        if (pObj) {
                            unsigned i = BSTArray_Add_4(&pMenu->parts, &arPart, pObj);
                            BSTSmartPointer<VatsEffectTarget> spTarget(VatsEffectTarget::Create());
                            VatsEffectTarget_HighlightPart(spTarget.ptr, pMenu->parts[i].pPart->ucPartNumber);
                            VatsEffectTarget_AddTargetObject(spTarget.ptr, *pspScene);
                            pMenu->parts[i].spVatsEffectTarget = spTarget;
                        }
                    }
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_140bdef50

// @f4 0x140bdf2c0
// <lambda_d8db24abff0fcf0eec1b3a3d880162ea>::operator()   vatsmenu.cpp:2314
namespace f4m_140bdf2d0 {
struct Target {
    void VatsEffectTarget_CreateOcclusionQueries();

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
    void* unk88;
    void* unk90;
};

struct Request {
    void VATSMenuPrivate_PartInfo_IssueRaycast();

    uint64_t unk00;
    uint64_t unk08;
    Target* target;
};

struct Manager {
    void TaskQueueInterface_QueueVATSOcclusionQuery(Target** target);
};

extern Manager* TaskQueueInterface_pInstance;

struct Handler {
    uint32_t lambda_d8db24ab_op_call(Request* request);
};

// Handles a request: a target with nothing attached at 0x88 and 0x90 is first prepared and handed to the manager;
// the request is then finished. Always returns 1.
uint32_t Handler::lambda_d8db24ab_op_call(Request* request)
{
    Target* target = request->target;
    if (!target->unk88 && !target->unk90) {
        target->VatsEffectTarget_CreateOcclusionQueries();
        TaskQueueInterface_pInstance->TaskQueueInterface_QueueVATSOcclusionQuery(&request->target);
    }
    request->VATSMenuPrivate_PartInfo_IssueRaycast();
    return 1;
}
}   // namespace f4m_140bdf2d0

// @f4 0x140bdf320
// <lambda_d8db24abff0fcf0eec1b3a3d880162ea>::<helper_func_cdecl>   vatsmenu.cpp:2314
namespace f4m_140bdf330 {
void VatsEffectTarget_CreateOcclusionQueries(char*);
void TaskQueueInterface_QueueVATSOcclusionQuery(char*, char*);
void VATSMenuPrivate_PartInfo_IssueRaycast(char*);
extern char* TaskQueueInterface_pInstance;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_d8db24ab(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((value1 + 0x88));
    if (value2 == 0) {
        char* value3 = *reinterpret_cast<char**>((value1 + 0x90));
        if (value3 == 0) {
            VatsEffectTarget_CreateOcclusionQueries(value1);
            char* value5 = TaskQueueInterface_pInstance;
            TaskQueueInterface_QueueVATSOcclusionQuery(value5, (arg0 + 0x10));
        }
    }
    VATSMenuPrivate_PartInfo_IssueRaycast(arg0);
    return 1;
}
}   // namespace f4m_140bdf330

// @f4 0x140bdf3b0
// <lambda_dee02a397cf3aad6ed936790e55f2f43>::operator()   vatsmenu.cpp:2461
namespace f4m_140bdf3c0 {
class BGSPerk;
class ActorValueInfo;
class BSScrapArrayAllocator;

template <class T, class Allocator>
class BSTArray {
public:
    void* pScrapHeap;
    T* pData;
    uint32_t uiCapacity;
    uint32_t uiSize;

    T& operator[](uint32_t auiIndex) { return pData[auiIndex]; }
};

struct ResistanceValue {
    float fValue;
    bool bFlag;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetValue(ActorValueInfo* apInfo);
};

class Actor {
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    ActorValueOwner kValueOwner;
    uint8_t GetPerkRank(const BGSPerk* apPerk);
};

struct PerkHolder {   // name guessed: only the perk pointer at +0x20 is used
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    BGSPerk* pPerk;
};

struct ResistanceInfo {
    ActorValueInfo* pActorValue;
    PerkHolder* pPerkHolder;
    uint32_t uiIndex;
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& akArray, const T& akValue);

struct lambda_dee02a397cf3aad6ed936790e55f2f43 {
    BSTArray<unsigned int, BSScrapArrayAllocator>& rkIndices;
    BSTArray<ResistanceValue, BSScrapArrayAllocator>& rkValues;
    Actor*& rpActor;

    void operator()(ResistanceInfo& arResistanceMap) const;
};

// src: PC_PDB_2019 0x140bdf3c0
void lambda_dee02a397cf3aad6ed936790e55f2f43::operator()(ResistanceInfo& arResistanceMap) const
{
    if (arResistanceMap.pActorValue) {
        AddUnique(rkIndices, arResistanceMap.uiIndex);
        rkValues[arResistanceMap.uiIndex].fValue += rpActor->kValueOwner.GetValue(arResistanceMap.pActorValue);
        if (arResistanceMap.pPerkHolder && arResistanceMap.pPerkHolder->pPerk) {
            rkValues[arResistanceMap.uiIndex].bFlag = rpActor->GetPerkRank(arResistanceMap.pPerkHolder->pPerk) != 0;
        }
    }
}
}   // namespace f4m_140bdf3c0

// @f4 0x140bdf480
// <lambda_3b9b62ad1a98d620d4f0ba575005c940>::operator()   vatsmenu.cpp:2661
namespace f4m_140bdf490 {
struct Object;
struct Object3;

extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[];
extern "C" void* DAT_1458e2a30;

extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void* MemoryManager_Allocate(void*, int, int, int);
extern "C" Object* VATSCommand_ctor(void*);
extern "C" void VATSMenuPrivate_SetVATSCommandValues(Object*, void*);
extern "C" bool ActionPoints_IsAttackAction(int);
extern "C" void HitData_InitializeHitData(Object3*, void*);
extern "C" void BSTSmartPointerIntrusiveRefCount_Release(void*);
extern "C" void VATS_QueueAction(void*, Object*);

struct Object3
{
    uint8_t pad0[0xc4];
    int flags;
};

struct Object
{
    long refCount;
    uint8_t pad4[0x1c];
    Object3 hitData;
};

struct ActionInfo
{
    uint8_t pad0[0x18];
    int action;
};

int lambda_3b9b62ad_op_call(void* apThis, ActionInfo* apAction)
{
    void* allocation;
    Object* command;

    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }

    allocation = MemoryManager_Allocate(DAT_1438cc980, 0x130, 0, 0);
    if (allocation != 0)
    {
        command = VATSCommand_ctor(allocation);
        if (command != 0)
        {
            _InterlockedIncrement(&command->refCount);
        }
    }
    else
    {
        command = 0;
    }

    VATSMenuPrivate_SetVATSCommandValues(command, apAction);

    if (ActionPoints_IsAttackAction(apAction->action))
    {
        Object3* hitData = &command->hitData;
        apThis = command;
        hitData->flags |= 0x3000;
        if (command != 0)
        {
            _InterlockedIncrement(&command->refCount);
        }
        HitData_InitializeHitData(hitData, &apThis);
        BSTSmartPointerIntrusiveRefCount_Release(apThis);
    }

    VATS_QueueAction(DAT_1458e2a30, command);
    BSTSmartPointerIntrusiveRefCount_Release(command);
    return 1;
}
}   // namespace f4m_140bdf490

// @f4 0x140bdf560
// <lambda_2136b7429ca06e27abc5048399608b25>::operator()   vatsmenu.cpp:2744
namespace f4m_140bdf570 {
extern void* DAT_1458e2a30;
void VATS_RemoveLastCommand(void*);

int lambda_2136b742_op_call()
{
    VATS_RemoveLastCommand(DAT_1458e2a30);
    return 1;
}
}   // namespace f4m_140bdf570

// @f4 0x140bdf580
// <lambda_2136b7429ca06e27abc5048399608b25>::<helper_func_cdecl>   vatsmenu.cpp:2744
namespace f4m_140bdf590 {
extern void* DAT_1458e2a30;
void VATS_RemoveLastCommand(void*);

int lambda_2136b742()
{
    VATS_RemoveLastCommand(DAT_1458e2a30);
    return 1;
}
}   // namespace f4m_140bdf590

// @f4 0x140bdf5e0
// <lambda_ad3e34fb834fad1a6d9eb334b1bca9fe>::operator()   vatsmenu.cpp:3673
namespace f4m_140bdf5f0 {
// The handle lookup.  src: traced callee
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_3(const void* ahActor, void* apOut);

// The actor teardown.  src: traced callee
extern "C" void ActorSounds_StopAllLoopingFireSounds(void* p);

// The handle-refcount base's v-table; slot 1 releases it.  src: reasoned name
struct BaseVTable {
    void* m_pad000;
    void (*m_pMethod1)(void* self);   // +0x08
};

// The intrusive handle-refcount base.  src: reasoned name
struct Base {
    BaseVTable* m_pVTable;      // +0x00
    volatile long m_refCount;   // +0x08
};

// The actor: the handle-refcount base is at +0x20.  src: reasoned name
class Actor {
public:
    uint8_t m_pad000[0x20];
    Base m_handleRef;   // +0x20
};

// The closure.  src: PC_PDB_2019 0x140bdf5f0 (lambda_ad3e34fb)
struct Lambda {
    bool operator()(const void* ahActor) const;
};

// Looks the actor up, stops its looping fire sounds and releases it.
bool Lambda::operator()(const void* ahActor) const
{
    Actor* spactor = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_3(ahActor, &spactor);

    Actor* p = spactor;
    if (p)
    {
        ActorSounds_StopAllLoopingFireSounds(p);

        Base* b = (Base*)((char*)p + 0x20);
        if ((_InterlockedDecrement(&b->m_refCount) & 0x3ff) == 0)
            b->m_pVTable->m_pMethod1(b);
    }

    return true;
}
}   // namespace f4m_140bdf5f0

// @f4 0x140bdf640
// <lambda_ad3e34fb834fad1a6d9eb334b1bca9fe>::<helper_func_cdecl>   vatsmenu.cpp:3678
namespace f4m_140bdf650 {
// The object lookup.  src: traced callee
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_3(void* a1, void* out);

// The object teardown.  src: traced callee
extern "C" void ActorSounds_StopAllLoopingFireSounds(void* p);

// The refcounted base's virtual table; slot 1 releases it.  src: reasoned name
struct BaseVTable {
    void* m_pad000;
    void (*m_pMethod1)(void* self);   // +0x08
};

// The refcounted base.  src: reasoned name
struct Base {
    BaseVTable* m_pVTable;      // +0x00
    volatile long m_refCount;   // +0x08
};

// The looked-up object.  src: reasoned name
struct Local {
    uint8_t m_pad000[0x20];
    Base m_base;   // +0x20
};

// Looks the object up and releases it.  src: reasoned name
bool lambda_ad3e34fb_f(void* a1)
{
    Local* local = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_3(a1, &local);

    if (local)
    {
        Local* p = local;
        ActorSounds_StopAllLoopingFireSounds(p);

        Base* b = &p->m_base;
        if ((_InterlockedDecrement(&b->m_refCount) & 0x3ff) == 0)
            b->m_pVTable->m_pMethod1(b);
    }

    return true;
}
}   // namespace f4m_140bdf650

// @f4 0x140bdf6c0
// <lambda_7290c9d2037b3e540960ee5e75039fba>::operator()   vatsmenu.cpp:3939
namespace f4m_140bdf6d0 {
uint64_t VATSMenuPrivate_IsValidVATSTarget(uint64_t, uint8_t);

bool lambda_7290c9d2_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = VATSMenuPrivate_IsValidVATSTarget(arg2, 1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint8_t*>(value2) = static_cast<uint8_t>(callResult1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value4);
    return value5 == static_cast<uint8_t>(0);
}
}   // namespace f4m_140bdf6d0

// @f4 0x140bdf710
// <lambda_0e8115cd28d0320de18609aee8f2a32c>::operator()   vatsmenu.cpp:3942
namespace f4m_140bdf720 {
struct Object;
struct Arg1;
class Type2_0;
struct Local8;
struct Type4_0;

struct Object
{
	Type4_0* p0;
};

struct Arg1
{
	Type2_0* p0;
};

class Type2_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177();
	virtual void V178();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void V183();
	virtual void V184();
	virtual void V185();
	virtual void V186();
	virtual void V187();
	virtual void V188();
	virtual void V189();
	virtual void V190();
	virtual void V191();
	virtual void V192();
	virtual void V193();
	virtual void V194();
	virtual void V195();
	virtual void V196();
	virtual void V197();
	virtual void V198();
	virtual unsigned char V199();
};

struct Local8
{
	char pad00[0x8];
};

struct Type4_0
{
	unsigned char u0;
};

unsigned __int64 TESObjectREFR_GetHandle(Type2_0*, void*);
unsigned char VATSMenuPrivate_IsValidVATSTarget_2(unsigned __int64, unsigned char);

unsigned int lambda_0e8115cd_op_call(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	Type2_0* v0 = apArg1->p0;
	if (v0)
	{
	unsigned char r0 = v0->V199();
	unsigned __int64 v1;
	v1 = r0;
	if ((unsigned char)r0)
	{
	unsigned __int64 r1 = TESObjectREFR_GetHandle(apArg1->p0, &kLocal8);
	unsigned char r2 = VATSMenuPrivate_IsValidVATSTarget_2(r1, 1);
	apThis->p0->u0 = (unsigned char)r2;
	v1 = r2;
	}
	}
	return !apThis->p0->u0;
}
}   // namespace f4m_140bdf720

// @f4 0x140bdf780
// <lambda_41a503370ca3d6efa3a846d5cdfa3643>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bdf790 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_41a50337_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bdf790

// @f4 0x140bdf800
// <lambda_c50dd134f2ef6a20fcc205d9c3f219ea>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bdf810 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c50dd134_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bdf810

// @f4 0x140bdf880
// <lambda_50c0b1458a2ed8ac4c3f9e2553c8c532>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bdf890 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_50c0b145_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bdf890

// @f4 0x140bdf900
// <lambda_65cb9c7db70afb438f5c45e4401ffd99>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bdf910 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_65cb9c7d_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bdf910

// @f4 0x140bdf980
// <lambda_c0246b9e6dcd81b75bfc8c966c8d0f1c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bdf990 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c0246b9e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bdf990

// @f4 0x140bdfa10
// <lambda_b94130d2b700f7a3fb5c255e0c7c58e6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bdfa20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b94130d2_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140bdfa20

// @f4 0x140bdfa60
// <lambda_b94130d2b700f7a3fb5c255e0c7c58e6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bdfa70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b94130d2(ManagedObject* const& object)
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
}   // namespace f4m_140bdfa70

// @f4 0x140bdfae0
// <lambda_2dd6820a8d660d90871dc1819ad54f54>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bdfaf0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_2dd6820a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140bdfaf0

// @f4 0x140bdfb00
// <lambda_2dd6820a8d660d90871dc1819ad54f54>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bdfb10 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_2dd6820a(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140bdfb10

// @f4 0x140bdfb30
// <lambda_838c55f04ec39750d31df483481036f2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bdfb40 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140bdfb40 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140bdfb40 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140bdfb40* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140bdfb40* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_838c55f0_op_call(void* context, Entry140bdfb40** item)
{
    EntryManager140bdfb40* manager = DAT_1458cd0a0;
    Entry140bdfb40* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140bdfb40

// @f4 0x140bdfb80
// <lambda_838c55f04ec39750d31df483481036f2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bdfb90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_838c55f0(ManagedObject* const& object)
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
}   // namespace f4m_140bdfb90

// @f4 0x140bdfbe0
// <lambda_c54b6e5a021babe23ca6eb1f9535691b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bdfbf0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_c54b6e5a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140bdfbf0

// @f4 0x140bdfc00
// <lambda_c54b6e5a021babe23ca6eb1f9535691b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bdfc10 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void BSResource_EntryDB_Force_2(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_c54b6e5a(EventSink* sink)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140bdfc10

// @f4 0x140bdfc30
// <lambda_644549926c2448bc8f295a3daf9de066>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bdfc40 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_64454992_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140bdfc40

// @f4 0x140bdfc50
// <lambda_644549926c2448bc8f295a3daf9de066>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bdfc60 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void BSResource_EntryDB_Force_3(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_64454992(EventSink* sink)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140bdfc60

// @f4 0x140bdfd00
// <lambda_d83ce2a1915bc8bb4c971397db607112>::operator()   aiprocess.h:1441
namespace f4m_140bdfd10 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_d83ce2a1_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140bdfd10

// @f4 0x140bdfd40
// <lambda_aa0a6ebd9dd9cbacd1691f7d19162e8b>::operator()   aiprocess.h:1453
namespace f4m_140bdfd50 {
void BSTArray_Add_2(void* apArg1);

int lambda_aa0a6ebd_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140bdfd50

// @f4 0x140bdfd70
// <lambda_2022b34bbf0ce263d7a2082598a40240>::operator()   projectile.h:361
namespace f4m_140bdfd80 {
uint8_t Projectile_Manager_IsProjectileCellAttached(char*);
uint32_t lambda_e70009a0_op_call(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_2022b34b_op_call(char* arg0, char* arg1)
{
    uint8_t result1 = Projectile_Manager_IsProjectileCellAttached(arg1);
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        return lambda_e70009a0_op_call(value2, arg1);
    }
    return 1;
}
}   // namespace f4m_140bdfd80

// @f4 0x140bdfdd0
// <lambda_95bba1a93511a131db6e19e31bfe92c0>::operator()   projectile.h:361
namespace f4m_140bdfde0 {
struct Object;
struct Arg1;
class Type2_0;
struct Type3_0;
struct Local18;
struct Type5_0;

struct Object
{
	Type3_0* p0;
};

struct Arg1
{
	Type2_0* p0;
};

class Type2_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177();
	virtual void V178();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void V183();
	virtual void V184();
	virtual void V185();
	virtual void V186();
	virtual void V187();
	virtual void V188();
	virtual void V189();
	virtual void V190();
	virtual void V191();
	virtual void V192();
	virtual void V193();
	virtual void V194();
	virtual void V195();
	virtual void V196();
	virtual void V197();
	virtual void V198();
	virtual unsigned char V199();
};

struct Type3_0
{
	Type5_0* p0;
};

struct Local18
{
	char pad00[0x8];
};

struct Type5_0
{
	unsigned char u0;
};

unsigned char Projectile_Manager_IsProjectileCellAttached(Arg1*);
unsigned __int64 TESObjectREFR_GetHandle(Type2_0*, void*);
unsigned char VATSMenuPrivate_IsValidVATSTarget_2(unsigned __int64, unsigned char);

unsigned int lambda_95bba1a9_op_call(Object* apThis, Arg1* apArg1)
{
	Local18 kLocal18;
	unsigned char r0 = Projectile_Manager_IsProjectileCellAttached(apArg1);
	if ((unsigned char)r0)
	{
	Type3_0* v0 = apThis->p0;
	Type2_0* v1 = apArg1->p0;
	unsigned __int64 v3;
	v3 = r0;
	if (v1)
	{
	unsigned char r1 = v1->V199();
	unsigned __int64 v2;
	v2 = r1;
	if ((unsigned char)r1)
	{
	unsigned __int64 r2 = TESObjectREFR_GetHandle(apArg1->p0, &kLocal18);
	unsigned char r3 = VATSMenuPrivate_IsValidVATSTarget_2(r2, 1);
	v0->p0->u0 = (unsigned char)r3;
	v2 = r3;
	}
	v3 = v2;
	}
	return !v0->p0->u0;
	}
	return 1;
}
}   // namespace f4m_140bdfde0

// @f4 0x140bdfe70
// <lambda_05d49c434912ca6c2e770ae705a670e7>::operator()   aiprocess.h:1441
namespace f4m_140bdfe80 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_05d49c43_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140bdfe80

// @f4 0x140bdff20
// VATSCamera::Camera::ActivateState<VATSCamera::ActorLookCameraState,VATSCamera::ActorLookCameraState::Data>   vatscamera.h:93
namespace f4m_140bdff30 {
struct Object;
class Type1_80;

struct Object
{
	char pad00[0x80];
	Type1_80* p80;
};

class Type1_80
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
};

unsigned __int64 VATSCamera_Camera_GetState(Object*);
void VATSCamera_ActorLookCameraState_Activate(unsigned __int64, unsigned __int64);
void VATSCamera_BaseCamera_SetCurrentState(Object*, unsigned __int64, float);

void VATSCamera_Camera_ActivateState(Object* apThis, unsigned __int64 auiArg1, float afArg2)
{
	Type1_80* v0 = apThis->p80;
	if (v0)
	{
	v0->V3();
	}
	unsigned __int64 r1 = VATSCamera_Camera_GetState(apThis);
	unsigned __int64 v1 = r1;
	VATSCamera_ActorLookCameraState_Activate(v1, auiArg1);
	VATSCamera_BaseCamera_SetCurrentState(apThis, v1, afArg2);
}
}   // namespace f4m_140bdff30

// @f4 0x140bdff90
// VATSCamera::Camera::ActivateState<VATSCamera::LookAtCameraState,VATSCamera::LookAtCameraState::Data>   vatscamera.h:93
namespace f4m_140bdffa0 {
struct Object;
class Type1_80;

struct Object
{
	char pad00[0x80];
	Type1_80* p80;
};

class Type1_80
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
};

unsigned __int64 VATSCamera_Camera_GetState_2(Object*);
void VATSCamera_LookAtCameraState_Activate(unsigned __int64, unsigned __int64);
void VATSCamera_BaseCamera_SetCurrentState(Object*, unsigned __int64, float);

void VATSCamera_Camera_ActivateState_2(Object* apThis, unsigned __int64 auiArg1, float afArg2)
{
	Type1_80* v0 = apThis->p80;
	if (v0)
	{
	v0->V3();
	}
	unsigned __int64 r1 = VATSCamera_Camera_GetState_2(apThis);
	unsigned __int64 v1 = r1;
	VATSCamera_LookAtCameraState_Activate(v1, auiArg1);
	VATSCamera_BaseCamera_SetCurrentState(apThis, v1, afArg2);
}
}   // namespace f4m_140bdffa0

// @f4 0x140be0000
// BSTArray<VATSMenuPrivate::PartInfo,BSTSmallArrayHeapAllocator<896> >::Add<std::nullptr_t,NiPointer<NiAVObject> >   bstarray.inl:641
namespace f4m_140be0010 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

extern unsigned char DAT_142d28018[];
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);

unsigned int BSTArray_Add_5(__int64 a0, __int64 a1, __int64 a2)
{
    struct { __int64 q[2]; } lframe;
    unsigned int v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1011;
    unsigned int v1012;
    unsigned int v1017;
    __int64 v1026;
    __int64 v1028;
    void* v1029;
    __int64 v1030;
    __int64 v1031;
    unsigned char* v1032;
    __int64 v1033;
    __int64 v1048;
    __int64 t7;
    int t9;
    int t10;
    __int64 t14;
    int t16;
    __int64 t18;
    int t20;
    v1006 = (unsigned int)(*(int*)((char*)((__int64)(a0))));
    v1007 = (__int64)((__int64)DAT_142d28018);
    v1008 = (__int64)((__int64)(a0));
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)((__int64)(a0));
    v1009 = (__int64)((__int64)&lframe);
    v1010 = (unsigned int)(v1006 & (unsigned int)2147483647);
    v1011 = (__int64)((__int64)(a0) + (__int64)904);
    v1012 = (unsigned int)((int)56);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1007);
    v1017 = (int)BSTArrayBase_AddUninitialized((__int64)(v1011), (__int64)(v1009), (int)((int)(v1010)), (int)((int)(v1012)));
    v1026 = (__int64)((__int64)(-1));
    if (v1017 != (unsigned int)(-1)) {
        v1028 = (__int64)(*(__int64*)((char*)(a2)));
        if (v1028 != (__int64)0) {
            t7 = (__int64)((__int64)&*(int*)((char*)(v1028) + 8));
            t9 = (int)_InterlockedIncrement((long*)(t7));
        }
        t10 = (int)((int)*(int*)((char*)(v1008)) & (int)((-2147483647 - 1)));
        if (t10 != (int)0) {
            v1029 = (void*)(v1008 + (__int64)8);
        } else {
            v1029 = (void*)(*(__int64*)((char*)(v1008) + 8));
        }
        v1030 = (__int64)(v1017);
        v1031 = (__int64)(v1030 * (__int64)56);
        v1032 = (unsigned char*)(v1031 + (__int64)v1029);
        if (v1032 != 0) {
            v1033 = (unsigned int)((unsigned int)0);
            *(__int64*)((char*)(v1032)) = (__int64)(v1033);
            (&*(__int64*)((char*)(v1032) + 8))[0] = (__int64)(v1028);
            if (v1028 != (__int64)0) {
                t14 = (__int64)((__int64)&*(int*)((char*)(v1028) + 8));
                t16 = (int)_InterlockedIncrement((long*)(t14));
            }
            *(__int64*)((char*)(v1032) + 8) = (__int64)(v1028);
            *(__int64*)((char*)(v1032) + 16) = (__int64)(v1033);
            *(__int64*)((char*)(v1032) + 32) = (__int64)(v1026);
            *(int*)((char*)(v1032) + 40) = (int)((int)(-1082130432));
            *(int*)((char*)(v1032) + 44) = (int)((int)(-1082130432));
            *(int*)((char*)(v1032) + 48) = (int)((unsigned int)(v1033));
            *(unsigned short*)((char*)(v1032) + 52) = (unsigned short)((unsigned short)(v1033));
            *(__int64*)((char*)(v1032) + 24) = (__int64)(v1026);
        }
        if (v1028 != (__int64)0) {
            t18 = (__int64)((__int64)&*(int*)((char*)(v1028) + 8));
            t20 = (int)_InterlockedDecrement((long*)(t18));
            if (t20 == (int)0) {
                ((vc0*)(v1028))->s1();
            }
        }
    }
    v1048 = (__int64)(*(__int64*)((char*)(a2)));
    if (v1048 != (__int64)0) {
        if (_InterlockedDecrement((long*)((char*)v1048 + 8)) == 0) {
            ((vc0*)(v1048))->s1();
        }
    }
    return v1017;
}
}   // namespace f4m_140be0010

// @f4 0x140be0100
// BSTArray<std::unique_ptr<BSGFxFunctionBase,std::default_delete<BSGFxFunctionBase> >,BSTArrayHeapAllocator>::Add<BSTFunction<VATSMenuPrivate::VatsMenuObj> *>   bstarray.inl:629
namespace f4m_140be0110 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_6(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140be0110

// @f4 0x140be0160
// BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo,std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo> >,BSTSmallArrayHeapAllocator<128> >::Add<VATSMenuPrivate::VatsMenuObj::F   bstarray.inl:629
namespace f4m_140be0170 {
namespace VATSMenuPrivate {
namespace VatsMenuObj {
class FXPartInfo;
}
}

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        uint8_t localStorage[N];
    };

    void* GetData() {
        return local ? static_cast<void*>(localStorage) : heap;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U>
    uint32_t Add(U aP0);
};

// src: PC_PDB_2019 0x140be0170
template <class T, class Allocator>
template <class U>
uint32_t BSTArray<T, Allocator>::Add(U aP0) {
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
    if (index != 0xFFFFFFFFu) {
        T* slot = reinterpret_cast<T*>(this->GetData()) + index;
        new (slot) T(aP0);
    }
    return index;
}

template uint32_t BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>, BSTSmallArrayHeapAllocator<128>>::Add<VATSMenuPrivate::VatsMenuObj::FXPartInfo*>(VATSMenuPrivate::VatsMenuObj::FXPartInfo* aP0);
}   // namespace f4m_140be0170

// @f4 0x140be01f0
// BSTArray<BSGFxShaderFXTarget *,BSTArrayHeapAllocator>::Add<VATSMenuPrivate::VatsMenuObj *>   bstarray.inl:629
namespace f4m_140be0200 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140be0200 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_7(PointerArray_140be0200* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140be0200

// @f4 0x140be0250
// BSTArray<VATSMenuPrivate::PartInfo,BSTSmallArrayHeapAllocator<896> >::Add<BGSBodyPart const *,NiAVObject *>   bstarray.inl:641
namespace f4m_140be0260 {
// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A1, class A2>
    uint32_t Add(A1 first, A2 second);

private:
    // src: PC_PDB_2019
    template <class A1, class A2>
    void ConstructItems(uint32_t index, uint32_t count, A1 first, A2 second);
};

class BGSBodyPart;
class NiAVObject;

namespace VATSMenuPrivate {
// src: PC_PDB_2019
class PartInfo {
public:
    // Built only through ConstructItems; this function uses only its size.

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};
}

// src: PC_PDB_2019 0x140be0260
template <>
template <>
uint32_t BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896 >>::Add<const BGSBodyPart*, NiAVObject*>(const BGSBodyPart* first, NiAVObject* second)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896 >> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(VATSMenuPrivate::PartInfo));
    if (index != 0xFFFFFFFF) {
        ConstructItems<const BGSBodyPart*, NiAVObject*>(index, 1, first, second);
    }
    return index;
}
}   // namespace f4m_140be0260

// @f4 0x140be02e0
// BSTArray<VATSMenuPrivate::PotentialVATSTarget,BSTArrayHeapAllocator>::Add<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float>   bstarray.inl:641
namespace f4m_140be02f0 {
struct Handle
{
    volatile uint32_t value;
};

struct PotentialVATSTarget
{
    uint32_t handle;
    uint8_t pad4[0x4];
    uint64_t unk8;
    void* ptr10;
    float value18;
    uint8_t flag1c;
};

struct StackObj20
{
    void* vtable;
    void* allocator;
};

extern unsigned char DAT_142c4a948[];
uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

uint32_t BSTArray_Add_8(BSTArrayHeapAllocator* array, const Handle& aP0, float aP1)
{
    StackObj20 functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = array;
    uint32_t result = BSTArrayBase_AddUninitialized((uint8_t*)array + 0x10, &functor, array->capacity, 0x20);
    if (result != 0xFFFFFFFF)
    {
        uint64_t index = result;
        uint64_t offset = index << 5;
        uint8_t* slot = (uint8_t*)array->data + offset;
        uint32_t handleValue = aP0.value;
        if (slot != 0)
        {
            PotentialVATSTarget* target = (PotentialVATSTarget*)slot;
            target->handle = handleValue;
            (&target->unk8)[0] = 0xFFFFFFFFFFFFFFFFULL;
            (&target->ptr10)[0] = 0;
            target->value18 = aP1;
            (&target->flag1c)[0] = 0;
        }
    }
    return result;
}
}   // namespace f4m_140be02f0

// @f4 0x140be0360
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::Add<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> > >   bstarray.inl:629
namespace f4m_140be0370 {
extern uint8_t DAT_142c4a948;

struct Object_140be0370
{
    virtual void unk00();
    virtual void unk08();
    long refCount;                      

    void decref_140be0370()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            unk08();
    }
};

struct RefObject_140be0370
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    Object_140be0370 refBase;     
};

struct Functor_140be0370
{
    Functor_140be0370(void* allocator) : vtable(&DAT_142c4a948), allocator(allocator) {}

    void* vtable;                       
    void* allocator;                    
};

struct Object2_140be0370
{
    void* data;                         
    uint32_t capacity;                  
    uint32_t unk0c;                     
    uint32_t size;                      
    uint32_t unk14;                     
};

uint32_t BSTArrayBase_AddUninitialized(void* base, Functor_140be0370* functor, uint32_t capacity, uint32_t itemSize);

uint32_t BSTArray_Add_3(Object2_140be0370* array, RefObject_140be0370** source)
{
    Functor_140be0370 functor(array);
    uint32_t index = BSTArrayBase_AddUninitialized(&array->size, &functor, array->capacity, 8);
    if (index != -1)
    {
        RefObject_140be0370* object = *source;
        if (object)
            _InterlockedIncrement(&object->refBase.refCount);
        RefObject_140be0370** slot = (RefObject_140be0370**)array->data + index;
        if (slot)
        {
            *slot = object;
            if (object)
                _InterlockedIncrement(&object->refBase.refCount);
            *slot = object;
        }
        if (object)
            object->refBase.decref_140be0370();
    }
    RefObject_140be0370* remaining = *source;
    if (remaining)
        remaining->refBase.decref_140be0370();
    return index;
}
}   // namespace f4m_140be0370

// @f4 0x140be0430
// BSTArray<VATSMenuPrivate::ActionInfo,BSTSmallArrayHeapAllocator<168> >::Add<enum ActionPoints::Action,float,NiPointer<TESObjectREFR> >   bstarray.inl:653
namespace f4m_140be0440 {
struct RefBase_140be0440
{
    void** vtable;              
    long refCount;              
};

struct RefObject_140be0440
{
    uint8_t unk00[0x20];        
    RefBase_140be0440 ref;      
};

struct ActionInfo_140be0440
{
    RefObject_140be0440* object; 
    uint64_t unk08;              
    uint64_t unk10;              
    uint32_t action;             
    uint32_t unk1c;              
    uint32_t unk20;              
    float value;                 
    float unk28;                 
    float unk2c;                 
    uint16_t unk30;              
};

struct SmallAllocator_140be0440
{
    uint32_t rawFlags;                       
    uint32_t unk04;                          
    ActionInfo_140be0440* heapData;          
    uint8_t unk10[0x98];                     
};

struct Object_140be0440
{
    SmallAllocator_140be0440 allocator;      
    uint64_t unkA8;                          
    BSTArrayBase base;                       
    uint32_t unkB4;                          
};

struct Functor_140be0440
{
    void** vtable;                           
    SmallAllocator_140be0440* allocator;     
};

extern void* DAT_142d28040[4];

typedef void (*ReleaseFn_140be0440)(RefBase_140be0440*);

// src: PC_PDB_2019 0x140be0440
uint32_t BSTArray_Add_9(Object_140be0440* array, uint32_t action, float value, RefObject_140be0440** holder)
{
    uint32_t flags = array->allocator.rawFlags;
    Functor_140be0440 functor;
    functor.vtable = DAT_142d28040;
    functor.allocator = &array->allocator;
    uint32_t index = array->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        flags & 0x7fffffffu,
        0x38);

    if (index != 0xFFFFFFFFu)
    {
        RefObject_140be0440* object = *holder;
        if (object)
            _InterlockedIncrement(&object->ref.refCount);

        ActionInfo_140be0440* data = (array->allocator.rawFlags & 0x80000000u)
            ? reinterpret_cast<ActionInfo_140be0440*>(&array->allocator.heapData)
            : array->allocator.heapData;
        ActionInfo_140be0440* info = &data[index];

        if (info)
        {
            info->object = object;
            if (object)
                _InterlockedIncrement(&object->ref.refCount);
            (&info->object)[0] = object;
            (&info->unk08)[0] = 0;
            info->unk10 = 0;
            info->action = action;
            info->value = value;
            info->unk1c = 0;
            info->unk20 = 0;
            info->unk28 = -1.0f;
            info->unk2c = 1.0f;
            info->unk30 = 0;
        }

        if (object)
        {
            RefBase_140be0440* base = &object->ref;
            long newValue = _InterlockedDecrement(&base->refCount);
            if ((newValue & 0x3ff) == 0)
                ((ReleaseFn_140be0440)base->vtable[1])(base);
        }
    }

    RefObject_140be0440* held = *holder;
    if (held)
    {
        RefBase_140be0440* base = &held->ref;
        long newValue = _InterlockedDecrement(&base->refCount);
        if ((newValue & 0x3ff) == 0)
            ((ReleaseFn_140be0440)base->vtable[1])(base);
    }

    return index;
}
}   // namespace f4m_140be0440

// @f4 0x140be0560
// BSGFxDisplayObject::AddChild<BSTSmallArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo,std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo> >,16>,VATSMenuPrivate::VatsMenuObj::FX   bsgfxdisplayobject.h:72
namespace f4m_140be0570 {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* flag);
extern "C" void* MemoryManager_Allocate(void* manager, uint64_t size, bool aligned, uint32_t extra);
extern "C" void* VatsMenuObj_FXPartInfo_ctor(void* memory, void* first, void* third);
extern "C" void BSTArray_Add_10(void* list, void* item);

extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];

// The list the item is added to: a flag word, an inline/heap union at +8 and a count at +0x88.
// src: reasoned name
struct ItemList {
    uint32_t flags;   // +0x00
    char pad4[4];
    void* data;       // +0x08 (or the inline first element)
    char pad10[0x78];
    uint32_t count;   // +0x88
};

// Creates the item and registers it, returning the most recently added element.
// src: reasoned name
void* AddItem(void* first, ItemList* list, void* third)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(DAT_1438cc980, 0x218, false, 0);
    if (memory != NULL)
        memory = VatsMenuObj_FXPartInfo_ctor(memory, first, third);
    BSTArray_Add_10(list, memory);

    void** data;
    if ((list->flags & 0x80000000u) != 0)
        data = reinterpret_cast<void**>(reinterpret_cast<char*>(list) + 8);
    else
        data = *reinterpret_cast<void***>(reinterpret_cast<char*>(list) + 8);
    uint32_t index = list->count - 1;
    return data[index];
}
}   // namespace f4m_140be0570

// @f4 0x140be0600
// UsesBSGFXFunctionHandler::AddFunction<VATSMenuPrivate::VatsMenuObj>   bsgfxfunctionhandler.h:122
namespace f4m_140be0610 {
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

// First base of the VATS menu object: 0x28 bytes with its own vtable.
struct VatsPrimaryBase140be0610 {
    virtual void Unk00();
    uint8_t unk08[0x20];
};

// Second base of the VATS menu object at +0x28; the callback base keeps a pointer to it.
struct VatsCallbackTarget140be0610 {
    uint64_t unk00;
};

// src: RTTI
namespace VATSMenuPrivate {
class VatsMenuObj : public VatsPrimaryBase140be0610, public VatsCallbackTarget140be0610 {
};
}
using VATSMenuPrivate::VatsMenuObj;

// Shared part of every bound callback; built by its own constructor.
struct FunctionBase140be0610 {
    uint8_t unk08[0x18];
};

void BSGFxFunctionBase_ctor(void* function, VatsCallbackTarget140be0610* target, void* arg1, void* arg2);

// A member function of an object, called back later.  src: RTTI (class key)
template <class T>
class BSTFunction : public FunctionBase140be0610 {
public:
    typedef void (T::*Method)();

    BSTFunction(T* object, Method method) : method(method), object(object) {}
    virtual void Invoke();

    Method method;
    T* object;
};

typedef BSTFunction<VatsMenuObj> VatsFunction140be0610;

// Builds the shared part with its constructor, then the bound method on top of it.
inline VatsFunction140be0610* ConstructVatsFunction140be0610(void* memory, VatsMenuObj* hint, VatsFunction140be0610::Method method, void* arg1, void* arg2)
{
    BSGFxFunctionBase_ctor(memory, hint, arg1, arg2);
    return new (memory) VatsFunction140be0610(hint, method);
}

// Array of the VATS menu object's bound callbacks.
struct VatsFunctionArray140be0610 : BSTArrayHeapAllocator, BSTArrayBase {
    // Appends one callback pointer.
    void PushBack(VatsFunction140be0610* function)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(VatsFunction140be0610*));
        if (index != 0xFFFFFFFF)
            new (static_cast<VatsFunction140be0610**>(data) + index) VatsFunction140be0610*(function);
    }

    void UsesBSGFXFunctionHandler_AddFunction(VatsMenuObj* hint, VatsFunction140be0610::Method method, void* arg1, void* arg2);
};

// Binds a method of the VATS menu object into a new callback and appends it to the array (a null entry when allocation fails).
void VatsFunctionArray140be0610::UsesBSGFXFunctionHandler_AddFunction(VatsMenuObj* hint, VatsFunction140be0610::Method method, void* arg1, void* arg2)
{
    void* memory = MemoryManager_Allocate(GetMemoryManager(), sizeof(VatsFunction140be0610), 0, false);
    VatsFunction140be0610* function = memory ? ConstructVatsFunction140be0610(memory, hint, method, arg1, arg2) : 0;
    PushBack(function);
}
}   // namespace f4m_140be0610

// @f4 0x140be07f0
// ArrayPartitionRecursive<unsigned int,<lambda_3cc52c5bc63062d21b6b33555d838b96>,BSScrapArrayAllocator>   bstarrayalg.inl:49
namespace f4m_140be0800 {
struct ItemOrder;
struct SortedItemIndices
{
    const void* allocator;
    uint32_t* indices;
};

// Comparison used by the VATS target-order partition.  src: PDB 1.10.155
int32_t lambda_3cc52c5b_op_call(const ItemOrder* order, uint32_t item, uint32_t pivot);

inline uint32_t* AtByteOffset(uint32_t* indices, size_t offset)
{
    return reinterpret_cast<uint32_t*>((uintptr_t)indices + offset);
}

inline uint32_t* AtOffsetBytes(uint32_t* indices, size_t offset)
{
    return reinterpret_cast<uint32_t*>(offset + reinterpret_cast<char*>(indices));
}

// ArrayPartitionRecursive<unsigned int, lambda, BSScrapArrayAllocator>.  src: PDB 1.10.155
uint32_t ArrayPartitionRecursive_f(SortedItemIndices* items, const ItemOrder* order, uint32_t lower, uint32_t upper)
{
    uint32_t left = lower;
    const size_t pivotOffset = static_cast<size_t>(left) * sizeof(uint32_t);
    uint32_t* initialIndices = items->indices;
    uint32_t right = upper;

    while (left < right)
    {
        while (left < right)
        {
            const uint32_t* currentIndices = items->indices;
            const uint32_t pivotValue = *AtByteOffset(initialIndices, pivotOffset);
            if (lambda_3cc52c5b_op_call(order, currentIndices[right], pivotValue) <= 0)
                break;
            --right;
        }

        while (left < right && lambda_3cc52c5b_op_call(order, *AtOffsetBytes(items->indices, static_cast<size_t>(left) * sizeof(uint32_t)), *AtByteOffset(initialIndices, pivotOffset)) <= 0)
            ++left;

        if (left >= right)
            break;

        uint32_t* const first = &items->indices[left];
        uint32_t* const second = &items->indices[right];
        const uint32_t saved = *first;
        *first = *second;
        *second = saved;
    }

    uint32_t* indices = items->indices;
    uint32_t* pivotEntry = AtByteOffset(indices, pivotOffset);
    uint32_t* lastEntry = indices + right;
    const uint32_t pivotValue = *pivotEntry;
    const uint32_t lastValue = *lastEntry;
    *pivotEntry = lastValue;
    *lastEntry = pivotValue;
    return right;
}
}   // namespace f4m_140be0800

// @f4 0x140be08e0
// ArrayPartitionRecursive<VATSMenuPrivate::TargetHeading,int __cdecl(VATSMenuPrivate::TargetHeading const &,VATSMenuPrivate::TargetHeading const &),BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_140be08f0 {
struct SortItem_140be08f0;

typedef int (*ItemCompare_140be08f0)(SortItem_140be08f0* const* a, SortItem_140be08f0* const* b);

struct SortArray_140be08f0
{
    SortItem_140be08f0** data;
};

static inline void SwapItems_140be08f0(SortItem_140be08f0** a, SortItem_140be08f0** b)
{
    SortItem_140be08f0* temp = *b;
    *b = *a;
    *a = temp;
}

uint32_t ArrayPartitionRecursive_2(SortArray_140be08f0* self, ItemCompare_140be08f0 compare, uint32_t low, uint32_t high)
{
    SortItem_140be08f0** pivot = self->data + low;
    uint32_t i = low;
    uint32_t j = high;
    while (i < j)
    {
        while (i < j)
        {
            SortItem_140be08f0** items = self->data;
            if (compare(items + j, pivot) <= 0)
                break;
            --j;
        }
        while (i < j)
        {
            SortItem_140be08f0** items = self->data;
            if (compare(items + i, pivot) > 0)
                break;
            ++i;
        }
        if (i < j)
            SwapItems_140be08f0(self->data + j, self->data + i);
    }
    SwapItems_140be08f0(self->data + j, self->data + low);
    return j;
}
}   // namespace f4m_140be08f0

// @f4 0x140be09b0
// ArrayQuickSortRecursive<unsigned int,<lambda_3cc52c5bc63062d21b6b33555d838b96>,BSScrapArrayAllocator>   bstarrayalg.inl:75
namespace f4m_140be09c0 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_f(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_140be09c0

// @f4 0x140be0a40
// ArrayQuickSortRecursive<VATSMenuPrivate::TargetHeading,int __cdecl(VATSMenuPrivate::TargetHeading const &,VATSMenuPrivate::TargetHeading const &),BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_140be0a50 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_2(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_2(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_2(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_2(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140be0a50

// @f4 0x140be0e00
// BSTArray<VATSMenuPrivate::ActionInfo,BSTSmallArrayHeapAllocator<168> >::ConstructItems<VATSMenuPrivate::ActionInfo const &>   bstarray.inl:1352
namespace f4m_140be0e10 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};
class BSHandleRefObject : public NiRefObject {};
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    TESFileArray* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class NiAVObject : public NiRefObject {};
class BGSBodyPart;
template<class T> class NiPointer {
    T* m_pObject;
public:
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject) {
        T* object = other.m_pObject;
        if (object)
            _InterlockedIncrement(&object->m_uiRefCount);
        m_pObject = object;
    }
};
namespace ActionPoints { enum Action : int; }
class VATSMenuPrivate {
public:
    struct ActionInfo {
        NiPointer<TESObjectREFR> spTarget;
        const BGSBodyPart* pPart;
        NiPointer<NiAVObject> spAimObj;
        ActionPoints::Action eAction;
        unsigned uiNumRoundsToFire, uiLoadedAmmoCount;
        float fActionPointCost, fChanceToHit, fDamageMult;
        bool bAttackSuccess, bCritical;
    };
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class P0>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0);
};
typedef VATSMenuPrivate::ActionInfo ActionInfo;

template<> template<>
// src: PC_PDB_2019 0x140be0e10
void BSTArray<ActionInfo, BSTSmallArrayHeapAllocator<168> >::ConstructItems<const ActionInfo&>(
    unsigned aiStartIndex, unsigned aiCount, const ActionInfo& aP0)
{
    ActionInfo* next = static_cast<ActionInfo*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ActionInfo(aP0);
}
}   // namespace f4m_140be0e10

// @f4 0x140be0eb0
// BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>,BSTSmallArrayHeapAllocator<2944> >::ConstructItems<BSTSmallArray<VATSMenuPrivate::ActionInfo,3> const &>   bstarray.inl:1352
namespace f4m_140be0ec0 {
class VATSMenuPrivate {
public:
    struct ActionInfo {
        unsigned char actionData[56];
    };
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        unsigned char local[N];
        void* heap;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {
public:
    BSTSmallArray(const BSTSmallArray& other) throw();
};

typedef BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> ActionList;
extern void BSTArray_ctor(ActionList*, const ActionList&) throw();
template<> inline ActionList::BSTSmallArray(const ActionList& other) throw()
{
    BSTArray_ctor(this, other);
}

template<> template<>
// src: PC_PDB_2019 0x140be0ec0
void BSTArray<ActionList, BSTSmallArrayHeapAllocator<2944> >::ConstructItems<const ActionList&>(
    unsigned aiStartIndex, unsigned aiCount, const ActionList& aP0)
{
    void* storage = capacityAndFlags & 0x80000000u ? local : heap;
    ActionList* next = static_cast<ActionList*>(storage) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ActionList(aP0);
}
}   // namespace f4m_140be0ec0

// @f4 0x140be0fc0
// BSTArray<VATSMenuPrivate::PartInfo,BSTSmallArrayHeapAllocator<896> >::ConstructItems<BGSBodyPart const *,NiAVObject *>   bstarray.inl:1366
namespace f4m_140be0fd0 {
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    long refCount;
};

template <class T>
class NiPointer {
    T* ptr;
public:
    NiPointer(T* value) : ptr(value) {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* object = other.ptr;
        if (object)
            _InterlockedIncrement(&object->refCount);
        ptr = object;
    }
    ~NiPointer() {
        if (ptr && !_InterlockedDecrement(&ptr->refCount))
            ptr->DeleteThis();
    }
};

class BGSBodyPart;
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();

class VatsEffectTarget;
extern void VatsEffectTarget_dtor(VatsEffectTarget*) throw();

class VatsEffectTarget {
    long refCount;
public:
    long DecRef() {
        return _InterlockedDecrement(&refCount);
    }
    ~VatsEffectTarget() { VatsEffectTarget_dtor(this); }
    static void operator delete(void* object) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
};

class BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && old->DecRef() == 0)
            delete old;
    }
};

class VATSMenuPrivate {
public:
    class PartInfo {
        const BGSBodyPart* pPart;
        NiPointer<NiAVObject> spPartObj;
        BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> spVatsEffectTarget;
        unsigned OcclusionResults[2];
        unsigned __int64 hPartRaycast;
        float fPercentVisible, fChanceToHit, fChanceToHitMod;
        bool bChanceUIDirty, bRaycastSuccess;
    public:
        PartInfo(const BGSBodyPart* part, const NiPointer<NiAVObject>& object)
            : pPart(part), spPartObj(object), spVatsEffectTarget(), hPartRaycast(-1),
              fPercentVisible(-1.0f), fChanceToHit(-1.0f), fChanceToHitMod(0.0f),
              bChanceUIDirty(false), bRaycastSuccess(false) {
            OcclusionResults[0] = OcclusionResults[1] = ~0u;
        }
    };
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
protected:
    void* QBuffer() {
        return capacityAndLocalFlag & 0x80000000u ? localStorage : heapStorage;
    }
};

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P, class Q>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0, Q aP1);
};

typedef VATSMenuPrivate::PartInfo PartInfo;
template<> template<>
// src: PC_PDB_2019 0x140be0fd0
void BSTArray<PartInfo, BSTSmallArrayHeapAllocator<896>>::ConstructItems<const BGSBodyPart*, NiAVObject*>(
    unsigned aiStartIndex, unsigned aiCount, const BGSBodyPart* aP0, NiAVObject* aP1)
{
    PartInfo* next = static_cast<PartInfo*>(QBuffer()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) PartInfo(aP0, aP1);
}
}   // namespace f4m_140be0fd0

// @f4 0x140be10c0
// BSTArray<VATSMenuPrivate::PotentialVATSTarget,BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float>   bstarray.inl:1366
namespace f4m_140be10d0 {
class TESObjectREFR;
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    unsigned value;
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
};

template<class T, class Handle> class BSPointerHandle {
    Handle handle;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class VatsEffectTarget;
template<class T> class BSTSmartPointer {
    T* ptr;
public:
    BSTSmartPointer() : ptr(0) {}
};

namespace VATSMenuPrivate {
struct PotentialVATSTarget {
    ObjectRefHandle targetHandle;
    size_t queryHandle;
    BSTSmartPointer<VatsEffectTarget> effectTarget;
    float distance;
    bool selected;

    PotentialVATSTarget(const ObjectRefHandle& target, float range)
        : targetHandle(target), queryHandle(size_t(-1)), distance(range), selected(false) {}
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1);
};

template<> template<>
// src: PC_PDB_2019 0x140be10d0
void BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator>::ConstructItems<ObjectRefHandle, float>(
    unsigned aiStartIndex, unsigned aiCount, ObjectRefHandle aP0, float aP1)
{
    typedef VATSMenuPrivate::PotentialVATSTarget Target;
    Target* next = static_cast<Target*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Target(aP0, aP1);
}
}   // namespace f4m_140be10d0

// @f4 0x140be12f0
// Find<TESObjectREFR *,ArrayEqualFunctor<TESObjectREFR *,NiPointer<TESObjectREFR> >,BSScrapArrayAllocator,NiPointer<TESObjectREFR> >   bstarrayalg.h:197
namespace f4m_140be1300 {
struct ArrayItem;

// BSTArray<ArrayItem*, BSScrapArrayAllocator>
struct ScrapItemArray : BSScrapArrayAllocator, BSTArrayBase
{
    int32_t Find_2(ArrayItem* const& item, uint32_t start) const;
};

// Index of the first slot at or after start holding item, or -1.
int32_t ScrapItemArray::Find_2(ArrayItem* const& item, uint32_t start) const
{
    int32_t index = -1;
    for (uint32_t i = start; i < size && index == -1; ++i)
    {
        if (static_cast<ArrayItem* const*>(data)[i] == item)
            index = i;
    }
    return index;
}
}   // namespace f4m_140be1300

// @f4 0x140be1340
// Find<TESObjectREFR *,BSScrapArrayAllocator,NiPointer<TESObjectREFR> >   bstarrayalg.h:220
namespace f4m_140be1350 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_3(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_140be1350

// @f4 0x140be1390
// Find<BSTTuple<TESObjectREFR *,BGSBodyPart const *>,ArrayEqualFunctor<BSTTuple<TESObjectREFR *,BGSBodyPart const *>,BSTTuple<TESObjectREFR *,BGSBodyPart const *> >,BSScrapArrayAllocator,BSTTuple<TESObj   bstarrayalg.h:197
namespace f4m_140be13a0 {
struct Entry
{
    uint64_t first;
    uint64_t second;
};

struct Container
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

struct SearchValue
{
    uint64_t first;
    uint64_t second;
};

int Find_4(Container* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    while (startIndex < count)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].first == target->first &&
            object->entries[startIndex].second == target->second)
            result = (int)startIndex;
        ++startIndex;
    }
    return result;
}
}   // namespace f4m_140be13a0

// @f4 0x140be13f0
// Find<VATSMenuPrivate::TargetHeading,<lambda_9bbdf98b029b0524cccc26be83904a8f>,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.h:197
namespace f4m_140be1400 {
// The value table.  src: reasoned name
struct Entry
{
    int m_i0;        // 0x00
    char pad004[4];
};

struct Self
{
    Entry* m_pData;  // 0x00
    char pad008[8];
    int m_iCount;    // 0x10
};

// Finds the first entry equal to the value, or -1.
// src: reasoned name
int Find_5(Self* self, int* a2, unsigned int start)
{
    int index = -1;
    unsigned int count = self->m_iCount;

    for (unsigned int i = start; i < count && index == -1; ++i)
    {
        if (self->m_pData[i].m_i0 == *a2)
            index = i;
    }

    return index;
}
}   // namespace f4m_140be1400

// @f4 0x140be1440
// Find<NiPointer<TESObjectREFR>,ArrayEqualFunctor<NiPointer<TESObjectREFR>,NiPointer<TESObjectREFR> >,BSTArrayHeapAllocator,NiPointer<TESObjectREFR> >   bstarrayalg.h:197
namespace f4m_140be1450 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_6(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140be1450

// @f4 0x140be1490
// Find<VATSMenuPrivate::PartInfo,<lambda_72e0ffac76332317abb41b8a7a9a254f>,BSTSmallArrayHeapAllocator<896>,BGSBodyPart const *>   bstarrayalg.h:197
namespace f4m_140be14a0 {
struct ObjectEntry {
    void* object;
    uint8_t unk08[0x30];
};

struct ObjectSmallArray {
    __forceinline ObjectEntry* Data() {
        return (flags & 0x80000000) ? reinterpret_cast<ObjectEntry*>(&storage) : heap;
    }

    int32_t Find_7(void* const& object, uint32_t start);

    uint32_t flags;
    uint32_t unk04;
    union {
        ObjectEntry* heap;
        uint8_t storage[0x380];
    };
    uint32_t size;
};

// Index of object at or after start, or -1.
int32_t ObjectSmallArray::Find_7(void* const& object, uint32_t start) {
    int32_t result = -1;
    for (uint32_t i = start; i < size; ++i) {
        if (result != -1) {
            break;
        }
        if (Data()[i].object == object) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140be14a0

// @f4 0x140be14f0
// Find<VATSMenuPrivate::PartInfo,<lambda_ef9cd08f8d50462dfd33d901e0cecb6c>,BSTSmallArrayHeapAllocator<896>,BGSLocalizedString>   bstarrayalg.h:197
namespace f4m_140be1500 {
// src: PC_PDB_2019 0x140be1500
class BGSLocalizedString
{
public:
    bool GetEquals(const BGSLocalizedString& arOther) const;

    void* StringData;       // BSFixedStringCS
};

struct PartEntry140be1500
{
    uint8_t unk00[0x40];
    BGSLocalizedString Name;    // 0x40
};

struct PartInfo140be1500
{
    PartEntry140be1500* Item;   // 0x00
    uint8_t unk08[0x30];
};

// BSTArray<PartInfo, BSTSmallArrayHeapAllocator<896> >: the allocator's inline
// buffer and heap pointer share offset 8, the element count sits after it.
struct PartArray140be1500
{
    uint32_t HeapFlag;          // 0x0000, high bit: elements live in the inline buffer
    uint32_t unk04;
    union
    {
        PartInfo140be1500 Elements[16];     // 0x0008
        PartInfo140be1500* Heap;
    };
    uint32_t size;              // 0x0388
};

int Find_f(const PartArray140be1500& arArray, const BGSLocalizedString& arValue, unsigned int aiStartIndex)
{
    const unsigned int count = arArray.size;
    int index = -1;
    for (unsigned int i = aiStartIndex; i < count && index == -1; ++i)
    {
        const PartInfo140be1500* items = (arArray.HeapFlag & 0x80000000) ? arArray.Elements : arArray.Heap;
        const PartEntry140be1500* entry = items[i].Item;
        if (entry && entry->Name.GetEquals(arValue))
            index = (int)i;
    }
    return index;
}
}   // namespace f4m_140be1500

// @f4 0x140be1580
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<<lambda_08706dcb680634e3d50a209e08f79bda> >   bstarray.h:712
namespace f4m_140be1590 {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

struct Actor;

// A 4-byte typed reference handle.  src: PC_PDB_2019 BSUntypedPointerHandle<21,5>
struct BSUntypedPointerHandle {
    unsigned int uiHandle;  // +0x00
};

// src: PC_PDB_2019 BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >
struct BSPointerHandle {
    BSUntypedPointerHandle handle;  // +0x00
};

// The reference count shared by every handle-tracked object.  src: PDB 1.10.155 NiRefObject
class NiRefObject {
public:
    virtual ~NiRefObject();    // vtable +0x00
    virtual void DeleteThis();  // vtable +0x08

    unsigned int uiRefCount;  // +0x08
};

// src: PDB 1.10.155 BSHandleRefObject
class BSHandleRefObject : public NiRefObject {
public:
    // The low 10 bits count the references; the rest carries the handle index.
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// Only the handle-tracking base of a reference is needed here.  src: PDB 1.10.155
struct Actor {
    char pad[0x20];                     // +0x00
    BSHandleRefObject handleRefObject;  // +0x20
};

// The array of reference handles this walks.  src: PC_PDB_2019
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>
class ActorHandleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }

    BSPointerHandle* begin()
    {
        if (empty())
            return nullptr;
        return (BSPointerHandle*)data;
    }

    BSPointerHandle* end()
    {
        if (empty())
            return nullptr;
        return (BSPointerHandle*)data + size;
    }
};

// The closure CollectPotentialTargets builds around its collection step.  src: PC_PDB_2019
struct CollectFunctor {
    const bool* abOnlyAccumulated;  // +0x00
    void* addPotentialTarget;       // +0x08
};

extern bool VATSMenuPrivate_IsValidVATSTarget(const BSPointerHandle* pHandle, bool abOnlyAccumulated);
extern void BSPointerHandleManagerInterface_GetSmartPointer_2(const BSPointerHandle* pHandle, Actor** papTarget);
extern void lambda_4aff7326_op_call(void* pFunctor, Actor* pTarget);

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<<lambda_08706dcb680634e3d50a209e08f79bda> >
// src: PC_PDB_2019 0x140be1590
BSContainer::ForEachResult BSTArray_ForEach_5(ActorHandleArray* pArray, const CollectFunctor* functor)
{
    for (BSPointerHandle* pCur = pArray->begin(), *pEnd = pArray->end(); pCur != pEnd; ++pCur) {
        BSPointerHandle handle = *pCur;
        if (VATSMenuPrivate_IsValidVATSTarget(&handle, *functor->abOnlyAccumulated)) {
            Actor* pHandleOwner = nullptr;
            BSPointerHandleManagerInterface_GetSmartPointer_2(&handle, &pHandleOwner);
            Actor* pTarget = pHandleOwner;
            if (pTarget != nullptr) {
                lambda_4aff7326_op_call(functor->addPotentialTarget, pTarget);
                pTarget->handleRefObject.DecRefCount();
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140be1590

// @f4 0x140be1650
// BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>,BSTSmallArrayHeapAllocator<2944> >::ForEach<<lambda_0aaf944f5edf540e7d01bd0d397690e9> >   bstarray.h:700
namespace f4m_140be1660 {
// src: PC_PDB_2019 0x140be1660

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

// BSTSmallArray<VATSMenuPrivate::ActionInfo,3> (0xb8 bytes); only visited here.
struct ActionInfoSmallArray {
    uint8_t storage[0xb8];
};

// The per-action-list functor (it visits every ActionInfo of one list).
struct ActionInfoFunctor;

BSContainer::ForEachResult BSTArray_ForEach_6(ActionInfoSmallArray* actions, const ActionInfoFunctor* functor);

// Lambda that forwards each action list to the inner per-action functor (captured by reference).
struct ActionListFunctor {
    const ActionInfoFunctor* inner;

    BSContainer::ForEachResult operator()(ActionInfoSmallArray& actions) const { return BSTArray_ForEach_6(&actions, inner); }
};

// BSTArray<BSTSmallArray<ActionInfo,3>, BSTSmallArrayHeapAllocator<2944> >
struct ActionListArray {
    enum { LOCAL_STORAGE = 0x80000000 };

    ActionInfoSmallArray* GetData()
    {
        return (capacity & LOCAL_STORAGE) ? reinterpret_cast<ActionInfoSmallArray*>(&heapData) : static_cast<ActionInfoSmallArray*>(heapData);
    }
    ActionInfoSmallArray* begin() { return size == 0 ? 0 : GetData(); }
    ActionInfoSmallArray* end() { return size ? GetData() + size : 0; }

    BSContainer::ForEachResult ForEach(const ActionListFunctor& functor);

    uint32_t capacity;
    union {
        void* heapData;
        uint8_t localData[2944];
    };
    uint32_t size;
};

BSContainer::ForEachResult ActionListArray::ForEach(const ActionListFunctor& functor)
{
    ActionInfoSmallArray* it = begin();
    ActionInfoSmallArray* last = end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140be1660

// @f4 0x140be1700
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator>::ForEach<<lambda_2022b34bbf0ce263d7a2082598a40240> >   bstarray.h:676
namespace f4m_140be1710 {
struct Obj;

struct ObjVtbl
{
    void* slots0[199];
    bool (*Slot199)(Obj* self); // +0x638
};

struct Obj
{
    ObjVtbl* vtbl;
};

struct ObjArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Obj** Begin() { return size == 0 ? 0 : (Obj**)data; }
    Obj** End() { return size == 0 ? 0 : (Obj**)data + size; }
};

struct Tag { uint8_t value; };
struct Request
{
    Tag* tag;
    void* target;
};

bool Projectile_Manager_IsProjectileCellAttached(Obj** slot);
void* TESObjectREFR_GetHandle(Obj* obj, void* out);
bool VATSMenuPrivate_IsValidVATSTarget_2(void* a, uint32_t b);
void lambda_4aff7326_op_call(void* a, Obj* b);

int BSTArray_ForEach_7(ObjArray* arr, Request** ctxp)
{
    Obj** it = arr->Begin();
    Obj** last = arr->End();
    for (; it != last; ++it) {
        if (!Projectile_Manager_IsProjectileCellAttached(it))
            continue;
        Obj* obj = *it;
        Request* req = ctxp[0];
        if (!obj)
            continue;
        if (!obj->vtbl->Slot199(obj))
            continue;
        Tag* tag = req->tag;
        void* tmp;
        void* r = TESObjectREFR_GetHandle(*it, &tmp);
        if (!VATSMenuPrivate_IsValidVATSTarget_2(r, tag->value))
            continue;
        lambda_4aff7326_op_call(req->target, *it);
    }
    return 1;
}
}   // namespace f4m_140be1710

// @f4 0x140be1830
// BSTArray<VATSMenuPrivate::ActionInfo,BSTSmallArrayHeapAllocator<168> >::ForEach<<lambda_3b9b62ad1a98d620d4f0ba575005c940> >   bstarray.h:700
namespace f4m_140be1840 {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced to the walk)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const { return this->size == 0 ? 0 : (T*)this->GetBuffer(); }
    T* end() const { return this->size ? (T*)this->GetBuffer() + this->size : 0; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (T* pIter = begin(), *pEnd = end(); pIter != pEnd; ++pIter)
        {
            eResult = arFunctor(*pIter);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

namespace VATSMenuPrivate
{
    // src: PC_PDB_2019 (VATSMenuPrivate::ActionInfo, 0x38 bytes; not read here)
    struct ActionInfo
    {
        uint64_t uiData[7];
    };
}

struct VATSActionInfoFunctor;
BSContainer::ForEachResult lambda_3b9b62ad_op_call(const VATSActionInfoFunctor* pFunctor, const VATSMenuPrivate::ActionInfo& arInfo);

// The lambda VATSMenu.cpp passes to ForEach; its body is lambda_3b9b62ad_op_call.
struct VATSActionInfoFunctor
{
    BSContainer::ForEachResult operator()(const VATSMenuPrivate::ActionInfo& arInfo) const
    {
        return lambda_3b9b62ad_op_call(this, arInfo);
    }

    void* pCapture;
};

// src: PC_PDB_2019 0x140be1840 (BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168> >::ForEach<lambda>)
template BSContainer::ForEachResult
BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168> >::ForEach<VATSActionInfoFunctor>(const VATSActionInfoFunctor&) const;
}   // namespace f4m_140be1840

// @f4 0x140be18d0
// BSTArray<VATSMenuPrivate::PotentialVATSTarget,BSTArrayHeapAllocator>::ForEach<<lambda_518534b998ce1e85f4f66caf8692cad4> >   bstarray.h:700
namespace f4m_140be18e0 {
class TESObjectREFR;

template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle handle;
};

namespace VATSMenuPrivate
{
    bool IsValidVATSTarget(const BSPointerHandle<TESObjectREFR>& arTarget, bool abCheckVisibility);
}

namespace VATSMenuPrivate
{
struct PotentialVATSTarget
{
    BSPointerHandle<TESObjectREFR> hTarget;
    uint32_t unknown04, unknown08, unknown0C, unknown10, unknown14, unknown18;
    bool bSelectable;
    uint8_t unknown1D[3];
};
}

typedef VATSMenuPrivate::PotentialVATSTarget TargetEntry;

enum ForEachResult { kStop, kContinue };

struct FindValidTargetFunctor
{
    bool* found;

    ForEachResult operator()(const TargetEntry& arEntry) const
    {
        *found = arEntry.bSelectable && VATSMenuPrivate::IsValidVATSTarget(arEntry.hTarget, true);
        return *found ? kStop : kContinue;
    }
};

class PotentialVATSTargetArray
{
public:
    class iterator
    {
    public:
        iterator(TargetEntry* apEntry) : entry(apEntry) {}
        TargetEntry& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        TargetEntry* entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : data);
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : data + size);
    }

    ForEachResult BSTArray_ForEach_2(const FindValidTargetFunctor& functor) const;

    TargetEntry* data;
    uint32_t capacity;
    uint32_t unknown0C;
    uint32_t size;
};

// src: PC_PDB_2019 0x140be18e0 (BSTArray<VATSMenuPrivate::PotentialVATSTarget>::ForEach<lambda>; placeholder name)
ForEachResult PotentialVATSTargetArray::BSTArray_ForEach_2(const FindValidTargetFunctor& functor) const
{
    ForEachResult result = kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140be18e0

// @f4 0x140be1970
// BSTArray<VATSMenuPrivate::ActionInfo,BSTSmallArrayHeapAllocator<168> >::ForEach<<lambda_576cd9ced85f7d22aaee724aa2f35380> >   bstarray.h:688
namespace f4m_140be1980 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// The heap or local block of a BSTSmallArray: the top bit of the first word says the local buffer is in use.
// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    const void* QBuffer() const { return bLocal ? static_cast<const void*>(cLocal) : pHeap; }

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pOld = m_pObject;
        if (pOld != arPointer.m_pObject)
        {
            T* pNew = arPointer.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (VATSMenuPrivate::ActionInfo, 0x38 bytes; the object it targets at 0x10)
namespace VATSMenuPrivate
{
    struct ActionInfo
    {
        char cData[0x10];
        NiPointer<NiRefObject> spTarget;
        char cData2[0x38 - 0x18];
    };
}

// The lambda in VATSMenu.cpp that takes the first target of the actions.
class lambda_576cd9ced85f7d22aaee724aa2f35380
{
public:
    BSContainer::ForEachResult operator()(const VATSMenuPrivate::ActionInfo& arInfo)
    {
        rspTarget = arInfo.spTarget;
        return rspTarget ? BSContainer::Stop : BSContainer::Continue;
    }

    NiPointer<NiRefObject>& rspTarget;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x140be1980
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168> >::ForEach<lambda_576cd9ced85f7d22aaee724aa2f35380>(
    lambda_576cd9ced85f7d22aaee724aa2f35380& functor) const;
}   // namespace f4m_140be1980

// @f4 0x140be1a40
// BSTArray<VATSMenuPrivate::PotentialVATSTarget,BSTArrayHeapAllocator>::ForEach<<lambda_60c89b6a8ac703f46f0ecb158ccf3a58> >   bstarray.h:676
namespace f4m_140be1a50 {
struct Element
{
    uint8_t unknown000[0x20];
};

class ElementVisitor
{
public:
    uint32_t lambda_60c89b6a_op_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_8(ElementVisitor* visitor) const;

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_8(ElementVisitor* visitor) const
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->lambda_60c89b6a_op_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140be1a50

// @f4 0x140be1ab0
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator>::ForEach<<lambda_95bba1a93511a131db6e19e31bfe92c0> >   bstarray.h:676
namespace f4m_140be1ac0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class HandleManager;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};

// src: PC_PDB_2019 (TESObjectREFR: the VATS-target test in vtable slot 199)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual void unresolved_vfunc_33();   // slot 33 (+0x108)
    virtual void unresolved_vfunc_34();   // slot 34 (+0x110)
    virtual void unresolved_vfunc_35();   // slot 35 (+0x118)
    virtual void unresolved_vfunc_36();   // slot 36 (+0x120)
    virtual void unresolved_vfunc_37();   // slot 37 (+0x128)
    virtual void unresolved_vfunc_38();   // slot 38 (+0x130)
    virtual void unresolved_vfunc_39();   // slot 39 (+0x138)
    virtual void unresolved_vfunc_40();   // slot 40 (+0x140)
    virtual void unresolved_vfunc_41();   // slot 41 (+0x148)
    virtual void unresolved_vfunc_42();   // slot 42 (+0x150)
    virtual void unresolved_vfunc_43();   // slot 43 (+0x158)
    virtual void unresolved_vfunc_44();   // slot 44 (+0x160)
    virtual void unresolved_vfunc_45();   // slot 45 (+0x168)
    virtual void unresolved_vfunc_46();   // slot 46 (+0x170)
    virtual void unresolved_vfunc_47();   // slot 47 (+0x178)
    virtual void unresolved_vfunc_48();   // slot 48 (+0x180)
    virtual void unresolved_vfunc_49();   // slot 49 (+0x188)
    virtual void unresolved_vfunc_50();   // slot 50 (+0x190)
    virtual void unresolved_vfunc_51();   // slot 51 (+0x198)
    virtual void unresolved_vfunc_52();   // slot 52 (+0x1a0)
    virtual void unresolved_vfunc_53();   // slot 53 (+0x1a8)
    virtual void unresolved_vfunc_54();   // slot 54 (+0x1b0)
    virtual void unresolved_vfunc_55();   // slot 55 (+0x1b8)
    virtual void unresolved_vfunc_56();   // slot 56 (+0x1c0)
    virtual void unresolved_vfunc_57();   // slot 57 (+0x1c8)
    virtual void unresolved_vfunc_58();   // slot 58 (+0x1d0)
    virtual void unresolved_vfunc_59();   // slot 59 (+0x1d8)
    virtual void unresolved_vfunc_60();   // slot 60 (+0x1e0)
    virtual void unresolved_vfunc_61();   // slot 61 (+0x1e8)
    virtual void unresolved_vfunc_62();   // slot 62 (+0x1f0)
    virtual void unresolved_vfunc_63();   // slot 63 (+0x1f8)
    virtual void unresolved_vfunc_64();   // slot 64 (+0x200)
    virtual void unresolved_vfunc_65();   // slot 65 (+0x208)
    virtual void unresolved_vfunc_66();   // slot 66 (+0x210)
    virtual void unresolved_vfunc_67();   // slot 67 (+0x218)
    virtual void unresolved_vfunc_68();   // slot 68 (+0x220)
    virtual void unresolved_vfunc_69();   // slot 69 (+0x228)
    virtual void unresolved_vfunc_70();   // slot 70 (+0x230)
    virtual void unresolved_vfunc_71();   // slot 71 (+0x238)
    virtual void unresolved_vfunc_72();   // slot 72 (+0x240)
    virtual void unresolved_vfunc_73();   // slot 73 (+0x248)
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390)
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398)
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0)
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8)
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0)
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8)
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0)
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8)
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0)
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8)
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0)
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8)
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0)
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8)
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400)
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408)
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410)
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418)
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420)
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428)
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430)
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438)
    virtual void unresolved_vfunc_136();   // slot 136 (+0x440)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448)
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450)
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458)
    virtual void unresolved_vfunc_140();   // slot 140 (+0x460)
    virtual void unresolved_vfunc_141();   // slot 141 (+0x468)
    virtual void unresolved_vfunc_142();   // slot 142 (+0x470)
    virtual void unresolved_vfunc_143();   // slot 143 (+0x478)
    virtual void unresolved_vfunc_144();   // slot 144 (+0x480)
    virtual void unresolved_vfunc_145();   // slot 145 (+0x488)
    virtual void unresolved_vfunc_146();   // slot 146 (+0x490)
    virtual void unresolved_vfunc_147();   // slot 147 (+0x498)
    virtual void unresolved_vfunc_148();   // slot 148 (+0x4a0)
    virtual void unresolved_vfunc_149();   // slot 149 (+0x4a8)
    virtual void unresolved_vfunc_150();   // slot 150 (+0x4b0)
    virtual void unresolved_vfunc_151();   // slot 151 (+0x4b8)
    virtual void unresolved_vfunc_152();   // slot 152 (+0x4c0)
    virtual void unresolved_vfunc_153();   // slot 153 (+0x4c8)
    virtual void unresolved_vfunc_154();   // slot 154 (+0x4d0)
    virtual void unresolved_vfunc_155();   // slot 155 (+0x4d8)
    virtual void unresolved_vfunc_156();   // slot 156 (+0x4e0)
    virtual void unresolved_vfunc_157();   // slot 157 (+0x4e8)
    virtual void unresolved_vfunc_158();   // slot 158 (+0x4f0)
    virtual void unresolved_vfunc_159();   // slot 159 (+0x4f8)
    virtual void unresolved_vfunc_160();   // slot 160 (+0x500)
    virtual void unresolved_vfunc_161();   // slot 161 (+0x508)
    virtual void unresolved_vfunc_162();   // slot 162 (+0x510)
    virtual void unresolved_vfunc_163();   // slot 163 (+0x518)
    virtual void unresolved_vfunc_164();   // slot 164 (+0x520)
    virtual void unresolved_vfunc_165();   // slot 165 (+0x528)
    virtual void unresolved_vfunc_166();   // slot 166 (+0x530)
    virtual void unresolved_vfunc_167();   // slot 167 (+0x538)
    virtual void unresolved_vfunc_168();   // slot 168 (+0x540)
    virtual void unresolved_vfunc_169();   // slot 169 (+0x548)
    virtual void unresolved_vfunc_170();   // slot 170 (+0x550)
    virtual void unresolved_vfunc_171();   // slot 171 (+0x558)
    virtual void unresolved_vfunc_172();   // slot 172 (+0x560)
    virtual void unresolved_vfunc_173();   // slot 173 (+0x568)
    virtual void unresolved_vfunc_174();   // slot 174 (+0x570)
    virtual void unresolved_vfunc_175();   // slot 175 (+0x578)
    virtual void unresolved_vfunc_176();   // slot 176 (+0x580)
    virtual void unresolved_vfunc_177();   // slot 177 (+0x588)
    virtual void unresolved_vfunc_178();   // slot 178 (+0x590)
    virtual void unresolved_vfunc_179();   // slot 179 (+0x598)
    virtual void unresolved_vfunc_180();   // slot 180 (+0x5a0)
    virtual void unresolved_vfunc_181();   // slot 181 (+0x5a8)
    virtual void unresolved_vfunc_182();   // slot 182 (+0x5b0)
    virtual void unresolved_vfunc_183();   // slot 183 (+0x5b8)
    virtual void unresolved_vfunc_184();   // slot 184 (+0x5c0)
    virtual void unresolved_vfunc_185();   // slot 185 (+0x5c8)
    virtual void unresolved_vfunc_186();   // slot 186 (+0x5d0)
    virtual void unresolved_vfunc_187();   // slot 187 (+0x5d8)
    virtual void unresolved_vfunc_188();   // slot 188 (+0x5e0)
    virtual void unresolved_vfunc_189();   // slot 189 (+0x5e8)
    virtual void unresolved_vfunc_190();   // slot 190 (+0x5f0)
    virtual void unresolved_vfunc_191();   // slot 191 (+0x5f8)
    virtual void unresolved_vfunc_192();   // slot 192 (+0x600)
    virtual void unresolved_vfunc_193();   // slot 193 (+0x608)
    virtual void unresolved_vfunc_194();   // slot 194 (+0x610)
    virtual void unresolved_vfunc_195();   // slot 195 (+0x618)
    virtual void unresolved_vfunc_196();   // slot 196 (+0x620)
    virtual void unresolved_vfunc_197();   // slot 197 (+0x628)
    virtual void unresolved_vfunc_198();   // slot 198 (+0x630)
    virtual bool unresolved_vfunc_199();   // slot 199 (+0x638)

    BSPointerHandle<TESObjectREFR> GetHandle();
};

// src: PC_PDB_2019 (Projectile)
class Projectile : public TESObjectREFR
{
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
};

// A smart pointer looked up from a handle.  src: PC_PDB_2019 (BSPointerHandleSmartPointer)
template <class Interface>
class BSPointerHandleSmartPointer
{
public:
    Projectile* get() const { return pObject; }
    Projectile* operator->() const { return pObject; }

    Projectile* pObject;
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectilePointer;

bool Projectile_Manager_IsProjectileCellAttached(const ProjectilePointer& arspProjectile);   // Projectile::Manager::IsProjectileCellAttached

namespace VATSMenuPrivate
{
    bool IsValidVATSTarget(const BSPointerHandle<TESObjectREFR>& arhTarget, bool abCheckDistance);
}

// The user lambda of VATSMenu.cpp: notes whether a projectile is a valid VATS target.
struct ValidTargetProjectileLambda
{
    BSContainer::ForEachResult operator()(ProjectilePointer& arspProjectile) const
    {
        if (arspProjectile.get() && arspProjectile->unresolved_vfunc_199())
            rbFound = VATSMenuPrivate::IsValidVATSTarget(arspProjectile->GetHandle(), true);
        return rbFound ? BSContainer::Stop : BSContainer::Continue;
    }

    bool& rbFound;
};

// Passes the projectiles of attached cells to the user lambda.
class lambda_95bba1a93511a131db6e19e31bfe92c0
{
public:
    BSContainer::ForEachResult operator()(ProjectilePointer& arspProjectile)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (Projectile_Manager_IsProjectileCellAttached(arspProjectile))
            eResult = rFunctor(arspProjectile);
        return eResult;
    }

    const ValidTargetProjectileLambda& rFunctor;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x140be1ac0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<ProjectilePointer>::ForEach<lambda_95bba1a93511a131db6e19e31bfe92c0>(lambda_95bba1a93511a131db6e19e31bfe92c0& functor);
}   // namespace f4m_140be1ac0

// @f4 0x140be1b80
// BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>,BSTSmallArrayHeapAllocator<2944> >::ForEach<<lambda_b157552f82fe636d6bf612c7075b88ee> >   bstarray.h:700
namespace f4m_140be1b90 {
// Heap block with room for N bytes of elements inside the array itself (bit 31 of capacity).  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        char local[N];
    };

    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }
};

struct KeyedEntry {
    const void* key;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

struct KeyedEntryArray : BSTSmallArrayHeapAllocator<3 * sizeof(KeyedEntry)>, BSTArrayBase {
    KeyedEntry& operator[](uint32_t index) { return static_cast<KeyedEntry*>(GetData())[index]; }
};

// Stops at the first group holding an entry with the key.
struct FindKeyVisitor {
    const void* key;
    bool* found;

    int operator()(KeyedEntryArray& group) const
    {
        for (uint32_t i = 0; !*found && i < group.size; ++i)
            *found = group[i].key == key;
        return !*found;
    }
};

struct KeyedEntryGroups : BSTSmallArrayHeapAllocator<16 * sizeof(KeyedEntryArray)>, BSTArrayBase {
    KeyedEntryArray* begin() { return size == 0 ? 0 : static_cast<KeyedEntryArray*>(GetData()); }
    KeyedEntryArray* end() { return size == 0 ? 0 : static_cast<KeyedEntryArray*>(GetData()) + size; }

    int BSTArray_ForEach_4(FindKeyVisitor& visitor);
};

int KeyedEntryGroups::BSTArray_ForEach_4(FindKeyVisitor& visitor)
{
    int result = 1;
    for (KeyedEntryArray& group : *this) {
        result = visitor(group);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140be1b90

// @f4 0x140be1c60
// BSTArray<VATSMenuPrivate::PotentialVATSTarget,BSTArrayHeapAllocator>::ForEach<<lambda_cd0547c1bc9745af8465ac55c6ce5a3b> >   bstarray.h:700
namespace f4m_140be1c70 {
struct InventoryEntry {
    uint64_t data[4];
};

struct InventoryVisitor {
    int lambda_cd0547c1_op_call(InventoryEntry* entry);
};

struct InventoryEntries {
    InventoryEntry* entries;
    uint64_t allocation;
    uint32_t count;

    InventoryEntry* GetIterator(uint32_t index)
    {
        InventoryEntry* iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }

    int BSTArray_ForEach_9(InventoryVisitor& visitor);
};

int InventoryEntries::BSTArray_ForEach_9(InventoryVisitor& visitor)
{
    int result = 1;
    InventoryEntry* entry = GetIterator(0);
    InventoryEntry* end = GetIterator(count);
    while (entry != end) {
        result = visitor.lambda_cd0547c1_op_call(entry);
        if (result != 1)
            break;
        ++entry;
    }
    return result;
}
}   // namespace f4m_140be1c70

// @f4 0x140be1cd0
// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_d574a3c9249452263a2d7de9a7e87a4f> >   bstarray.h:712
namespace f4m_140be1ce0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_d574a3c9_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_10(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_d574a3c9_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140be1ce0

// @f4 0x140be1d40
// BSTArray<VATSMenuPrivate::PartInfo,BSTSmallArrayHeapAllocator<896> >::ForEach<<lambda_d8db24abff0fcf0eec1b3a3d880162ea> >   bstarray.h:700
namespace f4m_140be1d50 {
// src: RTTI
struct Inner
{
    char pad0[0x88];
    void* m_a88;
    void* m_a90;
};

struct Elem
{
    char pad0[0x10];
    Inner* m_inner;
    char pad1[0x20];
};

struct Container
{
    unsigned int m_flags;
    char pad0[4];
    union
    {
        Elem* m_data;
        char m_inline[0x38];
    };
    char pad1[0x388 - 0x40];
    unsigned int m_count;
};

void VatsEffectTarget_CreateOcclusionQueries(Inner* inner);
void TaskQueueInterface_QueueVATSOcclusionQuery(void* owner, Inner** slot);
void VATSMenuPrivate_PartInfo_IssueRaycast(Elem* elem);

extern "C" void* TaskQueueInterface_pInstance;

static Elem* Begin(Container* self)
{
    if (self->m_count == 0)
        return 0;
    return (self->m_flags & 0x80000000) ? (Elem*)self->m_inline : self->m_data;
}

static Elem* End(Container* self)
{
    if (self->m_count == 0)
        return 0;
    Elem* base = (self->m_flags & 0x80000000) ? (Elem*)self->m_inline : self->m_data;
    return base + self->m_count;
}

int BSTArray_ForEach_3(Container* self)
{
    Elem* elem = Begin(self);
    Elem* stop = End(self);
    for (; elem != stop; ++elem)
    {
        Inner*& slot = elem->m_inner;
        if (slot->m_a88 == 0 && slot->m_a90 == 0)
        {
            VatsEffectTarget_CreateOcclusionQueries(slot);
            TaskQueueInterface_QueueVATSOcclusionQuery(TaskQueueInterface_pInstance, &slot);
        }
        VATSMenuPrivate_PartInfo_IssueRaycast(elem);
    }
    return 1;
}
}   // namespace f4m_140be1d50

// @f4 0x140be1df0
// VATS::ForEachCommand<<lambda_d574a3c9249452263a2d7de9a7e87a4f> >   vats.h:178
namespace f4m_140be1e00 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
void BSTArray_ForEach_10(void* sub, void* arg);
}

struct _140be1e00_AutoLock {
    BSSpinLock* lock;
    _140be1e00_AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(l, 0); }
    ~_140be1e00_AutoLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct _LockedUpdater_140be1e00 {
    uint8_t pad00[0x28];
    uint8_t sub[0xa8];
    BSSpinLock lock;

    void UpdateMember_140be1e00(void* arg);
};

// Acquires member spin-lock and updates subobject via BSTArray_ForEach_10.
// src: reasoned name
void _LockedUpdater_140be1e00::UpdateMember_140be1e00(void* arg) {
    _140be1e00_AutoLock guard(&lock);
    BSTArray_ForEach_10(sub, arg);
}
}   // namespace f4m_140be1e00

// @f4 0x140be1e60
// BGSBodyPartData::ForEachPart<<lambda_eef387d645cbda73c6cac67e00eaf5b4> >   bgsbodypartdata.h:75
namespace f4m_140be1e70 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();
extern void* op_new(unsigned __int64 aSize) throw();

class NiAVObject {
public:
    virtual ~NiAVObject() throw();
    virtual void DeleteThis();
    long refCount;
};

template <class T>
class NiPointer {
public:
    T* ptr;
    operator T*() const { return ptr; }
};

class VatsEffectTarget {
public:
    VatsEffectTarget(NiAVObject* object) throw();
    ~VatsEffectTarget() throw();
    void HighlightPart(unsigned auiPart) throw();
    void AddTargetObject(const NiPointer<NiAVObject>& aspObj) throw();
    long DecRef() { return _InterlockedDecrement(&refCount); }
    long IncRef() { return _InterlockedIncrement(&refCount); }
    static void* operator new(size_t size) { return op_new(size); }
    static void operator delete(void* object) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    long refCount;
    char pad[0xa8 - 4];
};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    __forceinline BSTSmartPointer(T* p) : ptr(p) {
        if (ptr)
            ptr->IncRef();
    }
    __forceinline ~BSTSmartPointer() {
        if (ptr && ptr->DecRef() == 0)
            delete ptr;
    }
    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& rhs) {
        if (rhs.ptr != ptr) {
            T* old = ptr;
            if (rhs.ptr)
                rhs.ptr->IncRef();
            ptr = rhs.ptr;
            if (old && old->DecRef() == 0)
                delete old;
        }
        return *this;
    }
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};

class BGSBodyPart;

template <unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
    void* QBuffer() { return (capacityAndLocalFlag & 0x80000000u) ? (void*)localStorage : heapStorage; }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->QBuffer())[i]; }
    unsigned QSize() const { return size; }
    bool empty() const { return size == 0; }
};

struct PartInfo {
    const BGSBodyPart* pPart;
    NiPointer<NiAVObject> spPartObj;
    BSTSmartPointer<VatsEffectTarget> spVatsEffectTarget;
    unsigned char rest[0x38 - 0x18];
};
typedef BSTArray<PartInfo, BSTSmallArrayHeapAllocator<896> > PartInfoArray;
extern unsigned BSTArray_Add_4(PartInfoArray* self, const BGSBodyPart* aP0, NiAVObject* aP1) throw();
extern unsigned Find_f(PartInfoArray* self, const void* aKey, unsigned aStart, unsigned char* apOut) throw();

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apScene, const BSFixedString& aName, bool bTestScenegraph, bool abDefer) throw();
};

struct BodyPartData {
    char pad0[0x170];
    int type;
};

class BGSBodyPart {
public:
    char pad0[8];
    BSFixedString name;
    char pad1[0x40 - 0x10];
    char key[0x100 - 0x40];
    BodyPartData* pData;
    char pad2[0x115 - 0x108];
    unsigned char eLimb;
    char pad3[0x120 - 0x116];
    unsigned char uiPart;
};

class TESForm;
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData) throw();
    ~BGSObjectInstance() {
        TBO_InstanceData* p = inst;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            delete p;
    }
    TESForm* object;
    TBO_InstanceData* inst;
};
class TESObjectWEAP;
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance((TESForm*)apObject, apInstanceData) {}
};
class BGSEquipIndex {
public:
        unsigned index;
};
namespace BGSBodyPartDefs {
enum LIMB_ENUM {
};
}

class TESObjectREFR {
public:
    bool GetDismembered(BGSBodyPartDefs::LIMB_ENUM aeLimb) throw();
};
class Actor : public TESObjectREFR {
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const throw();
};

class VATSMenu {
public:
    char pad0[0x250];
    BSTArray<unsigned char, BSTSmallArrayHeapAllocator<176> > partEnabled;
    PartInfoArray partInfos;
    char pad1[0x15cf - 0x310 - sizeof(PartInfoArray)];
    bool bFlag;
};

struct lambda_eef387d645cbda73c6cac67e00eaf5b4 {
    VATSMenu* menu;
    const bool* pbFlag;
    Actor** ppActor;
    NiPointer<NiAVObject>* pspRoot;

    __forceinline void operator()(BGSBodyPart& arPart) const {
        if (!menu->partEnabled[arPart.eLimb])
            return;
        if (!arPart.name.QLength())
            return;
        if ((!arPart.pData || arPart.pData->type != 5) && !*pbFlag)
            return;
        if ((*ppActor)->GetDismembered((BGSBodyPartDefs::LIMB_ENUM)arPart.eLimb))
            return;
        bool bEquipped = arPart.eLimb == 0x11 ?
            (*ppActor)->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0)).index != 0xffffffffu : true;
        if (!bEquipped)
            return;
        unsigned uiIndex;
        if (menu->bFlag || *pbFlag) {
            uiIndex = menu->partInfos.empty() ? 0xffffffffu : 0;
        } else {
            unsigned char uiOut;
            uiIndex = Find_f(&menu->partInfos, arPart.key, 0, &uiOut);
        }
        if (uiIndex < 0xffffffffu && menu->partInfos[uiIndex].spVatsEffectTarget) {
            menu->partInfos[uiIndex].spVatsEffectTarget->HighlightPart(arPart.uiPart);
            return;
        }
        NiAVObject* pObj = BSUtilities::GetObjectByName(*pspRoot, arPart.name, true, true);
        if (!pObj)
            return;
        unsigned uiNew = BSTArray_Add_4(&menu->partInfos, &arPart, pObj);
        BSTSmartPointer<VatsEffectTarget> spTarget(new VatsEffectTarget(0));
        spTarget->HighlightPart(((BGSBodyPart*)menu->partInfos[uiNew].pPart)->uiPart);
        spTarget->AddTargetObject(*pspRoot);
        menu->partInfos[uiNew].spVatsEffectTarget = spTarget;
    }
};

class BGSBodyPartData {
public:
    char pad0[0x58];
    BGSBodyPart* pPartArray[26];
    template <class F> void ForEachPart(const F& arFunctor);
};

template <class F>
// src: PC_PDB_2019 0x140be1e70
void BGSBodyPartData::ForEachPart(const F& arFunctor) {
    for (unsigned i = 0; i < 26; ++i) {
        BGSBodyPart* pPart = pPartArray[i];
        if (pPart)
            arFunctor(*pPart);
    }
}

template void BGSBodyPartData::ForEachPart<lambda_eef387d645cbda73c6cac67e00eaf5b4>(const lambda_eef387d645cbda73c6cac67e00eaf5b4&);
}   // namespace f4m_140be1e70

// @f4 0x140be22f0
// InventoryUserUIUtils::ForEachResistance<<lambda_dee02a397cf3aad6ed936790e55f2f43> >   inventoryuseruiinterface.h:406
namespace f4m_140be2300 {
// src: PDB 1.10.155 - ActorValueOwner virtual interface
class ActorValueOwner {
public:
    virtual void unk00();
    virtual float GetActorValue(void* pResistance);
};

// src: reasoned - actor layout around its value owner
struct Actor {
    uint64_t pad[0x58 / 8];
    ActorValueOwner actorValueOwner;
};

// src: PDB 1.10.155 - BGSDefaultObject::pForm
struct BGSDefaultObject {
    uint64_t pad[4];
    void* pForm;                 // +0x20
};

// src: PDB 1.10.155 - resistance accumulator slot
struct ResistanceEntry {
    float value;                 // +0x00
    uint8_t flag;                // +0x04
};

// src: reasoned - owner of the resistance accumulator buffer
struct ResistanceBuffer {
    uint64_t pad;
    ResistanceEntry* entries;    // +0x08
};

// src: PDB 1.10.155 - resistance lookup entry
struct ResistanceLookup {
    void* pResistance;           // +0x00
    BGSDefaultObject* pImmunityPerk; // +0x08
    uint32_t uiPosition;         // +0x10
};

// src: reasoned - the lambda captured by InventoryUserUIUtils::ForEachResistance
struct ResistanceFunctor {
    void* resistanceOrderToType; // +0x00
    ResistanceBuffer* resistances; // +0x08
    Actor** ptargetActor;        // +0x10
};

extern "C" uint32_t InventoryUserUIUtils_GetNumResistances();
extern "C" ResistanceLookup* InventoryUserUIUtils_GetResistance(uint32_t index);
extern "C" void AddUnique_f(void* array, uint32_t* value);
extern "C" uint8_t Actor_GetPerkRank(Actor* actor, void* perk);

// src: PC_PDB_2019 0x140be2300
void InventoryUserUIUtils_ForEachResistance(ResistanceFunctor* functor)
{
    for (uint32_t index = 0; index < InventoryUserUIUtils_GetNumResistances(); ++index) {
        ResistanceLookup* resistance = InventoryUserUIUtils_GetResistance(index);
        if (resistance == nullptr || resistance->pResistance == nullptr)
            continue;

        AddUnique_f(functor->resistanceOrderToType, &resistance->uiPosition);

        uint64_t slot = resistance->uiPosition;
        ResistanceEntry* entries = functor->resistances->entries;
        entries[slot].value += (*functor->ptargetActor)->actorValueOwner.GetActorValue(resistance->pResistance);

        BGSDefaultObject* immunityPerk = resistance->pImmunityPerk;
        if (immunityPerk != nullptr && immunityPerk->pForm != nullptr) {
            uint64_t flagSlot = resistance->uiPosition;
            ResistanceEntry* flagEntries = functor->resistances->entries;
            flagEntries[flagSlot].flag = Actor_GetPerkRank(*functor->ptargetActor, immunityPerk->pForm) != 0;
        }
    }
}
}   // namespace f4m_140be2300

// @f4 0x140be23d0
// ProcessLists::ForHighProcessArray<<lambda_7290c9d2037b3e540960ee5e75039fba> >   processlists.h:423
namespace f4m_140be23e0 {
struct Object
{
    uint8_t unknown000[0x40];
    uint32_t* items;
    uint8_t unknown048[0x8];
    uint32_t count;
};

bool VATSMenuPrivate_IsValidVATSTarget(const uint32_t* item, bool flag);

void ProcessLists_ForHighProcessArray(Object* object, uint8_t** result)
{
    bool keepGoing = true;
    for (uint32_t index = 0; index < object->count && keepGoing; ++index)
    {
        uint32_t item = object->items[index];
        **result = VATSMenuPrivate_IsValidVATSTarget(&item, true);
        keepGoing = **result == 0;
    }
}
}   // namespace f4m_140be23e0

// @f4 0x140be24c0
// IsInArray<BSTTuple<TESObjectREFR *,BGSBodyPart const *>,ArrayEqualFunctor<BSTTuple<TESObjectREFR *,BGSBodyPart const *>,BSTTuple<TESObjectREFR *,BGSBodyPart const *> >,BSScrapArrayAllocator,BSTTuple<T   bstarrayalg.h:305
namespace f4m_140be24d0 {
// Allocator block at the front of a scrap-backed BSTArray.
struct VatsScrapAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// One VATS target entry: the referring object and its body part.
struct VatsTarget {
    void* referrer;
    void* bodyPart;
};

// Scrap-backed array of VATS targets; the shared base supplies the element count.
struct VatsTargetArray : VatsScrapAllocator, BSTArrayBase {
};

// IsInArray<VatsTarget>  // src: PDB 1.10.155
bool IsInArray_f(VatsTargetArray* arArray, VatsTarget* arValue, void* arFunctor)
{
    uint32_t iSize = arArray->size;
    int foundIndex = -1;
    uint32_t index = 0;

    (void)arFunctor;

    if (iSize == 0)
        goto done;
    size_t byteOffset = 0;
scan:
    if (foundIndex != -1)
        goto done;
    if (*(void**)((char*)arArray->pBuffer + byteOffset) == arValue->referrer &&
        *(void**)((char*)arArray->pBuffer + byteOffset + 8) == arValue->bodyPart)
        foundIndex = (int)index;
    ++index;
    byteOffset += sizeof(VatsTarget);
    if (index < iSize)
        goto scan;
done:
    return foundIndex != -1;
}
}   // namespace f4m_140be24d0

// @f4 0x140be2520
// IsInArray<BSTTuple<TESObjectREFR *,BGSBodyPart const *>,BSScrapArrayAllocator,BSTTuple<TESObjectREFR *,BGSBodyPart const *> >   bstarrayalg.h:310
namespace f4m_140be2530 {
struct Entry
{
    uint64_t first;
    uint64_t second;
};

struct SearchArray
{
    uint8_t unknown000[0x8];
    Entry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

bool IsInArray_2(SearchArray* array, Entry* target)
{
    uint32_t count = array->count;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        do
        {
            if (found != -1)
                break;
            if (array->entries[index].first == target->first &&
                array->entries[index].second == target->second)
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace f4m_140be2530

// @f4 0x140be2580
// IsInArray<NiPointer<TESObjectREFR>,ArrayEqualFunctor<NiPointer<TESObjectREFR>,NiPointer<TESObjectREFR> >,BSTArrayHeapAllocator,NiPointer<TESObjectREFR> >   bstarrayalg.h:305
namespace f4m_140be2590 {
// Private type for IsInArray_3 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_3(PointerArray* self, void* const* candidate)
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
}   // namespace f4m_140be2590

// @f4 0x140be25e0
// IsInArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator,NiPointer<TESObjectREFR> >   bstarrayalg.h:310
namespace f4m_140be25f0 {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_4(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140be25f0

// @f4 0x140be2640
// BSTGlobalEvent::Notify<ShowingVATSCritAnim>   bstglobalevent.h:86
namespace f4m_140be2650 {
struct Manager140be2650 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140be2650 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140be2650* DAT_145a65378;
extern Source140be2650* DAT_1458cec18;
extern char DAT_145a65410[];
Manager140be2650* BSTGlobalEvent_EventSource_ctor(void* storage, void* source);
void BSTEventSource_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify(void* item)
{
    Manager140be2650* manager = DAT_145a65378;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor(DAT_145a65410, DAT_1458cec18->data);
        DAT_145a65378 = manager;
    }
    BSTEventSource_Notify(manager->items, item);
}
}   // namespace f4m_140be2650

// @f4 0x140be2690
// BSTGlobalEvent::Notify<VATSCommandTargetEvent>   bstglobalevent.h:86
namespace f4m_140be26a0 {
struct Manager140be26a0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140be26a0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140be26a0* DAT_145a64320;
extern Source140be26a0* DAT_1458cec18;
extern char DAT_145a64630[];
Manager140be26a0* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* source);
void BSTEventSource_Notify_2(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_2(void* item)
{
    Manager140be26a0* manager = DAT_145a64320;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_2(DAT_145a64630, DAT_1458cec18->data);
        DAT_145a64320 = manager;
    }
    BSTEventSource_Notify_2(manager->items, item);
}
}   // namespace f4m_140be26a0

// @f4 0x140be26e0
// BSTGlobalEvent::Notify<VATSForcedEnemyHealthPercentEvent>   bstglobalevent.h:86
namespace f4m_140be26f0 {
struct Manager140be26f0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140be26f0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140be26f0* DAT_145a64348;
extern Source140be26f0* DAT_1458cec18;
extern char DAT_145a64860[];
Manager140be26f0* BSTGlobalEvent_EventSource_ctor_3(void* storage, void* source);
void BSTEventSource_Notify_3(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_3(void* item)
{
    Manager140be26f0* manager = DAT_145a64348;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_3(DAT_145a64860, DAT_1458cec18->data);
        DAT_145a64348 = manager;
    }
    BSTEventSource_Notify_3(manager->items, item);
}
}   // namespace f4m_140be26f0

// @f4 0x140be2750
// QuickSort<unsigned int,<lambda_3cc52c5bc63062d21b6b33555d838b96>,BSScrapArrayAllocator>   bstarrayalg.inl:99
namespace f4m_140be2760 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_f(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_f(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_f(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_140be2760

// @f4 0x140be27d0
// QuickSort<VATSMenuPrivate::TargetHeading,int __cdecl(VATSMenuPrivate::TargetHeading const &,VATSMenuPrivate::TargetHeading const &),BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_140be27e0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_2(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_2(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_2(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_2(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_2(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_2(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140be27e0

// @f4 0x140be28a0
// BSGFxDisplayObjectScopedUpdate::SetAlpha<BSTSmallArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo,std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo> >,16> >   bsgfxdisplayobject.h:169
namespace f4m_140be28b0 {
struct UpdateTarget;

// A small array of pointers: sixteen kept inline (flag bit 31), more on the heap.
struct SmallPointerArray
{
	unsigned int m_capacityAndFlags;
	unsigned int m_pad04;
	union
	{
		UpdateTarget** m_heap;
		UpdateTarget* m_inline[16];
	};
	unsigned int m_size;

	UpdateTarget** data() { return (m_capacityAndFlags & 0x80000000) ? m_inline : m_heap; }
	UpdateTarget** begin() { return m_size == 0 ? 0 : data(); }
	UpdateTarget** end() { return m_size ? data() + m_size : 0; }
};

// A visitor built on the stack for each element.
struct TargetUpdater
{
	unsigned long long m_state[58];

	void BSGFxDisplayObjectScopedUpdate_ctor(UpdateTarget* a_target);
	void BSGFxDisplayObjectScopedUpdate_SetAlpha_2(float a_delta);
	void BSGFxDisplayObjectScopedUpdate_dtor();
};

struct TargetList
{
	SmallPointerArray m_targets;

	void BSGFxDisplayObjectScopedUpdate_SetAlpha(float a_delta);
};

void TargetList::BSGFxDisplayObjectScopedUpdate_SetAlpha(float a_delta)
{
	for (UpdateTarget* target : m_targets)
	{
		TargetUpdater updater;
		updater.BSGFxDisplayObjectScopedUpdate_ctor(target);
		updater.BSGFxDisplayObjectScopedUpdate_SetAlpha_2(a_delta);
		updater.BSGFxDisplayObjectScopedUpdate_dtor();
	}
}
}   // namespace f4m_140be28b0

// @f4 0x140be2a80
// BSScrapArray<BSTTuple<float,bool> >::BSScrapArray<BSTTuple<float,bool> >   bsscraparray.inl:48
namespace f4m_140be2a90 {
void BSTArray_ctor_2(void* apThis);

void* BSScrapArray_ctor(void* apThis)
{
	BSTArray_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_140be2a90

// @f4 0x140be2aa0
// BSScrapArray<BSTTuple<TESObjectREFR *,BGSBodyPart const *> >::BSScrapArray<BSTTuple<TESObjectREFR *,BGSBodyPart const *> >   bsscraparray.inl:35
namespace f4m_140be2ab0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<TESObjectREFR*,BGSBodyPart*>>: a BSTArray<BSTTuple<TESObjectREFR*,BGSBodyPart*>, BSScrapArrayAllocator>.
class BSTTupleTESObjectREFRBGSBodyPartScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleTESObjectREFRBGSBodyPartScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleTESObjectREFRBGSBodyPartScrapArray* BSTTupleTESObjectREFRBGSBodyPartScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSTTuple<TESObjectREFR*,BGSBodyPart*>) */);
    return this;
}
}   // namespace f4m_140be2ab0

// @f4 0x140be2b10
// BSTArray<float,BSTSmallArrayHeapAllocator<64> >::BSTArray<float,BSTSmallArrayHeapAllocator<64> >   bstarray.inl:43
namespace f4m_140be2b20 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_3(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140be2b20

// @f4 0x140be2b40
// BSTArray<BSTTuple<float,bool>,BSScrapArrayAllocator>::BSTArray<BSTTuple<float,bool>,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_140be2b50 {
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapPointerArray* BSTArray_ctor_2(uint32_t capacity, uint32_t count);
};

ScrapPointerArray* ScrapPointerArray::BSTArray_ctor_2(uint32_t capacity, uint32_t count)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (BSTArrayBase_InitialReserve(&base, functor, capacity > count ? capacity : count, 8) && count != 0) {
        base.size = count;
    }
    return this;
}
}   // namespace f4m_140be2b50

// @f4 0x140be2bd0
// BSTArray<BSTTuple<TESObjectREFR *,BGSBodyPart const *>,BSScrapArrayAllocator>::BSTArray<BSTTuple<TESObjectREFR *,BGSBodyPart const *>,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140be2be0 {
void BSTArrayBase_ctor(char*);
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char DAT_142c49db8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTArray_ctor_4(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x18)) = 0;
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x10)) = 0;
    *reinterpret_cast<uint32_t*>(((arg0 + 0x18) - 0x8)) = 0;
    BSTArrayBase_ctor((arg0 + 0x18));
    out1.f0 = DAT_142c49db8;
    out1.f8 = arg0;
    BSTArrayBase_InitialReserve((arg0 + 0x18), &out1, arg1, 0x10);
    return arg0;
}
}   // namespace f4m_140be2be0

// @f4 0x140be2c40
// BSTArray<VATSMenuPrivate::ActionInfo,BSTSmallArrayHeapAllocator<168> >::BSTArray<VATSMenuPrivate::ActionInfo,BSTSmallArrayHeapAllocator<168> >   bstarray.inl:102
namespace f4m_140be2c50 {
namespace ActionPoints {  // src: PDB 1.10.155
    enum Action {
        kActionNone = 0
    };
}

// NiPointer<T>: the engine's reference-counted pointer; copying one takes a reference.
// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& arOther)
    {
        m_pObject = arOther.m_pObject;
        T* pObject = arOther.m_pObject;
        if (pObject != nullptr)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    T* m_pObject;
};

class NiAVObject : public NiRefObject
{
};

class BGSBodyPart;

namespace VATSMenuPrivate {
    // One entry of the VATS action list.  // src: PDB 1.10.155
    struct ActionInfo
    {
        NiPointer<TESObjectREFR> spTarget;
        const BGSBodyPart* pPart;
        NiPointer<NiAVObject> spAimObj;
        ActionPoints::Action eAction;
        unsigned int uiNumRoundsToFire;
        unsigned int uiLoadedAmmoCount;
        float fActionPointCost;
        float fChanceToHit;
        float fDamageMult;
        bool bAttackSuccess;
        bool bCritical;
    };

    // BSTSmallArrayHeapAllocator<168>: room for three ActionInfo entries.  // src: PDB 1.10.155
    struct ActionInfoArrayAllocator
    {
        struct {
            unsigned __int32 uiAllocSize : 31;
            unsigned __int32 uiUsingInternalBuffer : 1;
        } core;
        union {
            unsigned __int8 internalBytes[168];
            ActionInfo* pExternal;
        } buffer;
    };

    // BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>  // src: PDB 1.10.155
    struct ActionInfoArray : ActionInfoArrayAllocator, BSTArrayBase
    {
    };

    // The allocator callback the shared array logic grows through.  // src: PDB 1.10.155
    struct ActionInfoArrayFunctor
    {
        const void* vftable;
        ActionInfoArray* allocator;
    };
}  // namespace VATSMenuPrivate

extern const unsigned char DAT_142d28040[];  // BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168>> vftable
extern const unsigned char DAT_142c496c8[];  // BSTArrayBase::IAllocatorFunctor vftable

extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase::BSTArrayBase
extern "C" void BSTArrayBase_InitialReserve(BSTArrayBase* base, VATSMenuPrivate::ActionInfoArrayFunctor* functor, uint32_t count, uint32_t itemSize);  // BSTArrayBase::InitialReserve
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, VATSMenuPrivate::ActionInfoArrayFunctor* functor, uint32_t capacity, uint32_t itemSize);  // BSTArrayBase::AddUninitialized

// The copy constructor of the VATS action list.  // src: reasoned
VATSMenuPrivate::ActionInfoArray* BSTArray_ctor(VATSMenuPrivate::ActionInfoArray* self, const VATSMenuPrivate::ActionInfoArray* aCopy)
{
    self->core.uiAllocSize = 0;
    self->core.uiUsingInternalBuffer = 1;
    BSTArrayBase_ctor(static_cast<BSTArrayBase*>(self));

    VATSMenuPrivate::ActionInfoArrayFunctor functor;
    functor.vftable = DAT_142d28040;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(static_cast<BSTArrayBase*>(self), &functor, aCopy->size, sizeof(VATSMenuPrivate::ActionInfo));

    const VATSMenuPrivate::ActionInfo* p = aCopy->size == 0 ? nullptr : (aCopy->core.uiUsingInternalBuffer ? reinterpret_cast<const VATSMenuPrivate::ActionInfo*>(aCopy->buffer.internalBytes) : aCopy->buffer.pExternal);
    const VATSMenuPrivate::ActionInfo* pEnd = aCopy->size == 0 ? nullptr : (aCopy->core.uiUsingInternalBuffer ? reinterpret_cast<const VATSMenuPrivate::ActionInfo*>(aCopy->buffer.internalBytes) : aCopy->buffer.pExternal) + aCopy->size;

    const void* pBaseVftable = DAT_142c496c8;
    while (p != pEnd) {
        VATSMenuPrivate::ActionInfoArrayFunctor addFunctor;
        addFunctor.vftable = DAT_142d28040;
        addFunctor.allocator = self;
        uint32_t index = BSTArrayBase_AddUninitialized(static_cast<BSTArrayBase*>(self), &addFunctor, self->core.uiAllocSize, sizeof(VATSMenuPrivate::ActionInfo));
        addFunctor.vftable = pBaseVftable;

        if (index != 0xFFFFFFFF) {
            VATSMenuPrivate::ActionInfo* entry = (self->core.uiUsingInternalBuffer ? reinterpret_cast<VATSMenuPrivate::ActionInfo*>(self->buffer.internalBytes) : self->buffer.pExternal) + index;
            if (entry != nullptr)
                new (entry) VATSMenuPrivate::ActionInfo(*p);
        }
        ++p;
    }
    return self;
}
}   // namespace f4m_140be2c50

// @f4 0x140be2df0
// BSTArray<VATSMenuPrivate::ActionInfo,BSTSmallArrayHeapAllocator<168> >::BSTArray<VATSMenuPrivate::ActionInfo,BSTSmallArrayHeapAllocator<168> >   bstarray.inl:43
namespace f4m_140be2e00 {
void BSTArrayBase_ctor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSTArray_ctor_5(char* arg0)
{
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    BSTArrayBase_ctor((arg0 + 0xB0));
    return arg0;
}
}   // namespace f4m_140be2e00

// @f4 0x140be2e20
// BSTArray<VATSMenuPrivate::PotentialVATSTarget,BSTArrayHeapAllocator>::BSTArray<VATSMenuPrivate::PotentialVATSTarget,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140be2e30 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_6(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140be2e30

// @f4 0x140be2e40
// BSTArray<VATSMenuPrivate::TargetHeading,BSTArrayHeapAllocator>::BSTArray<VATSMenuPrivate::TargetHeading,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140be2e50 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_7(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140be2e50

// @f4 0x140be2e60
// BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>,BSTSmallArrayHeapAllocator<2944> >::BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>,BSTSmallArrayHeapAllocator<2944> >   bstarray.inl:56
namespace f4m_140be2e70 {
void BSTArrayBase_ctor(char*);
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char DAT_142d28068[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTArray_ctor_8(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    BSTArrayBase_ctor((arg0 + 0xB88));
    out1.f0 = DAT_142d28068;
    out1.f8 = arg0;
    BSTArrayBase_InitialReserve((arg0 + 0xB88), &out1, arg1, 0xB8);
    return arg0;
}
}   // namespace f4m_140be2e70

// @f4 0x140be2ed0
// BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo,std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo> >,BSTSmallArrayHeapAllocator<128> >::BSTArray<std::unique_ptr<VATSMenuPr   bstarray.inl:56
namespace f4m_140be2ee0 {
void BSTArrayBase_ctor(char*);
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char DAT_142d19240[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTArray_ctor_9(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    BSTArrayBase_ctor((arg0 + 0x88));
    out1.f0 = DAT_142d19240;
    out1.f8 = arg0;
    BSTArrayBase_InitialReserve((arg0 + 0x88), &out1, arg1, 8);
    return arg0;
}
}   // namespace f4m_140be2ee0

// @f4 0x140be2f40
// BSTArray<VATSMenuPrivate::PartInfo,BSTSmallArrayHeapAllocator<896> >::BSTArray<VATSMenuPrivate::PartInfo,BSTSmallArrayHeapAllocator<896> >   bstarray.inl:56
namespace f4m_140be2f50 {
void BSTArrayBase_ctor(char*);
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char DAT_142d28018[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTArray_ctor_10(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    BSTArrayBase_ctor((arg0 + 0x388));
    out1.f0 = DAT_142d28018;
    out1.f8 = arg0;
    BSTArrayBase_InitialReserve((arg0 + 0x388), &out1, arg1, 0x38);
    return arg0;
}
}   // namespace f4m_140be2f50

// @f4 0x140be2fb0
// BSTArray<bool,BSTSmallArrayHeapAllocator<26> >::BSTArray<bool,BSTSmallArrayHeapAllocator<26> >   bstarray.inl:56
namespace f4m_140be2fc0 {
void BSTArrayBase_ctor(char*);
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char DAT_142d28090[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTArray_ctor_11(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    BSTArrayBase_ctor((arg0 + 0x28));
    out1.f0 = DAT_142d28090;
    out1.f8 = arg0;
    BSTArrayBase_InitialReserve((arg0 + 0x28), &out1, arg1, 1);
    return arg0;
}
}   // namespace f4m_140be2fc0

// @f4 0x140be31f0
// BSTFunction<VATSMenuPrivate::VatsMenuObj>::BSTFunction<VATSMenuPrivate::VatsMenuObj>   bsgfxfunctionhandler.h:88
namespace f4m_140be3200 {
extern uint8_t DAT_142d27ce8[];
void BSGFxFunctionBase_ctor(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t *
BSTFunction_ctor(uint64_t *argument1,int64_t argument2,uint64_t *argument3,uint64_t argument4,
             uint64_t argument5)

{
  int64_t value1;
  
  value1 = argument2;
  if (argument2 != 0) {
    value1 = argument2 + 0x28;
  }
  BSGFxFunctionBase_ctor((uint64_t)(argument1),(uint64_t)(value1),(uint64_t)(argument4),(uint64_t)(argument5));
  *argument1 = (uint64_t)DAT_142d27ce8;
  argument1[4] = *argument3;
  argument1[5] = argument3[1];
  argument1[6] = argument2;
  return argument1;
}
}   // namespace f4m_140be3200

// @f4 0x140be3260
// BSTSmallArray<float,16>::BSTSmallArray<float,16>   bstsmallarray.inl:129
namespace f4m_140be3270 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140be3270

// @f4 0x140be3290
// BSTSmallArray<VATSMenuPrivate::ActionInfo,3>::BSTSmallArray<VATSMenuPrivate::ActionInfo,3>   bstsmallarray.inl:165
namespace f4m_140be32a0 {
void BSTArray_ctor(void* apThis);

void* BSTSmallArray_ctor_2(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140be32a0

// @f4 0x140be32b0
// BSTSmallArray<VATSMenuPrivate::ActionInfo,3>::BSTSmallArray<VATSMenuPrivate::ActionInfo,3>   bstsmallarray.inl:129
namespace f4m_140be32c0 {
void BSTArrayBase_ctor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSTSmallArray_ctor_3(char* arg0)
{
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    BSTArrayBase_ctor((arg0 + 0xB0));
    return arg0;
}
}   // namespace f4m_140be32c0

// @f4 0x140be32e0
// BSTSmallArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>,16>::BSTSmallArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>,16>   bstsmallarray.inl:141
namespace f4m_140be32f0 {
void BSTArrayBase_ctor(char*);
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char DAT_142d28068[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTSmallArray_ctor_4(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    BSTArrayBase_ctor((arg0 + 0xB88));
    out1.f0 = DAT_142d28068;
    out1.f8 = arg0;
    BSTArrayBase_InitialReserve((arg0 + 0xB88), &out1, arg1, 0xB8);
    return arg0;
}
}   // namespace f4m_140be32f0

// @f4 0x140be3350
// BSTSmallArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo,std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo> >,16>::BSTSmallArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::   bstsmallarray.inl:141
namespace f4m_140be3360 {
void BSTArrayBase_ctor(char*);
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char DAT_142d19240[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTSmallArray_ctor_5(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    BSTArrayBase_ctor((arg0 + 0x88));
    out1.f0 = DAT_142d19240;
    out1.f8 = arg0;
    BSTArrayBase_InitialReserve((arg0 + 0x88), &out1, arg1, 8);
    return arg0;
}
}   // namespace f4m_140be3360

// @f4 0x140be33c0
// BSTSmallArray<VATSMenuPrivate::PartInfo,16>::BSTSmallArray<VATSMenuPrivate::PartInfo,16>   bstsmallarray.inl:141
namespace f4m_140be33d0 {
void BSTArrayBase_ctor(char*);
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char DAT_142d28018[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTSmallArray_ctor_6(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    BSTArrayBase_ctor((arg0 + 0x388));
    out1.f0 = DAT_142d28018;
    out1.f8 = arg0;
    BSTArrayBase_InitialReserve((arg0 + 0x388), &out1, arg1, 0x38);
    return arg0;
}
}   // namespace f4m_140be33d0

// @f4 0x140be3430
// BSTSmallArray<bool,26>::BSTSmallArray<bool,26>   bstsmallarray.inl:141
namespace f4m_140be3440 {
void BSTArrayBase_ctor(char*);
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char DAT_142d28090[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTSmallArray_ctor_7(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    BSTArrayBase_ctor((arg0 + 0x28));
    out1.f0 = DAT_142d28090;
    out1.f8 = arg0;
    BSTArrayBase_InitialReserve((arg0 + 0x28), &out1, arg1, 1);
    return arg0;
}
}   // namespace f4m_140be3440

// @f4 0x140be3610
// TMenuFactory<VATSMenu,&VATSMenuPrivate::VATSMenuName>::TMenuFactory<VATSMenu,&VATSMenuPrivate::VATSMenuName>   tmenufactory.h:39
namespace f4m_140be3620 {
extern unsigned char VATSMenuPrivate_VATSMenuName[];
extern void* DAT_1458d0898;
extern unsigned char DAT_145a66dd0[];

void TMenuFactory_CreateMenu();
void* UI_ctor(void*);
void UI_RegisterMenu(void*, void*, void (*)(), void*);

void* TMenuFactory_ctor(void* object, void* object2)
{
    if (DAT_1458d0898 == 0) {
        DAT_1458d0898 = UI_ctor(DAT_145a66dd0);
    }
    UI_RegisterMenu(DAT_1458d0898, VATSMenuPrivate_VATSMenuName, TMenuFactory_CreateMenu, object2);
    return object;
}
}   // namespace f4m_140be3620

// @f4 0x140be3740
// VATSMenuPrivate::ActionInfo::ActionInfo
namespace f4m_140be3750 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* VATSMenuPrivate_ActionInfo_ctor(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        long value3 = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x28)));
    }
    *reinterpret_cast<char**>(arg0) = value2;
    char* value4 = *reinterpret_cast<char**>((arg1 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x8)) = value4;
    char* value5 = *reinterpret_cast<char**>((arg1 + 0x10));
    *reinterpret_cast<char**>((arg0 + 0x10)) = value5;
    char* value6 = *reinterpret_cast<char**>((arg1 + 0x10));
    if (value6 != 0) {
        long value7 = _InterlockedIncrement(reinterpret_cast<long*>((value6 + 0x8)));
    }
    *reinterpret_cast<char**>((arg0 + 0x10)) = value6;
    uint32_t value8 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
    *reinterpret_cast<uint32_t*>((arg0 + 0x18)) = value8;
    uint32_t value9 = *reinterpret_cast<uint32_t*>((arg1 + 0x1C));
    *reinterpret_cast<uint32_t*>((arg0 + 0x1C)) = value9;
    uint32_t value10 = *reinterpret_cast<uint32_t*>((arg1 + 0x20));
    *reinterpret_cast<uint32_t*>((arg0 + 0x20)) = value10;
    uint32_t value11 = *reinterpret_cast<uint32_t*>((arg1 + 0x24));
    *reinterpret_cast<uint32_t*>((arg0 + 0x24)) = value11;
    uint32_t value12 = *reinterpret_cast<uint32_t*>((arg1 + 0x28));
    *reinterpret_cast<uint32_t*>((arg0 + 0x28)) = value12;
    uint32_t value13 = *reinterpret_cast<uint32_t*>((arg1 + 0x2C));
    *reinterpret_cast<uint32_t*>((arg0 + 0x2C)) = value13;
    uint8_t value14 = *reinterpret_cast<uint8_t*>((arg1 + 0x30));
    *reinterpret_cast<uint8_t*>((arg0 + 0x30)) = value14;
    uint8_t value15 = *reinterpret_cast<uint8_t*>((arg1 + 0x31));
    *reinterpret_cast<uint8_t*>((arg0 + 0x31)) = value15;
    return arg0;
}
}   // namespace f4m_140be3750

// @f4 0x140be3c10
// HUDActionPointData::HUDActionPointData   uimessagedata.h:88
namespace f4m_140be3c20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    int m20; // +0x20
    uint8_t pad24[0x4];
    unsigned int m28; // +0x28
    uint8_t pad2c[0x44];
    unsigned char m70; // +0x70
};

extern unsigned char DAT_142d1a078[];
extern unsigned char DAT_142d276b0[];
void BSTArrayBase_ctor(void*);
void BSFixedString_ctor(void*, int);
void UIMessage_ctor(void*);

void* HUDActionPointData_ctor(Object* apArg1)
{
    UIMessage_ctor(apArg1);
    apArg1->m0 = DAT_142d1a078;
    BSFixedString_ctor(&apArg1->m18, 0);
    apArg1->m20 = 2;
    (&apArg1->m0)[0] = DAT_142d276b0;
    apArg1->m28 = 0x80000000;
    BSTArrayBase_ctor(&apArg1->m70);
    return apArg1;
}
}   // namespace f4m_140be3c20

// @f4 0x140be3cb0
// VATSMenuPrivate::VatsMenuObj::FXPartInfo::PartInfoInit::PartInfoInit   vatsmenu.cpp:1045
namespace f4m_140be3cc0 {
void BSFixedString_ctor_2(char*);
void BSGFxDisplayObject_DisplayObjectInit_ctor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FXPartInfo_PartInfoInit_ctor(char* arg0)
{
    BSGFxDisplayObject_DisplayObjectInit_ctor(arg0);
    BSFixedString_ctor_2((arg0 + 0x110));
    *reinterpret_cast<uint32_t*>((arg0 + 0x118)) = 0x0;
    *reinterpret_cast<uint8_t*>((arg0 + 0x11C)) = 0x0;
    return arg0;
}
}   // namespace f4m_140be3cc0

// @f4 0x140be3e20
// BSScrapArray<BSTTuple<float,bool> >::~BSScrapArray<BSTTuple<float,bool> >
namespace f4m_140be3e30 {
struct BSTTupleFloatBool;  // BSTTuple<float,bool>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<float,bool>, BSScrapArrayAllocator>
struct BSTTupleFloatBoolArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleFloatBoolArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140be3e30

// @f4 0x140be3e50
// BSScrapArray<BSTTuple<TESObjectREFR *,BGSBodyPart const *> >::~BSScrapArray<BSTTuple<TESObjectREFR *,BGSBodyPart const *> >
namespace f4m_140be3e60 {
struct BSTTupleTESObjectREFRBGSBodyPart;  // BSTTuple<TESObjectREFR*,BGSBodyPart*>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<TESObjectREFR*,BGSBodyPart*>, BSScrapArrayAllocator>
struct BSTTupleTESObjectREFRBGSBodyPartArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleTESObjectREFRBGSBodyPartArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140be3e60

// @f4 0x140be3e80
// BSTArray<float,BSTSmallArrayHeapAllocator<64> >::~BSTArray<float,BSTSmallArrayHeapAllocator<64> >   bstarray.inl:155
namespace f4m_140be3e90 {
// Destructor of a small-buffer array: frees its storage when it has any, clears the count, then runs the
// BSTArrayBase destructor. The top bit of the first field selects the inline storage at +8.
// src: reasoned name unknown; kept as the placeholder.

struct SmallArray140be3e90 {
    uint32_t flags;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[0x40];
    } storage;
    BSTArrayBase base;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray140be3e90* array);   // frees the storage
void BSTArrayBase_dtor(BSTArrayBase* base);           // BSTArrayBase's destructor

void BSTArray_dtor(SmallArray140be3e90* array)
{
    void* data = (array->flags & 0x80000000) ? static_cast<void*>(array->storage.local) : array->storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
}
}   // namespace f4m_140be3e90

// @f4 0x140be3ec0
// BSTArray<BSTTuple<float,bool>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<float,bool>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140be3ed0 {
struct ScrapArrayAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

struct ScrapArrayStorage {
    ScrapArrayAllocator allocator;
    BSTArrayBase elements;
};

void BSScrapArrayAllocator_Deallocate(ScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* elements);

// src: reasoned name from releasing the scrap allocation and destroying the array base.
void DestroyScrapArrayStorage(ScrapArrayStorage* array)
{
    if (array->allocator.data) {
        BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->elements.size = 0;
    }
    BSTArrayBase_dtor(&array->elements);
}
}   // namespace f4m_140be3ed0

// @f4 0x140be3ef0
// BSTArray<BSTTuple<TESObjectREFR *,BGSBodyPart const *>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<TESObjectREFR *,BGSBodyPart const *>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140be3f00 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140be3f00

// @f4 0x140be3f20
// BSTArray<VATSMenuPrivate::ActionInfo,BSTSmallArrayHeapAllocator<168> >::~BSTArray<VATSMenuPrivate::ActionInfo,BSTSmallArrayHeapAllocator<168> >   bstarray.inl:155
namespace f4m_140be3f30 {
struct Object
{
    uint8_t unknown000[0xb0];
    uint8_t unknown0b0;
};

void BSTArray_Clear_2(Object* object, bool flag);
void BSTArrayBase_dtor(uint8_t* field);

void BSTArray_dtor_3(Object* object)
{
    BSTArray_Clear_2(object, true);
    BSTArrayBase_dtor(&object->unknown0b0);
}
}   // namespace f4m_140be3f30

// @f4 0x140be3f50
// BSTArray<VATSMenuPrivate::PotentialVATSTarget,BSTArrayHeapAllocator>::~BSTArray<VATSMenuPrivate::PotentialVATSTarget,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140be3f60 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_4(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_140be3f60

// @f4 0x140be3f80
// BSTArray<VATSMenuPrivate::TargetHeading,BSTArrayHeapAllocator>::~BSTArray<VATSMenuPrivate::TargetHeading,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140be3f90 {
struct VATSMenuPrivate_TargetHeading;  // VATSMenuPrivate::TargetHeading
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<VATSMenuPrivate::TargetHeading, BSTArrayHeapAllocator>
struct VATSMenuPrivate_TargetHeadingArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void VATSMenuPrivate_TargetHeadingArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140be3f90

// @f4 0x140be3fc0
// BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>,BSTSmallArrayHeapAllocator<2944> >::~BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>,BSTSmallArrayHeapAllocator<2944> >   bstarray.inl:155
namespace f4m_140be3fd0 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0xb78];
    uint32_t value;
};

void BSTArray_DestructItems(Object* object, int zero, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTArray_dtor_6(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTArray_DestructItems(object, 0, object->value);
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace f4m_140be3fd0

// @f4 0x140be4010
// BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo,std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo> >,BSTSmallArrayHeapAllocator<128> >::~BSTArray<std::unique_ptr<VATSMenuP   bstarray.inl:155
namespace f4m_140be4020 {
// src: PC_PDB_2019 0x140be4020
// BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>, BSTSmallArrayHeapAllocator<128> >::~BSTArray()
// (Game/Interface/Menus/VATSMenu.cpp): deletes the part infos, frees the storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

namespace VATSMenuPrivate {

// src: PC_PDB_2019 (VATSMenuPrivate::VatsMenuObj)
class VatsMenuObj
{
public:
    // src: PC_PDB_2019 (VATSMenuPrivate::VatsMenuObj::FXPartInfo, reduced)
    class FXPartInfo
    {
    public:
        virtual ~FXPartInfo();
    };
};

}   // namespace VATSMenuPrivate

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>, BSTSmallArrayHeapAllocator<128> >;
}   // namespace f4m_140be4020

// @f4 0x140be40a0
// BSTArray<VATSMenuPrivate::PartInfo,BSTSmallArrayHeapAllocator<896> >::~BSTArray<VATSMenuPrivate::PartInfo,BSTSmallArrayHeapAllocator<896> >   bstarray.inl:155
namespace f4m_140be40b0 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x378];
    uint32_t value;
};

void BSTArray_DestructItems_2(Object* object, uint32_t index, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTArray_dtor_7(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTArray_DestructItems_2(object, 0, object->value);
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace f4m_140be40b0

// @f4 0x140be40f0
// BSTArray<bool,BSTSmallArrayHeapAllocator<26> >::~BSTArray<bool,BSTSmallArrayHeapAllocator<26> >   bstarray.inl:155
namespace f4m_140be4100 {
// BSTArray_dtor_8: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140be4100 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140be4100 {
    void BSTArray_dtor_8();

    SmallArrayAllocator_140be4100 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_140be4100::BSTArray_dtor_8()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140be4100

// @f4 0x140be42c0
// BSTSmallArray<float,16>::~BSTSmallArray<float,16>
namespace f4m_140be42d0 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140be42d0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140be42d0 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_140be42d0 allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray_140be42d0::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140be42d0

// @f4 0x140be4300
// BSTSmallArray<VATSMenuPrivate::ActionInfo,3>::~BSTSmallArray<VATSMenuPrivate::ActionInfo,3>
namespace f4m_140be4310 {
void BSTArrayBase_dtor(BSTArrayBase* base);

struct EntryList
{
    uint8_t unk00[0xb0];
    BSTArrayBase entriesBase;  // 0xb0

    void BSTArray_Clear_2(bool freeMemory);
    void BSTSmallArray_dtor_2();
};

// Clears the list and frees its memory, then tears down the array base.
void EntryList::BSTSmallArray_dtor_2()
{
    BSTArray_Clear_2(true);
    BSTArrayBase_dtor(&entriesBase);
}
}   // namespace f4m_140be4310

// @f4 0x140be4330
// BSTSmallArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>,16>::~BSTSmallArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>,16>
namespace f4m_140be4340 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0xb78];
    uint32_t value;
};

void BSTArray_DestructItems(Object* object, int zero, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTSmallArray_dtor_3(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTArray_DestructItems(object, 0, object->value);
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace f4m_140be4340

// @f4 0x140be4390
// BSTSmallArray<VATSMenuPrivate::PartInfo,16>::~BSTSmallArray<VATSMenuPrivate::PartInfo,16>
namespace f4m_140be43a0 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x378];
    uint32_t value;
};

void BSTArray_DestructItems_2(Object* object, uint32_t index, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTSmallArray_dtor_4(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTArray_DestructItems_2(object, 0, object->value);
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace f4m_140be43a0

// @f4 0x140be43e0
// BSTSmallArray<bool,26>::~BSTSmallArray<bool,26>
namespace f4m_140be43f0 {
// BSTSmallArray_dtor_5: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140be43f0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140be43f0 {
    void BSTSmallArray_dtor_5();

    SmallArrayAllocator_140be43f0 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_140be43f0::BSTSmallArray_dtor_5()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140be43f0

// @f4 0x140be4420
// BSTValueEventSource<ShowingVATSCritAnim>::~BSTValueEventSource<ShowingVATSCritAnim>   bstvalueevent.h:343
namespace f4m_140be4430 {
extern "C" void* DAT_142d27af8[];
extern "C" void* DAT_142d27ae0[];
extern "C" uint8_t* DAT_145a65380;
extern "C" void BSTEventSource_UnregisterSink_2(void* mgr, void* sink);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
extern "C" void BSTValueEventSource_BroadcastEvent(void* self);

struct AutoSpinLock_140be4430 {
    BSSpinLock* lock;
    AutoSpinLock_140be4430(BSSpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    ~AutoSpinLock_140be4430() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap_140be4430 {
    uint8_t val;
    ~FlagWrap_140be4430() {
        if (val) val = 0;
    }
};

struct EventSink_140be4430 {
    void* vtbl;
    ~EventSink_140be4430() {
        vtbl = DAT_142d27ae0;
    }
};

struct EventSource_140be4430 : EventSink_140be4430 {
    uint8_t pad08[0x1];
    FlagWrap_140be4430 flag28;
    uint8_t padMid[0x2];
    BSSpinLock lock;

    ~EventSource_140be4430();
};

// Unregisters and clears the VShowingVATSCritAnim value event source under spin-lock.
// src: reasoned name
EventSource_140be4430::~EventSource_140be4430()
{
    vtbl = DAT_142d27af8;
    if (DAT_145a65380) {
        BSTEventSource_UnregisterSink_2(DAT_145a65380 + 0x10, this);
    }
    {
        AutoSpinLock_140be4430 guard(&lock);
        if (flag28.val) flag28.val = 0;
        BSTValueEventSource_BroadcastEvent(this);
    }
}
}   // namespace f4m_140be4430

// @f4 0x140be4550
// VATSMenuPrivate::ActionInfo::~ActionInfo
namespace f4m_140be4560 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void VATSMenuPrivate_ActionInfo_dtor(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        long count0 = _InterlockedDecrement((long*)&apArg1->m10->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    int value4 = -1;
    if (apArg1->m0 != 0)
    {
        Object4* sub = (Object4*)&apArg1->m0->m20;
        long result = _InterlockedDecrement((long*)&sub->m8);
        if (((result) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value4 = result;
    }
}
}   // namespace f4m_140be4560

// @f4 0x140be45b0
// VATSMenuPrivate::VatsMenuObj::FXPartInfo::~FXPartInfo
namespace f4m_140be45c0 {
// VatsMenuObj_FXPartInfo_dtor: tears down the three 0xb0-byte parts of a record, last to first.

struct RecordPart
{
    void BSGFxShaderFXTarget_dtor();

    unsigned char pad00[0xb0];
};

struct ThreePartRecord
{
    void VatsMenuObj_FXPartInfo_dtor();

    RecordPart parts[3];
};

void ThreePartRecord::VatsMenuObj_FXPartInfo_dtor()
{
    parts[2].BSGFxShaderFXTarget_dtor();
    parts[1].BSGFxShaderFXTarget_dtor();
    parts[0].BSGFxShaderFXTarget_dtor();
}
}   // namespace f4m_140be45c0

// @f4 0x140be4660
// VATSMenuPrivate::PartInfo::~PartInfo   vatsmenu.cpp:702
namespace f4m_140be4670 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void VatsEffectTarget_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void VATSMenuPrivate_PartInfo_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            VatsEffectTarget_dtor(value1);
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
    }
    char* value8 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value8 != 0) {
        long value9 = _InterlockedDecrement(reinterpret_cast<long*>((value8 + 0x8)));
        if (value9 == 0) {
            char* value10 = *reinterpret_cast<char**>(value8);
            (*reinterpret_cast<void (***)(char*)>(value8))[1](value8);
        }
    }
}
}   // namespace f4m_140be4670

// @f4 0x140be46e0
// VATSMenuPrivate::VatsMenuObj::FXPartInfo::PartInfoInit::~PartInfoInit
namespace f4m_140be46f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xe0];
    unsigned char me0; // +0xe0
    uint8_t pade1[0x7];
    unsigned char me8; // +0xe8
    uint8_t pade9[0xf];
    void* mf8; // +0xf8
    void* m100; // +0x100
    uint8_t pad108[0x8];
    unsigned char m110; // +0x110
};

struct Object2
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
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorCPP_DestructArray(void*, void*);
void BSFixedString_dtor(void*);
void BSFixedStringCS_dtor(void*);

void FXPartInfo_PartInfoInit_dtor(Object* apArg1)
{
    BSFixedString_dtor(&apArg1->m110);
    Scaleform_ConstructorCPP_DestructArray(apArg1->mf8, apArg1->m100);
    if (apArg1->mf8 != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1->mf8);
    }
    BSFixedStringCS_dtor(&apArg1->me8);
    BSFixedStringCS_dtor(&apArg1->me0);
}
}   // namespace f4m_140be46f0

// @f4 0x140be4740
// VATSMenuPrivate::PotentialVATSTarget::~PotentialVATSTarget
namespace f4m_140be4750 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void VatsEffectTarget_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void VATSMenuPrivate_PotentialVATSTarget_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            VatsEffectTarget_dtor(value1);
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_140be4750

// @f4 0x140be47f0
// BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_140be4800 {
void BSTSmartPointerIntrusiveRefCount_Release(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTSmartPointer_op_assign(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    if (value1 != value2) {
        if (value1 != 0) {
            long value3 = _InterlockedIncrement(reinterpret_cast<long*>(value1));
        }
        *reinterpret_cast<char**>(arg0) = value1;
        BSTSmartPointerIntrusiveRefCount_Release(value2);
    }
    return arg0;
}
}   // namespace f4m_140be4800

// @f4 0x140be4820
// BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140be4830 {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void BSTSmartPointerIntrusiveRefCount_Release(RefObject* object);

RefPtr* BSTSmartPointer_op_assign_2(RefPtr* self, RefObject* source)
{
    RefObject* previous = self->object;
    if (source != previous)
    {
        if (source != NULL)
            _InterlockedIncrement(&source->refCount);
        self->object = source;
        BSTSmartPointerIntrusiveRefCount_Release(previous);
    }
    return self;
}
}   // namespace f4m_140be4830

// @f4 0x140be4850
// BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_140be4860 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void VatsEffectTarget_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_op_assign_3(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            VatsEffectTarget_dtor(previous);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_140be4860

// @f4 0x140be48d0
// std::unique_ptr<VATSMenuPrivate::VatsMenuObj,std::default_delete<VATSMenuPrivate::VatsMenuObj> >::operator=   memory:1381
namespace f4m_140be48e0 {
struct _140be48e0_Base {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct _140be48e0_Ptr {
    _140be48e0_Base* p;

    // src: reasoned name
    _140be48e0_Ptr* __fastcall MoveAssign(_140be48e0_Ptr* rhs);
};

_140be48e0_Ptr* __fastcall _140be48e0_Ptr::MoveAssign(_140be48e0_Ptr* rhs) {
    if (this != rhs) {
        _140be48e0_Base* np = rhs->p;
        rhs->p = 0;
        _140be48e0_Base* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}
}   // namespace f4m_140be48e0

// @f4 0x140be4e20
// Scaleform::RefCountImplCore::`vector deleting destructor'
namespace f4m_140be4e30 {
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

// src: reasoned - vector deleting destructor of a 16-byte element type (count stored 8 bytes before the array).
struct PooledElement
{
	~PooledElement() { Scaleform_RefCountImplCore_dtor(); }

	void Scaleform_RefCountImplCore_dtor() throw();  // destructor body
	void* Scaleform_RefCountImplCore_vector_deleting_destructor(uint32_t a_flags);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

void* PooledElement::Scaleform_RefCountImplCore_vector_deleting_destructor(uint32_t a_flags)
{
	if (a_flags & 2) {
		int32_t* header = reinterpret_cast<int32_t*>(this) - 2;
		int32_t count = *header;
		PooledElement* element = this + count;
		while (--count >= 0)
			(--element)->~PooledElement();
		if (a_flags & 1)
			MemoryManager::GetSingleton().Deallocate(header, false);
		return header;
	}
	this->~PooledElement();
	if (a_flags & 1)
		MemoryManager::GetSingleton().Deallocate(this, false);
	return this;
}
}   // namespace f4m_140be4e30

// @f4 0x140be4f60
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<26> >::`scalar deleting destructor'
namespace f4m_140be4f70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140be4f70

// @f4 0x140be4fb0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896> >::`scalar deleting destructor'
namespace f4m_140be4fc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140be4fc0

// @f4 0x140be5000
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168> >::`scalar deleting destructor'
namespace f4m_140be5010 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140be5010

// @f4 0x140be5050
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944> >::`scalar deleting destructor'
namespace f4m_140be5060 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_destructor_4(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140be5060

// @f4 0x140be50a0
// BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim> >::`scalar deleting destructor'
namespace f4m_140be50b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ShowingVATSCritAnim;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VShowingVATSCritAnim@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140be50b0

// @f4 0x140be50f0
// BSTFunction<VATSMenuPrivate::VatsMenuObj>::`scalar deleting destructor'
namespace f4m_140be5100 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Object
{
	void** pVtable;
};
extern void* DAT_142d27ce8[];
void BSGFxFunctionBase_dtor(Object* apThis);

Object* BSTFunction_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d27ce8;
	BSGFxFunctionBase_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140be5100

// @f4 0x140be5150
// BSTSmallArray<VATSMenuPrivate::ActionInfo,3>::`scalar deleting destructor'
namespace f4m_140be5160 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSTArray_Clear_2(void*, unsigned char);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);

void* BSTSmallArray_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSTArray_Clear_2(apArg1, 1);
    BSTArrayBase_dtor(&apArg1->mb0);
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
}   // namespace f4m_140be5160

// @f4 0x140be51c0
// BSTValueEventSource<ShowingVATSCritAnim>::`scalar deleting destructor'
namespace f4m_140be51d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ShowingVATSCritAnim;

template <class T> class BSTValueEventSource;

void BSTValueEventSource_dtor(BSTValueEventSource<ShowingVATSCritAnim>* object);  // BSTValueEventSource<ShowingVATSCritAnim>'s destructor

// src: RTTI (slot 0 of BSTValueEventSource<ShowingVATSCritAnim>'s vtable, .?AV?$BSTValueEventSource@VShowingVATSCritAnim@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTValueEventSource<ShowingVATSCritAnim>* object, unsigned int flags)
{
    BSTValueEventSource_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140be51d0

// @f4 0x140be5220
// Scaleform::RefCountBase<Scaleform::GFx::FunctionHandler,2>::`scalar deleting destructor'
namespace f4m_140be5230 {
// src: reasoned (the Scaleform memory heap; Free is v-table slot 12)
class MemoryHeap {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* apMem);     // +0x60
};

// src: shared symbol (the global heap pointer)
extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The base destructor the deleting destructor calls.  src: traced callee 0x14210ead0
extern "C" void Scaleform_RefCountImplCore_dtor(void* apThis);

// The scalar deleting destructor of the Scaleform reference-counted base: run the
// destructor, then free the storage through the global heap when the delete flags
// ask for it, and hand the pointer back.
// src: PC_PDB_2019 0x140be5230 (??_GRefCountBaseStatImpl<RefCountImpl,2>)
extern "C" void* Scaleform_RefCountBase_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
    Scaleform_RefCountImplCore_dtor(apThis);

    if ((auiFlags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(apThis);

    return apThis;
}
}   // namespace f4m_140be5230

// @f4 0x140be5260
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,2>::`scalar deleting destructor'
namespace f4m_140be5270 {
// src: reasoned (the Scaleform memory heap; Free is v-table slot 12)
class MemoryHeap {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* apMem);     // +0x60
};

// src: shared symbol (the global heap pointer)
extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The base destructor the deleting destructor calls.  src: traced callee 0x14210ead0
extern "C" void Scaleform_RefCountImplCore_dtor(void* apThis);

// The scalar deleting destructor of the Scaleform reference-counted base: run the
// destructor, then free the storage through the global heap when the delete flags
// ask for it, and hand the pointer back.
// src: PC_PDB_2019 0x140be5270 (??_GRefCountBaseStatImpl<RefCountImpl,2>)
extern "C" void* Scaleform_RefCountBaseStatImpl_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
    Scaleform_RefCountImplCore_dtor(apThis);

    if ((auiFlags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(apThis);

    return apThis;
}
}   // namespace f4m_140be5270

// @f4 0x140be52a0
// std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo,std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo> >::`scalar deleting destructor'
namespace f4m_140be52b0 {
// src: reasoned name. An object owned outright and deleted through its virtual destructor.
class OwnedPolymorphicObject {
public:
    virtual ~OwnedPolymorphicObject();
};

// src: reasoned name (a unique-pointer holder: one owned object).
struct OwnedObjectHolder {
    OwnedPolymorphicObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one owned object, written out).
// Deletes the object, and returns the holder's memory to the engine heap when bit 0 of flags is set.
OwnedObjectHolder* std_unique_ptr_scalar_deleting_destructor(OwnedObjectHolder* holder, uint32_t flags)
{
    if (holder->object) {
        delete holder->object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140be52b0

// @f4 0x140be5310
// VATSMenuPrivate::ASFunctionHandler::`scalar deleting destructor'
namespace f4m_140be5320 {
extern "C" void SWFToCodeFunctionHandler_dtor(void *obj);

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
    void *VATSMenuPrivate_ASFunctionHandler_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::VATSMenuPrivate_ASFunctionHandler_scalar_deleting_destructor(unsigned int flag)
{
    SWFToCodeFunctionHandler_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140be5320

// @f4 0x140be5350
// VATSMenuPrivate::ActionInfo::`scalar deleting destructor'
namespace f4m_140be5360 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* VATSMenuPrivate_ActionInfo_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        long count0 = _InterlockedDecrement((long*)&apArg1->m10->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    int value4 = -1;
    if (apArg1->m0 != 0)
    {
        Object4* sub = (Object4*)&apArg1->m0->m20;
        long result = _InterlockedDecrement((long*)&sub->m8);
        if (((result) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value4 = result;
    }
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
}   // namespace f4m_140be5360

// @f4 0x140be53f0
// VATSMenuPrivate::VatsMenuObj::FXPartInfo::`scalar deleting destructor'
namespace f4m_140be5400 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Memberb0
{
	char data[0xb0];
};

struct Member160
{
	char data[0x8];
};

struct Object
{
	char pad00[0xb0];
	Memberb0 kb0;
	Member160 k160;
};
void BSGFxShaderFXTarget_dtor(void* apThis);

Object* VatsMenuObj_FXPartInfo_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	BSGFxShaderFXTarget_dtor(&apThis->k160);
	BSGFxShaderFXTarget_dtor(&apThis->kb0);
	BSGFxShaderFXTarget_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140be5400

// @f4 0x140be5460
// Scaleform::GFx::FunctionHandler::`scalar deleting destructor'
namespace f4m_140be5470 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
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
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142d274e0[];
void Scaleform_RefCountImplCore_dtor(Object*, int);

void* GFx_FunctionHandler_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d274e0;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_140be5470

// @f4 0x140be54b0
// HUDActionPointData::`scalar deleting destructor'
namespace f4m_140be54c0 {
// src: PC_PDB_2019 0x140be54c0

extern "C" {
    extern char DAT_1438cc980[];        // cbuffer
    extern unsigned int DAT_1438cce00;  // uiinitFence
    extern char DAT_142c9c110[];        // ??_7IUIMessageData@@6B@
    void MemoryManager_UpdateInitState(char*, unsigned int*);   // MemoryManager::UpdateInitState
    void Deallocate(char*, void*, bool);     // MemoryManager::Deallocate
    void BSTArrayBase_dtor(void*);                  // BSTArrayBase::~BSTArrayBase
    void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);                  // BSTSmallArrayHeapAllocatorCore::Deallocate
    void BSFixedString_dtor(void*);                  // BSFixedString::~BSFixedString
    void UIMessage_dtor(void*);                  // UIMessage::~UIMessage
}

inline MemoryManager& MemMgr()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *(MemoryManager*)DAT_1438cc980;
}

struct SmallAlloc
{
    unsigned int m_uiCapacity;
    union {
        void* m_pHeap;
        char  m_pInline[0x40];
    };
    unsigned int m_uiCount;   // +0x48 within the allocator = +0x70 on the object
};

struct Obj
{
    void* m_vptr;                 // +0x00
    char  m_pad08[0x10];          // +0x08
    void* m_name;                 // +0x18
    char  m_pad20[0x08];          // +0x20
    SmallAlloc SegmentWidths;     // +0x28
};

void* HUDActionPointData_scalar_deleting_destructor(Obj* p, unsigned int flags)
{
    SmallAlloc* a = &p->SegmentWidths;
    void* data = (a->m_uiCapacity & 0x80000000u) ? (void*)a->m_pInline : a->m_pHeap;
    if (data != 0) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(a);
        a->m_uiCount = 0;
    }
    BSTArrayBase_dtor(&a->m_uiCount);
    BSFixedString_dtor(&p->m_name);
    p->m_vptr = DAT_142c9c110;
    UIMessage_dtor(p);
    if (flags & 1)
        MemMgr().Deallocate(p, false);
    return p;
}
}   // namespace f4m_140be54c0

// @f4 0x140be5560
// VATSMenuPrivate::PartInfo::`scalar deleting destructor'
namespace f4m_140be5570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void VATSMenuPrivate_PartInfo_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* VATSMenuPrivate_PartInfo_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    VATSMenuPrivate_PartInfo_dtor(apArg1, apArg2);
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
}   // namespace f4m_140be5570

// @f4 0x140be55c0
// VATSMenuPrivate::PotentialVATSTarget::`scalar deleting destructor'
namespace f4m_140be55d0 {
struct RefCounted_140be55d0
{
    long refCount;
};

struct ManagedObject_140be55d0
{
    uint64_t unk00;
    uint64_t unk08;
    RefCounted_140be55d0* member;
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void VatsEffectTarget_dtor(RefCounted_140be55d0* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* object, bool releaseMemory);

ManagedObject_140be55d0* VATSMenuPrivate_PotentialVATSTarget_scalar_deleting_destructor(ManagedObject_140be55d0* object, uint32_t flags)
{
    RefCounted_140be55d0* member = object->member;
    if (member != 0)
    {
        if (_InterlockedDecrement(&member->refCount) == 0)
        {
            VatsEffectTarget_dtor(member);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, member, false);
        }
    }
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140be55d0

// @f4 0x140be5660
// Scaleform::RefCountImpl::`scalar deleting destructor'
namespace f4m_140be5670 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountImpl_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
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
}   // namespace f4m_140be5670

// @f4 0x140be56c0
// SWFToCodeFunctionHandler::`scalar deleting destructor'
namespace f4m_140be56d0 {
extern "C" void SWFToCodeFunctionHandler_dtor(void *obj);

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
    void *SWFToCodeFunctionHandler_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::SWFToCodeFunctionHandler_scalar_deleting_destructor(unsigned int flag)
{
    SWFToCodeFunctionHandler_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140be56d0

// @f4 0x140be5700
// VATSMenu::`scalar deleting destructor'
namespace f4m_140be5710 {
extern "C" void VATSMenu_dtor(void *obj);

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
    void *VATSMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::VATSMenu_scalar_deleting_destructor(unsigned int flag)
{
    VATSMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140be5710

// @f4 0x140be5740
// VATSMenuPrivate::VatsMenuObj::`scalar deleting destructor'
namespace f4m_140be5750 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace VATSMenuPrivate {
    class VatsMenuObj;
}

void VATSMenuPrivate_VatsMenuObj_dtor(VATSMenuPrivate::VatsMenuObj* object);  // VATSMenuPrivate::VatsMenuObj's destructor

// src: RTTI (slot 0 of VATSMenuPrivate::VatsMenuObj's vtable, .?AVVatsMenuObj@VATSMenuPrivate@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(VATSMenuPrivate::VatsMenuObj* object, unsigned int flags)
{
    VATSMenuPrivate_VatsMenuObj_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140be5750

// @f4 0x140be57b0
// BSTArray<float,BSTSmallArrayHeapAllocator<64> >::Add   bstarray.inl:584
namespace f4m_140be57c0 {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray140be57c0 {
    BSTSmallArrayHeapAllocator<0x40> allocator;  // 00
    BSTArrayBase base;                        // 48

    uint32_t BSTArray_Add_11(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray140be57c0::BSTArray_Add_11(const uint32_t& item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(item);
    }
    return index;
}
}   // namespace f4m_140be57c0

// @f4 0x140be5830
// BSTArray<BSTTuple<TESObjectREFR *,BGSBodyPart const *>,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140be5840 {
// BSTTuple<TESObjectREFR*,BGSBodyPart*>
struct BSTTupleTESObjectREFRBGSBodyPart {
    BSTTupleTESObjectREFRBGSBodyPart(const BSTTupleTESObjectREFRBGSBodyPart& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<BSTTuple<TESObjectREFR*,BGSBodyPart*>, BSScrapArrayAllocator>
struct BSTTupleTESObjectREFRBGSBodyPartArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleTESObjectREFRBGSBodyPart& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleTESObjectREFRBGSBodyPartArrayScrap::Add(const BSTTupleTESObjectREFRBGSBodyPart& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleTESObjectREFRBGSBodyPart));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleTESObjectREFRBGSBodyPart*>(data)[index]) BSTTupleTESObjectREFRBGSBodyPart(item);
    }
    return index;
}
}   // namespace f4m_140be5840

// @f4 0x140be58a0
// BSTArray<VATSMenuPrivate::ActionInfo,BSTSmallArrayHeapAllocator<168> >::Add   bstarray.inl:602
namespace f4m_140be58b0 {
namespace ActionPoints {  // src: PDB 1.10.155
    enum Action {
        kActionNone = 0
    };
}

namespace VATSMenuPrivate {  // src: PDB 1.10.155
    struct TESObjectREFR;
    struct BGSBodyPart;
    struct NiAVObject;

    template <class T>
    struct NiPointer {
        T* pObject;
    };

    // One entry of the VATS action list.
    struct ActionInfo {
        NiPointer<TESObjectREFR> spTarget;
        const BGSBodyPart* pPart;
        NiPointer<NiAVObject> spAimObj;
        ActionPoints::Action eAction;
        unsigned int uiNumRoundsToFire;
        unsigned int uiLoadedAmmoCount;
        float fActionPointCost;
        float fChanceToHit;
        float fDamageMult;
        bool bAttackSuccess;
        bool bCritical;
    };

    // BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>  src: PDB 1.10.155
    struct ActionInfoArray {
        struct {  // BSTSmallArrayHeapAllocatorCore
            unsigned __int32 uiAllocSize : 31;
            unsigned __int32 uiUsingInternalBuffer : 1;
        } core;
        union {  // the internal storage or the heap block
            ActionInfo internal[3];
            ActionInfo* pExternal;
        } buffer;
        BSTArrayBase base;  // size and the shared add logic
    };

    // The allocator callback value BSTArrayBase::AddUninitialized works through: the array's
    // interface pointer while it resolves, then the plain interface when the call returns.
    struct ActionInfoArrayFunctor {
        const void* vftable;
        void* allocator;
    };
}  // namespace VATSMenuPrivate

// The allocator callback's virtual table for BSTSmallArrayHeapAllocator<168>, and the vtable a
// freshly built BSTArrayBase::IAllocatorFunctor value starts with.
extern const unsigned char DAT_142d28040[];  // BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168>>
extern const unsigned char DAT_142c496c8[];  // BSTArrayBase::IAllocatorFunctor

// VATSMenuPrivate::ActionInfo copy constructor.
void VATSMenuPrivate_ActionInfo_ctor(VATSMenuPrivate::ActionInfo* self, VATSMenuPrivate::ActionInfo* value);

// BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>::Add  // src: PDB 1.10.155
uint32_t BSTArray_Add_12(VATSMenuPrivate::ActionInfoArray* array, VATSMenuPrivate::ActionInfo* value)
{
    VATSMenuPrivate::ActionInfoArrayFunctor arFunctor;

    arFunctor.allocator = array;
    arFunctor.vftable = DAT_142d28040;

    uint32_t index = array->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor),
        array->core.uiAllocSize, sizeof(VATSMenuPrivate::ActionInfo));

    arFunctor.vftable = DAT_142c496c8;

    VATSMenuPrivate::ActionInfo* data;
    if (array->core.uiUsingInternalBuffer != 0) {  // the entry goes into the built-in storage
        data = &array->buffer.internal[0];
    } else {
        data = array->buffer.pExternal;
    }

    VATSMenuPrivate::ActionInfo* entry = data + index;
    if (entry != nullptr) {
        VATSMenuPrivate_ActionInfo_ctor(entry, value);
    }
    return index;
}
}   // namespace f4m_140be58b0

// @f4 0x140be5930
// BSTArray<VATSMenuPrivate::ActionInfo,BSTSmallArrayHeapAllocator<168> >::Add   bstarray.inl:584
namespace f4m_140be5940 {
// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);

private:
    // src: PC_PDB_2019
    template <class A1>
    void ConstructItems(uint32_t index, uint32_t count, A1 first);
};

namespace VATSMenuPrivate {
// src: PC_PDB_2019
struct ActionInfo {
public:
    // Built only through ConstructItems; this function uses only its size.

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};
}

// src: PC_PDB_2019 0x140be5940
template <>
uint32_t BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168 >>::Add(const VATSMenuPrivate::ActionInfo& value)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168 >> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(VATSMenuPrivate::ActionInfo));
    if (index != 0xFFFFFFFF) {
        ConstructItems<const VATSMenuPrivate::ActionInfo&>(index, 1, value);
    }
    return index;
}
}   // namespace f4m_140be5940

// @f4 0x140be5a50
// HUDActionPointData::AddSegment   uimessagedata.h:90
namespace f4m_140be5a60 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    enum { kLocal = 0x80000000 };
    void* GetData() { return (capacity & kLocal) ? static_cast<void*>(&local) : heap; }
    uint32_t capacity;   // 00
    union {
        void* heap;
        struct { uint64_t q[N / 8]; } local;
    };                   // 08
};
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;
    uint32_t AddUninitialized() {
        uint32_t uiCapacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, uiCapacity & 0x7fffffff, sizeof(T));
    }
    void Add(const T& aItem) {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != uint32_t(-1))
            new (&static_cast<T*>(this->GetData())[uiIndex]) T(aItem);
    }
};
class HUDDataBase {
public:
    virtual ~HUDDataBase();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};
class HUDActionPointData : public HUDDataBase {
public:
    void AddSegment(float afWidth);
    BSTSmallArray<float, 16> SegmentWidths;   // 28
};

// src: PC_PDB_2019 0x140be5a60
void HUDActionPointData::AddSegment(float afWidth) {
    if (SegmentWidths.size < 16)
        SegmentWidths.Add(afWidth);
}
}   // namespace f4m_140be5a60

// @f4 0x140be5ad0
// BSTArray<float,BSTSmallArrayHeapAllocator<64> >::AddUninitialized   bstarray.inl:731
namespace f4m_140be5ae0 {
// BSTArray_AddUninitialized: adds one uninitialised 4-byte element to a small array with 0x40 bytes of inline
// storage and returns its index.

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity() const { return header & 0x7fffffff; }

    uint32_t header;
    unsigned char storage[N];
    unsigned char pad[0x4];
};

struct SmallUIntArray
{
    uint32_t BSTArray_AddUninitialized();

    BSTSmallArrayHeapAllocator<0x40> allocator;
    BSTArrayBase base;
};

uint32_t SmallUIntArray::BSTArray_AddUninitialized()
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(&allocator);
    return base.AddUninitialized(functor, allocator.capacity(), sizeof(uint32_t));
}
}   // namespace f4m_140be5ae0

// @f4 0x140be5b10
// BSTArray<BSTTuple<TESObjectREFR *,BGSBodyPart const *>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140be5b20 {
struct BSTTupleTESObjectREFRBGSBodyPart;  // BSTTuple<TESObjectREFR*,BGSBodyPart*>
class ScrapHeap;

// BSTArray<BSTTuple<TESObjectREFR*,BGSBodyPart*>, BSScrapArrayAllocator>
struct BSTTupleTESObjectREFRBGSBodyPartArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESObjectREFRBGSBodyPartArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESObjectREFR*,BGSBodyPart*>) */);
}
}   // namespace f4m_140be5b20

// @f4 0x140be5b50
// BSTArray<VATSMenuPrivate::ActionInfo,BSTSmallArrayHeapAllocator<168> >::AddUninitialized   bstarray.inl:731
namespace f4m_140be5b60 {
struct VATSMenuPrivate_ActionInfo;  // VATSMenuPrivate::ActionInfo

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>
struct VATSMenuPrivate_ActionInfoArraySmall168 : BSTSmallArrayHeapAllocator<168>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t VATSMenuPrivate_ActionInfoArraySmall168::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(VATSMenuPrivate::ActionInfo) */);
}
}   // namespace f4m_140be5b60

// @f4 0x140be5b90
// BSTArray<VATSMenuPrivate::PotentialVATSTarget,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140be5ba0 {
struct VATSMenuPrivate_PotentialVATSTarget;  // VATSMenuPrivate::PotentialVATSTarget

// BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator>
struct VATSMenuPrivate_PotentialVATSTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t VATSMenuPrivate_PotentialVATSTargetArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(VATSMenuPrivate::PotentialVATSTarget) */);
}
}   // namespace f4m_140be5ba0

// @f4 0x140be5bd0
// BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>,BSTSmallArrayHeapAllocator<2944> >::AddUninitialized   bstarray.inl:731
namespace f4m_140be5be0 {
struct BSTSmallArrayVATSMenuPrivate_ActionInfo3;  // BSTSmallArray<VATSMenuPrivate::ActionInfo,3>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>, BSTSmallArrayHeapAllocator<2944>>
struct BSTSmallArrayVATSMenuPrivate_ActionInfo3ArraySmall2944 : BSTSmallArrayHeapAllocator<2944>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmallArrayVATSMenuPrivate_ActionInfo3ArraySmall2944::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 184  /* sizeof(BSTSmallArray<VATSMenuPrivate::ActionInfo,3>) */);
}
}   // namespace f4m_140be5be0

// @f4 0x140be5c10
// BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo,std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo> >,BSTSmallArrayHeapAllocator<128> >::AddUninitialized   bstarray.inl:731
namespace f4m_140be5c20 {
struct Std_unique_ptrVATSMenuPrivate_VatsMenuObj_FXPartInfo;  // std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>, BSTSmallArrayHeapAllocator<128>>
struct Std_unique_ptrVATSMenuPrivate_VatsMenuObj_FXPartInfoArraySmall128 : BSTSmallArrayHeapAllocator<128>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Std_unique_ptrVATSMenuPrivate_VatsMenuObj_FXPartInfoArraySmall128::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>) */);
}
}   // namespace f4m_140be5c20

// @f4 0x140be5c50
// BSTArray<VATSMenuPrivate::PartInfo,BSTSmallArrayHeapAllocator<896> >::AddUninitialized   bstarray.inl:731
namespace f4m_140be5c60 {
struct VATSMenuPrivate_PartInfo;  // VATSMenuPrivate::PartInfo

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896>>
struct VATSMenuPrivate_PartInfoArraySmall896 : BSTSmallArrayHeapAllocator<896>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t VATSMenuPrivate_PartInfoArraySmall896::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(VATSMenuPrivate::PartInfo) */);
}
}   // namespace f4m_140be5c60

// @f4 0x140be5cc0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<26> >::Allocate   bstarray.h:838
namespace f4m_140be5cd0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 26); }
}   // namespace f4m_140be5cd0

// @f4 0x140be5cd0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896> >::Allocate   bstarray.h:838
namespace f4m_140be5ce0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate_2(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 896); }
}   // namespace f4m_140be5ce0

// @f4 0x140be5ce0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168> >::Allocate   bstarray.h:838
namespace f4m_140be5cf0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate_3(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 168); }
}   // namespace f4m_140be5cf0

// @f4 0x140be5cf0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944> >::Allocate   bstarray.h:838
namespace f4m_140be5d00 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate_4(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 2944); }
}   // namespace f4m_140be5d00

// @f4 0x140be5d00
// BSTSmallArrayHeapAllocator<26>::Allocate   bstsmallarray.inl:36
namespace f4m_140be5d10 {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_Allocate(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0x1a);
}
}   // namespace f4m_140be5d10

// @f4 0x140be5d10
// BSTSmallArrayHeapAllocator<896>::Allocate   bstsmallarray.inl:36
namespace f4m_140be5d20 {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_Allocate_2(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0x380);
}
}   // namespace f4m_140be5d20

// @f4 0x140be5d20
// BSTSmallArrayHeapAllocator<168>::Allocate   bstsmallarray.inl:36
namespace f4m_140be5d30 {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_Allocate_3(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0xa8);
}
}   // namespace f4m_140be5d30

// @f4 0x140be5d30
// BSTSmallArrayHeapAllocator<2944>::Allocate   bstsmallarray.inl:36
namespace f4m_140be5d40 {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_Allocate_4(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0xb80);
}
}   // namespace f4m_140be5d40

// @f4 0x140be5d40
// BSWrap   bscoremath.inl:80
namespace f4m_140be5d50 {
void BSWrap_f(uint64_t arg1, uint32_t arg2, uint32_t arg3)
{
    if (!(static_cast<int32_t>(arg2) >= static_cast<int32_t>(arg3))) {
        const uint32_t value111 = *reinterpret_cast<const uint32_t*>(arg1);
        if (!(static_cast<int32_t>(value111) >= static_cast<int32_t>(arg2))) {
            *reinterpret_cast<uint32_t*>(arg1) = ((arg3 - static_cast<uint32_t>((static_cast<int32_t>(((arg2 - value111) - 1)) % static_cast<int32_t>((arg3 - arg2))))) - 1);
        } else {
            if (!(static_cast<int32_t>(value111) < static_cast<int32_t>(arg3))) {
                *reinterpret_cast<uint32_t*>(arg1) = (static_cast<uint32_t>((static_cast<int32_t>((value111 - arg2)) % static_cast<int32_t>((arg3 - arg2)))) + arg2);
            }
        }
    }
}
}   // namespace f4m_140be5d50

// @f4 0x140be5d90
// BSTValueEventSource<ShowingVATSCritAnim>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140be5da0 {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* DAT_145a65378;
extern char DAT_145a65410;
extern char* DAT_1458cec18;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_ctor(void* table, char* name);
void BSTEventSource_Notify(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_BroadcastEvent(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a65378)
            DAT_145a65378 = BSTGlobalEvent_EventSource_ctor(&DAT_145a65410, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify(&DAT_145a65378->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a65378)
            DAT_145a65378 = BSTGlobalEvent_EventSource_ctor(&DAT_145a65410, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify(&DAT_145a65378->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_140be5da0

// @f4 0x140be5e60
// BSTFunction<VATSMenuPrivate::VatsMenuObj>::CallFlashFunction   bsgfxfunctionhandler.h:98
namespace f4m_140be5e70 {
struct VirtualTable_140be5e70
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
    VirtualTable_140be5e70* vtable = static_cast<VirtualTable_140be5e70*>(self);
    void (*func)(void*) = static_cast<void (*)(void*)>(vtable->unk20);
    func(static_cast<char*>(vtable->unk30) + vtable->unk28);
}
}   // namespace f4m_140be5e70

// @f4 0x140be5e70
// BSTArray<float,BSTSmallArrayHeapAllocator<64> >::Clear   bstarray.inl:1188
namespace f4m_140be5e80 {
// BSTArray_Clear_3: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140be5e80 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
};

struct SmallArray_140be5e80 {
    void BSTArray_Clear_3(bool a_freeMemory);

    SmallArrayAllocator_140be5e80 allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray_140be5e80::BSTArray_Clear_3(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140be5e80

// @f4 0x140be5eb0
// BSTArray<BSTTuple<float,bool>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140be5ec0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_4(bool enable);
};

void NiCamera::BSTArray_Clear_4(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140be5ec0

// @f4 0x140be5ee0
// BSTArray<BSTTuple<TESObjectREFR *,BGSBodyPart const *>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140be5ef0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_5(bool enable);
};

void NiCamera::BSTArray_Clear_5(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140be5ef0

// @f4 0x140be5fd0
// BSTArray<VATSMenuPrivate::PotentialVATSTarget,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140be5fe0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline void HeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

struct Shared_FUN_1401e7e60 {
    uint32_t refCount;
};

void VatsEffectTarget_dtor(Shared_FUN_1401e7e60* object);

struct Entry_FUN_140be5fe0 {
    void* unk00;
    void* unk08;
    Shared_FUN_1401e7e60* object;
    void* unk18;
};

struct EntryArray_FUN_140be5fe0 : BSTArrayHeapAllocator, BSTArrayBase {};

void BSTArray_Clear(EntryArray_FUN_140be5fe0* self, bool release)
{
    if (self->data) {
        uint32_t size = self->size;
        if (size) {
            Entry_FUN_140be5fe0* e = (Entry_FUN_140be5fe0*)self->data;
            size_t n = size;
            do {
                Shared_FUN_1401e7e60* object = e->object;
                if (object) {
                    if (_InterlockedDecrement((long*)&object->refCount) == 0) {
                        VatsEffectTarget_dtor(object);
                        HeapFree(object);
                    }
                }
                ++e;
                --n;
            } while (n);
        }
        if (release)
            self->Deallocate();
        self->size = 0;
    }
}
}   // namespace f4m_140be5fe0

// @f4 0x140be6090
// BSTArray<VATSMenuPrivate::TargetHeading,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140be60a0 {
struct VATSMenuPrivate_TargetHeading;  // VATSMenuPrivate::TargetHeading

// BSTArray<VATSMenuPrivate::TargetHeading, BSTArrayHeapAllocator>
struct VATSMenuPrivate_TargetHeadingArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void VATSMenuPrivate_TargetHeadingArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140be60a0

// @f4 0x140be60c0
// BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>,BSTSmallArrayHeapAllocator<2944> >::Clear   bstarray.inl:1188
namespace f4m_140be60d0 {
// src: PC_PDB_2019 0x140be60d0
// void BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>, BSTSmallArrayHeapAllocator<2944> >::Clear(bool)
// (Game/Interface/Menus/VATSMenu.cpp): destroys the elements and, when asked, frees the storage; the array is then
// empty.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            DestructItems(0, this->size);
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }

private:
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

namespace VATSMenuPrivate {

// src: PC_PDB_2019 (VATSMenuPrivate::ActionInfo, reduced)
struct ActionInfo
{
    char data[0x38];
};

}   // namespace VATSMenuPrivate

template void BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944> >::Clear(
    bool abFreeMemory);
}   // namespace f4m_140be60d0

// @f4 0x140be6120
// BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo,std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo> >,BSTSmallArrayHeapAllocator<128> >::Clear   bstarray.inl:1188
namespace f4m_140be6130 {
// src: PC_PDB_2019 0x140be6130
// void BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>, BSTSmallArrayHeapAllocator<128> >
// ::Clear(bool abFreeMemory) (Game/Interface/Menus/VATSMenu.cpp): deletes the part infos and, when asked, frees the
// storage.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

namespace VATSMenuPrivate {

// src: PC_PDB_2019 (VATSMenuPrivate::VatsMenuObj)
class VatsMenuObj
{
public:
    // src: PC_PDB_2019 (VATSMenuPrivate::VatsMenuObj::FXPartInfo, reduced)
    class FXPartInfo
    {
    public:
        virtual ~FXPartInfo();
    };
};

}   // namespace VATSMenuPrivate

template void BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>, BSTSmallArrayHeapAllocator<128> >::Clear(
    bool abFreeMemory);
}   // namespace f4m_140be6130

// @f4 0x140be61b0
// BSTArray<VATSMenuPrivate::PartInfo,BSTSmallArrayHeapAllocator<896> >::Clear   bstarray.inl:1188
namespace f4m_140be61c0 {
// src: PC_PDB_2019 0x140be61c0
// void BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896> >::Clear(bool)
// (Game/Interface/Menus/VATSMenu.cpp): destroys the elements and, when asked, frees the storage; the array is then
// empty.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            DestructItems(0, this->size);
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }

private:
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

namespace VATSMenuPrivate {

// src: PC_PDB_2019 (VATSMenuPrivate::PartInfo, reduced)
class PartInfo
{
public:
    char data[0x38];
};

}   // namespace VATSMenuPrivate

template void BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896> >::Clear(bool abFreeMemory);
}   // namespace f4m_140be61c0

// @f4 0x140be6210
// BSTArray<bool,BSTSmallArrayHeapAllocator<26> >::Clear   bstarray.inl:1188
namespace f4m_140be6220 {
// BSTArray_Clear_6: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140be6220 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

struct SmallArray_140be6220 {
    void BSTArray_Clear_6(bool a_freeMemory);

    SmallArrayAllocator_140be6220 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_140be6220::BSTArray_Clear_6(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140be6220

// @f4 0x140be63a0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<26> >::Deallocate   bstarray.h:847
namespace f4m_140be63b0 {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace f4m_140be63b0

// @f4 0x140be63b0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896> >::Deallocate   bstarray.h:847
namespace f4m_140be63c0 {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Deallocate_2();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Deallocate_2()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace f4m_140be63c0

// @f4 0x140be63c0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168> >::Deallocate   bstarray.h:847
namespace f4m_140be63d0 {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Deallocate_3();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Deallocate_3()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace f4m_140be63d0

// @f4 0x140be63d0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944> >::Deallocate   bstarray.h:847
namespace f4m_140be63e0 {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Deallocate_4();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Deallocate_4()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace f4m_140be63e0

// @f4 0x140be63e0
// BSTSmallArrayHeapAllocator<26>::Deallocate   bstsmallarray.inl:59
namespace f4m_140be63f0 {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace f4m_140be63f0

// @f4 0x140be63f0
// BSTSmallArrayHeapAllocator<896>::Deallocate   bstsmallarray.inl:59
namespace f4m_140be6400 {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_Deallocate_2(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace f4m_140be6400

// @f4 0x140be6400
// BSTSmallArrayHeapAllocator<168>::Deallocate   bstsmallarray.inl:59
namespace f4m_140be6410 {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_Deallocate_3(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace f4m_140be6410

// @f4 0x140be6410
// BSTSmallArrayHeapAllocator<2944>::Deallocate   bstsmallarray.inl:59
namespace f4m_140be6420 {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_Deallocate_4(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace f4m_140be6420

// @f4 0x140be6420
// BSTArray<float,BSTSmallArrayHeapAllocator<64> >::DestructItems   bstarray.inl:1452
namespace f4m_140be6430 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_140be6430

// @f4 0x140be6430
// BSTArray<BSTTuple<float,bool>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140be6440 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_4()
{
}
}   // namespace f4m_140be6440

// @f4 0x140be6440
// BSTArray<BSTTuple<TESObjectREFR *,BGSBodyPart const *>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140be6450 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_5()
{
}
}   // namespace f4m_140be6450

// @f4 0x140be6450
// BSTArray<VATSMenuPrivate::ActionInfo,BSTSmallArrayHeapAllocator<168> >::DestructItems   bstarray.inl:1452
namespace f4m_140be6460 {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Holder
{
    uint8_t unknown000[0x20];
    RefCounted refCounted;
};

struct Element
{
    Holder* unknown000;
    uint8_t unknown008[8];
    RefCounted* unknown010;
    uint8_t unknown018[0x20];
};

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    Element* elements;
};

void BSTArray_DestructItems_6(ElementArray* object, uint32_t index, uint32_t count)
{
    Element* base;
    if (object->flags & 0x80000000)
        base = (Element*)&object->elements;
    else
        base = object->elements;
    Element* current = base + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCounted* item = current->unknown010;
        if (item != NULL)
        {
            if (InterlockedDecrement(&item->refCount) == 0)
                item->unknown008();
        }
        Holder* holder = current->unknown000;
        if (holder != NULL)
        {
            RefCounted* target = &holder->refCounted;
            if ((InterlockedDecrement(&target->refCount) & 0x3ff) == 0)
                target->unknown008();
        }
        ++current;
    }
}
}   // namespace f4m_140be6460

// @f4 0x140be64d0
// BSTArray<VATSMenuPrivate::PotentialVATSTarget,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140be64e0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();

class VatsEffectTarget;
extern void VatsEffectTarget_dtor(VatsEffectTarget*) throw();

class VatsEffectTarget {
    long refCount;
public:
    long DecRef() {
        return _InterlockedDecrement(&refCount);
    }
    ~VatsEffectTarget() { VatsEffectTarget_dtor(this); }
    static void operator delete(void* object) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
};

template<class T> class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && old->DecRef() == 0)
            delete old;
    }
};

namespace VATSMenuPrivate {
    struct PotentialVATSTarget {
        unsigned targetHandle;
        size_t targetIndex;
        BSTSmartPointer<VatsEffectTarget> effectTarget;
        float distance;
        bool selected;
    };
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140be64e0
void BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    using VATSMenuPrivate::PotentialVATSTarget;
    PotentialVATSTarget* item = static_cast<PotentialVATSTarget*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~PotentialVATSTarget();
}
}   // namespace f4m_140be64e0

// @f4 0x140be6690
// BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo,std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo> >,BSTSmallArrayHeapAllocator<128> >::DestructItems   bstarray.inl:1452
namespace f4m_140be66a0 {
struct Element
{
    virtual void unknown000(int value);
};

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    Element* elements;
};

void BSTArray_DestructItems_7(ElementArray* object, uint32_t index, uint32_t count)
{
    Element** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (Element**)object->elements;
    Element** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        Element* element = *current;
        if (element != NULL)
            element->unknown000(1);
        ++current;
    }
}
}   // namespace f4m_140be66a0

// @f4 0x140be66f0
// BSTArray<VATSMenuPrivate::PartInfo,BSTSmallArrayHeapAllocator<896> >::DestructItems   bstarray.inl:1452
namespace f4m_140be6700 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();

class VatsEffectTarget;
extern void VatsEffectTarget_dtor(VatsEffectTarget*) throw();

class VatsEffectTarget {
    long refCount;
public:
    long DecRef() {
        return _InterlockedDecrement(&refCount);
    }
    ~VatsEffectTarget() { VatsEffectTarget_dtor(this); }
    static void operator delete(void* object) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
};

class BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && old->DecRef() == 0)
            delete old;
    }
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class NiAVObject : public NiRefObject {};
class BGSBodyPart;
class VATSMenuPrivate {
public:
    class PartInfo {
        const BGSBodyPart* pPart;
        NiPointer<NiAVObject> spPartObj;
        BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> spVatsEffectTarget;
        unsigned OcclusionResults[2];
        unsigned __int64 hPartRaycast;
        float fPercentVisible, fChanceToHit, fChanceToHitMod;
        bool bChanceUIDirty, bRaycastSuccess;
    };
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140be6700
void BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896>>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    typedef VATSMenuPrivate::PartInfo PartInfo;
    PartInfo* item = static_cast<PartInfo*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        item[i].~PartInfo();
}
}   // namespace f4m_140be6700

// @f4 0x140be6880
// BSTArray<BSTTuple<float,bool>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140be6890 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140be6890 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140be6890::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140be6890

// @f4 0x140be68c0
// BSTArray<BSTTuple<TESObjectREFR *,BGSBodyPart const *>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140be68d0 {
class ScrapArray_140be68d0 : public BSScrapArrayAllocator
{
public:
    void BSTArray_InitialReserve_2(uint32_t count);

    BSTArrayBase base;      // 0x18
};

// BSTArrayBase member (not declared in BSTArray.h yet): sizes the block for count items.
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// Reserves room for count 16-byte items.
void ScrapArray_140be68d0::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(&base, functor, count, 0x10);
}
}   // namespace f4m_140be68d0

// @f4 0x140be6900
// BSTArray<VATSMenuPrivate::ActionInfo,BSTSmallArrayHeapAllocator<168> >::InitialReserve   bstarray.inl:1486
namespace f4m_140be6910 {
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char DAT_142d28040[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTArray_InitialReserve_3(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f8 = arg0;
    out1.f0 = DAT_142d28040;
    BSTArrayBase_InitialReserve((arg0 + 0xB0), &out1, arg1, 0x38);
}
}   // namespace f4m_140be6910

// @f4 0x140be6940
// BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>,BSTSmallArrayHeapAllocator<2944> >::InitialReserve   bstarray.inl:1486
namespace f4m_140be6950 {
// Small-array heap allocator whose inline buffer holds 16 elements of 184 bytes.
// src: RTTI (vtable ??_7?$BSTArrayAllocatorFunctor@V?$BSTSmallArrayHeapAllocator@$0LIA@@@@@6B@)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint8_t inlineBuffer[InlineBytes];
    void* heapBlock;
};

// Grows an array's storage.  src: modding community (BSTArrayBase methods)
extern "C" void BSTArrayBase_InitialReserve(void* array, BSTArrayBase::IAllocatorFunctor* allocator,
                              uint32_t count, uint32_t itemSize);

// The allocator occupies the first 0xb88 bytes of the object; the array follows it.
// src: RTTI (allocator type) and the accessed offsets
struct SmallArrayOwner {
    BSTSmallArrayHeapAllocator<2944> allocator;
    BSTArrayBase array;

    void BSTArray_InitialReserve_4(uint32_t count);
};

void SmallArrayOwner::BSTArray_InitialReserve_4(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944> > functor(&allocator);
    BSTArrayBase_InitialReserve(&array, &functor, count, 0xb8);
}
}   // namespace f4m_140be6950

// @f4 0x140be6980
// BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo,std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo> >,BSTSmallArrayHeapAllocator<128> >::InitialReserve   bstarray.inl:1486
namespace f4m_140be6990 {
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char DAT_142d19240[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTArray_InitialReserve_5(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f8 = arg0;
    out1.f0 = DAT_142d19240;
    BSTArrayBase_InitialReserve((arg0 + 0x88), &out1, arg1, 8);
}
}   // namespace f4m_140be6990

// @f4 0x140be69c0
// BSTArray<VATSMenuPrivate::PartInfo,BSTSmallArrayHeapAllocator<896> >::InitialReserve   bstarray.inl:1486
namespace f4m_140be69d0 {
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char DAT_142d28018[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTArray_InitialReserve_6(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f8 = arg0;
    out1.f0 = DAT_142d28018;
    BSTArrayBase_InitialReserve((arg0 + 0x388), &out1, arg1, 0x38);
}
}   // namespace f4m_140be69d0

// @f4 0x140be6a00
// BSTArray<bool,BSTSmallArrayHeapAllocator<26> >::InitialReserve   bstarray.inl:1486
namespace f4m_140be6a10 {
// A heap block with room for N bytes of inline storage.  src: RTTI (class key and template argument)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlags;
    union {
        void* heap;
        char local[N];
    } storage;
};

// A byte array with 26 bytes of inline storage.
struct BSTSmallByteArray : BSTSmallArrayHeapAllocator<26> {
    BSTArrayBase base;
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t itemSize);

// src: reasoned name (grows the small byte array to hold at least capacity items)
void BSTSmallByteArray_Reserve(BSTSmallByteArray* array, uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<26> > functor(array);
    BSTArrayBase_InitialReserve(&array->base, functor, capacity, 1);
}
}   // namespace f4m_140be6a10

// @f4 0x140be6a40
// BSTArray<BSTTuple<float,bool>,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_140be6a50 {
uint64_t BSTArrayBase_InitialReserve(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

void BSTArray_InitialSetup(uint64_t arg1, uint32_t arg2, uint32_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = BSTArrayBase_InitialReserve(arg1 + 0x18, reinterpret_cast<uintptr_t>(&localState1), (arg2 > arg3) ? arg2 : arg3, 8);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        if (!(arg3 == 0)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x18) = arg3;
            return;
        }
        return;
    }
    return;
}
}   // namespace f4m_140be6a50

// @f4 0x140be6aa0
// VATSMenuPrivate::PartInfo::IssueOcclusionQueries   vatsmenu.cpp:748
namespace f4m_140be6ab0 {
void VatsEffectTarget_CreateOcclusionQueries(char*);
void TaskQueueInterface_QueueVATSOcclusionQuery(char*, char*);
void VATSMenuPrivate_PartInfo_IssueRaycast(char*);
extern char* TaskQueueInterface_pInstance;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void VATSMenuPrivate_PartInfo_IssueOcclusionQueries(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((value1 + 0x88));
    if (value2 == 0) {
        char* value3 = *reinterpret_cast<char**>((value1 + 0x90));
        if (value3 == 0) {
            VatsEffectTarget_CreateOcclusionQueries(value1);
            char* value5 = TaskQueueInterface_pInstance;
            TaskQueueInterface_QueueVATSOcclusionQuery(value5, (arg0 + 0x10));
        }
    }
    VATSMenuPrivate_PartInfo_IssueRaycast(arg0);
}
}   // namespace f4m_140be6ab0

// @f4 0x140be6af0
// VATSMenuPrivate::PartInfo::IssueRaycast   vatsmenu.cpp:721
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_140be6b00 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo

extern __declspec(align(16)) const __m128 vBS2HkScaleSC_f;
extern __declspec(align(16)) const __m128 DirectX_g_XMMask3;
extern float fBS2HkScaleSC_f;

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    NiPoint3A() {}
    hkVector4f ToHavok() const {
        hkVector4f result;
        result.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&x), vBS2HkScaleSC_f), DirectX_g_XMMask3);
        return result;
    }
};

template<class T>
class NiPointer {
public:
    T* ptr;
    operator bool() const { return ptr != 0; }
    T* operator->() const { return ptr; }
};
struct NiTransform {
    float rotate[12];
    NiPoint3 translate;
    float scale;
};
class NiAVObject : public NiRefObject {
public:
    char pad10[0x70 - 0x10];
    NiTransform world;
};

class PlayerCamera {
public:
    bool GetCameraPosition(NiPoint3& arPosition, bool abAddPlayerPos) throw();
};
extern PlayerCamera* DAT_1458ceb28;

struct bhkCollisionQueryResultHandle {
    unsigned long long data;
    bhkCollisionQueryResultHandle() {}
};

struct hkcdRay;
static __forceinline void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray);
struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
    __forceinline void setEndPoints(const hkVector4f& start, const hkVector4f& end, const hkSimdFloat32& fraction = hkSimdFloat32::getConstant(HK_QUADREAL_1)) {
        hkVector4f direction;
        direction.setSub(end, start);
        hkcdRay_setDirection(direction, fraction, this);
        m_origin = start;
    }
};
static __forceinline void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray) {
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}
class hknpCollisionFilter;
struct hknpQueryFilterData {
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    hknpQueryFilterData() : m_materialId(hkHandle<unsigned short, 0xffff, struct MaterialTag>::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hknpCollisionQuery() { m_filter = 0; m_levelOfDetail = 0; }
};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
    hknpRayCastQuery() : m_flags(0) {}
    hknpRayCastQuery(const hkVector4f& start, const hkVector4f& end) { m_ray.setEndPoints(start, end); m_flags = 0; }
};

class bhkCollisionQueryRequest {
public:
    bhkCollisionQueryRequest(const hknpRayCastQuery& query, unsigned char type) throw();
    char pad00[0x30];
    unsigned long long layerMask;
    hkRefPtr<hkReferencedObject> userData;
    char pad40[0x44 - 0x40];
    unsigned pad44 : 7;
    unsigned flag : 1;
    unsigned pad45 : 24;
};
namespace bhkCollisionQuery {
bhkCollisionQueryResultHandle RequestQuery(const bhkCollisionQueryRequest& req) throw();
}

class CFilter {
public:
    CFilter() {}
    unsigned short layer;
    unsigned short group;
};
class Actor {
public:
    CFilter GetCollisionFilter() const throw();
};
extern Actor* pPlayer_f;

class BGSBodyPart;
class VatsEffectTarget;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefMan>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace VATSMenuPrivate {
struct PartInfo {
    const BGSBodyPart* pPart;
    NiPointer<NiAVObject> spPartObj;
    BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> spVatsEffectTarget;
    unsigned OcclusionResults[2];
    bhkCollisionQueryResultHandle hPartRaycast;
    float fPercentVisible;
    float fChanceToHit;
    float fChanceToHitMod;
    bool bChanceUIDirty;
    bool bRaycastSuccess;
    void IssueRaycast();
};
}

// src: PC_PDB_2019 0x140be6b00
void VATSMenuPrivate::PartInfo::IssueRaycast() {
    if (spPartObj) {
        NiPoint3A camPos;
        DAT_1458ceb28->GetCameraPosition(camPos, true);
        hkVector4f raycastToHK;
        raycastToHK(0) = spPartObj->world.translate.x * fBS2HkScaleSC_f;
        raycastToHK(1) = spPartObj->world.translate.y * fBS2HkScaleSC_f;
        raycastToHK(2) = spPartObj->world.translate.z * fBS2HkScaleSC_f;
        raycastToHK(3) = 0.0f;
        hknpRayCastQuery raycastInput(camPos.ToHavok(), raycastToHK);
        raycastInput.m_filterData.m_collisionFilterInfo = pPlayer_f->GetCollisionFilter().group << 16;
        bhkCollisionQueryRequest req(raycastInput, 1);
        req.flag = 0;
        req.layerMask = 0x28026616;
        req.flag = 1;
        hPartRaycast = bhkCollisionQuery::RequestQuery(req);
    }
}
}   // namespace f4m_140be6b00
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x140be6ce0
// BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>,BSTSmallArrayHeapAllocator<2944> >::MoveItems   bstarray.inl:1478
namespace f4m_140be6cf0 {
struct BSTSmallArrayVATSMenuPrivate_ActionInfo3;  // BSTSmallArray<VATSMenuPrivate::ActionInfo,3>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>, BSTSmallArrayHeapAllocator<2944>>
struct BSTSmallArrayVATSMenuPrivate_ActionInfo3ArraySmall2944 : BSTSmallArrayHeapAllocator<2944>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmallArrayVATSMenuPrivate_ActionInfo3ArraySmall2944::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(GetData(), destIndex, srcIndex, count, 184  /* sizeof(BSTSmallArray<VATSMenuPrivate::ActionInfo,3>) */);
}
}   // namespace f4m_140be6cf0

// @f4 0x140be6d20
// BSTEventSource<ShowingVATSCritAnim>::Notify   bstevent.h:207
namespace f4m_140be6d30 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140be6d30Functor {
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
        Unknown140be6d30Functor functor;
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

class UnknownEvent140be6d30;
class Unknown140be6d30;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140be6d30 {
public:
    virtual ~UnknownSink140be6d30();
    virtual int ProcessEvent(const UnknownEvent140be6d30* event, Unknown140be6d30* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140be6d30 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140be6d30*> sinks;
    BSTArray<UnknownSink140be6d30*> pendingRegisters;
    BSTArray<UnknownSink140be6d30*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140be6d30* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140be6d30::BSTEventSource_Notify(const UnknownEvent140be6d30* event)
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
}   // namespace f4m_140be6d30

// @f4 0x140be7020
// BSTEventSource<VATSCommandTargetEvent>::Notify   bstevent.h:207
namespace f4m_140be7030 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140be7030Functor {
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
        Unknown140be7030Functor functor;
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

class UnknownEvent140be7030;
class Unknown140be7030;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140be7030 {
public:
    virtual ~UnknownSink140be7030();
    virtual int ProcessEvent(const UnknownEvent140be7030* event, Unknown140be7030* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140be7030 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140be7030*> sinks;
    BSTArray<UnknownSink140be7030*> pendingRegisters;
    BSTArray<UnknownSink140be7030*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140be7030* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140be7030::BSTEventSource_Notify_2(const UnknownEvent140be7030* event)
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
}   // namespace f4m_140be7030

// @f4 0x140be7320
// BSTEventSource<VATSForcedEnemyHealthPercentEvent>::Notify   bstevent.h:207
namespace f4m_140be7330 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140be7330Functor {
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
        Unknown140be7330Functor functor;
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

class UnknownEvent140be7330;
class Unknown140be7330;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140be7330 {
public:
    virtual ~UnknownSink140be7330();
    virtual int ProcessEvent(const UnknownEvent140be7330* event, Unknown140be7330* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140be7330 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140be7330*> sinks;
    BSTArray<UnknownSink140be7330*> pendingRegisters;
    BSTArray<UnknownSink140be7330*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_3(const UnknownEvent140be7330* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140be7330::BSTEventSource_Notify_3(const UnknownEvent140be7330* event)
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
}   // namespace f4m_140be7330

// @f4 0x140be7620
// BSWeightedRandom<enum BGSBodyPartDefs::LIMB_ENUM,26>::PickResult   bsweightedrandom.h:76
namespace f4m_140be7630 {
uint32_t BSRandom_UnsignedInt(uint32_t value) throw();

struct Weights_140be7630
{
    uint32_t values[26];        // 0x00
    uint32_t counts[1];         // 0x68
    uint32_t pad6c[0xd0 / 4 - 0x1b];
    uint32_t seed;              // 0xd0
    uint32_t count;             // 0xd4
};

uint32_t BSWeightedRandom_PickResult(Weights_140be7630* self)
{
    uint32_t roll = BSRandom_UnsignedInt(self->seed);
    uint32_t result = 0;
    for (uint32_t i = 0; i < self->count; ++i)
    {
        uint32_t c = self->counts[i];
        if (roll < c)
        {
            result = self->values[i];
            break;
        }
        roll -= c;
    }
    return result;
}
}   // namespace f4m_140be7630

// @f4 0x140be7670
// VATSMenuPrivate::ThumbstickInputHandler::Process   vatsmenu.cpp:960
namespace f4m_140be7680 {
extern float DAT_1438465b8;
extern float DAT_145b5b6d4;
extern uint64_t NiPoint2_ZERO;

struct Vector
{
    uint64_t unknown000;
    float unknown008;
    bool unknown00c;
};

struct Components
{
    float x;
    float y;
};

void VATSMenuPrivate_ThumbstickInputHandler_Process(Vector* object, float x, float y)
{
    Components components;
    components.x = x;
    components.y = y;
    float lengthSquared = x * x + y * y;
    float limit = DAT_1438465b8 * DAT_1438465b8;
    if (lengthSquared >= limit)
    {
        float distance = DAT_145b5b6d4 + object->unknown008;
        uint64_t* source = object->unknown00c == 0 ? &NiPoint2_ZERO : (uint64_t*)&components;
        object->unknown008 = distance;
        object->unknown000 = *source;
    }
    else
    {
        object->unknown008 = 0.0f;
        uint64_t initial = NiPoint2_ZERO;
        object->unknown00c = true;
        object->unknown000 = initial;
    }
}
}   // namespace f4m_140be7680

// @f4 0x140be7780
// VATSMenuPrivate::PartInfo::ProcessOcclusionQueries   vatsmenu.cpp:762
namespace f4m_140be7790 {
struct bhkCollisionQueryRequest;

struct bhkCollisionQueryResultHandle
{
    uint64_t ullData;
};

struct bhkCollisionQueryResult
{
    const void* pCollisionResultA;
    uint32_t uiResultSize;
    int32_t eQueryType;
};

struct EffectTarget
{
    uint8_t pad[0x98];
    uint32_t m98; // +0x98
    uint32_t m9c; // +0x9c
};

struct PartInfo
{
    const void* pPart;
    void* spPartObj;
    EffectTarget* spVatsEffectTarget;
    uint32_t OcclusionResults[2];
    bhkCollisionQueryResultHandle hPartRaycast;
    float fPercentVisible;
    float fChanceToHit;
    float fChanceToHitMod;
    bool bChanceUIDirty;
    bool bRaycastSuccess;

    bool VATSMenuPrivate_PartInfo_ProcessOcclusionQueries() const;
};

struct BodyInfo
{
    uint32_t shapeKey;
    uint16_t materialId;
    uint16_t pad;
    uint32_t bodyId;
    uint32_t filterInfo;
    uint64_t userData;
};

struct CollectorHit
{
    __m128 position;
    __m128 normal;
    uint32_t fraction;
    uint32_t pad24;
    BodyInfo queryBodyInfo;
    BodyInfo hitBodyInfo;
    uint64_t tail;
};

extern unsigned char DAT_142c4cec8[];
extern float DAT_142c48d60;
extern __m128 DAT_143828670;
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
extern void* DAT_1459dc5c8;
extern void* pPlayer_f;

struct Collector
{
    void** vtablePtr;
    int32_t hints;
    uint32_t padC;
    __m128 earlyOut;
    void* data;
    int32_t size;
    int32_t capacity;
    CollectorHit hits[10];

    Collector()
        : hints(0),
          vtablePtr((void**)DAT_142c4cec8),
          capacity((int32_t)0x8000000a),
          data((void*)hits)
    {
    }
};

int bhkCollisionQuery_GetResults(const bhkCollisionQueryResultHandle&, bhkCollisionQueryResult&, bhkCollisionQueryRequest*);
bool bhkCollisionQueryResult_HasHit(const bhkCollisionQueryResult&);
bool bhkCollisionQueryResult_FillCollector(const bhkCollisionQueryResult&, void*);
void* TESObjectCELL_GetbhkWorld(void*);
void* hknpThreadSafetyCheck_acquireReadAccess(void*);
void hknpThreadSafetyCheck_releaseReadAccess(void*);
uint32_t bhkUtilFunctions_GetMaterialForShape(const void*, uint32_t);
void VATSMenuPrivate_PartInfo_IssueRaycast(PartInfo*);

bool PartInfo::VATSMenuPrivate_PartInfo_ProcessOcclusionQueries() const
{
    PartInfo* part = const_cast<PartInfo*>(this);
    bool result = true;
    uint32_t first = part->spVatsEffectTarget->m98;
    if (first < 0xffffffffU)
        part->OcclusionResults[0] = first;

    uint32_t second = part->spVatsEffectTarget->m9c;
    if (second < 0xffffffffU)
        part->OcclusionResults[1] = second;

    uint32_t count = part->OcclusionResults[0];
    uint32_t visible = part->OcclusionResults[1];
    if (count < 0xffffffffU && visible < 0xffffffffU)
    {
        if (count != 0)
        {
            float ratio = (float)visible / (float)count;
            float percent = DAT_142c48d60;
            if (!(ratio > percent))
                percent = ratio;
            part->fPercentVisible = percent;
        }
        else
        {
            part->fPercentVisible = 0.0f;
        }
    }
    else
    {
        result = false;
    }

    if (part->hPartRaycast.ullData != 0xffffffffffffffffULL)
    {
        bhkCollisionQueryResult queryResult = { 0, 0, 7 };
        int state = bhkCollisionQuery_GetResults(part->hPartRaycast, queryResult, 0);

        if (state == 1)
        {
            part->bRaycastSuccess = state != 0;
            if (bhkCollisionQueryResult_HasHit(queryResult) && DAT_1459dc5c8 != 0)
            {
                Collector tempRayCollector;
                __m128 zero = _mm_setzero_ps();

                int remaining = 9;
                uint16_t materialId = 0xffff;
                CollectorHit* hit = tempRayCollector.hits;
                do
                {
                    --remaining;
                    hit->tail = 0;
                    hit->position = zero;
                    hit->normal = zero;
                    hit->fraction = 0x7f7fffee;
                    hit->queryBodyInfo.shapeKey = 0x7fffffff;
                    hit->queryBodyInfo.bodyId = 0xffffffff;
                    hit->queryBodyInfo.materialId = materialId;
                    hit->queryBodyInfo.filterInfo = 0;
                    hit->queryBodyInfo.userData = 0;
                    hit->hitBodyInfo.shapeKey = 0x7fffffff;
                    hit->hitBodyInfo.bodyId = 0xffffffff;
                    hit->hitBodyInfo.materialId = materialId;
                    hit->hitBodyInfo.filterInfo = 0;
                    hit->hitBodyInfo.userData = 0;
                    ++hit;
                } while (remaining >= 0);

                tempRayCollector.earlyOut = DAT_143828670;
                tempRayCollector.size = 0;
                bhkCollisionQueryResult_FillCollector(queryResult, &tempRayCollector);

                uint8_t* hits = (uint8_t*)tempRayCollector.data;
                void* cell = *(void**)((uint8_t*)pPlayer_f + 0xb8);
                if (cell != 0)
                {
                    void* world = TESObjectCELL_GetbhkWorld(cell);
                    if (world != 0)
                    {
                        void* physicsSystem = *(void**)((uint8_t*)world + 0x60);
                        if (physicsSystem != 0)
                        {
                            int32_t index = *(int32_t*)(hits + 0x40);
                            void* safety = (uint8_t*)physicsSystem + 0x690;
                            hknpThreadSafetyCheck_acquireReadAccess(safety);
                            uint8_t* bodyData = *(uint8_t**)((uint8_t*)physicsSystem + 0x20) +
                                static_cast<int64_t>(index) * 0x90;
                            hknpThreadSafetyCheck_releaseReadAccess(safety);

                            void* shape = *(void**)(bodyData + 0x48);
                            if (shape != 0)
                            {
                                uint32_t material = *(uint32_t*)((uint8_t*)DAT_1459dc5c8 + 0x68);
                                part->bRaycastSuccess =
                                    bhkUtilFunctions_GetMaterialForShape(shape, *(uint32_t*)(hits + 0x48)) != material;
                            }
                        }
                    }
                }

                tempRayCollector.size = 0;
                tempRayCollector.earlyOut = DAT_143828670;
                tempRayCollector.vtablePtr = (void**)DAT_142c4cec8;
                if (tempRayCollector.capacity >= 0)
                {
                    static_cast<hkMemoryAllocator&>(hkContainerHeapAllocator_s_alloc).bufFree(tempRayCollector.data,
                        (tempRayCollector.capacity & 0x3fffffff) * sizeof(CollectorHit));
                }
            }

            part->hPartRaycast.ullData = 0xffffffffffffffffULL;
            return result;
        }

        if (state == 2)
            return false;

        if (state == 3)
            VATSMenuPrivate_PartInfo_IssueRaycast(part);
    }

    return result;
}
}   // namespace f4m_140be7790

// @f4 0x140be7a60
// ActorValue::QAP_RATE_MULT   actorvalue.h:278
namespace f4m_140be7a70 {
// ActorValue_QAP_RATE_MULT: the pointer at +0x2B0 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_140be7a70 {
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    void*    value;  // 2B0
};

Inner_140be7a70* BSTSingletonImplicit_QInstance();

void* ActorValue_QAP_RATE_MULT()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_140be7a70

// @f4 0x140be7ac0
// UserEvents::QApplyCritical   usereventdefines.h:103
namespace f4m_140be7ad0 {
extern int DAT_145a68fe8;
extern unsigned char DAT_145a68fe0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QApplyCritical_2_destroy_ApplyCriticalStr();

void* UserEvents_QApplyCritical()
{
    if ((DAT_145a68fe8 & 1) == 0)
    {
        DAT_145a68fe8 = DAT_145a68fe8 | 1;
        BSFixedString_ctor(DAT_145a68fe0, "ApplyCritical");
        atexit_f(QApplyCritical_2_destroy_ApplyCriticalStr);
    }
    return DAT_145a68fe0;
}
}   // namespace f4m_140be7ad0

// @f4 0x140be7c10
// UserEvents::QChangePart   usereventdefines.h:109
namespace f4m_140be7c20 {
extern int DAT_145a68ff8;
extern unsigned char DAT_145a68ff0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QChangePart_2_destroy_ChangePartStr();

void* UserEvents_QChangePart()
{
    if ((DAT_145a68ff8 & 1) == 0)
    {
        DAT_145a68ff8 = DAT_145a68ff8 | 1;
        BSFixedString_ctor(DAT_145a68ff0, "ChangePart");
        atexit_f(QChangePart_2_destroy_ChangePartStr);
    }
    return DAT_145a68ff0;
}
}   // namespace f4m_140be7c20

// @f4 0x140be7c70
// UserEvents::QClick   usereventdefines.h:110
namespace f4m_140be7c80 {
extern int DAT_145a69008;
extern unsigned char DAT_145a69000[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClick_2_destroy_ClickStr();

void* UserEvents_QClick()
{
    if ((DAT_145a69008 & 1) == 0)
    {
        DAT_145a69008 = DAT_145a69008 | 1;
        BSFixedString_ctor(DAT_145a69000, "Click");
        atexit_f(QClick_2_destroy_ClickStr);
    }
    return DAT_145a69000;
}
}   // namespace f4m_140be7c80

// @f4 0x140be7cf0
// UserEvents::QCursor   usereventdefines.h:117
namespace f4m_140be7d00 {
extern int DAT_145a69018;
extern unsigned char DAT_145a69010[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QCursor_2_destroy_CursorStr();

void* UserEvents_QCursor()
{
    if ((DAT_145a69018 & 1) == 0)
    {
        DAT_145a69018 = DAT_145a69018 | 1;
        BSFixedString_ctor(DAT_145a69010, "Cursor");
        atexit_f(QCursor_2_destroy_CursorStr);
    }
    return DAT_145a69010;
}
}   // namespace f4m_140be7d00

// @f4 0x140be7da0
// UserEvents::QNextPart   usereventdefines.h:143
namespace f4m_140be7db0 {
extern int DAT_145a69028;
extern unsigned char DAT_145a69020[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QNextPart_2_destroy_NextPartStr();

void* UserEvents_QNextPart()
{
    if ((DAT_145a69028 & 1) == 0)
    {
        DAT_145a69028 = DAT_145a69028 | 1;
        BSFixedString_ctor(DAT_145a69020, "NextPart");
        atexit_f(QNextPart_2_destroy_NextPartStr);
    }
    return DAT_145a69020;
}
}   // namespace f4m_140be7db0

// @f4 0x140be7e00
// UserEvents::QNextTarget   usereventdefines.h:145
namespace f4m_140be7e10 {
extern int DAT_145a69038;
extern unsigned char DAT_145a69030[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QNextTarget_2_destroy_NextTargetStr();

void* UserEvents_QNextTarget()
{
    if ((DAT_145a69038 & 1) == 0)
    {
        DAT_145a69038 = DAT_145a69038 | 1;
        BSFixedString_ctor(DAT_145a69030, "NextTarget");
        atexit_f(QNextTarget_2_destroy_NextTargetStr);
    }
    return DAT_145a69030;
}
}   // namespace f4m_140be7e10

// @f4 0x140be7eb0
// UserEvents::QPick   usereventdefines.h:149
namespace f4m_140be7ec0 {
extern int DAT_145a69048;
extern unsigned char DAT_145a69040[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPick_2_destroy_PickStr();

void* UserEvents_QPick()
{
    if ((DAT_145a69048 & 1) == 0)
    {
        DAT_145a69048 = DAT_145a69048 | 1;
        BSFixedString_ctor(DAT_145a69040, "Pick");
        atexit_f(QPick_2_destroy_PickStr);
    }
    return DAT_145a69040;
}
}   // namespace f4m_140be7ec0

// @f4 0x140be7f10
// UserEvents::QPrevPart   usereventdefines.h:155
namespace f4m_140be7f20 {
extern int DAT_145a69058;
extern unsigned char DAT_145a69050[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPrevPart_2_destroy_PrevPartStr();

void* UserEvents_QPrevPart()
{
    if ((DAT_145a69058 & 1) == 0)
    {
        DAT_145a69058 = DAT_145a69058 | 1;
        BSFixedString_ctor(DAT_145a69050, "PrevPart");
        atexit_f(QPrevPart_2_destroy_PrevPartStr);
    }
    return DAT_145a69050;
}
}   // namespace f4m_140be7f20

// @f4 0x140be7f70
// UserEvents::QPrevTarget   usereventdefines.h:157
namespace f4m_140be7f80 {
extern int DAT_145a69068;
extern unsigned char DAT_145a69060[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPrevTarget_2_destroy_PrevTargetStr();

void* UserEvents_QPrevTarget()
{
    if ((DAT_145a69068 & 1) == 0)
    {
        DAT_145a69068 = DAT_145a69068 | 1;
        BSFixedString_ctor(DAT_145a69060, "PrevTarget");
        atexit_f(QPrevTarget_2_destroy_PrevTargetStr);
    }
    return DAT_145a69060;
}
}   // namespace f4m_140be7f80

// @f4 0x140be8040
// ActorValue::QVANS_PERK   actorvalue.h:269
namespace f4m_140be8050 {
// The global object returned by the singleton accessor; its exact type is not modelled by the shared headers.
struct GlobalService {
    char reserved[0x268];
    void* dependent;  // +0x268
};

extern "C" GlobalService* BSTSingletonImplicit_QInstance();

// Look up the dependent object held by the global service singleton.
void* ActorValue_QVANS_PERK() {
    return BSTSingletonImplicit_QInstance()->dependent;
}
}   // namespace f4m_140be8050

// @f4 0x140be8150
// BSTSmallArrayHeapAllocator<26>::Reallocate   bstsmallarray.inl:50
namespace f4m_140be8160 {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
};

// Moves the items into a block with room for minCount (local or on the heap).  src: modding community (Buffout 4 PDB)
template <>
bool BSTSmallArrayHeapAllocator<26>::Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
{
    return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, 26);
}
}   // namespace f4m_140be8160

// @f4 0x140be8180
// BSTSmallArrayHeapAllocator<896>::Reallocate   bstsmallarray.inl:50
namespace f4m_140be8190 {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
};

// Moves the items into a block with room for minCount (local or on the heap).  src: modding community (Buffout 4 PDB)
template <>
bool BSTSmallArrayHeapAllocator<896>::Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
{
    return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, 896);
}
}   // namespace f4m_140be8190

// @f4 0x140be81b0
// BSTSmallArrayHeapAllocator<168>::Reallocate   bstsmallarray.inl:50
namespace f4m_140be81c0 {
extern "C" void BSTSmallArrayHeapAllocatorCore_Reallocate(void* obj, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t itemSize);

// Forwards the array and its arguments to the common growth helper, supplying the element size.
void BSTSmallArrayHeapAllocator_Reallocate(void* obj, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) {
    BSTSmallArrayHeapAllocatorCore_Reallocate(obj, a, b, c, d, e, 0xa8);
}
}   // namespace f4m_140be81c0

// @f4 0x140be81e0
// BSTSmallArrayHeapAllocator<2944>::Reallocate   bstsmallarray.inl:50
namespace f4m_140be81f0 {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
};

// Moves the items into a block with room for minCount (local or on the heap).  src: modding community (Buffout 4 PDB)
template <>
bool BSTSmallArrayHeapAllocator<2944>::Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
{
    return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, 2944);
}
}   // namespace f4m_140be81f0

// @f4 0x140be8210
// BSTEventSource<BSTValueRequestEvent<ShowingVATSCritAnim> >::RegisterSink   bstevent.h:131
namespace f4m_140be8220 {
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
void BSTEventSource_RegisterSink(RegistrationLists* lists, void* item)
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
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_140be8220

// @f4 0x140be83c0
// BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>,BSTSmallArrayHeapAllocator<2944> >::Remove   bstarray.inl:1040
namespace f4m_140be83d0 {
class TESObjectREFR;
class BGSBodyPart;
class NiAVObject;
template<class T> class NiPointer { T* ptr; };
namespace ActionPoints { enum Action : int; }
namespace VATSMenuPrivate {
    struct ActionInfo {
        NiPointer<TESObjectREFR> spTarget;
        const BGSBodyPart* pPart;
        NiPointer<NiAVObject> spAimObj;
        ActionPoints::Action eAction;
        unsigned uiNumRoundsToFire, uiLoadedAmmoCount;
        float fActionPointCost, fChanceToHit, fDamageMult;
        bool bAttackSuccess, bCritical;
    };
}

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    void BSTArray_DestructItems(unsigned start, unsigned count);
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};

typedef BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> ActionList;
typedef BSTArray<ActionList, BSTSmallArrayHeapAllocator<2944> > ActionListArray;

template<>
// src: PC_PDB_2019 0x140be83d0
void ActionListArray::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        if (GetData()) {
            BSTArray_DestructItems(0, size);
            size = 0;
        }
    } else {
        BSTArray_DestructItems(aiIndex, aiHowMany);
        const unsigned remaining = size - aiIndex - aiHowMany;
        MoveItems(GetData(), aiIndex, aiIndex + aiHowMany, remaining, sizeof(ActionList));
        size -= aiHowMany;
    }
}
}   // namespace f4m_140be83d0

// @f4 0x140be8470
// BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>,BSTSmallArrayHeapAllocator<2944> >::RemoveAt   bstarray.inl:1076
namespace f4m_140be8480 {
class TESObjectREFR;
class BGSBodyPart;
class NiAVObject;
template<class T> class NiPointer { T* ptr; };
namespace ActionPoints { enum Action : int; }
namespace VATSMenuPrivate {
    struct ActionInfo {
        NiPointer<TESObjectREFR> spTarget;
        const BGSBodyPart* pPart;
        NiPointer<NiAVObject> spAimObj;
        ActionPoints::Action eAction;
        unsigned uiNumRoundsToFire, uiLoadedAmmoCount;
        float fActionPointCost, fChanceToHit, fDamageMult;
        bool bAttackSuccess, bCritical;
    };
}

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    void Remove(unsigned, unsigned);
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere);
};
template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};
typedef BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> ActionList;
typedef BSTArray<ActionList, BSTSmallArrayHeapAllocator<2944> > ActionListArray;
typedef BSTArrayIterator<ActionList> ActionListIterator;

template<>
// src: PC_PDB_2019 0x140be8480
ActionListIterator ActionListArray::RemoveAt(ActionListIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    Remove(index, 1);
    return ActionListIterator(*this, index);
}
}   // namespace f4m_140be8480

// @f4 0x140be8520
// BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>,BSTSmallArrayHeapAllocator<2944> >::RemoveFast   bstarray.inl:1121
namespace f4m_140be8530 {
class TESObjectREFR;
class BGSBodyPart;
class NiAVObject;
template<class T> class NiPointer { T* ptr; };
namespace ActionPoints { enum Action : int; }
namespace VATSMenuPrivate {
    struct ActionInfo {
        NiPointer<TESObjectREFR> spTarget;
        const BGSBodyPart* pPart;
        NiPointer<NiAVObject> spAimObj;
        ActionPoints::Action eAction;
        unsigned uiNumRoundsToFire, uiLoadedAmmoCount;
        float fActionPointCost, fChanceToHit, fDamageMult;
        bool bAttackSuccess, bCritical;
    };
}

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    void BSTArray_RemoveFast(unsigned, unsigned);
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};
typedef BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> ActionList;
typedef BSTArray<ActionList, BSTSmallArrayHeapAllocator<2944> > ActionListArray;
typedef BSTArrayIterator<ActionList> ActionListIterator;

template<>
// src: PC_PDB_2019 0x140be8530
ActionListIterator ActionListArray::RemoveFast(ActionListIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    BSTArray_RemoveFast(index, 1);
    return ActionListIterator(*this, index);
}
}   // namespace f4m_140be8530

// @f4 0x140be85d0
// BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>,BSTSmallArrayHeapAllocator<2944> >::RemoveFast   bstarray.inl:1146
namespace f4m_140be85e0 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

struct ItemArray : BSTSmallArrayHeapAllocator<0xb80>, BSTArrayBase
{
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    void BSTArray_DestructItems(uint32_t index, uint32_t count);
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);
};

void ItemArray::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moved = remaining < count ? remaining : count;
    BSTArray_DestructItems(index, count);
    uint32_t source = size - moved;
    MoveItems(GetData(), index, source, moved, 0xb8);
    size -= count;
}
}   // namespace f4m_140be85e0

// @f4 0x140be8670
// BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>,BSTSmallArrayHeapAllocator<2944> >::RemoveLast   bstarray.inl:1173
namespace f4m_140be8680 {
struct Object;

struct Object
{
	char pad00[0xb88];
	unsigned int ub88;
};

unsigned __int64 BSTArray_DestructItems(Object*, unsigned int, unsigned int);

void BSTArray_RemoveLast(Object* apThis)
{
	unsigned __int64 r0 = BSTArray_DestructItems(apThis, apThis->ub88 - 1, 1);
	unsigned __int64 v0 = r0;
	--apThis->ub88;
}
}   // namespace f4m_140be8680

// @f4 0x140be86b0
// BSTArray<VATSMenuPrivate::PotentialVATSTarget,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140be86c0 {
struct VATSMenuPrivate_PotentialVATSTarget;  // VATSMenuPrivate::PotentialVATSTarget
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator>
struct VATSMenuPrivate_PotentialVATSTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void VATSMenuPrivate_PotentialVATSTargetArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 32  /* sizeof(VATSMenuPrivate::PotentialVATSTarget) */);
}
}   // namespace f4m_140be86c0

// @f4 0x140be8800
// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<8> >::SetSize   bstarray.inl:380
namespace f4m_140be8810 {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return BSTSmallArrayHeapAllocatorCore_Allocate(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<uint, BSTSmallArrayHeapAllocator<8>>
struct UintArraySmall8 : BSTSmallArrayHeapAllocator<8>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool UintArraySmall8::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (newSize > capacity) {
            if (capacity == 0) {
                result = Allocate(newSize, 4  /* sizeof(uint) */);
            } else {
                result = Reallocate(newSize, size, 0, 0, 4  /* sizeof(uint) */);
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140be8810

// @f4 0x140be88b0
// BSTArray<VATSMenuPrivate::TargetHeading,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140be88c0 {
// src: PC_PDB_2019 0x140be88c0

struct TargetHeading {
    unsigned int a;
    unsigned int b;
};

extern "C" bool BSTArrayHeapAllocator_Allocate(void* allocator, unsigned int count, unsigned int itemSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(void* allocator, unsigned int minCount, unsigned int frontCount, unsigned int shiftCount, unsigned int backCount, unsigned int itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);
};

bool BSTArray<TargetHeading, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = aiNewSize;
            result = true;
            size = aiNewSize;
        }
    } else {
        if (aiNewSize == size) {
            result = true;
        } else {
            unsigned int cap = this->BSTArrayHeapAllocator::capacity;
            if (aiNewSize > cap) {
                if (cap == 0)
                    result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 8);
                else
                    result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 8);
                if (!result)
                    goto done;
                {
                    unsigned int count = aiNewSize - size;
                    TargetHeading* p = (TargetHeading*)data + size;
                    if (count) {
                        unsigned long long n = count;
                        do {
                            if (p) { p->a = 0xffffffff; p->b = 0x7f7fffff; }
                            ++p;
                        } while (--n);
                    }
                    size = aiNewSize;
                    return result;
                }
            } else if (aiNewSize >= size) {
                unsigned int count = aiNewSize - size;
                TargetHeading* p = (TargetHeading*)data + size;
                if (count) {
                    unsigned long long n = count;
                    do {
                        if (p) { p->a = 0xffffffff; p->b = 0x7f7fffff; }
                        ++p;
                    } while (--n);
                }
            }
        }
    }
    size = aiNewSize;
done:
    return result;
}
}   // namespace f4m_140be88c0

// @f4 0x140be89d0
// BSTArray<bool,BSTSmallArrayHeapAllocator<26> >::SetSize   bstarray.inl:380
namespace f4m_140be89e0 {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return BSTSmallArrayHeapAllocatorCore_Allocate(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<bool, BSTSmallArrayHeapAllocator<26>>
struct BoolArraySmall26 : BSTSmallArrayHeapAllocator<26>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BoolArraySmall26::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (newSize > capacity) {
            if (capacity == 0) {
                result = Allocate(newSize, 1  /* sizeof(bool) */);
            } else {
                result = Reallocate(newSize, size, 0, 0, 1  /* sizeof(bool) */);
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140be89e0

// @f4 0x140be8b00
// BSTValueEventSource<ShowingVATSCritAnim>::SetValue   bstvalueevent.h:367
namespace f4m_140be8b10 {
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

// src: reasoned name. BSTValueEventSource<Event> for a one-byte event, seen as its fields: the held value, its
// flag and the lock guarding them.
struct ValueSourceFields1 {
    void* vtable;      // 00
    uint8_t value;     // 08
    bool present;      // 09
    char pad0A[2];     // 0A
    BSSpinLock lock;   // 0C
};

void BSTValueEventSource_BroadcastEvent(ValueSourceFields1* source) throw();  // sends the new value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, stores the value (marking it held) and sends it to the sinks.
void BSTValueEventSource_SetValue(ValueSourceFields1* source, const uint8_t* value)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->value = *value;
    } else {
        source->value = *value;
        source->present = true;
    }
    BSTValueEventSource_BroadcastEvent(source);
}
}   // namespace f4m_140be8b10

// @f4 0x140be8c70
// BSTEventSource<BSTValueRequestEvent<ShowingVATSCritAnim> >::UnregisterSink   bstevent.h:166
namespace f4m_140be8c80 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_2(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink_2(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_2(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140be8c80

// @f4 0x140be93a0
// std::unique_ptr<VATSMenuPrivate::VatsMenuObj,std::default_delete<VATSMenuPrivate::VatsMenuObj> >::reset   memory:1432
namespace f4m_140be93b0 {
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void std_unique_ptr_reset(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}
}   // namespace f4m_140be93b0

// @f4 0x142a8c5a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a8c5b0 {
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
}   // namespace f4m_142a8c5b0

// @f4 0x142a8c5d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a8c5e0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a8c5e0

// @f4 0x142a8c5e0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a8c5f0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8c5f0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a8c5f0

// @f4 0x142a8c630
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a8c640 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a8c640

// @f4 0x142a8c640
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a8c650 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a8c650

// @f4 0x142a8c650
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a8c660 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a8c660

// @f4 0x142a8c660
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142a8c670 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a8c670

// @f4 0x142a8c670
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a8c680 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a8c680

// @f4 0x142a8c680
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a8c690 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_6();

void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a8c690

// @f4 0x142a8c690
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a8c6a0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_7();

void init_MaxKeyValue_7()
{
    atexit_f(destroy_MaxKeyValue_7);
}
}   // namespace f4m_142a8c6a0

// @f4 0x142a8c6a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a8c6b0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_8();

void init_MaxKeyValue_8()
{
    atexit_f(destroy_MaxKeyValue_8);
}
}   // namespace f4m_142a8c6b0

// @f4 0x142a8c6b0
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_142a8c6c0 {
void atexit_f(void (*)());
void BSAttachTechniques_destroy_AttachTechniqueM();

void BSAttachTechniques_init_AttachTechniqueM()
{
    atexit_f(BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_142a8c6c0

// @f4 0x142a8c6c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a8c6d0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a8c6d0

// @f4 0x142a8c6e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a8c6f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a8c6f0

// @f4 0x142a8c700
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a8c710 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a8c710

// @f4 0x142a8c710
// VATSMenuPrivate::`dynamic initializer for 'PotentialTargets''   vatsmenu.cpp:329
namespace f4m_142a8c720 {
extern unsigned char VATSMenuPrivate_PotentialTargets[];
extern unsigned char DAT_145a68fb8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void VATSMenuPrivate_destroy_PotentialTargets();

void VATSMenuPrivate_init_PotentialTargets()
{
    BSTArrayHeapAllocator_ctor(VATSMenuPrivate_PotentialTargets);
    BSTArrayBase_ctor(DAT_145a68fb8);
    atexit_f(VATSMenuPrivate_destroy_PotentialTargets);
}
}   // namespace f4m_142a8c720

// @f4 0x142a8c740
// VATSMenuPrivate::`dynamic initializer for 'VATSMenuFactory''   vatsmenu.cpp:236
namespace f4m_142a8c750 {
extern unsigned char VATSMenuPrivate_VATSMenuName[];
extern void* DAT_1458d0898;
extern unsigned char DAT_145a66dd0[];

void VATSMenuPrivate_StaticUpdate();
void TMenuFactory_CreateMenu();
void* UI_ctor(void*);
void UI_RegisterMenu(void*, void*, void (*)(), void (*)());

void VATSMenuPrivate_init_VATSMenuFactory()
{
    if (DAT_1458d0898 == 0) {
        DAT_1458d0898 = UI_ctor(DAT_145a66dd0);
    }
    UI_RegisterMenu(DAT_1458d0898, VATSMenuPrivate_VATSMenuName, TMenuFactory_CreateMenu, VATSMenuPrivate_StaticUpdate);
}
}   // namespace f4m_142a8c750

// @f4 0x142a8c790
// `dynamic initializer for 'bVATSMovementEvents''   vatsmenu.cpp:121
namespace f4m_142a8c7a0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting bVATSMovementEvents_f;   // INISetting "bVATSMovementEvents:VATS"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bVATSMovementEvents();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bVATSMovementEvents:VATS": registers it with the INISettingCollection.
// src: STRING "bVATSMovementEvents:VATS" (the key of the setting at bVATSMovementEvents_f)
void InitINISetting_bVATSMovementEvents_VATS()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&bVATSMovementEvents_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_bVATSMovementEvents);
}
}   // namespace f4m_142a8c7a0

// @f4 0x142a8c7f0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a8c800 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a8c800

// @f4 0x142a8c810
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a8c820 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a8c820

// @f4 0x142a8c830
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a8c840 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a8c840

// @f4 0x142a8c850
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a8c860 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a8c860

// @f4 0x142a8c870
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a8c880 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a8c880

// @f4 0x142a8d3b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a8d3c0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a68fd4;
extern float DAT_145a68fd8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a68fd4 = fBS2HkScaleSC_f;
    DAT_145a68fd8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a8d3c0

// @f4 0x142a8d3e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a8d3f0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a68fc4;
extern float DAT_145a68fc8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a68fc4 = fHk2BSScaleSC;
    DAT_145a68fc8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a8d3f0

// @f4 0x142bd11b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd11c0 {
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
void DestroyNiPtrArray_142bd11c0() {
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
}   // namespace f4m_142bd11c0

// @f4 0x142bd1210
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd1220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd1220

// @f4 0x142bd1220
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bd1230 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd1230

// @f4 0x142bd1230
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd1240 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd1240

// @f4 0x142bd1240
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bd1250 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd1250

// @f4 0x142bd1250
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd1260 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd1260

// @f4 0x142bd1260
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bd1270 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bd1270

// @f4 0x142bd1270
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd1280 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bd1280

// @f4 0x142bd1280
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bd1290 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bd1290

// @f4 0x142bd1290
// `UserEvents::QApplyCritical'::`2'::`dynamic atexit destructor for 'ApplyCriticalStr''
namespace f4m_142bd12a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68fe0;
void BSFixedString_dtor(void *object);

void QApplyCritical_2_destroy_ApplyCriticalStr() { BSFixedString_dtor(&DAT_145a68fe0); }
}   // namespace f4m_142bd12a0

// @f4 0x142bd12a0
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142bd12b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143782c68;
void BSTScatterTableBase_dtor(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM() { BSTScatterTableBase_dtor(&DAT_143782c68); }
}   // namespace f4m_142bd12b0

// @f4 0x142bd12b0
// `UserEvents::QChangePart'::`2'::`dynamic atexit destructor for 'ChangePartStr''
namespace f4m_142bd12c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68ff0;
void BSFixedString_dtor(void *object);

void QChangePart_2_destroy_ChangePartStr() { BSFixedString_dtor(&DAT_145a68ff0); }
}   // namespace f4m_142bd12c0

// @f4 0x142bd12c0
// `UserEvents::QClick'::`2'::`dynamic atexit destructor for 'ClickStr''
namespace f4m_142bd12d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69000;
void BSFixedString_dtor(void *object);

void QClick_2_destroy_ClickStr() { BSFixedString_dtor(&DAT_145a69000); }
}   // namespace f4m_142bd12d0

// @f4 0x142bd12d0
// `UserEvents::QCursor'::`2'::`dynamic atexit destructor for 'CursorStr''
namespace f4m_142bd12e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69010;
void BSFixedString_dtor(void *object);

void QCursor_2_destroy_CursorStr() { BSFixedString_dtor(&DAT_145a69010); }
}   // namespace f4m_142bd12e0

// @f4 0x142bd12e0
// `UserEvents::QNextPart'::`2'::`dynamic atexit destructor for 'NextPartStr''
namespace f4m_142bd12f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69020;
void BSFixedString_dtor(void *object);

void QNextPart_2_destroy_NextPartStr() { BSFixedString_dtor(&DAT_145a69020); }
}   // namespace f4m_142bd12f0

// @f4 0x142bd12f0
// `UserEvents::QNextTarget'::`2'::`dynamic atexit destructor for 'NextTargetStr''
namespace f4m_142bd1300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69030;
void BSFixedString_dtor(void *object);

void QNextTarget_2_destroy_NextTargetStr() { BSFixedString_dtor(&DAT_145a69030); }
}   // namespace f4m_142bd1300

// @f4 0x142bd1300
// `UserEvents::QPick'::`2'::`dynamic atexit destructor for 'PickStr''
namespace f4m_142bd1310 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69040;
void BSFixedString_dtor(void *object);

void QPick_2_destroy_PickStr() { BSFixedString_dtor(&DAT_145a69040); }
}   // namespace f4m_142bd1310

// @f4 0x142bd1310
// VATSMenuPrivate::`dynamic atexit destructor for 'PotentialTargets''
namespace f4m_142bd1320 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};


extern Object* VATSMenuPrivate_PotentialTargets;
extern int DAT_1438cce00;
extern int DAT_145a68fb8;
extern unsigned char DAT_1438cc980[];
void* VatsEffectTarget_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void VATSMenuPrivate_destroy_PotentialTargets()
{
    Object2* value11 = (Object2*)VATSMenuPrivate_PotentialTargets;
    if (VATSMenuPrivate_PotentialTargets != 0)
    {
        Object2* value9 = (Object2*)VATSMenuPrivate_PotentialTargets;
        if (DAT_145a68fb8 != 0)
        {
            int value = DAT_145a68fb8;
            Object2* cur = (Object2*)&VATSMenuPrivate_PotentialTargets->m10;
            unsigned __int64 cur2 = (unsigned int)value;
            void* value8;
            do
            {
                value8 = cur->m0;
                if (cur->m0 != 0)
                {
                    void* value4 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m0) == 0)
                    {
                        VatsEffectTarget_dtor(value4);
                        if (DAT_1438cce00 != 2)
                        {
                            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                        }
                        MemoryManager_Deallocate(DAT_1438cc980, value4, 0);
                    }
                    value8 = value4;
                }
                cur = (Object2*)((uint8_t*)cur + 0x20);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value9 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&VATSMenuPrivate_PotentialTargets);
        DAT_145a68fb8 = 0;
        value11 = value9;
    }
    BSTArrayBase_dtor(&DAT_145a68fb8);
    BSTArrayHeapAllocator_dtor(&VATSMenuPrivate_PotentialTargets);
}
}   // namespace f4m_142bd1320

// @f4 0x142bd13d0
// `UserEvents::QPrevPart'::`2'::`dynamic atexit destructor for 'PrevPartStr''
namespace f4m_142bd13e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69050;
void BSFixedString_dtor(void *object);

void QPrevPart_2_destroy_PrevPartStr() { BSFixedString_dtor(&DAT_145a69050); }
}   // namespace f4m_142bd13e0

// @f4 0x142bd13e0
// `UserEvents::QPrevTarget'::`2'::`dynamic atexit destructor for 'PrevTargetStr''
namespace f4m_142bd13f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69060;
void BSFixedString_dtor(void *object);

void QPrevTarget_2_destroy_PrevTargetStr() { BSFixedString_dtor(&DAT_145a69060); }
}   // namespace f4m_142bd13f0

// @f4 0x142bd13f0
// `dynamic atexit destructor for 'bVATSMovementEvents''
namespace f4m_142bd1400 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bVATSMovementEvents:VATS".
extern SettingT<INISettingCollection> bVATSMovementEvents_f;

// Exit-time destructor of the INI setting "bVATSMovementEvents:VATS".  src: STRING "bVATSMovementEvents:VATS" (the setting's key)
void DestroyINISetting_bVATSMovementEvents_VATS()
{
    bVATSMovementEvents_f.~SettingT();
}
}   // namespace f4m_142bd1400

// @f4 0x142bd1470
// `dynamic atexit destructor for 'fVATSAPCostWeaponThrown''
namespace f4m_142bd1480 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection_2;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection_2->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fVATSAPCostWeaponThrown".
extern SettingT<GameSettingCollection> fVATSAPCostWeaponThrown_f;

// Exit-time destructor of the game setting "fVATSAPCostWeaponThrown".  src: STRING "fVATSAPCostWeaponThrown" (the setting's key)
void DestroyGameSetting_fVATSAPCostWeaponThrown()
{
    fVATSAPCostWeaponThrown_f.~SettingT();
}
}   // namespace f4m_142bd1480
