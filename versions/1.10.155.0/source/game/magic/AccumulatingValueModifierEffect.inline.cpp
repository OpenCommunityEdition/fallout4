// The inline functions and templates of headers that the original's compiler wrote out for AccumulatingValueModifierEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ValueModifierEffect;
class __declspec(dllexport) AccumulatingValueModifierEffect;
class __declspec(dllexport) ActiveEffect;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/magic/accumulatingvaluemodifiereffect.h"
#include "game/magic/accumulatingvaluemodifiereffect.local.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magictarget.h"
#include "game/magic/valuemodifiereffect.h"
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#endif

template BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(AccumulatingValueModifierEffect *);
template bool BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>::operator!=<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template void ActiveEffectList::ForEach<FindMaxMagnitudeVisitor>(FindMaxMagnitudeVisitor &);
template void ActiveEffectList::ForEach<FinishActiveEffectVisitor>(FinishActiveEffectVisitor &);
template void MagicTarget::ForEachActiveEffect<FindMaxMagnitudeVisitor>(FindMaxMagnitudeVisitor &);
template void MagicTarget::ForEachActiveEffect<FinishActiveEffectVisitor>(FinishActiveEffectVisitor &);
template AccumulatingValueModifierEffect * BSTSmartPointerIntrusiveRefCount<AccumulatingValueModifierEffect>::Acquire(AccumulatingValueModifierEffect *);

#ifdef BETAVERSION
template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<FinishActiveEffectVisitor>(FinishActiveEffectVisitor &);
#endif
