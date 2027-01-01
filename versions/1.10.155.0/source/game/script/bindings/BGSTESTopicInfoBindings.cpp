#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicinfo.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSTESTopicInfoBindings.cpp"

namespace GameScript { namespace {

TESQuest *mem_TopicInfo_GetOwningQuest(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESTopicInfo *apSelf) {
    if (apSelf->pParentTopic)
        return apSelf->pParentTopic->GetOwnerQuest();
    return 0;
}

}}  // namespace GameScript

namespace GameScript {

void BindTESTopicInfoTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESTopicInfo::uiTypeID, "TopicInfo");
}

void BindTESTopicInfoToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 49);

    BIND_MEM(0, TESTopicInfo, TopicInfo, GetOwningQuest, TESQuest *);
    BIND_INLINE_MEM_0(TESTopicInfo, TopicInfo, HasBeenSaid, bool, return apSelf->QHasPlayerHeardAlready());
}

}  // namespace GameScript
