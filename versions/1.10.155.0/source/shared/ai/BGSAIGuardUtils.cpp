#include "bscore/bscoretypes.h"
#include "game/ai/actor.h"
#include "shared/ai/bgsaiguardutils.h"
#include "shared/formcomponents/tesform.h"

namespace GuardUtils { bool CheckSuspicionsVsForm(TESForm *apForm, Actor &arActor); }

namespace GuardUtils {

CheckSuspicionsVsFormList::CheckSuspicionsVsFormList(Actor &arActor) : rActor(arActor), bSuspicious(false) {}

}  // namespace GuardUtils

BSContainer::ForEachResult GuardUtils::CheckSuspicionsVsFormList::operator()(TESForm *apForm) {
    if (GuardUtils::CheckSuspicionsVsForm(apForm, rActor)) {
        bSuspicious = true;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
