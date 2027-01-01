// The inline functions and templates of headers that the original's compiler wrote out for LightEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/magic/activeeffect.h"
#include "game/magic/lighteffect.h"
#include "game/magic/magictarget.h"

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<LightEffect::AttachBestLightVisitor>(LightEffect::AttachBestLightVisitor &);
template void ActiveEffectList::ForEach<LightEffect::AttachBestLightVisitor>(LightEffect::AttachBestLightVisitor &);
template void MagicTarget::ForEachActiveEffect<LightEffect::AttachBestLightVisitor>(LightEffect::AttachBestLightVisitor &);
