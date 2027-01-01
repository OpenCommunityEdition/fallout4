// The inline functions and templates of headers that the original's compiler wrote out for MagicUtilities.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) MagicItemDataCollector;
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) Actor;
class __declspec(dllexport) EffectItem;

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
#include "game/ai/actor.h"
#include "game/magic/magictarget.h"
#include "game/magic/magicutilities.h"
#include "game/magic/magicutilities.local.h"
#include "shared/ai/actorvalue.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/magic/effectitem.h"
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bssystem/bstsmartpointer.h"
#include "game/magic/activeeffect.h"
#endif

template void ActiveEffectList::ForEach<CountActorValueEffects>(CountActorValueEffects &);
template void MagicTarget::ForEachActiveEffect<CountActorValueEffects>(CountActorValueEffects &);

#ifdef BETAVERSION
template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<CountActorValueEffects>(CountActorValueEffects &);
#endif
