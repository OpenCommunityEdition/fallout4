#include "shared/ai/packageeventaction.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgstopicsubtypeunion.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/world/tesobjectrefr.h"

PackageEventAction::PackageEventAction() {
    pIdle = 0;
    eType = PEAT_BEGIN;
}

PackageEventAction::~PackageEventAction() {
    pIdle = 0;
    TopicSubtypeUnion.SetTopic(0);
}

TESTopicInfo *PackageEventAction::GetTopicInfo(TESObjectREFR *apSpeaker) const {
    void *stack_buffer_r9;
    return TopicSubtypeUnion.GetTopicInfo(apSpeaker, 0, *reinterpret_cast<bool *>(&stack_buffer_r9));
}

void PackageEventAction::SetIdle(TESIdleForm *apIdle) {
    pIdle = apIdle;
}

void PackageEventAction::Copy(PackageEventAction *apCopy) {
    pIdle = apCopy->pIdle;
    TopicSubtypeUnion.Copy(&apCopy->TopicSubtypeUnion);
    SetType(apCopy->eType);
}

bool PackageEventAction::Compare(PackageEventAction *apCompare) {
    if (pIdle != apCompare->pIdle)
        return 1 != 0;
    return static_cast<unsigned __int64>(TopicSubtypeUnion.Compare(&apCompare->TopicSubtypeUnion)) != 0;
}
