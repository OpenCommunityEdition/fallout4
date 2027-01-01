#include "bscore/bstset.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgscompoundsounddef.local.h"

namespace {

ResolveDescriptorFormsFunctor::ResolveDescriptorFormsFunctor(TESForm *apOwner) : pOwner(apOwner) {}

AudibilityTestFunctor::AudibilityTestFunctor(float afDistance) : fDistance(afDistance), bAudible(false) {}

MaxAudibleDistanceFunctor::MaxAudibleDistanceFunctor() : fMaxDistance(0.0f) {}

HasChildFormFunctor::HasChildFormFunctor(const TESForm *apFormToCheckFor, unsigned int auiRecurseLimit) : pFormToCheckFor(apFormToCheckFor), uiRecurseLimit(auiRecurseLimit), bFound(false) {}

}  // namespace
