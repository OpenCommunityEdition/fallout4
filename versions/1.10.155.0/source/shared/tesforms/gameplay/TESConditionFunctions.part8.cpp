#include "f4_common.h"
#include <intrin.h>
#include <cstring>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include <stdint.h>
#include "Actor.h"
#include "BSTArray.h"
#include <type_traits>
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include <math.h>
#include <emmintrin.h>
#include <stdlib.h>
#include "BSHandleRefObject.h"
#include <new>
#include <cstdint>
#include <windows.h>

// @f4 0x1404c88c0
// Script::SameFactionAsPCConditionFunction   tesconditionfunctions.cpp:1181
namespace f4m_1404c88d0 {
extern void* pPlayer;
void Script_SameFactionConditionFunction(void*, void*, int);

void Script_SameFactionAsPCConditionFunction(void* apArg1)
{
    Script_SameFactionConditionFunction(apArg1, pPlayer, 0);
}
}   // namespace f4m_1404c88d0

// @f4 0x1404c88e0
// Script::SameRaceAsPCConditionFunction   tesconditionfunctions.cpp:1198
namespace f4m_1404c88f0 {
extern void* pPlayer;
void Script_SameRaceConditionFunction(void*, void*, int);

void Script_SameRaceAsPCConditionFunction(void* apArg1)
{
    Script_SameRaceConditionFunction(apArg1, pPlayer, 0);
}
}   // namespace f4m_1404c88f0

// @f4 0x1404c8900
// Script::SameSexAsPCConditionFunction   tesconditionfunctions.cpp:1215
namespace f4m_1404c8910 {
extern void* pPlayer;
void Script_SameSexConditionFunction(void*, void*, int);

void Script_SameSexAsPCConditionFunction(void* apArg1)
{
    Script_SameSexConditionFunction(apArg1, pPlayer, 0);
}
}   // namespace f4m_1404c8910

// @f4 0x1404c9880
// Script::GetVMScriptVariableConditionFunction   tesconditionfunctions.cpp:1979
namespace f4m_1404c9890 {
uint64_t FindPapyrusObjectOnRef_f(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint8_t Script_GetVMScriptVariableConditionFunction(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint32_t*>(arg4) = 0;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value2 == 0) {
        return 1;
    }
    if (arg2 == 0) {
        return 1;
    }
    if (arg3 == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    FindPapyrusObjectOnRef_f(value2, value3, arg2, arg3, arg4);
    return 1;
}
}   // namespace f4m_1404c9890

// @f4 0x1404cdb60
// Script::GetDefaultOpenConditionFunction   tesconditionfunctions.cpp:4972
namespace f4m_1404cdb70 {
struct Object;
struct Arg3;

struct Object
{
	unsigned __int64 u0;
};

struct Arg3
{
	unsigned int u0;
};

unsigned char TESObjectREFR_GetAction(unsigned __int64, unsigned int);

unsigned char Script_GetDefaultOpenConditionFunction(Object* apThis, void*, void*, Arg3* apArg3)
{
	if (!apThis->u0)
	{
	return 0;
	}
	apArg3->u0 = 0;
	unsigned char r0 = TESObjectREFR_GetAction(apThis->u0, 8);
	unsigned __int64 v0 = r0;
	if ((unsigned char)v0)
	{
	apArg3->u0 = 0x3f800000;
	}
	return 1;
}
}   // namespace f4m_1404cdb70

// @f4 0x1404cfcb0
// Script::GetLastPlayerActionConditionFunction   tesconditionfunctions.cpp:5944
namespace f4m_1404cfcc0 {
// The global settings object.  src: reasoned name
extern "C" void* pPlayer;

// Reads the current level.  src: reasoned name
extern "C" int PlayerCharacter_GetRecentAction(void* aSettings);

// Converts the current level to a float.
// src: reasoned name
bool Script_GetLastPlayerActionConditionFunction(void* a1, void* a2, void* a3, float* out)
{
    *out = 0.0f;
    int level = PlayerCharacter_GetRecentAction(pPlayer);
    *out = (float)level;
    return true;
}
}   // namespace f4m_1404cfcc0

// @f4 0x1404d2f90
// Script::GetEventDataConditionFunction   tesconditionfunctions.cpp:8781
namespace f4m_1404d2fa0 {
// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: the story manager event a condition runs for
class StoryEventData {
public:
    uint32_t BGSStoryEventScriptFunctions_GetEventData(uint32_t function, uint32_t member, void* data);  // the value of an event data member
};

extern __declspec(thread) StoryEventData* Script_pScopeEvent;   // the event the running condition belongs to

void TESParameters_SplitParameter(void* param, uint16_t& function, uint16_t& member);   // unpacks an event data parameter

// src: string in the executable (console command table: GetEventData, condition function)
bool Cmd_GetEventData_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    uint16_t function = 0;
    uint16_t member = 0;
    TESParameters_SplitParameter(param1, function, member);
    result = (float)Script_pScopeEvent->BGSStoryEventScriptFunctions_GetEventData(function, member, param2);
    return true;
}
}   // namespace f4m_1404d2fa0

