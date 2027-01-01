#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1413f3650
// GameScript::`anonymous namespace'::mem_LeveledSpell_AddForm   bgsteslevspellbindings.cpp:28
namespace f4m_1413f3660 {
namespace BSScript
{
struct IVirtualMachine;
}

struct TESForm
{
    char pad00[0x1a];
    uint8_t cFormType;
};

struct TESLeveledList
{
    virtual void Slot00();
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
    virtual bool AcceptsFormType(uint8_t formType);
};

struct TESLevSpell
{
    char pad00[0x68];
    TESLeveledList leveledList;
};

namespace BSScript
{
struct ICachedErrorMessage
{
    void* vtable;
    const char* message;
    BSFixedString name;
};
}

extern "C" void TESLeveledList_AddScriptAddedLeveledObject(TESLeveledList* list, TESLevSpell* spell, uint16_t level, int flag, TESForm* form);
extern "C" void GameScript_LogFormError(const TESForm* form, const char* message, BSScript::IVirtualMachine* vm, unsigned int stackId, int severity);
extern "C" void BSFixedString_ctor(BSFixedString* str);
extern "C" void BSFixedString_dtor(BSFixedString* str);
extern "C" void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage* message);
extern "C" void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage* message);

extern char DAT_142d8dce0;
extern char DAT_142da53a8;
extern char DAT_142da5718;

namespace GameScript
{
namespace
{
// src: PC_PDB_2019 0x1413f3660
void mem_LeveledSpell_AddForm(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESLevSpell* apSelf, TESForm* arg1, unsigned int arg2)
{
    if (arg1 != nullptr) {
        if (apSelf->leveledList.AcceptsFormType(arg1->cFormType)) {
            TESLeveledList_AddScriptAddedLeveledObject(&apSelf->leveledList, apSelf, static_cast<uint16_t>(arg2), 1, arg1);
        } else {
            GameScript_LogFormError(arg1, &DAT_142da5718, apVM, auiStackID, 2);
        }
    } else {
        BSScript::ICachedErrorMessage errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vtable = &DAT_142d8dce0;
        errorMessage.message = &DAT_142da53a8;
        BSFixedString_ctor(&errorMessage.name);
        void** vtable = *reinterpret_cast<void***>(apVM);
        reinterpret_cast<void (__fastcall *)(BSScript::IVirtualMachine*, BSScript::ICachedErrorMessage*, unsigned int, unsigned int)>(vtable[0x1e0 / 8])(apVM, &errorMessage, auiStackID, 2);
        BSFixedString_dtor(&errorMessage.name);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
}
}
}
}   // namespace f4m_1413f3660
