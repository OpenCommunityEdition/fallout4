#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include "Actor.h"
#include <type_traits>
#include "TESForm.h"

// @f4 0x140d22500
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d22510 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d22510

// @f4 0x140d22550
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d22560 {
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
}   // namespace f4m_140d22560

// @f4 0x140d225b0
// <lambda_a06376a71a4b847cec74fb9ae6f96da1>::operator()   aiprocess.h:1380
namespace f4m_140d225c0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_a06376a7_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140d225c0

// @f4 0x140d225e0
// <lambda_15025c6c1d89a5b1f8ad82ee15ea98e4>::operator()   aiprocess.h:1395
namespace f4m_140d225f0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_15025c6c_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140d225f0

// @f4 0x140d22620
// <lambda_af7db0ed79c4f859b9c78259fbe55e53>::operator()   enhanceweaponeffect.cpp:191
namespace f4m_140d22630 {
extern "C" void* Actor_GetCurrentWeaponEnchantment(void* self, uint32_t id);

struct FUN_140d22630_Struct {
    uint8_t* unk00;
    uint64_t* unk08;
    uint8_t* unk10;
};

extern "C" bool lambda_af7db0ed_op_call(FUN_140d22630_Struct* self, void* param)
{
    uint32_t id = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(param) + 0x18);
    void* result = Actor_GetCurrentWeaponEnchantment(*reinterpret_cast<void**>(self->unk08), id);
    *self->unk00 = (result != nullptr);
    *self->unk10 = 1;
    return *self->unk00 != 0;
}
}   // namespace f4m_140d22630

// @f4 0x140d22680
// <lambda_1214fe9eccfa2beaaceb14232bf98925>::operator()   enhanceweaponeffect.cpp:292
namespace f4m_140d22690 {
// addr: 0x140d22690
// src: PC_PDB_2019 0x140d22690
// src: public symbol name, PC_PDB_2019 0x140d22690

// BGSEquipIndex
struct BGSEquipIndex_140d22690
{
    uint32_t uiIndex;
};

struct EnchantmentItem_140d22690;
struct MagicItem_140d22690;

// Actor
struct Actor_140d22690
{
    // GetCurrentWeaponEnchantment
    EnchantmentItem_140d22690* Actor_GetCurrentWeaponEnchantment(BGSEquipIndex_140d22690 aIndex) const throw();
    // SetCurrentWeaponEnchantment
    void Actor_SetCurrentWeaponEnchantment(EnchantmentItem_140d22690* apEnchantment, BGSEquipIndex_140d22690 aIndex) throw();
    // SetSelectedSpell
    void Actor_SetSelectedSpell(int aeSource, MagicItem_140d22690* apSpell) throw();
};

int Actor_GetMagicCastingSource(Actor_140d22690* apActor, BGSEquipIndex_140d22690 aIndex) throw();

// BGSObjectInstanceT<TESObjectWEAP> equip data
struct EquippedWeapon_140d22690
{
    uint8_t pad00[0x18];
    BGSEquipIndex_140d22690 equipIndex;
};

// BSContainer::ForEachResult
enum ForEachResult_140d22690
{
    kStop_140d22690 = 0,
    kContinue_140d22690 = 1
};

// captured lambda state
struct Lambda_140d22690
{
    Actor_140d22690** ppActor;
    EnchantmentItem_140d22690** ppEnchantment;
    uint32_t* puiMask;
};

ForEachResult_140d22690 lambda_1214fe9e_op_call(Lambda_140d22690* self, const EquippedWeapon_140d22690& arEquippedWeapon) throw()
{
    if (!(*self->ppActor)->Actor_GetCurrentWeaponEnchantment(arEquippedWeapon.equipIndex))
    {
        (*self->ppActor)->Actor_SetCurrentWeaponEnchantment(*self->ppEnchantment, arEquippedWeapon.equipIndex);
        (*self->ppActor)->Actor_SetSelectedSpell(Actor_GetMagicCastingSource(*self->ppActor, arEquippedWeapon.equipIndex),
            (MagicItem_140d22690*)*self->ppEnchantment);
    }
    *self->puiMask |= 1 << arEquippedWeapon.equipIndex.uiIndex;
    return kContinue_140d22690;
}
}   // namespace f4m_140d22690

// @f4 0x140d22730
// <lambda_83504d803cd5e6855b7984860ab5a0a9>::operator()   enhanceweaponeffect.cpp:329
namespace f4m_140d22740 {
extern "C" uint64_t Actor_GetCurrentWeaponEnchantment(void* self, uint32_t index);
extern "C" void Actor_SetCurrentWeaponEnchantment(void* self, uint32_t a, uint32_t b);
extern "C" uint32_t Actor_GetMagicCastingSource(void* self, uint32_t index);
extern "C" void Actor_SetSelectedSpell(void* self, uint32_t a, uint32_t b);

struct FUN_140d22740_Inner {
    uint64_t unk00;
};

struct FUN_140d22740_Arg {
    uint8_t unk00[0x18];
    uint32_t unk18;
};

struct FUN_140d22740_Self {
    FUN_140d22740_Inner** unk00;
    uint64_t* unk08;
};

extern "C" uint32_t lambda_83504d80_op_call(FUN_140d22740_Self* self, FUN_140d22740_Arg* arg)
{
    uint64_t result = Actor_GetCurrentWeaponEnchantment(self->unk00[0], arg->unk18);
    uint64_t* ptr = reinterpret_cast<uint64_t*>(self->unk08);
    if (result == *ptr) {
        Actor_SetCurrentWeaponEnchantment(self->unk00[0], 0, arg->unk18);
        uint32_t value = Actor_GetMagicCastingSource(self->unk00[0], arg->unk18);
        Actor_SetSelectedSpell(self->unk00[0], value, 0);
    }
    return 1;
}
}   // namespace f4m_140d22740

