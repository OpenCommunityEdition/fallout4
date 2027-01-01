#include "shared/ai/packageeventaction.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgstopicsubtypeunion.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#ifdef BETAVERSION
extern const char *sPackEventActionDebugNames[4];
#endif

PackageEventAction::PackageEventAction() {
    pIdle = 0;
    eType = PEAT_BEGIN;
}

PackageEventAction::~PackageEventAction() {
    pIdle = 0;
    TopicSubtypeUnion.SetTopic(0);
}

TESTopicInfo *PackageEventAction::GetTopicInfo(TESObjectREFR *apSpeaker) const {
    bool bResult;
    return TopicSubtypeUnion.GetTopicInfo(apSpeaker, 0, bResult);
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

#ifdef BETAVERSION
const char *PackageEventAction::GetDebugName() const {
    return sPackEventActionDebugNames[eType];
}
#endif
