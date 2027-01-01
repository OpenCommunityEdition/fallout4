#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "game/interface/pipboymanager.h"
#include "shared/tesforms/objects/bgsterminal.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSBGSTerminalBindings.cpp"
namespace GameScript { namespace { void mem_Terminal_ShowOnPipboy(BSScript::IVirtualMachine *, unsigned int, BGSTerminal *); }}

namespace GameScript { namespace {

void mem_Terminal_ShowOnPipboy(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSTerminal *apSelf) {
    PipboyManager::QInstance().PlayPipboyOpenTerminalAnim(apSelf);
}

}}  // namespace GameScript

namespace GameScript {

void BindBGSTerminalTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSTerminal::uiTypeID, "Terminal");
}

void BindBGSTerminalToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 46);

    BIND_MEM(0, BGSTerminal, Terminal, ShowOnPipboy, void);
}

}  // namespace GameScript