// @f4 0x140d227a0
// `anonymous namespace'::CheckEnhanceWeaponTarget   enhanceweaponeffect.cpp:351
namespace f4m_140d227b0 {
// src: PC_PDB_2019 0x140d227b0

class Actor;

class MagicTarget {
public:
    Actor* GetTargetAsActor();
};

namespace ActiveEffectFactory {
struct CheckTargetArgs {
    MagicTarget* target;
};
}

class Actor {
public:
    virtual void vf_000(); virtual void vf_001(); virtual void vf_002(); virtual void vf_003();
    virtual void vf_004(); virtual void vf_005(); virtual void vf_006(); virtual void vf_007();
    virtual void vf_008(); virtual void vf_009(); virtual void vf_00A(); virtual void vf_00B();
    virtual void vf_00C(); virtual void vf_00D(); virtual void vf_00E(); virtual void vf_00F();
    virtual void vf_010(); virtual void vf_011(); virtual void vf_012(); virtual void vf_013();
    virtual void vf_014(); virtual void vf_015(); virtual void vf_016(); virtual void vf_017();
    virtual void vf_018(); virtual void vf_019(); virtual void vf_01A(); virtual void vf_01B();
    virtual void vf_01C(); virtual void vf_01D(); virtual void vf_01E(); virtual void vf_01F();
    virtual void vf_020(); virtual void vf_021(); virtual void vf_022(); virtual void vf_023();
    virtual void vf_024(); virtual void vf_025(); virtual void vf_026(); virtual void vf_027();
    virtual void vf_028(); virtual void vf_029(); virtual void vf_02A(); virtual void vf_02B();
    virtual void vf_02C(); virtual void vf_02D(); virtual void vf_02E(); virtual void vf_02F();
    virtual void vf_030(); virtual void vf_031(); virtual void vf_032(); virtual void vf_033();
    virtual void vf_034(); virtual void vf_035(); virtual void vf_036(); virtual void vf_037();
    virtual void vf_038(); virtual void vf_039(); virtual void vf_03A(); virtual void vf_03B();
    virtual void vf_03C(); virtual void vf_03D(); virtual void vf_03E(); virtual void vf_03F();
    virtual void vf_040(); virtual void vf_041(); virtual void vf_042(); virtual void vf_043();
    virtual void vf_044(); virtual void vf_045(); virtual void vf_046(); virtual void vf_047();
    virtual void vf_048(); virtual void vf_049(); virtual void vf_04A(); virtual void vf_04B();
    virtual void vf_04C(); virtual void vf_04D(); virtual void vf_04E(); virtual void vf_04F();
    virtual void vf_050(); virtual void vf_051(); virtual void vf_052(); virtual void vf_053();
    virtual void vf_054(); virtual void vf_055(); virtual void vf_056(); virtual void vf_057();
    virtual void vf_058(); virtual void vf_059(); virtual void vf_05A(); virtual void vf_05B();
    virtual void vf_05C(); virtual void vf_05D(); virtual void vf_05E(); virtual void vf_05F();
    virtual void vf_060(); virtual void vf_061(); virtual void vf_062(); virtual void vf_063();
    virtual void vf_064(); virtual void vf_065(); virtual void vf_066(); virtual void vf_067();
    virtual void vf_068(); virtual void vf_069(); virtual void vf_06A(); virtual void vf_06B();
    virtual void vf_06C(); virtual void vf_06D(); virtual void vf_06E(); virtual void vf_06F();
    virtual void vf_070(); virtual void vf_071(); virtual void vf_072(); virtual void vf_073();
    virtual void vf_074(); virtual void vf_075(); virtual void vf_076(); virtual void vf_077();
    virtual void vf_078(); virtual void vf_079(); virtual void vf_07A(); virtual void vf_07B();
    virtual void vf_07C(); virtual void vf_07D(); virtual void vf_07E(); virtual void vf_07F();
    virtual void vf_080(); virtual void vf_081(); virtual void vf_082(); virtual void vf_083();
    virtual void vf_084(); virtual void vf_085(); virtual void vf_086(); virtual void vf_087();
    virtual void vf_088(); virtual void vf_089(); virtual void vf_08A(); virtual void vf_08B();
    virtual void vf_08C(); virtual void vf_08D(); virtual void vf_08E(); virtual void vf_08F();
    virtual void vf_090(); virtual void vf_091(); virtual void vf_092(); virtual void vf_093();
    virtual void vf_094(); virtual void vf_095(); virtual void vf_096(); virtual void vf_097();
    virtual void vf_098(); virtual void vf_099(); virtual void vf_09A(); virtual void vf_09B();
    virtual void vf_09C(); virtual void vf_09D(); virtual void vf_09E(); virtual void vf_09F();
    virtual void vf_0A0(); virtual void vf_0A1(); virtual void vf_0A2(); virtual void vf_0A3();
    virtual void vf_0A4(); virtual void vf_0A5(); virtual void vf_0A6(); virtual void vf_0A7();
    virtual void vf_0A8(); virtual void vf_0A9(); virtual void vf_0AA(); virtual void vf_0AB();
    virtual void vf_0AC(); virtual void vf_0AD(); virtual void vf_0AE(); virtual void vf_0AF();
    virtual void vf_0B0(); virtual void vf_0B1(); virtual void vf_0B2(); virtual void vf_0B3();
    virtual void vf_0B4(); virtual void vf_0B5(); virtual void vf_0B6(); virtual void vf_0B7();
    virtual void vf_0B8(); virtual void vf_0B9(); virtual void vf_0BA(); virtual void vf_0BB();
    virtual void vf_0BC(); virtual void vf_0BD(); virtual void vf_0BE(); virtual void vf_0BF();
    virtual bool fn_600(bool b);
    int GetEnhanceSlot() { return (weaponInstance >> 1) & 7; }
    uint8_t pad_008[0x134 - 0x8];
    uint32_t weaponInstance;
    uint8_t pad_138[0x300 - 0x138];
    void* process;
};

struct lambda_76cad91b02cd94bdcb604ac7f6bb98ce {
    bool* bresult;
    Actor** pactor;
};

void AIProcess_ForEachEquippedWeapon(void* process, lambda_76cad91b02cd94bdcb604ac7f6bb98ce& lam);

// `anonymous namespace'::CheckEnhanceWeaponTarget
bool CheckEnhanceWeaponTarget_f(ActiveEffectFactory::CheckTargetArgs& arArgs) {
    bool bresult = false;
    MagicTarget* ptarget = arArgs.target;
    if (ptarget) {
        Actor* pactor = ptarget->GetTargetAsActor();
        if (pactor && !pactor->fn_600(false) && pactor->GetEnhanceSlot() >= 3) {
            lambda_76cad91b02cd94bdcb604ac7f6bb98ce lam;
            lam.bresult = &bresult;
            lam.pactor = &pactor;
            AIProcess_ForEachEquippedWeapon(pactor->process, lam);
        }
    }
    return bresult;
}
}   // namespace f4m_140d227b0

// @f4 0x140d22850
// <lambda_76cad91b02cd94bdcb604ac7f6bb98ce>::operator()   enhanceweaponeffect.cpp:357
namespace f4m_140d22860 {
extern "C" void* Actor_GetCurrentWeaponEnchantment(void* self, uint32_t id);

struct Param_140d22860 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

struct FUN_140d22860_Struct {
    uint8_t* flag;
    void** container;
};

extern "C" bool lambda_76cad91b_op_call(FUN_140d22860_Struct* self, Param_140d22860* param)
{
    void* result = Actor_GetCurrentWeaponEnchantment(*self->container, param->unk18);
    *self->flag = (result == nullptr);
    return *self->flag == 0;
}
}   // namespace f4m_140d22860

// @f4 0x140d228a0
// <lambda_2b6dd718a20ffb06a4f8881992192059>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d228b0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2b6dd718_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d228b0

// @f4 0x140d22920
// <lambda_4e7d49176b838630d112e8b3e8cb2468>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d22930 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_4e7d4917_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d22930

// @f4 0x140d229a0
// <lambda_8e4441687109bd2b901da9fb0a2a0ab4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d229b0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8e444168_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d229b0

// @f4 0x140d22a30
// <lambda_82fab050976647f0a62622c8368cf3f0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d22a40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_82fab050_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d22a40

// @f4 0x140d22a80
// <lambda_82fab050976647f0a62622c8368cf3f0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d22a90 {
struct QueuedEntry {
    char pad0[0xc];
    volatile uint32_t flags;
};

struct PendingEntryQueue {
    void* head;
};

struct EntryQueueOwner {
    char pad0[0x100];
    PendingEntryQueue pendingQueue;
};

extern EntryQueueOwner* DAT_1438ccfd0;
void BSResource_EntryDBBase_ForceLoadEntry_2(PendingEntryQueue* queue, QueuedEntry* entry);

// Queues the entry when its state bits read 1 or 2
// src: reasoned name
bool lambda_82fab050(QueuedEntry** entryRef)
{
    EntryQueueOwner* owner = DAT_1438ccfd0;
    QueuedEntry* entry = *entryRef;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&owner->pendingQueue, entry);
        state = entry->flags;
    }
    return true;
}
}   // namespace f4m_140d22a90

