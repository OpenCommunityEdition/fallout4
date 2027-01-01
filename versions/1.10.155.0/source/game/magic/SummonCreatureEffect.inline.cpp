// The inline functions and templates of headers that the original's compiler wrote out for SummonCreatureEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActiveEffect;
class __declspec(dllexport) SummonCreatureEffect;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/aiprocess.h"
#include "game/magic/activeeffect.h"
#include "game/magic/summoncreatureeffect.h"
#include "game/magic/summoncreatureeffect.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tempeffects/bstempeffect.h"

template BSPathingAvoidNode && std::move<BSPathingAvoidNode &>(BSPathingAvoidNode &);
template ConcreteTempEffectFactory<SummonPlacementEffect, 11>::ConcreteTempEffectFactory();
template NiPointer<SummonPlacementEffect>::NiPointer();
template ConcreteTempEffectFactory<SummonPlacementEffect, 11>::~ConcreteTempEffectFactory();
template NiPointer<SummonPlacementEffect>::~NiPointer();
template NiPointer<SummonPlacementEffect> & NiPointer<SummonPlacementEffect>::operator=(SummonPlacementEffect *);
template bool NiPointer<SummonPlacementEffect>::operator!=(SummonPlacementEffect *) const;
template SummonPlacementEffect * NiPointer<SummonPlacementEffect>::operator->() const;
template SummonPlacementEffect * NiPointer<SummonPlacementEffect>::Acquire(SummonPlacementEffect *);
template BSTempEffect * ConcreteTempEffectFactory<SummonPlacementEffect, 11>::Create();
template void NiPointer<SummonPlacementEffect>::Release(SummonPlacementEffect *);
