#include "bscore/bsstring.h"
#include "bssystem/bsfixedstring.h"
#include "shared/ai/bgspackagedatatopic.h"
#include "shared/ai/ipackagedata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgstopicsubtypeunion.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BSFixedString BGSPackageDataTopic::Type;

void BGSPackageDataTopic::Copy(const IPackageData *apSource) {
    const BGSPackageDataTopic *pPackageDataTopic = dynamic_cast<const BGSPackageDataTopic *>(apSource);
    if (pPackageDataTopic)
        Data.Copy(&pPackageDataTopic->Data);
}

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