// @f4 0x140d22b00
// <lambda_2f74f30afa6e9f0b0290135d90f4d087>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d22b10 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_2f74f30a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d22b10

// @f4 0x140d22b20
// <lambda_2f74f30afa6e9f0b0290135d90f4d087>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d22b30 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_2f74f30a(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d22b30

// @f4 0x140d22b70
// <lambda_863d5447cabb622c8c0ab689d5e516b3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d22b80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_863d5447_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d22b80

// @f4 0x140d22bc0
// <lambda_863d5447cabb622c8c0ab689d5e516b3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d22bd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_863d5447(ManagedObject* const& object)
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
}   // namespace f4m_140d22bd0

// @f4 0x140d22c40
// <lambda_c05d4c9ae66de62af9779bf771e92af7>::operator()   aiprocess.h:1441
namespace f4m_140d22c50 {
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
int lambda_c05d4c9a_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140d22c50

// @f4 0x140d22c80
// <lambda_7064ed5dc8f6d75a78046f6b9fd8d8f3>::operator()   aiprocess.h:1453
namespace f4m_140d22c90 {
void BSTArray_Add_2(void* apArg1);

int lambda_7064ed5d_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140d22c90

// @f4 0x140d22cb0
// <lambda_b872efcbb87b98eb18391ae3d5e31ee4>::operator()   aiprocess.h:1453
namespace f4m_140d22cc0 {
struct ResultFlagsRef_140d22cc0
{
    uint8_t* found;
    uint8_t* unk08;
    uint8_t* done;
};

struct LookupContext_140d22cc0
{
    uint8_t* unk00;
    uint8_t* unk08;
};

struct LookupRequest_140d22cc0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t key;
};

void* Actor_GetCurrentWeaponEnchantment(void* table, uint32_t key);

struct ResultState_140d22cc0
{
    ResultFlagsRef_140d22cc0* refs;
};

bool lambda_b872efcb_op_call(ResultState_140d22cc0* state, LookupRequest_140d22cc0* request)
{
    ResultFlagsRef_140d22cc0* refs = state->refs;
    uint8_t** tableSlot = (uint8_t**)refs->unk08;
    void* found = Actor_GetCurrentWeaponEnchantment(*tableSlot, request->key);
    *refs->found = found != 0;
    *refs->done = 1;
    return *refs->found != 0;
}
}   // namespace f4m_140d22cc0

// @f4 0x140d22d20
// <lambda_b87a66589eded3895485347f7da263e3>::operator()   aiprocess.h:1453
namespace f4m_140d22d30 {
uint64_t Actor_GetCurrentWeaponEnchantment(uint64_t, uint64_t);
void Actor_SetCurrentWeaponEnchantment(uint64_t, uint64_t, uint64_t);
uint64_t Actor_GetMagicCastingSource(uint64_t, uint64_t);
void Actor_SetSelectedSpell(uint64_t, uint64_t, uint64_t);

uint64_t lambda_b87a6658_op_call(int64_t *argument1,int64_t argument2)

{
  uint64_t *value1;
  uint32_t value2;
  int64_t value3;
  
  value1 = (uint64_t *)*argument1;
  value3 = Actor_GetCurrentWeaponEnchantment((uint64_t)(*(uint64_t *)*value1),(uint64_t)(*(uint32_t *)(argument2 + 0x18)));
  if (value3 == *(int64_t *)value1[1]) {
    Actor_SetCurrentWeaponEnchantment((uint64_t)(*(uint64_t *)*value1),(uint64_t)(0),(uint64_t)(*(uint32_t *)(argument2 + 0x18)));
    value2 = (uint32_t)(Actor_GetMagicCastingSource((uint64_t)(*(uint64_t *)*value1),(uint64_t)(*(uint32_t *)(argument2 + 0x18))));
    Actor_SetSelectedSpell((uint64_t)(*(uint64_t *)*value1),(uint64_t)(value2),(uint64_t)(0));
  }
  return 1;
}
}   // namespace f4m_140d22d30

// @f4 0x140d22da0
// <lambda_24ea6ca675f1b74eb662e35cc0ab39ee>::operator()   aiprocess.h:1453
namespace f4m_140d22db0 {
uint64_t Actor_GetCurrentWeaponEnchantment(uint64_t, uint64_t);

bool lambda_24ea6ca6_op_call(uint64_t *argument1,int64_t argument2)



{

  int64_t value1;

  

  argument1 = (uint64_t *)*argument1;

  value1 = Actor_GetCurrentWeaponEnchantment((uint64_t)(*(uint64_t *)argument1[1]),(uint64_t)(*(uint32_t *)(argument2 + 0x18)));

  *(bool *)*argument1 = value1 == 0;

  return *(char *)*argument1 == '\0';

}
}   // namespace f4m_140d22db0

// @f4 0x140d22e00
// <lambda_fe513496724db00e7bb19892b550a779>::operator()   aiprocess.h:1441
namespace f4m_140d22e10 {
struct Form_140d22e10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140d22e10
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140d22e10** form);

struct Functor_140d22e10
{
    const uint8_t* formType;
    Collector_140d22e10** collector;

    uint32_t operator()(Form_140d22e10** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_fe513496_op_call(Functor_140d22e10* self, Form_140d22e10** form)
{
    return (*self)(form);
}
}   // namespace f4m_140d22e10

// @f4 0x140d22e60
// <lambda_56082231b962a1770de5a7c9c62fb881>::operator()   aiprocess.h:1441
namespace f4m_140d22e70 {
extern uint64_t Actor_GetCurrentWeaponEnchantment(uint64_t, uint32_t);

int lambda_56082231_op_call(uint64_t *argument1,int64_t *argument2)
{
  uint64_t *value1;
  int64_t value2;

  if (*(char *)(*argument2 + 0x1a) == *(char *)*argument1) {
    value1 = *(uint64_t **)argument1[1];
    value2 = Actor_GetCurrentWeaponEnchantment((uint64_t)(*(uint64_t *)value1[1]), (uint32_t)((int)argument2[3]));
    *(bool *)*value1 = value2 != 0;
    *(uint8_t *)value1[2] = 1;
    return *(char *)*value1 != '\0';
  }
  return true;
}
}   // namespace f4m_140d22e70

// @f4 0x140d22f90
// <lambda_50f60f70009f5d59da6b2ae9439d9c0d>::operator()   aiprocess.h:1441
namespace f4m_140d22fa0 {
struct Key22 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t kind1a;
};

struct Inner22 {
    void *ptr00;
};

struct Obj22 {
    uint8_t *flag00;
    Inner22 *inner08;
};

struct Slot22 {
    uint8_t *tag00;
    Obj22 **obj08;
};

struct Rec22 {
    Key22 *key00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t val18;
};

void *Actor_GetCurrentWeaponEnchantment(void *p, uint32_t v);

int lambda_50f60f70_op_call(Slot22 *a, Rec22 *b)
{
    uint8_t tag = *a->tag00;
    if (b->key00->kind1a == tag) {
        Obj22 *o = *a->obj08;
        void *r = Actor_GetCurrentWeaponEnchantment(o->inner08->ptr00, b->val18);
        *o->flag00 = (r == nullptr);
        return *o->flag00 == 0;
    }
    return 1;
}
}   // namespace f4m_140d22fa0

// @f4 0x140d22ff0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_50f60f70009f5d59da6b2ae9439d9c0d> >   bstarray.h:712
namespace f4m_140d23240 {
struct Info_140d23240 {
    char pad[0x1a];
    uint8_t kind;
};

struct Elem_140d23240 {
    Info_140d23240* info;
    char pad[0x10];
    uint32_t id;
    char pad2[12];
};

struct Out_140d23240 {
    uint8_t* flag;
    void** src;
};

struct Functor_140d23240 {
    uint8_t* kind;
    Out_140d23240** out;
};

struct Array_140d23240 {
    Elem_140d23240* data;
    uint32_t pad;
    uint32_t pad2;
    uint32_t size;

