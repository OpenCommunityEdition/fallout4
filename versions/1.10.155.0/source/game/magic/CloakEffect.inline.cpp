// The inline functions and templates of headers that the original's compiler wrote out for CloakEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActiveEffect;

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magictarget.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/tesforms/objects/tesobject.h"

template BSScrapArray<NiPointer<Actor>>::BSScrapArray(unsigned int);
template BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::~BSTArray();
template NiPointer<Actor> & BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::operator[](unsigned int);
template void BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::InitialReserve(unsigned int);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, Actor * a0, MagicSystem::CastingSource a1, MagicItem * a2, EffectItem * a3, TESBoundObject * a4, MagicTarget::ResultsCollector * a5) { ::new (p) MagicTarget::AddTargetData(a0, a1, a2, a3, a4, a5); }
#pragma inline_depth()
