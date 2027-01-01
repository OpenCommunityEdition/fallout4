// The inline functions and templates of headers that the original's compiler wrote out for PlayerCharacter_Combat.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ImageSpaceModifierInstanceDOF;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) BGSProjectile;
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) Projectile;

#include <xmmintrin.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/playercharacter.h"
#include "game/ai/playercharacter_combat.local.h"
#include "game/ai/processlists.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"
#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "bscore/bsttuple.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/actor.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template void ProcessLists::ForHighProcessArray<PlayerMagnetismUtil::ActorTargetFinder>(PlayerMagnetismUtil::ActorTargetFinder &) const;
template NiPointer<ImageSpaceModifierInstanceDOF> & NiPointer<ImageSpaceModifierInstanceDOF>::operator=(ImageSpaceModifierInstanceDOF *);
template struct EmitConversion<NiPointer<ImageSpaceModifierInstanceDOF>, ImageSpaceModifierInstanceDOF *>;
template ImageSpaceModifierInstanceDOF * NiPointer<ImageSpaceModifierInstanceDOF>::operator->() const;
template ImageSpaceModifierInstanceDOF * NiPointer<ImageSpaceModifierInstanceDOF>::Acquire(ImageSpaceModifierInstanceDOF *);
template unsigned int BSTArray<EquippedItem, BSTArrayHeapAllocator>::Add(EquippedItem const &);
template unsigned int BSTArray<EquippedItem, BSTArrayHeapAllocator>::AddUninitialized();

#ifdef BETAVERSION
template unsigned int BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator>::Add<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float);
template void BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>(unsigned int, unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float);
template bool BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator>::CopyTo<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>(BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator> &) const;
template BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator>::BSTArray();
template BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>::BSTTuple();
template BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator>::~BSTArray();
template BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> & BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>::operator=(BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const &);
template BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const & BSTArrayConstIterator<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>>::operator*() const;
template BSTArrayConstIterator<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>> & BSTArrayConstIterator<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>>::operator++();
template unsigned int BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::Add(BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const &);
template unsigned int BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::QAllocSize() const;
template void BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>::Set(BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float> const &);
template bool BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::SetSize(unsigned int);
template BSTArrayConstIterator<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>> BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>> BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator>::end() const;
#endif