    Elem_140d23240* begin() { return size == 0 ? 0 : data; }
    Elem_140d23240* end() { return size == 0 ? 0 : data + size; }
};

void* Actor_GetCurrentWeaponEnchantment(void* table, uint32_t id);

int BSTArray_ForEach(Array_140d23240* arr, Functor_140d23240* f)
{
    Elem_140d23240* it = arr->begin();
    Elem_140d23240* last = arr->end();
    int result = 1;
    for (; it != last; ++it)
    {
        if (it->info->kind == *f->kind)
        {
            Out_140d23240* o = *f->out;
            void* r = Actor_GetCurrentWeaponEnchantment(*o->src, it->id);
            *o->flag = r == 0;
            result = *o->flag == 0;
            if (result != 1)
                break;
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace f4m_140d23240

// @f4 0x140d230b0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_56082231b962a1770de5a7c9c62fb881> >   bstarray.h:712
namespace f4m_140d23000 {
struct Info_140d23000 {
    char pad[0x1a];
    uint8_t kind;
};

struct Elem_140d23000 {
    Info_140d23000* info;
    char pad[0x10];
    uint32_t id;
    char pad2[12];
};

struct Out_140d23000 {
    uint8_t* flag;
    void** src;
    uint8_t* done;
};

struct Functor_140d23000 {
    uint8_t* kind;
    Out_140d23000** out;
};

struct Array_140d23000 {
    Elem_140d23000* data;
    uint32_t pad;
    uint32_t pad2;
    uint32_t size;

    Elem_140d23000* begin() { return size == 0 ? 0 : data; }
    Elem_140d23000* end() { return size == 0 ? 0 : data + size; }
};

void* Actor_GetCurrentWeaponEnchantment(void* table, uint32_t id);

int BSTArray_ForEach_2(Array_140d23000* arr, Functor_140d23000* f)
{
    Elem_140d23000* it = arr->begin();
    Elem_140d23000* last = arr->end();
    int result = 1;
    for (; it != last; ++it)
    {
        if (it->info->kind == *f->kind)
        {
            Out_140d23000* o = *f->out;
            void* r = Actor_GetCurrentWeaponEnchantment(*o->src, it->id);
            *o->flag = r != 0;
            *o->done = 1;
            result = *o->flag != 0;
            if (result != 1)
                break;
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace f4m_140d23000

// @f4 0x140d23180
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_72db9b918376f840a30a6a9df8c76606> >   bstarray.h:712
namespace f4m_140d230d0 {
// addr: 0x140d230d0
// src: public symbol name, PC_PDB_2019 0x140d230d0
// BSTArray<EquippedItem>::ForEach with the lambda that filters equipped items by form type
// and clears the weapon enchantment that the effect had applied.

class EnchantmentItem;
class MagicItem;

class BGSEquipIndex_140d230d0
{
public:
    uint32_t uiIndex;
};

enum CastingSource_140d230d0
{
    kLeftHand_140d230d0 = 0
};

class Actor_140d230d0
{
public:
    // GetCurrentWeaponEnchantment
    EnchantmentItem* Actor_GetCurrentWeaponEnchantment(BGSEquipIndex_140d230d0 aIndex) const;
    // SetCurrentWeaponEnchantment
    void Actor_SetCurrentWeaponEnchantment(EnchantmentItem* apEnchantment, BGSEquipIndex_140d230d0 aIndex);
    // SetSelectedSpell
    void Actor_SetSelectedSpell(CastingSource_140d230d0 aeSource, MagicItem* apSpell);
};

CastingSource_140d230d0 Actor_GetMagicCastingSource(Actor_140d230d0* apActor, BGSEquipIndex_140d230d0 aIndex);

struct TESForm_140d230d0
{
    char pad00[0x1a];
    uint8_t ucFormType;
};

struct EquippedItem_140d230d0
{
    TESForm_140d230d0* pObject;     // 0x00
    char pad08[0x10];
    BGSEquipIndex_140d230d0 equipIndex;       // 0x18
    char pad1c[0x0c];
};

enum ForEachResult_140d230d0
{
    kStop_140d230d0 = 0,
    kContinue_140d230d0 = 1
};

// captures of the inner lambda: the actor and the enchantment to remove
struct ClearEnchantLambda_140d230d0
{
    Actor_140d230d0** ppActor;
    EnchantmentItem** ppEnchantment;

    ForEachResult_140d230d0 operator()(EquippedItem_140d230d0& arItem) const
    {
        if ((*ppActor)->Actor_GetCurrentWeaponEnchantment(arItem.equipIndex) == *ppEnchantment)
        {
            (*ppActor)->Actor_SetCurrentWeaponEnchantment(0, arItem.equipIndex);
            (*ppActor)->Actor_SetSelectedSpell(Actor_GetMagicCastingSource(*ppActor, arItem.equipIndex), 0);
        }
        return kContinue_140d230d0;
    }
};

// captures of the outer lambda: the form type filter and the inner functor
struct FormTypeLambda_140d230d0
{
    uint8_t* peFormType;
    ClearEnchantLambda_140d230d0** ppFunctor;

    ForEachResult_140d230d0 operator()(EquippedItem_140d230d0& arItem) const
    {
        if (arItem.pObject->ucFormType == *peFormType)
            return (**ppFunctor)(arItem);
        return kContinue_140d230d0;
    }
};

struct EquippedItemArray_140d230d0
{
    EquippedItem_140d230d0* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;

    EquippedItem_140d230d0* begin() { EquippedItem_140d230d0* r = 0; if (uiSize) r = pData; return r; }
    EquippedItem_140d230d0* end() { EquippedItem_140d230d0* r = 0; if (uiSize) r = pData + uiSize; return r; }
    ForEachResult_140d230d0 BSTArray_ForEach_3(FormTypeLambda_140d230d0& arFunctor);
};

ForEachResult_140d230d0 EquippedItemArray_140d230d0::BSTArray_ForEach_3(FormTypeLambda_140d230d0& arFunctor)
{
    EquippedItem_140d230d0* it = begin();
    EquippedItem_140d230d0* itEnd = end();
    for (; it != itEnd; ++it)
    {
        if (arFunctor(*it) == kStop_140d230d0)
            return kStop_140d230d0;
    }
    return kContinue_140d230d0;
}
}   // namespace f4m_140d230d0

// @f4 0x140d23250
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_9315e400799cf01841e6db31be1f566f> >   bstarray.h:712
namespace f4m_140d231a0 {
// BSTArray_ForEach_4: hands each item of an array whose object has the filter's type to lambda_1214fe9e_op_call with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t lambda_1214fe9e_op_call(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? lambda_1214fe9e_op_call(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t BSTArray_ForEach_4(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_ForEach_4(TypeFilter& filter)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140d231a0

// @f4 0x140d232f0
// AIProcess::ForEachEquippedItem<<lambda_24ea6ca675f1b74eb662e35cc0ab39ee> >   aiprocess.h:1438
namespace f4m_140d233f0 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_ForEach(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_ForEach(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140d233f0

// @f4 0x140d233a0
// AIProcess::ForEachEquippedItem<<lambda_46c95da931c95f837b881d834a372dc9> >   aiprocess.h:1438
namespace f4m_140d23300 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult_140d23300 : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct AIProcess_140d23300;

struct TESForm_140d23300 {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem_140d23300 {
	TESForm_140d23300* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray_140d23300 {
	EquippedItem_140d23300* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9_140d23300 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor;
};

BSSpinLock* __fastcall AIProcess_GetEquippedItemArrayLock(AIProcess_140d23300* thisPtr);
EquippedItemArray_140d23300* __fastcall AIProcess_GetEquippedItemArray(AIProcess_140d23300* thisPtr);

BSContainer::ForEachResult_140d23300 __fastcall lambda_1214fe9e_op_call(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor,
	EquippedItem_140d23300* arItem);

BSContainer::ForEachResult_140d23300 __fastcall AIProcess_ForEachEquippedItem_2(
	AIProcess_140d23300* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9_140d23300& arFunctor)
{
	BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray_140d23300* pItems = AIProcess_GetEquippedItemArray(thisPtr);
	BSContainer::ForEachResult_140d23300 result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem_140d23300* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem_140d23300* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = lambda_1214fe9e_op_call(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace f4m_140d23300

// @f4 0x140d23490
// AIProcess::ForEachEquippedItem<<lambda_b872efcbb87b98eb18391ae3d5e31ee4> >   aiprocess.h:1438
namespace f4m_140d234a0 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_ForEach_2(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_3(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_ForEach_2(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140d234a0

// @f4 0x140d23540
// AIProcess::ForEachEquippedItem<<lambda_b87a66589eded3895485347f7da263e3> >   aiprocess.h:1438
namespace f4m_140d23550 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_ForEach_3(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_4(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_ForEach_3(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140d23550

// @f4 0x140d235f0
// AIProcess::ForEachEquippedWeapon<<lambda_1214fe9eccfa2beaaceb14232bf98925> >   aiprocess.h:1452
namespace f4m_140d23600 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_2(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_2(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_2(process, 0x2b, &slot);
}
}   // namespace f4m_140d23600

// @f4 0x140d23610
// AIProcess::ForEachEquippedWeapon<<lambda_76cad91b02cd94bdcb604ac7f6bb98ce> >   aiprocess.h:1452
namespace f4m_140d23620 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140d23620 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_ForEach(void*, void**);

int AIProcess_ForEachEquippedWeapon(Rel140d23620* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140d23620* obj = (Rel140d23620*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_ForEach(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140d23620

// @f4 0x140d236b0
// AIProcess::ForEachEquippedWeapon<<lambda_83504d803cd5e6855b7984860ab5a0a9> >   aiprocess.h:1452
namespace f4m_140d236c0 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140d236c0 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_ForEach_3(void*, void**);

int AIProcess_ForEachEquippedWeapon_3(Rel140d236c0* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140d236c0* obj = (Rel140d236c0*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_ForEach_3(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140d236c0

// @f4 0x140d23750
// AIProcess::ForEachEquippedWeapon<<lambda_af7db0ed79c4f859b9c78259fbe55e53> >   aiprocess.h:1452
namespace f4m_140d23760 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140d23760 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_ForEach_2(void*, void**);

int AIProcess_ForEachEquippedWeapon_4(Rel140d23760* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140d23760* obj = (Rel140d23760*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_ForEach_2(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140d23760

// @f4 0x140d23800
// EnhanceWeaponEffect::EnhanceWeaponEffect   enhanceweaponeffect.cpp:65
namespace f4m_140d23810 {
struct Object
{
	void** pVtable;
	char pad08[0xb0];
	void** pVtableb8;
	unsigned __int64 uc0;
};
extern void* DAT_142d3b158[];
void DualValueModifierEffect_ctor(Object* apThis);
extern void* DAT_142d3b280[];

Object* EnhanceWeaponEffect_ctor(Object* apThis)
{
	DualValueModifierEffect_ctor(apThis);
	apThis->pVtable = DAT_142d3b158;
	apThis->uc0 = 0;
	apThis->pVtableb8 = DAT_142d3b280;
	return apThis;
}
}   // namespace f4m_140d23810

// @f4 0x140d23870
// BSTEventSink<ActorInventoryEvent>::`scalar deleting destructor'
namespace f4m_140d23880 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

struct ActorInventoryEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    BSTEventSink* BSTEventSink_scalar_deleting_destructor(uint32_t deletionFlags);
};

template <>
BSTEventSink<ActorInventoryEvent>*
BSTEventSink<ActorInventoryEvent>::BSTEventSink_scalar_deleting_destructor(uint32_t deletionFlags)
{
    this->BSTEventSink::~BSTEventSink();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140d23880

// @f4 0x140d238c0
// EnhanceWeaponEffect::`scalar deleting destructor'
namespace f4m_140d238d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Object
{
	char pad00[0xb8];
	void** pVtableb8;
};
extern void* DAT_142d3b138[];
void ActiveEffect_dtor(Object* apThis);

Object* EnhanceWeaponEffect_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtableb8 = DAT_142d3b138;
	ActiveEffect_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140d238d0

// @f4 0x140d23930
// EnhanceWeaponEffect::CheckCast   enhanceweaponeffect.cpp:182
namespace f4m_140d23940 {
// addr: 0x140d23940
// src: PC_PDB_2019 0x140d23940
// src: reasoned from the PDB name EnhanceWeaponEffect::CheckCast, field layout reasoned from use

unsigned int AppendPointerAndGetId(void* apPointer);

struct Actor_140d23940;
struct MagicCaster_140d23940
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual Actor_140d23940* GetCasterAsActor();
};

struct EnchantFunctor_140d23940
{
    bool* pAllEnchanted;
    Actor_140d23940** ppActor;
    bool* pFound;
};

struct InventoryList_140d23940;
void AIProcess_ForEachEquippedWeapon_4(InventoryList_140d23940* apList, EnchantFunctor_140d23940* apFunctor);

struct Actor_140d23940
{
    char pad0[0x134];
    unsigned int bFlag0 : 1;
    unsigned int uiState : 3;
    char pad1[0x300 - 0x138];
    InventoryList_140d23940* pInventory;
};

const char* EnhanceWeaponEffect_GetWeaponEnchantedString();
const char* EnhanceWeaponEffect_GetNoWeaponString();

extern unsigned int uiWeaponEnchantedReason;
extern unsigned int uiNoWeaponReason;

bool EnhanceWeaponEffect_CheckCast(MagicCaster_140d23940* apCaster, void* apItem, void* apEffect, unsigned int& auiReason)
{
    if (apCaster)
    {
        Actor_140d23940* pcasterActor = apCaster->GetCasterAsActor();
        if (pcasterActor && pcasterActor->pInventory)
        {
            bool bfound = false;
            bool ballEnchanted = true;
            EnchantFunctor_140d23940 functor;
            functor.pAllEnchanted = &ballEnchanted;
            functor.ppActor = &pcasterActor;
            functor.pFound = &bfound;
            AIProcess_ForEachEquippedWeapon_4(pcasterActor->pInventory, &functor);
            if (bfound && (int)pcasterActor->uiState >= 3)
            {
                if (ballEnchanted)
                {
                    if (uiWeaponEnchantedReason == 0xFFFFFFFF)
                        uiWeaponEnchantedReason = AppendPointerAndGetId((void*)&EnhanceWeaponEffect_GetWeaponEnchantedString);
                    auiReason = uiWeaponEnchantedReason;
                    return false;
                }
                return true;
            }
            if (uiNoWeaponReason == 0xFFFFFFFF)
                uiNoWeaponReason = AppendPointerAndGetId((void*)&EnhanceWeaponEffect_GetNoWeaponString);
            auiReason = uiNoWeaponReason;
        }
    }
    return false;
}
}   // namespace f4m_140d23940

// @f4 0x140d23a20
// EnhanceWeaponEffect::ClearTargetImpl   enhanceweaponeffect.cpp:70
namespace f4m_140d23a30 {
class Actor;
class AIProcess;

class MagicTarget
{
public:
    Actor* GetTargetAsActor();
};

struct ActorInventoryEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class AIProcess
{
public:
    void AIProcess_UnregisterActorInventoryEventSink(BSTEventSink<ActorInventoryEvent>* apSink);
};

class Actor
{
public:
    char pad[0x300];
    AIProcess* currentProcess;     // 0x300

    AIProcess* GetCurrentProcess() const { return currentProcess; }
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    char pad08[0x58 - 0x8];
    MagicTarget* pTarget;          // 0x58
    char pad60[0xb8 - 0x60];

    Actor* GetTargetActor() const { return pTarget ? pTarget->GetTargetAsActor() : 0; }
};

class ValueModifierEffect : public ActiveEffect
{
public:
    virtual void ClearTargetImpl();
};

class DualValueModifierEffect : public ValueModifierEffect
{
};

class ActorValueInfo;

class EnhanceWeaponEffect : public DualValueModifierEffect, public BSTEventSink<ActorInventoryEvent>
{
public:
    virtual void ClearTargetImpl();

    const ActorValueInfo* pSecondaryActorValue;   // 0xc0
};

// src: PC_PDB_2019 0x140d23a30
void EnhanceWeaponEffect::ClearTargetImpl()
{
    Actor* actor = GetTargetActor();
    AIProcess* process = actor ? actor->GetCurrentProcess() : 0;
    if (process)
        process->AIProcess_UnregisterActorInventoryEventSink(this);
    ValueModifierEffect::ClearTargetImpl();
}
}   // namespace f4m_140d23a30

// @f4 0x140d23a70
// EnhanceWeaponEffect::ClearWeaponEnchantment   enhanceweaponeffect.cpp:321
namespace f4m_140d23a80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x78];
    Object2* m78;
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
};

struct Object3
{
    uint8_t pad0[0x58];
    void* m58;
    void EnhanceWeaponEffect_ClearWeaponEnchantment();
};

struct Object4
{
    uint8_t pad0[0x300];
    void* m300;
};

struct StackObj20
{
    void* m0;
    void* __restrict m8;
};

Object* ActiveEffect_QEffectSetting(void*);
Object4* MagicTarget_GetTargetAsActor(void*);
void* AIProcess_ForEachEquippedWeapon_3(void*, void*);

void Object3::EnhanceWeaponEffect_ClearWeaponEnchantment()
{
    void* tmp2;
    void* tmp;
    StackObj20 tmp3;
    void* value5 = 0;
    if (((Object*)ActiveEffect_QEffectSetting(this))->m78 != 0)
    {
        void* value4 = 0;
        if (((Object*)ActiveEffect_QEffectSetting(this))->m78->m1a == 0x18)
        {
            Object* result3;
            result3 = (Object*)ActiveEffect_QEffectSetting(this);
            value4 = result3->m78;
            value5 = value4;
        }
    }
    void* value6;
    value6 = this->m58;
    tmp = value5;
    if (value6 && value5 != 0)
    {
        Object4* result4 = (Object4*)MagicTarget_GetTargetAsActor(value6);
        tmp2 = result4;
        if (result4 != 0)
        {
            tmp3.m0 = &tmp2;
            tmp3.m8 = &tmp;
            AIProcess_ForEachEquippedWeapon_3(result4->m300, &tmp3);
        }
    }
}
}   // namespace f4m_140d23a80

// @f4 0x140d23b00
// EnhanceWeaponEffect::Finish   enhanceweaponeffect.cpp:91
namespace f4m_140d23b10 {
class TESForm
{
public:
    char pad00[0x1a];
    uint8_t formType;       // 0x1a
};

class EffectSetting
{
public:
    char pad00[0x78];
    TESForm* pAssociatedForm;   // 0x78
};

class MagicTarget
{
public:
    Actor* GetTargetAsActor();
};

template <class T> class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};
struct ActorInventoryEvent;

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Finish();
    EffectSetting* QEffectSetting() const;

    char pad08[0x58 - 0x8];
    MagicTarget* pTarget;       // 0x58
    char pad60[0xb8 - 0x60];
};

class ValueModifierEffect : public ActiveEffect
{
protected:
    virtual void Finish();
};

class DualValueModifierEffect : public ValueModifierEffect
{
};

void AIProcess_UnregisterActorInventoryEventSink(AIProcess* apProcess, BSTEventSink<ActorInventoryEvent>* apSink);

struct EquippedWeaponFunctor_140d23b10
{
    Actor** ppActor;
    TESForm** ppForm;
};
void AIProcess_ForEachEquippedWeapon_3(AIProcess* apProcess, EquippedWeaponFunctor_140d23b10* apFunctor);

static inline void ForEachEquippedWeapon(MagicTarget* apTarget, TESForm* apForm)
{
    if (apTarget && apForm)
    {
        Actor* pActor = apTarget->GetTargetAsActor();
        if (pActor)
        {
            EquippedWeaponFunctor_140d23b10 kFunctor;
            kFunctor.ppActor = &pActor;
            kFunctor.ppForm = &apForm;
            AIProcess_ForEachEquippedWeapon_3(pActor->pCurrentProcess, &kFunctor);
        }
    }
}

class EnhanceWeaponEffect : public DualValueModifierEffect, public BSTEventSink<ActorInventoryEvent>
{
public:
    virtual void Finish();

    const void* pSecondaryActorValue;   // 0xc0
};

// src: PC_PDB_2019 0x140d23b10
void EnhanceWeaponEffect::Finish()
{
    Actor* pActor = pTarget ? pTarget->GetTargetAsActor() : 0;
    AIProcess* pProcess = pActor ? pActor->pCurrentProcess : 0;
    TESForm* pForm = 0;
    if (pProcess)
        AIProcess_UnregisterActorInventoryEventSink(pProcess, this);

    if (QEffectSetting()->pAssociatedForm)
    {
        if (QEffectSetting()->pAssociatedForm->formType == 0x18)
            pForm = QEffectSetting()->pAssociatedForm;
    }

    ForEachEquippedWeapon(pTarget, pForm);
    ValueModifierEffect::Finish();
}
}   // namespace f4m_140d23b10

// @f4 0x140d23bd0
// EnhanceWeaponEffect::FinishLoadGame   enhanceweaponeffect.cpp:105
namespace f4m_140d23be0 {
extern "C" bool EnhanceWeaponEffect_SetWeaponEnchantment(void* self);
extern "C" void ActiveEffect_Dispel(void* self, bool flag);
extern "C" void ActiveEffect_FinishLoadGame(void* self, void* arg);

struct Cls_140d23be0 {
    uint8_t unk00[0x84];
    uint32_t flags84;
};

extern "C" void EnhanceWeaponEffect_FinishLoadGame(Cls_140d23be0* self, void* arg)
{
    uint8_t v = static_cast<uint8_t>(self->flags84 >> 0xf);
    uint8_t n = static_cast<uint8_t>(~v);
    if ((n & 1) != 0) {
        if (!EnhanceWeaponEffect_SetWeaponEnchantment(self)) {
            ActiveEffect_Dispel(self, true);
            return;
        }
    }
    ActiveEffect_FinishLoadGame(self, arg);
}
}   // namespace f4m_140d23be0

// @f4 0x140d23c30
// EnhanceWeaponEffect::GetAdditionalActorValue   enhanceweaponeffect.cpp:235
namespace f4m_140d23c40 {
struct Obj {
    char m_pad_0x0[0xc0];
    void* m_value;
};

void* EnhanceWeaponEffect_GetAdditionalActorValue(Obj* self) { return self->m_value; }
}   // namespace f4m_140d23c40

// @f4 0x140d23c40
// EnhanceWeaponEffect::GetAssociatedEnchantment   enhanceweaponeffect.cpp:258
namespace f4m_140d23c50 {
uint64_t ActiveEffect_QEffectSetting(uint64_t);

uint64_t EnhanceWeaponEffect_GetAssociatedEnchantment(uint64_t arg1)
{
    const uint64_t callResult91 = ActiveEffect_QEffectSetting(arg1);
    const uint64_t value141 = *reinterpret_cast<const uint64_t*>(callResult91 + 0x78);
    if (!(value141 == 0)) {
        const uint64_t callResult241 = ActiveEffect_QEffectSetting(arg1);
        const uint64_t value291 = *reinterpret_cast<const uint64_t*>(callResult241 + 0x78);
        const uint8_t value331 = *reinterpret_cast<const uint8_t*>(value291 + 0x1a);
        if (!(value331 != 0x18)) {
            const uint64_t callResult421 = ActiveEffect_QEffectSetting(arg1);
            const uint64_t value471 = *reinterpret_cast<const uint64_t*>(callResult421 + 0x78);
            return value471;
        } else {
            return static_cast<uint64_t>(0);
        }
    } else {
        return static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_140d23c50

// @f4 0x140d23c90
// EnhanceWeaponEffect::GetNoWeaponString   enhanceweaponeffect.cpp:242
namespace f4m_140d23ca0 {
// Same code as 0x140043c10 (matched). Original name unknown.

extern void* DAT_143732188;

void* EnhanceWeaponEffect_GetNoWeaponString_2()
{
    return DAT_143732188;
}
}   // namespace f4m_140d23ca0

// @f4 0x140d23ca0
// EnhanceWeaponEffect::GetSecondaryAVWeight   enhanceweaponeffect.cpp:228
namespace f4m_140d23cb0 {
extern float DAT_142c48d60;

float EnhanceWeaponEffect_GetSecondaryAVWeight()
{
    return DAT_142c48d60;
}
}   // namespace f4m_140d23cb0

// @f4 0x140d23cb0
// EnhanceWeaponEffect::GetWeaponEnchantedString   enhanceweaponeffect.cpp:249
namespace f4m_140d23cc0 {
extern void* DAT_1437321a0;

void* EnhanceWeaponEffect_GetWeaponEnchantedString()
{
    return DAT_1437321a0;
}
}   // namespace f4m_140d23cc0

// @f4 0x140d23da0
// EnhanceWeaponEffect::ProcessEvent   enhanceweaponeffect.cpp:132
namespace f4m_140d23db0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x40];
    void* m40;
    uint8_t pad48[0x70];
    void* mb8;
    uint8_t padc0[0x60];
    void* m120;
};

struct Object2
{
    int m0;
};

struct Object3
{
    uint8_t pad0[0x130];
    void* m130;
};

struct Object4
{
    void* m0;
    uint8_t pad8[0x108];
    void* m110;
};

struct Object5
{
    uint32_t m0;
};

struct Object6
{
    uint8_t pad0[0x300];
    void* m300;
};

extern "C" uint64_t Actor_GetMagicEquipSlot(uint64_t, uint64_t);
extern "C" uint64_t TESObjectREFR_GetEquipIndex(uint64_t, uint64_t, uint64_t);
void* BSTSingletonImplicit_QInstance();
void ActiveEffect_Dispel(uint64_t, uint8_t);
Object6* MagicTarget_GetTargetAsActor(void*);
void Actor_SetCurrentWeaponEnchantment(int64_t, uint64_t, uint32_t);
void Actor_SetSelectedSpell(int64_t, uint32_t, uint64_t);

int EnhanceWeaponEffect_ProcessEvent(Object* apThis, Object2* apEvent, void* apSource)
{
    Object6* actor;
    Object4* sink;
    void* spell;
    Object3* instance;
    bool sameActorValue;
    uint64_t equipSlot;
    Object5* equipIndex;
    uint32_t equipIndexValue;
    uint64_t equipSlot2;
    Object5* equipIndex2;
    uint32_t equipIndexValue2;

    actor = (Object6*)MagicTarget_GetTargetAsActor(*(void**)((uint8_t*)apThis - 0x60));
    uint8_t* base = (uint8_t*)apThis;
    sink = (Object4*)(base - 0xb8);
    void* vtable = *(void**)sink;
    spell = ((void* (*)(void*))(*(void**)((uint8_t*)vtable + 0x110)))(sink);
    instance = (Object3*)BSTSingletonImplicit_QInstance();
    if ((*(void**)(base - 0x20) == instance->m130) ||
        ((spell != 0) && ((instance = (Object3*)BSTSingletonImplicit_QInstance(), spell == instance->m130))))
    {
        sameActorValue = true;
    }
    else
    {
        sameActorValue = false;
    }

    if (apEvent->m0)
    {
        if (apEvent->m0 != 2)
        {
            return 0;
        }
        if ((0 != actor) && (actor->m300 != 0))
        {
            uint32_t source0 = 0;
            uint32_t source1 = sameActorValue == 0 ? 1 : 0;
            Actor_SetSelectedSpell((int64_t)actor, source1, source0);
            equipSlot = Actor_GetMagicEquipSlot((uint64_t)actor, source1);
            equipIndex = (Object5*)TESObjectREFR_GetEquipIndex((uint64_t)actor, (uint64_t)&equipIndexValue, equipSlot);
            Actor_SetCurrentWeaponEnchantment((int64_t)actor, 0, equipIndex->m0);

            if (spell != 0)
            {
                uint32_t source2 = sameActorValue != 0 ? 1 : 0;
                Actor_SetSelectedSpell((int64_t)actor, source2, 0);
                equipSlot2 = Actor_GetMagicEquipSlot((uint64_t)actor, source2);
                equipIndex2 = (Object5*)TESObjectREFR_GetEquipIndex((uint64_t)actor, (uint64_t)&equipIndexValue2, equipSlot2);
                Actor_SetCurrentWeaponEnchantment((int64_t)actor, 0, equipIndex2->m0);
            }
        }
    }
    ActiveEffect_Dispel((uint64_t)sink, 1);
    return 0;
}
}   // namespace f4m_140d23db0

// @f4 0x140d23ed0
// EnhanceWeaponEffect::Revert   enhanceweaponeffect.cpp:116
namespace f4m_140d23ee0 {
class Actor;
class AIProcess;

class MagicTarget
{
public:
    Actor* GetTargetAsActor();
};

struct ActorInventoryEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class AIProcess
{
public:
    void AIProcess_UnregisterActorInventoryEventSink(BSTEventSink<ActorInventoryEvent>* apSink);
};

class Actor
{
public:
    char pad[0x300];
    AIProcess* currentProcess;     // 0x300

    AIProcess* GetCurrentProcess() const { return currentProcess; }
};

class BGSLoadFormBuffer;

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);

    char pad08[0x58 - 0x8];
    MagicTarget* pTarget;          // 0x58
    char pad60[0xb8 - 0x60];

    Actor* GetTargetActor() const { return pTarget ? pTarget->GetTargetAsActor() : 0; }
};

class ValueModifierEffect : public ActiveEffect
{
public:
    virtual void ClearTargetImpl();
};

class DualValueModifierEffect : public ValueModifierEffect
{
};

class ActorValueInfo;

class EnhanceWeaponEffect : public DualValueModifierEffect, public BSTEventSink<ActorInventoryEvent>
{
public:
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);

    const ActorValueInfo* pSecondaryActorValue;   // 0xc0
};

// src: PC_PDB_2019 0x140d23ee0
void EnhanceWeaponEffect::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    ActiveEffect::Revert(apLoadGameBuffer);
    Actor* actor = GetTargetActor();
    AIProcess* process = actor ? actor->GetCurrentProcess() : 0;
    if (process)
        process->AIProcess_UnregisterActorInventoryEventSink(this);
}
}   // namespace f4m_140d23ee0

// @f4 0x140d23f30
// EnhanceWeaponEffect::SetWeaponEnchantment   enhanceweaponeffect.cpp:280
namespace f4m_140d23f40 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x78];
    Object2* m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

struct Object3
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    uint8_t pad60[0x38];
    void* m98; // +0x98
    uint8_t pada0[0x20];
    void* mc0; // +0xc0
};

struct Object4
{
    uint8_t pad0[0x300];
    void* m300; // +0x300
};

struct Object5
{
    uint8_t pad0[0x130];
    void* m130; // +0x130
    uint8_t pad138[0x158];
    void* m290; // +0x290
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

Object5* BSTSingletonImplicit_QInstance();
Object* ActiveEffect_QEffectSetting(void*);
Object4* MagicTarget_GetTargetAsActor(void*);
void* AIProcess_ForEachEquippedItem_2(void*, unsigned char, void*);

uint8_t EnhanceWeaponEffect_SetWeaponEnchantment(Object3* apArg1)
{
    void* tmp;
    void* tmp2;
    int tmp3;
    void* tmp4;
    StackObj20 tmp5;
    void* value5 = 0;
    Object* result = (Object*)ActiveEffect_QEffectSetting(apArg1);
    if ((&result->m78)[0] != 0)
    {
        Object* result2 = (Object*)ActiveEffect_QEffectSetting(apArg1);
        void* value4 = 0;
        if (result2->m78->m1a == 0x18)
        {
            Object* result3 = (Object*)ActiveEffect_QEffectSetting(apArg1);
            value4 = result3->m78;
            value5 = value4;
        }
    }
    void* value6 = apArg1->m58;
    tmp = value5;
    if (value6 != 0 && value5)
    {
        Object4* result4 = (Object4*)MagicTarget_GetTargetAsActor(value6);
        tmp2 = result4;
        if (result4 != 0)
        {
            tmp3 = 0;
            tmp5.m0 = &tmp2;
            tmp5.m8 = &tmp;
            tmp5.m10 = &tmp3;
            tmp4 = &tmp5;
            AIProcess_ForEachEquippedItem_2((&result4->m300)[0], 0x2b, &tmp4);
            if ((unsigned int)tmp3 > 1)
            {
                if ((tmp3 & 1) == 0)
                {
                    Object5* result6 = (Object5*)BSTSingletonImplicit_QInstance();
                    void* value10 = (&result6->m130)[0];
                    (&apArg1->mc0)[0] = 0;
                    apArg1->m98 = value10;
                    return true;
                }
            }
            if (1 == tmp3)
            {
                Object5* result7 = (Object5*)BSTSingletonImplicit_QInstance();
                void* value12 = result7->m290;
                apArg1->mc0 = 0;
                apArg1->m98 = value12;
                return true;
            }
            Object5* result8 = (Object5*)BSTSingletonImplicit_QInstance();
            void* value14 = (&result8->m130)[0];
            Object5* result9 = (Object5*)BSTSingletonImplicit_QInstance();
            void* value16 = result9->m290;
            apArg1->mc0 = value14;
            (&apArg1->m98)[0] = value16;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140d23f40

// @f4 0x140d24070
// EnhanceWeaponEffect::Start   enhanceweaponeffect.cpp:81
namespace f4m_140d24080 {
void ActiveEffect_Dispel(void*, bool);
void ValueModifierEffect_Start(void*);
uint8_t EnhanceWeaponEffect_SetWeaponEnchantment(void*);

void EnhanceWeaponEffect_Start(void* object)
{
    if (EnhanceWeaponEffect_SetWeaponEnchantment(object) == 0) {
        ActiveEffect_Dispel(object, true);
        return;
    }
    ValueModifierEffect_Start(object);
}
}   // namespace f4m_140d24080

// @f4 0x142a9edc0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a9edd0 {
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
}   // namespace f4m_142a9edd0

// @f4 0x142a9edf0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a9ee00 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a9ee00

// @f4 0x142a9ee00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9ee10 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9ee10

// @f4 0x142a9ee10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9ee20 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9ee20

// @f4 0x142a9ee20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a9ee30 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a9ee30

// @f4 0x142a9ee30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a9ee40 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a9ee40

// @f4 0x142a9ee40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a9ee50 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a9ee50

// @f4 0x142a9ee60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a9ee70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a9ee70

// @f4 0x142a9ee80
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9ee90 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9ee90

// @f4 0x142a9ee90
// `anonymous namespace'::`dynamic initializer for 'enhanceWeaponRegistrar''   enhanceweaponeffect.cpp:369
namespace f4m_142a9eea0 {
extern unsigned char DAT_145a73ca4[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), void (*)(), void (*)());
void CheckEnhanceWeaponTarget_f();
void EnhanceWeaponEffect_CheckCast();
void EnhanceWeaponEffect_Instantiate();

void init_enhanceWeaponRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a73ca4, 39, EnhanceWeaponEffect_Instantiate, EnhanceWeaponEffect_CheckCast, CheckEnhanceWeaponTarget_f);
}
}   // namespace f4m_142a9eea0

// @f4 0x142a9eed0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a9eee0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a9eee0

// @f4 0x142a9eef0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a9ef00 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a9ef00

// @f4 0x142a9ef10
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a9ef20 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a9ef20

// @f4 0x142a9ef30
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a9ef40 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a9ef40

// @f4 0x142a9ef50
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a9ef60 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a9ef60

// @f4 0x142a9ef70
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a9ef80 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a73cc4;
extern float DAT_145a73cc8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a73cc4 = fBS2HkScaleSC_f;
	DAT_145a73cc8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a9ef80

// @f4 0x142a9efa0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a9efb0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a73cb4;
extern float DAT_145a73cb8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a73cb4 = fHk2BSScaleSC;
	DAT_145a73cb8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a9efb0

// @f4 0x142bd9500
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd9510 {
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
void DestroyNiPtrArray_142bd9510() {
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
}   // namespace f4m_142bd9510

// @f4 0x142bd9560
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd9570 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd9570

// @f4 0x142bd9570
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd9580 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd9580

// @f4 0x142bd9580
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd9590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd9590

// @f4 0x142bd9590
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd95a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd95a0
