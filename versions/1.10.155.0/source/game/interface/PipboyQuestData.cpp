#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboyquestdata.h"
#include "game/interface/pipboyquestdata.local.h"
#include "game/interface/pipboythrottlemanager.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsinstancedquestobjective.h"
#include "shared/tesforms/character/bgsquestobjective.h"
#include "shared/tesforms/character/tesquest.h"

namespace PlayerCharacterQuestEvent { void UnregisterSink(BSTEventSink<Event> *); }
namespace TESQuestEvent { void UnregisterSink(BSTEventSink<Event> *); }

const BSFixedString PipboyQuestData::TextKeySC("text");
const BSFixedString PipboyQuestData::SWFFileKeySC("SWFFile");
const BSFixedString PipboyQuestData::FormIDKeySC("formID");
const BSFixedString PipboyQuestData::InstanceKeySC("instance");
const BSFixedString PipboyQuestData::ActiveKeySC("active");
const BSFixedString PipboyQuestData::EnableKeySC("enabled");
const BSFixedString PipboyQuestData::CompleteKeySC("completed");
const BSFixedString PipboyQuestData::TypeKeySC("type");
const BSFixedString PipboyQuestData::ObjectiveArrayKeySC("objectives");
const BSFixedString PipboyQuestData::TargetIDKeySC("questTargetID");
const BSFixedString PipboyQuestData::SortValKeySC("sortval");
const BSFixedString PipboyQuestData::DescriptionKeySC("desc");
const BSFixedString PipboyQuestData::FailedKeySC("failed");
const BSFixedString PipboyQuestData::ObjectiveOrKeySC("or");

namespace nsQuestMenuUtils {

GetQuestTargetInfoFunctor::GetQuestTargetInfoFunctor(QuestTargetArray &arActiveTargets) : rActiveTargets(arActiveTargets), bFound(false),
                                                     iFormId(0) {}

bool GetQuestTargetInfoFunctor::HasFoundFormId() {
    return bFound;
}

int GetQuestTargetInfoFunctor::GetFormID() {
    return iFormId;
}

}  // namespace nsQuestMenuUtils

PipboyQuestData::PipboyQuestData(PipboyThrottleManager &arThrottleManager, PipboyArray &arQuestArray) : PipboyDataGroup(arThrottleManager,
                                 arQuestArray), uiSortIndex(0), rQuestArray(arQuestArray) {}

void PipboyQuestData::DoClearSink() {
    PlayerCharacterQuestEvent::UnregisterSink(this);
    TESQuestEvent::UnregisterSink(this);
}

PipboyObject *PipboyQuestData::CreateQuest(const BGSInstancedQuestObjective *apQuestObjective) {
    PipboyObject *pquest = nullptr;
    if (IsMiscQuest(apQuestObjective->QOwner()))
        pquest = GenerateMiscQuest();
    else
        pquest = GenerateStandardQuest(apQuestObjective);
    return pquest;
}

TESQuest *PipboyQuestData::GetQuestFromInfo(unsigned int auiFormID) {
    TESForm *pFormByNumericID = TESForm::GetFormByNumericID(auiFormID);
    if (pFormByNumericID && pFormByNumericID->GetFormTypeAsChar() == 80)
        return static_cast<TESQuest *>(pFormByNumericID);
    return 0;
}

bool PipboyQuestData::IsMiscQuest(const TESQuest *apQuest) {
    return apQuest && apQuest->QQuestType() == QTYPE_MISCELLANEOUS;
}

bool PipboyQuestData::IsMiscObjective(const BGSInstancedQuestObjective *apObjective) {
    return apObjective && IsMiscQuest(apObjective->QOwner());
}