// @f4 0x1404d6a30
// Script::EPMagic_SpellHasSkillConditionFunction   tesconditionfunctions.cpp:11293
namespace f4m_1404d6a40 {
// stand-in: EffectSetting (a magic effect)
struct EffectSetting {
    uint8_t pad00[0x80];
    void* m_skill;                      // 80: the actor value of the effect's skill
};

// stand-in: EffectItem (an effect of a magic item)
struct EffectItem {
    uint8_t pad00[0x10];
    EffectSetting* m_effectSetting;     // 10
};

// stand-in: TESForm (virtuals up to 0x180)
class TESForm {
public:
    virtual ~TESForm();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual bool vf180();               // 180: whether the form is a magic item

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: MagicItem
class MagicItem : public TESForm {
public:
    EffectItem* MagicItem_GetCostliestEffect(uint32_t type, bool checkConditions);   // the costliest effect of the item
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0xe0];
    TESForm* m_baseForm;                // e0
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: EPMagic_SpellHasSkill, condition function)
bool Cmd_EPMagic_SpellHasSkill_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef && params.m_actionRef->m_baseForm->vf180() && param1)
    {
        MagicItem* item = (MagicItem*)params.m_actionRef->m_baseForm;
        result = item->MagicItem_GetCostliestEffect(5, false)->m_effectSetting->m_skill == param1 ? 1.0f : 0.0f;
    }
    return true;
}
}   // namespace f4m_1404d6a40

