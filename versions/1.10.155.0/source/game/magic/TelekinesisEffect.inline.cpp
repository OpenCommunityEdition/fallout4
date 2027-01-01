// The inline functions and templates of headers that the original's compiler wrote out for TelekinesisEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) MagicCaster;
class __declspec(dllexport) bhkCharacterController;
class __declspec(dllexport) PlayerCharacter;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/hknpbsmousespringaction.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/playercharacter.h"
#include "game/magic/magiccaster.h"
#include "game/magic/telekinesiseffect.local.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"

template BSContainer::ForEachResult BSTArray<hkRefPtr<hknpBSMouseSpringAction>, BSTArrayHeapAllocator>::ForEach<TelekinesisEffect::RemoveSpringFunctor>(TelekinesisEffect::RemoveSpringFunctor &) const;
template void PlayerCharacter::ForEachMouseSpring<TelekinesisEffect::RemoveSpringFunctor>(TelekinesisEffect::RemoveSpringFunctor &) const;
template BSTArrayConstIterator<hkRefPtr<hknpBSMouseSpringAction>>::BSTArrayConstIterator(hkRefPtr<hknpBSMouseSpringAction> const *);
template BSTArrayConstIterator<hkRefPtr<hknpBSMouseSpringAction>>::~BSTArrayConstIterator();
template bool BSTArrayConstIterator<hkRefPtr<hknpBSMouseSpringAction>>::operator!=(BSTArrayConstIterator<hkRefPtr<hknpBSMouseSpringAction>> const &) const;
template hknpBSMouseSpringAction * hkRefPtr<hknpBSMouseSpringAction>::operator->() const;
template hkRefPtr<hknpBSMouseSpringAction> const & BSTArrayConstIterator<hkRefPtr<hknpBSMouseSpringAction>>::operator*() const;
template BSTArrayConstIterator<hkRefPtr<hknpBSMouseSpringAction>> & BSTArrayConstIterator<hkRefPtr<hknpBSMouseSpringAction>>::operator++();
template BSTArrayConstIterator<hkRefPtr<hknpBSMouseSpringAction>> BSTArray<hkRefPtr<hknpBSMouseSpringAction>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<hkRefPtr<hknpBSMouseSpringAction>> BSTArray<hkRefPtr<hknpBSMouseSpringAction>, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template void PlayerCharacter::ForEachMouseSpring<TelekinesisEffect::CheckRigidBodyFunctor>(TelekinesisEffect::CheckRigidBodyFunctor &) const;
#endif
