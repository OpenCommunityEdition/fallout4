// The inline functions and templates of headers that the original's compiler wrote out for DebugTextProjectile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) Projectile;
class __declspec(dllexport) Hazard;
class __declspec(dllexport) BGSHazard;
#endif

#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/combat/hazard.h"
#include "game/ai/combat/projectile.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/objects/bgshazard.h"
#endif

#ifdef BETAVERSION
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>::BSPointerHandle(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &);
template BSTArrayConstIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::BSTArrayConstIterator(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const *);
template BSTArrayIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::BSTArrayIterator(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> *);
template NiPointer<Hazard>::NiPointer();
template BSTArrayConstIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::~BSTArrayIterator();
template NiPointer<Hazard>::~NiPointer();
template NiPointer<Hazard> & NiPointer<Hazard>::operator=(Hazard *);
template bool BSTArrayConstIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::operator!=(BSTArrayConstIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>> const &) const;
template bool NiPointer<Hazard>::operator!=(Hazard *) const;
template Hazard * NiPointer<Hazard>::Acquire(Hazard *);
template Hazard::Manager & BSTSingletonSDM<Hazard::Manager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template Hazard::Manager & BSTSingletonSDMBase<BSTSDMTraits<Hazard::Manager, BSTSingletonSDMOpStaticBuffer<Hazard::Manager>>>::QInstance();
template Hazard::Manager *& BSTSingletonSDMBase<BSTSDMTraits<Hazard::Manager, BSTSingletonSDMOpStaticBuffer<Hazard::Manager>>>::QInstancePtr();
template void NiPointer<Hazard>::Release(Hazard *);
template BSTArrayIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::end();
#endif