// @f4 0x1404d8340
// Script::ObjectTemplateItemHasKeywordConditionFunction   tesconditionfunctions.cpp:12537
namespace f4m_1404d8350 {
uint64_t Template_Item_HasNameKeyword(uint64_t);

uint8_t Script_ObjectTemplateItemHasKeywordConditionFunction(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint32_t*>(arg4) = 0;
    if (!(arg2 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        if (!(value2 == 0)) {
            const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x34);
            if (!(value3 == 0)) {
                const uint64_t callResult1 = Template_Item_HasNameKeyword(value2);
                if (!(static_cast<uint8_t>(callResult1) == 0)) {
                    *reinterpret_cast<uint32_t*>(arg4) = 0x3f800000;
                    return 1;
                }
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1404d8350

// @f4 0x1404d8390
// Script::ObjectTemplateItemCheckNameConditionFunction   tesconditionfunctions.cpp:12559
namespace f4m_1404d83a0 {
extern "C" bool Template_Item_HasNameKeyword(void* self);

extern "C" bool Script_ObjectTemplateItemCheckNameConditionFunction(void* self, void* arg2, uint32_t arg3, uint32_t* out)
{
    *out = 0;
    if (arg2 != nullptr) {
        void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x30);
        if (p != nullptr) {
            if (Template_Item_HasNameKeyword(p)) {
                *out = 0x3F800000;
                return true;
            }
            return true;
        }
    }
    return true;
}
}   // namespace f4m_1404d83a0

// @f4 0x1404d83e0
// Script::ObjectTemplateItemGetLevelConditionFunction   tesconditionfunctions.cpp:12582
namespace f4m_1404d83f0 {
struct FUN_1404d83f0_Data
{
    uint8_t unk00[0x32];
    uint8_t level; // 0x32
};

// Reasoned: condition-style getter: the data's level (0x32 of 0x30) as a float, 0 without data.
struct FUN_1404d83f0_Object
{
    bool Script_ObjectTemplateItemGetLevelConditionFunction(void* a, void* b, float* result) const;

    uint8_t             unk00[0x30];
    FUN_1404d83f0_Data* data; // 0x30
};

bool FUN_1404d83f0_Object::Script_ObjectTemplateItemGetLevelConditionFunction(void* a, void* b, float* result) const
{
    *result = 0.0f;
    if (data)
        *result = (float)data->level;
    return true;
}
}   // namespace f4m_1404d83f0

// @f4 0x1404d8670
// Script::GetModdedItemHasKeywordConditionFunction   tesconditionfunctions.cpp:12719
namespace f4m_1404d8680 {
uint64_t ExamineMenu_ModdedItemHasKeyword(uint64_t);

uint8_t Script_GetModdedItemHasKeywordConditionFunction(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint32_t*>(arg4) = 0;
    if (!(arg2 == 0)) {
        const uint64_t callResult1 = ExamineMenu_ModdedItemHasKeyword(arg2);
        if (!(static_cast<uint8_t>(callResult1) == 0)) {
            *reinterpret_cast<uint32_t*>(arg4) = 0x3f800000;
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1404d8680

// @f4 0x1404da5b0
// Script::ClearCachedValues   tesconditionfunctions.cpp:5846
namespace f4m_1404da5c0 {
extern int fInFaction;
extern int fIsPlayableRace;
extern void* pFaction_f;
extern void* pInFactionRef;
extern void* pOPTidobj;
extern void* pOPTidref;
extern void* pOPTvoice;
extern void* pOPTvoiceref;
extern void* pIsPlayableRaceRef;

int Script_ClearCachedValues()
{
    pFaction_f = 0;
    pInFactionRef = 0;
    fInFaction = 0;
    pOPTidobj = 0;
    pOPTidref = 0;
    pOPTvoice = 0;
    pOPTvoiceref = 0;
    pIsPlayableRaceRef = 0;
    fIsPlayableRace = 0;
    return 0;
}
}   // namespace f4m_1404da5c0

// @f4 0x1404dd000
// `anonymous namespace'::FindAliasWithScript::FindAliasWithScript   tesconditionfunctions.cpp:241
namespace f4m_1404dd010 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
    unsigned char m18;
    uint8_t pad19[0x7];
    void* m20;
    int m28;
    unsigned char m2c;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object4
{
    Object5* m0;
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8;
};

extern unsigned char DAT_142c93850[];
void BSFixedString_ctor_3(void*, void*, Object2*, void*);

Object* FindAliasWithScript_ctor(Object* apArg1, void* apArg2, Object2* apArg3, void* apArg4, Object4* apArg5)
{
    apArg1->m8 = apArg2;
    (&apArg1->m0)[0] = &DAT_142c93850;
    apArg1->m10 = apArg3->m0;
    if (apArg3->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg3->m0->m8);
    }
    BSFixedString_ctor_3(&apArg1->m18, apArg4, apArg3, apArg4);
    apArg1->m20 = apArg5->m0;
    if (apArg5->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg5->m0->m8);
    }
    apArg1->m28 = 0;
    apArg1->m2c = 0;
    return apArg1;
}
}   // namespace f4m_1404dd010

// @f4 0x1404dd400
// `anonymous namespace'::FindAliasWithScript::~FindAliasWithScript
namespace f4m_1404dd410 {
struct FUN_1404dd410_RefObject {
    virtual void* Destroy(uint32_t flags);
    volatile long refCount;
};

struct FUN_1404dd410_Object {
    void** vtable;
    void* unused;
    FUN_1404dd410_RefObject* first;
    void* name;
    FUN_1404dd410_RefObject* second;
};

void BSFixedString_dtor(void* name);

extern void* DAT_142c51f78[];

// Destructor: releases the two reference-counted members and the name, then resets the vtable.
void FindAliasWithScript_dtor(FUN_1404dd410_Object* object)
{
    FUN_1404dd410_RefObject* second = object->second;
    if (second && _InterlockedDecrement(&second->refCount) == 0) {
        second->Destroy(1);
    }
    BSFixedString_dtor(&object->name);
    FUN_1404dd410_RefObject* first = object->first;
    if (first && _InterlockedDecrement(&first->refCount) == 0) {
        first->Destroy(1);
    }
    object->vtable = DAT_142c51f78;
}
}   // namespace f4m_1404dd410

// @f4 0x1404dd6f0
// `anonymous namespace'::CheckIfItemIsEquippedFunctor::operator()   tesconditionfunctions.cpp:1570
namespace f4m_1404dd700 {
class Arg1;
struct Object;

class Arg1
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
	virtual unsigned char V46();
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

unsigned char TESObjectREFR_WearingObject(unsigned __int64, Arg1*, unsigned int);

unsigned int CheckIfItemIsEquippedFunctor_op_call(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = apArg1->V46();
	if ((unsigned char)r0)
	{
	unsigned char r1 = TESObjectREFR_WearingObject(apThis->u8, apArg1, 0);
	unsigned __int64 v0 = r1;
	if ((unsigned char)v0)
	{
	apThis->u0 = 0x3f800000;
	return 0;
	}
	}
	return 1;
}
}   // namespace f4m_1404dd700

// @f4 0x1404dd970
// `anonymous namespace'::IsRefAtLocationFunctor::operator()   tesconditionfunctions.cpp:7705
namespace f4m_1404dd980 {
extern "C" bool BGSLocation_IsRefAtLocation(void* self, void* a, uint32_t b);

struct Obj_1404dd980 {
    uint64_t unk00;
    uint32_t unk08;
};

struct Arg_1404dd980 {
    uint8_t unk00[0x1A];
    uint8_t unk1A;
};

extern "C" uint32_t IsRefAtLocationFunctor_op_call(Obj_1404dd980* self, Arg_1404dd980* arg)
{
    if (arg->unk1A == 0x6B) {
        if (BGSLocation_IsRefAtLocation(arg, reinterpret_cast<void*>(self->unk00), 0)) {
            self->unk08 = 0x3F800000;
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1404dd980

// @f4 0x1404ddae0
// `anonymous namespace'::FindAliasWithScript::`scalar deleting destructor'
namespace f4m_1404ddaf0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object3* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c51f78[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* FindAliasWithScript_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m8) == 0)
        {
            value->vf0(1);
        }
    }
    BSFixedString_dtor(&apArg1->m18);
    if (apArg1->m10 != 0)
    {
        Object3* value4 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value4->vf0(1);
        }
    }
    apArg1->m0 = DAT_142c51f78;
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
}   // namespace f4m_1404ddaf0
