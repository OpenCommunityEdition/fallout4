// The inline functions and templates of headers that the original's compiler wrote out for SummonCreatureEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) CheckLineOfSightFilterMisc;
class __declspec(dllexport) ActiveEffect;
class __declspec(dllexport) SummonCreatureEffect;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/magic/activeeffect.h"
#include "game/magic/summoncreatureeffect.h"
#include "game/magic/summoncreatureeffect.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tempeffects/bstempeffect.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template BSPathingAvoidNode && std::move<BSPathingAvoidNode &>(BSPathingAvoidNode &);
template ConcreteTempEffectFactory<SummonPlacementEffect, 11>::ConcreteTempEffectFactory();
template NiPointer<SummonPlacementEffect>::NiPointer();
template ConcreteTempEffectFactory<SummonPlacementEffect, 11>::~ConcreteTempEffectFactory();
template NiPointer<SummonPlacementEffect>::~NiPointer();
template NiPointer<SummonPlacementEffect> & NiPointer<SummonPlacementEffect>::operator=(SummonPlacementEffect *);
template bool NiPointer<SummonPlacementEffect>::operator!=(SummonPlacementEffect *) const;
template struct EmitConversion<NiPointer<SummonPlacementEffect>, SummonPlacementEffect *>;
template SummonPlacementEffect * NiPointer<SummonPlacementEffect>::operator->() const;
template SummonPlacementEffect * NiPointer<SummonPlacementEffect>::Acquire(SummonPlacementEffect *);
template BSTempEffect * ConcreteTempEffectFactory<SummonPlacementEffect, 11>::Create();
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (SummonCreatureEffect::*)() const, &SummonCreatureEffect::QSummonedCreature>;
template void NiPointer<SummonPlacementEffect>::Release(SummonPlacementEffect *);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(BSPathing::CheckLineOfSightFilter *p) { p->BSPathing::CheckLineOfSightFilter::~CheckLineOfSightFilter(); }
#pragma inline_depth()
