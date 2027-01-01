// The inline functions and templates of headers that the original's compiler wrote out for DebugTextProjectile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) Projectile;
class __declspec(dllexport) Hazard;
class __declspec(dllexport) Explosion;
class __declspec(dllexport) BGSHazard;
#endif

#ifdef BETAVERSION
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/combat/explosion.h"
#include "game/ai/combat/hazard.h"
#include "game/ai/combat/projectile.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/objects/bgshazard.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

#ifdef BETAVERSION
// template BSContainer::ForEachResult BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::ForEach<RenderExplosionFunctor>(RenderExplosionFunctor &);
#ifndef BETAVERSION
template void Explosion::Manager::ForEach<RenderExplosionFunctor>(RenderExplosionFunctor &);
#endif
#ifndef BETAVERSION
template BSContainer::ForEachResult BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::ForEach<RenderHazardFunctor>(RenderHazardFunctor &);
#endif
#ifndef BETAVERSION
template void Hazard::Manager::ForEach<RenderHazardFunctor>(RenderHazardFunctor &);
#endif
#ifndef BETAVERSION
template void Projectile::Manager::ForEachProjectile<RenderProjectileFunctor>(RenderProjectileFunctor const &, bool, bool, bool);
#endif
template BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>::BSPointerHandle(BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> const &);
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>::BSPointerHandle(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &);
template BSTArrayConstIterator<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>>::BSTArrayConstIterator(BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> const *);
template BSTArrayConstIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::BSTArrayConstIterator(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const *);
template BSTArrayIterator<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>>::BSTArrayIterator(BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> *);
template BSTArrayIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::BSTArrayIterator(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> *);
template NiPointer<Explosion>::NiPointer();
template NiPointer<Hazard>::NiPointer();
template BSTArrayConstIterator<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>>::~BSTArrayIterator();
template BSTArrayIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::~BSTArrayIterator();
template NiPointer<Explosion>::~NiPointer();
template NiPointer<Hazard>::~NiPointer();
template NiPointer<Explosion> & NiPointer<Explosion>::operator=(Explosion *);
template NiPointer<Hazard> & NiPointer<Hazard>::operator=(Hazard *);
template bool BSTArrayConstIterator<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>>::operator!=(BSTArrayConstIterator<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>> const &) const;
template bool BSTArrayConstIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::operator!=(BSTArrayConstIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>> const &) const;
template bool NiPointer<Explosion>::operator!=(Explosion *) const;
template bool NiPointer<Hazard>::operator!=(Hazard *) const;
template struct EmitConversion<NiPointer<Explosion>, Explosion *>;
template struct EmitConversion<NiPointer<Hazard>, Hazard *>;
template struct EmitConversion<NiPointer<Projectile>, Projectile *>;
template Explosion * NiPointer<Explosion>::operator->() const;
template Hazard * NiPointer<Hazard>::operator->() const;
template BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> & BSTArrayIterator<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>>::operator*() const;
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> & BSTArrayIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::operator*() const;
template BSTArrayIterator<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>> & BSTArrayIterator<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>>::operator++();
template BSTArrayIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>> & BSTArrayIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::operator++();
template Explosion * NiPointer<Explosion>::Acquire(Explosion *);
template Hazard * NiPointer<Hazard>::Acquire(Hazard *);
template bool BSPointerHandleManagerInterface<Explosion, HandleManager>::GetSmartPointer(BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> &, NiPointer<Explosion> &);
template bool BSPointerHandleManagerInterface<Hazard, HandleManager>::GetSmartPointer(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> &, NiPointer<Hazard> &);
template Explosion::Manager & BSTSingletonSDM<Explosion::Manager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template Hazard::Manager & BSTSingletonSDM<Hazard::Manager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template Explosion::Manager & BSTSingletonSDMBase<BSTSDMTraits<Explosion::Manager, BSTSingletonSDMOpStaticBuffer<Explosion::Manager>>>::QInstance();
template Hazard::Manager & BSTSingletonSDMBase<BSTSDMTraits<Hazard::Manager, BSTSingletonSDMOpStaticBuffer<Hazard::Manager>>>::QInstance();
template Explosion::Manager *& BSTSingletonSDMBase<BSTSDMTraits<Explosion::Manager, BSTSingletonSDMOpStaticBuffer<Explosion::Manager>>>::QInstancePtr();
template Hazard::Manager *& BSTSingletonSDMBase<BSTSDMTraits<Hazard::Manager, BSTSingletonSDMOpStaticBuffer<Hazard::Manager>>>::QInstancePtr();
template void NiPointer<Explosion>::Release(Explosion *);
template void NiPointer<Hazard>::Release(Hazard *);
template BSTArrayIterator<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::end();
#endif
