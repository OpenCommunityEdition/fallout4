#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/helpmessagemanager.h"
#include "game/interface/uimessagedata.h"
#include "game/script/bindings/bgsbgsmessagebindings.local.h"
#include "shared/misc/message.h"
#include "shared/tesforms/gameplay/bgsmessage.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSBGSMessageBindings.cpp"
namespace GameScript { namespace { bool latentMem_Message_Show(BSScript::IVirtualMachine *, unsigned int, BGSMessage *, float, float, float, float, float, float, float, float, float); }}

namespace GameScript { namespace {

ScriptMessageBoxCallback::ScriptMessageBoxCallback(unsigned int auiStackID, BSScript::IVirtualMachine *apVM) : uiStackID(auiStackID),
                                                   pVM(apVM) {}

void mem_Message_ShowAsHelpMessage(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSMessage *apSelf, const BSFixedString &arg1,
                                   float arg2, float arg3, int arg4, const BSFixedString &arg5, int arg6) {
    HelpMessageManager::QInstance().AddHelpMessage(apSelf, arg1, arg2, arg3, arg4, arg5, arg6);
}

void mem_Message_UnshowAsHelpMessage(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSMessage *apSelf) {
    HelpMessageManager::QInstance().DeactivateHelpMessage(apSelf);
}

}}  // namespace GameScript

namespace GameScript {

void BindBGSMessageTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSMessage::uiTypeID, "Message");
}

void BindBGSMessageToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 158);

    BIND_LATENT_MEM(9, BGSMessage, Message, Show, int, float, float, float, float, float, float, float, float, float);
    BIND_MEM(6, BGSMessage, Message, ShowAsHelpMessage, void, const BSFixedString &, float, float, int, const BSFixedString &, int);
    BIND_MEM(0, BGSMessage, Message, UnshowAsHelpMessage, void);
    BIND_INLINE_STATIC_0(Message, ClearHelpMessages, void, HelpMessageManager::QInstance().ClearHelpMessages());
    BIND_INLINE_STATIC_1(Message, ResetHelpMessage, void, const BSFixedString &, HelpMessageManager::QInstance().ResetHelpMessage(arg1));
}

}  // namespace GameScript
