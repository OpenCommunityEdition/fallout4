#include "bscore/bstset.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgscompoundsounddef.h"
#include "shared/tesforms/gameplay/bgscompoundsounddef.local.h"
#include "shared/tesforms/gameplay/bgssounddescriptor.h"

namespace {

ResolveDescriptorFormsFunctor::ResolveDescriptorFormsFunctor(TESForm *apOwner) : pOwner(apOwner) {}

AudibilityTestFunctor::AudibilityTestFunctor(float afDistance) : fDistance(afDistance), bAudible(false) {}

bool AudibilityTestFunctor::QAudible() const {
    return bAudible;
}

MaxAudibleDistanceFunctor::MaxAudibleDistanceFunctor() : fMaxDistance(0.0f) {}

float MaxAudibleDistanceFunctor::QMaxDistance() const {
    return fMaxDistance;
}

HasChildFormFunctor::HasChildFormFunctor(const TESForm *apFormToCheckFor, unsigned int auiRecurseLimit) :
                                         pFormToCheckFor(apFormToCheckFor), uiRecurseLimit(auiRecurseLimit), bFound(false) {}

bool HasChildFormFunctor::QHasChildForm() const {
    return bFound;
}

}  // namespace

BGSCompoundSoundDef::BGSCompoundSoundDef() {}

BGSCompoundSoundDef::~BGSCompoundSoundDef() {}

bool BGSCompoundSoundDef::DoGetMultiResolves() const {
    return true;
}
