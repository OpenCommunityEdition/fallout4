// The inline functions and templates of headers that the original's compiler wrote out for LightEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/magic/activeeffect.h"
#include "game/magic/lighteffect.h"
#include "game/magic/magictarget.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<LightEffect::AttachBestLightVisitor>(LightEffect::AttachBestLightVisitor &);
template void ActiveEffectList::ForEach<LightEffect::AttachBestLightVisitor>(LightEffect::AttachBestLightVisitor &);
template void MagicTarget::ForEachActiveEffect<LightEffect::AttachBestLightVisitor>(LightEffect::AttachBestLightVisitor &);
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (PlayerCharacter::*)() const, &PlayerCharacter::QLightTarget>;
