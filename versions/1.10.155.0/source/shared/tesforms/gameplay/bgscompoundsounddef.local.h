#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstset.h"

class BGSSoundDescriptorForm;
class TESForm;

namespace {

class ResolveDescriptorFormsFunctor {
    ResolveDescriptorFormsFunctor(const ResolveDescriptorFormsFunctor &);
public:
    ResolveDescriptorFormsFunctor(TESForm *);
    void SwapResults(BSTSet<BGSSoundDescriptorForm *> &);
    BSContainer::ForEachResult operator()(BGSSoundDescriptorForm *);
private:
    ResolveDescriptorFormsFunctor &operator=(const ResolveDescriptorFormsFunctor &);
    TESForm *pOwner;
    BSTSet<BGSSoundDescriptorForm *> kResolvedForms;
};

class AudibilityTestFunctor {
    AudibilityTestFunctor(const AudibilityTestFunctor &);
public:
    AudibilityTestFunctor(float);
    bool QAudible() const;
    BSContainer::ForEachResult operator()(const BGSSoundDescriptorForm *);
private:
    AudibilityTestFunctor &operator=(const AudibilityTestFunctor &);
    float fDistance;
    bool bAudible;
};

class MaxAudibleDistanceFunctor {
    MaxAudibleDistanceFunctor(const MaxAudibleDistanceFunctor &);
public:
    MaxAudibleDistanceFunctor();
    float QMaxDistance() const;
    BSContainer::ForEachResult operator()(const BGSSoundDescriptorForm *);
private:
    MaxAudibleDistanceFunctor &operator=(const MaxAudibleDistanceFunctor &);
    float fMaxDistance;
};

class HasChildFormFunctor {
    HasChildFormFunctor(const HasChildFormFunctor &);
public:
    HasChildFormFunctor(const TESForm *, unsigned int);
    bool QHasChildForm() const;
    BSContainer::ForEachResult operator()(const BGSSoundDescriptorForm *);
private:
    HasChildFormFunctor &operator=(const HasChildFormFunctor &);
    const TESForm *pFormToCheckFor;
    const unsigned int uiRecurseLimit;
    bool bFound;
};

}
