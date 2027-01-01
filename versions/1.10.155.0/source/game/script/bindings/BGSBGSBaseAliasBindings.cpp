#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesquest.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSBGSBaseAliasBindings.cpp"
namespace GameScript { namespace { void mem_Alias_StartObjectProfiling(BSScript::IVirtualMachine *, unsigned int, BGSBaseAlias *); }}
namespace GameScript { namespace { void mem_Alias_StopObjectProfiling(BSScript::IVirtualMachine *, unsigned int, BGSBaseAlias *); }}

namespace GameScript {

void BindBGSBaseAliasTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSBaseAlias::uiTypeID, "Alias");
}

void BindBGSBaseAliasToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 70);

    BIND_INLINE_MEM_0(BGSBaseAlias, Alias, GetOwningQuest, TESQuest *, return apSelf->QOwningQuest());
    apVM->SetCallableFromTasklets("Alias", "GetOwningQuest", true);
    BIND_MEM(0, BGSBaseAlias, Alias, StartObjectProfiling, void);
    apVM->SetCallableFromTasklets("Alias", "StartObjectProfiling", true);
    BIND_MEM(0, BGSBaseAlias, Alias, StopObjectProfiling, void);
    apVM->SetCallableFromTasklets("Alias", "StopObjectProfiling", true);
}

}  // namespace GameScript
