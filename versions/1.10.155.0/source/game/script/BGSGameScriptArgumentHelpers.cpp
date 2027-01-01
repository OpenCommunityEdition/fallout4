#include "bscore/bsscraparray.h"
#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptvariable.h"
#include "game/ai/actor.h"
#include "game/script/bgsgamescriptargumenthelpers.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "Script\\BGSGameScriptArgumentHelpers.cpp"

namespace GameScript {

SingleObjectRefrHandleArgument::SingleObjectRefrHandleArgument(const NiPointer<TESObjectREFR> &apArg, BSScript::IVirtualMachine &arVM)
    : pArg(apArg), rVM(arVM) {}

SingleObjectRefrHandleArgument::SingleObjectRefrHandleArgument(const SingleObjectRefrHandleArgument &aOther)
    : pArg(aOther.pArg), rVM(aOther.rVM) {}

bool SingleObjectRefrHandleArgument::operator()(BSScrapArray<BSScript::Variable> &arArgs) const {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 40);
    arArgs.SetSize(1);
    arArgs[0] = BSScript::TypeTraits<const TESObjectREFR *>::CreateVarFromValue(pArg, rVM);
    return true;
}

SingleActorArgument::SingleActorArgument(const NiPointer<TESObjectREFR> &apArg, BSScript::IVirtualMachine &arVM)
    : pArg(apArg), rVM(arVM) {}

SingleActorArgument::SingleActorArgument(const SingleActorArgument &aOther) : pArg(aOther.pArg), rVM(aOther.rVM) {}

bool SingleActorArgument::operator()(BSScrapArray<BSScript::Variable> &arArgs) const {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 70);
    arArgs.SetSize(1);
    if (pArg && pArg->IsActor()) {
        const Actor *const pActor = static_cast<const Actor *>(static_cast<TESObjectREFR *>(pArg));
        arArgs[0] = BSScript::TypeTraits<const Actor *>::CreateVarFromValue(pActor, rVM);
    } else {
        arArgs[0] = BSScript::Variable::QNoneValue();
    }
    return true;
}

}  // namespace GameScript
