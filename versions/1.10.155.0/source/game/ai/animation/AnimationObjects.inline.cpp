// The inline functions and templates of headers that the original's compiler wrote out for AnimationObjects.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESObjectANIO;
class __declspec(dllexport) AnimationObjects;

#include "bsanimation/bsanimationstream.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/animation/animationobjects.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/modelloader.h"
#include "shared/tesforms/objects/tesobjectanio.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template unsigned int BSTArray<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add<AnimationObject *>(AnimationObject *);
template void BSTArray<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<AnimationObject *>(unsigned int, unsigned int, AnimationObject *);
template bool BGSLoadGameBuffer::LoadFormID<TESObjectANIO>(TESObjectANIO *&);
template bool IAnimationStreamRead::Read<unsigned int>(unsigned int &);
template bool IAnimationStreamWrite::Write<unsigned int>(unsigned int const &);
template BSTArray<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayIterator<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTSingletonSDM<AnimationObjects, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<AnimationObjects, BSTSingletonSDMOpStaticBuffer<AnimationObjects>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<AnimationObjects>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(AnimationObject *);
template NiPointer<QueuedAnimationObject>::NiPointer(NiPointer<QueuedAnimationObject> const &);
template NiPointer<QueuedAnimationObject>::NiPointer();
template BSTArray<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template BSTSingletonSDM<AnimationObjects, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<AnimationObjects, BSTSingletonSDMOpStaticBuffer<AnimationObjects>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<AnimationObjects>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template NiPointer<QueuedAnimationObject>::~NiPointer();
template NiPointer<QueuedAnimationObject> & NiPointer<QueuedAnimationObject>::operator=(NiPointer<QueuedAnimationObject> const &);
template NiPointer<QueuedAnimationObject> & NiPointer<QueuedAnimationObject>::operator=(QueuedAnimationObject *);
template bool BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>::operator==(AnimationObject const *) const;
template bool NiPointer<QueuedAnimationObject>::operator==(QueuedAnimationObject *) const;
template bool BSTArrayConstIterator<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>::operator!=(AnimationObject const *) const;
template bool NiPointer<QueuedAnimationObject>::operator!=(QueuedAnimationObject *) const;
template BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int);
template struct EmitConversion<NiPointer<QueuedAnimationObject>, QueuedAnimationObject *>;
template AnimationObject * BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template QueuedAnimationObject * NiPointer<QueuedAnimationObject>::operator->() const;
template BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount> & BSTArrayIterator<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTArrayIterator<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template AnimationObject * BSTSmartPointerIntrusiveRefCount<AnimationObject>::Acquire(AnimationObject *);
template QueuedAnimationObject * NiPointer<QueuedAnimationObject>::Acquire(QueuedAnimationObject *);
template unsigned int BSTArray<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTSmartPointerIntrusiveRefCount<AnimationObject>::Release(AnimationObject *);
template void NiPointer<QueuedAnimationObject>::Release(QueuedAnimationObject *);
template void BSTArray<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end();
