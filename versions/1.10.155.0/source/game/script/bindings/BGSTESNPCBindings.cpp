#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "game/ai/actor.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesclass.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/bgsoutfit.h"

namespace GameScript { void LogFormError(const TESForm *, const char *, BSScript::IVirtualMachine *, unsigned int, BSScript::ErrorLogger::Severity); }
extern TES *tes;
#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSTESNPCBindings.cpp"
namespace GameScript { namespace { int mem_ActorBase_GetDeadCount(BSScript::IVirtualMachine *, unsigned int, TESNPC *); }}
namespace GameScript { namespace { Actor *mem_ActorBase_GetUniqueActor(BSScript::IVirtualMachine *, unsigned int, TESNPC *); }}

namespace GameScript { namespace {

int mem_ActorBase_GetDeadCount(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESNPC *apSelf) {
    return tes->GetDeadCount(apSelf);
}

Actor *mem_ActorBase_GetUniqueActor(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESNPC *apSelf) {
    if (apSelf->QUnique())
        return TESNPC::GetUniqueActor(apSelf);
    LogFormError(apSelf, "Cannot GetUniqueActor for an NPC not flagged as Unique", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return 0;
}

void mem_ActorBase_SetOutfit(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESNPC *apSelf, BGSOutfit *arg1, bool arg2) {
    if (arg1) {
        if (arg2)
            apSelf->SetSleepOutfit(arg1);
        else
            apSelf->SetDefaultOutfit(arg1);
    } else {
        LogFormError(apSelf, "Cannot set sleep or default outfit to None", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

}}  // namespace GameScript

namespace GameScript {

void BindTESNPCTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESNPC::uiTypeID, "ActorBase");
}

void BindTESNPCToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 91);

    BIND_INLINE_MEM_0(TESNPC, ActorBase, GetClass, TESClass *, return apSelf->GetClass());
    BIND_MEM(0, TESNPC, ActorBase, GetDeadCount, int);
    BIND_INLINE_MEM_0(TESNPC, ActorBase, GetGiftFilter, BGSListForm *, return apSelf->QGiftFilter());
    BIND_INLINE_MEM_0(TESNPC, ActorBase, GetRace, TESRace *, return apSelf->GetRace());
    BIND_INLINE_MEM_0(TESNPC, ActorBase, GetLevel, unsigned int, return apSelf->GetLevel());
    BIND_INLINE_MEM_0(TESNPC, ActorBase, GetLevelExact, unsigned int, return apSelf->GetLevelExact());
    apVM->SetCallableFromTasklets("ActorBase", "GetLevelExact", true);
    BIND_INLINE_MEM_0(TESNPC, ActorBase, GetSex, int, return apSelf->GetSex());
    BIND_MEM(0, TESNPC, ActorBase, GetUniqueActor, Actor *);
    BIND_INLINE_MEM_0(TESNPC, ActorBase, IsEssential, bool, return apSelf->GetEssential());
    BIND_INLINE_MEM_0(TESNPC, ActorBase, IsInvulnerable, bool, return apSelf->GetInvulnerable());
    BIND_INLINE_MEM_0(TESNPC, ActorBase, IsProtected, bool, return apSelf->GetProtected());
    BIND_INLINE_MEM_0(TESNPC, ActorBase, IsUnique, bool, return apSelf->QUnique());
    BIND_INLINE_MEM_1(TESNPC, ActorBase, SetEssential, void, bool, apSelf->SetEssential(arg1));
    BIND_INLINE_MEM_1(TESNPC, ActorBase, SetInvulnerable, void, bool, apSelf->SetInvulnerable(arg1));
    BIND_INLINE_MEM_1(TESNPC, ActorBase, SetProtected, void, bool, apSelf->SetProtected(arg1));
    BIND_MEM(2, TESNPC, ActorBase, SetOutfit, void, BGSOutfit *, bool);
}

}  // namespace GameScript
