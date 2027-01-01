#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/tesforms/character/testopic.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSTESTopicBindings.cpp"
namespace GameScript { namespace { void mem_Topic_Add(BSScript::IVirtualMachine *, unsigned int, TESTopic *); }}

namespace GameScript {

void BindTESTopicTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESTopic::uiTypeID, "Topic");
}

void BindTESTopicToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 43);

    BIND_MEM(0, TESTopic, Topic, Add, void);
}

}  // namespace GameScript
