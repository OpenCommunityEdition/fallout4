#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/objects/tesobjectmisc.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSTESObjectMISCBindings.cpp"
namespace GameScript { namespace { unsigned int mem_MiscObject_GetObjectComponentCount(BSScript::IVirtualMachine *, unsigned int, TESObjectMISC *, BGSComponent *); }}

namespace GameScript {

void BindTESObjectMISCTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESObjectMISC::uiTypeID, "MiscObject");
}

void BindTESObjectMISCToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 61);

    BIND_MEM(1, TESObjectMISC, MiscObject, GetObjectComponentCount, unsigned int, BGSComponent *);
}

}  // namespace GameScript
