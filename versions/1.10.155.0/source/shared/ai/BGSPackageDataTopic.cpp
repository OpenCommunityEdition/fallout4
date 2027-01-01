#include "bscore/bsstring.h"
#include "shared/ai/bgspackagedatatopic.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgstopicsubtypeunion.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/world/tesobjectrefr.h"

void BGSPackageDataTopic::InitItem(TESForm *apOwner) {
    Data.InitItem(apOwner);
}

void BGSPackageDataTopic::GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &arBuf, TESForm *) const {
    Data.GetDescription(arBuf);
}

TESTopicInfo *BGSPackageDataTopic::GetTopicInfo(TESObjectREFR *apSpeaker, TESObjectREFR *apTalkTarget,
    bool &arbDispositionFailureOut) const {
    return Data.GetTopicInfo(apSpeaker, apTalkTarget, arbDispositionFailureOut);
}
