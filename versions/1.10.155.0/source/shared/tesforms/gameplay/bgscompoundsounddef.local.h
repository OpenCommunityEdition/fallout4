#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstset.h"

class BGSSoundDescriptorForm;
class TESForm;
template <class T> struct BSTScatterTableDefaultHashPolicy;

namespace `anonymous-namespace' {

class ResolveDescriptorFormsFunctor {
    ResolveDescriptorFormsFunctor(const `anonymous-namespace'::ResolveDescriptorFormsFunctor &);
public:
    ResolveDescriptorFormsFunctor(TESForm *);
    void SwapResults(BSTSet<BGSSoundDescriptorForm *, BSTScatterTableDefaultHashPolicy> &);
    BSContainer::ForEachResult operator()(BGSSoundDescriptorForm *);
private:
    `anonymous-namespace'::ResolveDescriptorFormsFunctor & operator=(const `anonymous-namespace'::ResolveDescriptorFormsFunctor &);
    TESForm * pOwner;  // 0x0
    BSTSet<BGSSoundDescriptorForm *, BSTScatterTableDefaultHashPolicy> kResolvedForms;  // 0x8
};

class AudibilityTestFunctor {
    AudibilityTestFunctor(const `anonymous-namespace'::AudibilityTestFunctor &);
public:
    AudibilityTestFunctor(float);
    bool QAudible() const;
    BSContainer::ForEachResult operator()(const BGSSoundDescriptorForm *);
private:
    `anonymous-namespace'::AudibilityTestFunctor & operator=(const `anonymous-namespace'::AudibilityTestFunctor &);
    float fDistance;  // 0x0
    bool bAudible;  // 0x4
};

class MaxAudibleDistanceFunctor {
    MaxAudibleDistanceFunctor(const `anonymous-namespace'::MaxAudibleDistanceFunctor &);
public:
    MaxAudibleDistanceFunctor();
    float QMaxDistance() const;
    BSContainer::ForEachResult operator()(const BGSSoundDescriptorForm *);
private:
    `anonymous-namespace'::MaxAudibleDistanceFunctor & operator=(const `anonymous-namespace'::MaxAudibleDistanceFunctor &);
    float fMaxDistance;  // 0x0
};

class HasChildFormFunctor {
    HasChildFormFunctor(const `anonymous-namespace'::HasChildFormFunctor &);
public:
    HasChildFormFunctor(const TESForm *, unsigned int);
    bool QHasChildForm() const;
    BSContainer::ForEachResult operator()(const BGSSoundDescriptorForm *);
private:
    `anonymous-namespace'::HasChildFormFunctor & operator=(const `anonymous-namespace'::HasChildFormFunctor &);
    const TESForm * pFormToCheckFor;  // 0x0
    const unsigned int uiRecurseLimit;  // 0x8
    bool bFound;  // 0xc
};

}  // namespace `anonymous-namespace'
