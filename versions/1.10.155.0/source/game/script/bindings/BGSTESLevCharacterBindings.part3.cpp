#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <new>

// @f4 0x1413f2220
// GameScript::`anonymous namespace'::mem_LeveledActor_AddForm   bgsteslevcharacterbindings.cpp:27
namespace f4m_1413f2230 {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct LeveledList {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual bool AcceptsFormType(unsigned char formType) { return false; }
};

struct TESLevCharacter {
    unsigned char field_00[0x68];
    LeveledList leveledList;
};

struct TESForm {
    unsigned char field_00[0x1a];
    unsigned char formType;
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

void TESLeveledList_AddScriptAddedLeveledObject(LeveledList* list, TESLevCharacter* leveledActor, uint16_t level, int flag, TESForm* form);
void GameScript_LogFormError(TESForm* form, const char* message, VirtualMachine* vm, unsigned int stackId, int severity);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);
extern char DAT_142d8dce0;

// Papyrus native: adds a form to a leveled actor at the given level.
void GameScript_mem_LeveledActor_AddForm(VirtualMachine* vm, unsigned int stackId, TESLevCharacter* leveledActor, TESForm* form, uint16_t level)
{
    if (form != 0) {
        if (leveledActor->leveledList.AcceptsFormType(form->formType)) {
            TESLeveledList_AddScriptAddedLeveledObject(&leveledActor->leveledList, leveledActor, level, 1, form);
        } else {
            GameScript_LogFormError(form, "Cannot add invalid form to leveled actor", vm, stackId, 2);
        }
    } else {
        CachedErrorMessageImpl errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vtable = &DAT_142d8dce0;
        errorMessage.message = "Cannot add form None to leveled list";
        BSFixedString_ctor(&errorMessage.name);
        vm->LogError(&errorMessage, stackId, 2);
        BSFixedString_dtor(&errorMessage.name);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
}
}   // namespace f4m_1413f2230
