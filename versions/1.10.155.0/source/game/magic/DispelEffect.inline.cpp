// The inline functions and templates of headers that the original's compiler wrote out for DispelEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/magic/activeeffect.h"
#include "game/magic/dispeleffect.local.h"
#include "game/magic/magictarget.h"

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<DispelAppropriateEffectsVisitor>(DispelAppropriateEffectsVisitor &);
template void ActiveEffectList::ForEach<DispelAppropriateEffectsVisitor>(DispelAppropriateEffectsVisitor &);
template void MagicTarget::ForEachActiveEffect<DispelAppropriateEffectsVisitor>(DispelAppropriateEffectsVisitor &);
template BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(ActiveEffect *);
