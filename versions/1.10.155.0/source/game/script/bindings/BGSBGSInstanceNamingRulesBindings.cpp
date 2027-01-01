#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/tesforms/gameplay/bgsinstancenamingrules.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSBGSInstanceNamingRulesBindings.cpp"
namespace GameScript { namespace { void mem_InstanceNamingRules_MergeWith(BSScript::IVirtualMachine *, unsigned int, BGSInstanceNamingRules *, const BGSInstanceNamingRules *); }}

namespace GameScript {

void BindBGSInstanceNamingRulesTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSInstanceNamingRules::uiTypeID, "InstanceNamingRules");
}

void BindBGSInstanceNamingRulesToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 57);

    BIND_MEM(1, BGSInstanceNamingRules, InstanceNamingRules, MergeWith, void, const BGSInstanceNamingRules *);
}

}  // namespace GameScript
