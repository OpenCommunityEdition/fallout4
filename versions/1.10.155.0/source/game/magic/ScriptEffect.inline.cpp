// The inline functions and templates of headers that the original's compiler wrote out for ScriptEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/combat/explosion.h"
#include "game/magic/scripteffect.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template BSContainer::ForEachResult BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::ForEach<FindExplosionFunctor>(FindExplosionFunctor &);
template void Explosion::Manager::ForEach<FindExplosionFunctor>(FindExplosionFunctor &);
template BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>::BSPointerHandle(BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> const &);
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Explosion, HandleManager>>::BSPointerHandleSmartPointer(BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> &);
template BSTArrayConstIterator<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>>::BSTArrayConstIterator(BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> const *);
template BSTArrayIterator<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>>::BSTArrayIterator(BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> *);
template NiPointer<Explosion>::NiPointer();
template BSTArrayConstIterator<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>>::~BSTArrayIterator();
template NiPointer<Explosion>::~NiPointer();
template NiPointer<Explosion> & NiPointer<Explosion>::operator=(NiPointer<Explosion> const &);
template NiPointer<Explosion> & NiPointer<Explosion>::operator=(Explosion *);
template bool BSTArrayConstIterator<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>>::operator!=(BSTArrayConstIterator<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>> const &) const;
template bool NiPointer<Explosion>::operator!=(Explosion *) const;
template struct EmitConversion<NiPointer<Explosion>, Explosion *>;
template Explosion * NiPointer<Explosion>::operator->() const;
template BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> & BSTArrayIterator<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>>::operator*() const;
template BSTArrayIterator<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>> & BSTArrayIterator<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>>::operator++();
template Explosion * NiPointer<Explosion>::Acquire(Explosion *);
template bool BSPointerHandleManagerInterface<Explosion, HandleManager>::GetSmartPointer(BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> &, NiPointer<Explosion> &);
template Explosion::Manager & BSTSingletonSDM<Explosion::Manager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template Explosion::Manager & BSTSingletonSDMBase<BSTSDMTraits<Explosion::Manager, BSTSingletonSDMOpStaticBuffer<Explosion::Manager>>>::QInstance();
template Explosion::Manager *& BSTSingletonSDMBase<BSTSDMTraits<Explosion::Manager, BSTSingletonSDMOpStaticBuffer<Explosion::Manager>>>::QInstancePtr();
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (Explosion::*)() const, &Explosion::QOwner>;
template void NiPointer<Explosion>::Release(Explosion *);
template BSTArrayIterator<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::end();
