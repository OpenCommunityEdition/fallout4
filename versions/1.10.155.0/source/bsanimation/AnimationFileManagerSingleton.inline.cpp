// The inline functions and templates of headers that the original's compiler wrote out for AnimationFileManagerSingleton.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IAnimationClipLoaderSingleton;
class __declspec(dllexport) hkbAnimationBindingWithTriggers;
class __declspec(dllexport) BShkbAnimationGraph;

#include "bsanimation/animationfilemanagersingleton.h"
#include "bsanimation/animationfilemanagersingleton.local.h"
#include "bsanimation/bsanimationdbdata.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsresource/bsresourceutil.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/behavior/behavior/generator/clip/ianimationcliploadersingleton.h"
#include "havok/source/common/base/types/hkrefptr.h"
#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "bscore/bsttuple.h"
#include "bssystem/bsfixedstring.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template bool BSResource::QAvailable<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>(BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> const &);
template BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<LoadedIdleAnimData>::BSTArrayConstIterator(LoadedIdleAnimData const *);
template BSTArrayConstIterator<LoadedIdleAnimData>::BSTArrayConstIterator(BSTArrayConstIterator<LoadedIdleAnimData> const &);
template BSTArrayConstIterator<LoadingIdleAnimData>::BSTArrayConstIterator(LoadingIdleAnimData const *);
template BSTArrayConstIterator<LoadingIdleAnimData>::BSTArrayConstIterator(BSTArrayConstIterator<LoadingIdleAnimData> const &);
template BSTArrayIterator<LoadedIdleAnimData>::BSTArrayIterator(LoadedIdleAnimData *);
template BSTArrayIterator<LoadedIdleAnimData>::BSTArrayIterator(BSTArrayIterator<LoadedIdleAnimData> const &);
template BSTArrayIterator<LoadingIdleAnimData>::BSTArrayIterator(LoadingIdleAnimData *);
template BSTArrayIterator<LoadingIdleAnimData>::BSTArrayIterator(BSTArrayIterator<LoadingIdleAnimData> const &);
template BSTSingletonSDM<AnimationFileManagerSingleton, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<AnimationFileManagerSingleton, BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>::BSTSingletonSDMOpStaticBuffer();
template hkRefPtr<hkbAnimationBindingWithTriggers>::hkRefPtr(hkRefPtr<hkbAnimationBindingWithTriggers> const &);
template hkRefPtr<hkbAnimationBindingWithTriggers>::hkRefPtr(hkbAnimationBindingWithTriggers *);
template hkRefPtr<hkbAnimationBindingWithTriggers>::hkRefPtr();
template BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<LoadedIdleAnimData>::~BSTArrayConstIterator();
template BSTArrayConstIterator<LoadingIdleAnimData>::~BSTArrayConstIterator();
template BSTArrayIterator<LoadedIdleAnimData>::~BSTArrayIterator();
template BSTArrayIterator<LoadingIdleAnimData>::~BSTArrayIterator();
template BSTSingletonSDM<AnimationFileManagerSingleton, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<AnimationFileManagerSingleton, BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>::~BSTSingletonSDMOpStaticBuffer();
template hkRefPtr<hkbAnimationBindingWithTriggers>::~hkRefPtr();
template BSTArrayIterator<LoadedIdleAnimData> const & BSTArrayIterator<LoadedIdleAnimData>::operator=(BSTArrayIterator<LoadedIdleAnimData> const &);
template BSTArrayIterator<LoadingIdleAnimData> const & BSTArrayIterator<LoadingIdleAnimData>::operator=(BSTArrayIterator<LoadingIdleAnimData> const &);
template BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> & BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::operator=(BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> const &);
template void hkRefPtr<hkaAnimationBinding>::operator=(hkaAnimationBinding *);
template void hkRefPtr<hkbAnimationBindingWithTriggers>::operator=(hkRefPtr<hkbAnimationBindingWithTriggers> const &);
template void hkRefPtr<hkbAnimationBindingWithTriggers>::operator=(hkbAnimationBindingWithTriggers *);
template bool BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::operator==(BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> const &);
template bool BSTArrayConstIterator<LoadedIdleAnimData>::operator!=(BSTArrayConstIterator<LoadedIdleAnimData> const &) const;
template bool BSTArrayConstIterator<LoadingIdleAnimData>::operator!=(BSTArrayConstIterator<LoadingIdleAnimData> const &) const;
template LoadedIdleAnimData & BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>::operator[](unsigned int);
template LoadingIdleAnimData & BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::operator[](unsigned int);
template LoadingIdleAnimData const & BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<hkRefPtr<hkbAnimationBindingWithTriggers>, hkbAnimationBindingWithTriggers *>;
template hkbAnimationBindingWithTriggers * hkRefPtr<hkbAnimationBindingWithTriggers>::operator->() const;
template LoadingIdleAnimData const & BSTArrayConstIterator<LoadingIdleAnimData>::operator*() const;
template LoadedIdleAnimData & BSTArrayIterator<LoadedIdleAnimData>::operator*() const;
template LoadingIdleAnimData & BSTArrayIterator<LoadingIdleAnimData>::operator*() const;
template BSTArrayConstIterator<LoadingIdleAnimData> & BSTArrayConstIterator<LoadingIdleAnimData>::operator++();
template BSTArrayIterator<LoadedIdleAnimData> & BSTArrayIterator<LoadedIdleAnimData>::operator++();
template BSTArrayIterator<LoadingIdleAnimData> & BSTArrayIterator<LoadingIdleAnimData>::operator++();
template unsigned int BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>::Destroy(AnimationFileManagerSingleton *);
template void BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<LoadedIdleAnimData>);
template unsigned int BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<LoadingIdleAnimData>);
template void BSTSingletonSDM<AnimationFileManagerSingleton, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<AnimationFileManagerSingleton, BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>>>::KillSDM();
template void BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<LoadedIdleAnimData> BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<LoadedIdleAnimData>);
template BSTArrayIterator<LoadingIdleAnimData> BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<LoadingIdleAnimData>);
template BSTArrayIterator<LoadedIdleAnimData> BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<LoadedIdleAnimData>);
template void BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<LoadingIdleAnimData> BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<LoadingIdleAnimData>);
template void BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template BSTArrayIterator<LoadedIdleAnimData> BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<LoadingIdleAnimData> BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<LoadingIdleAnimData> BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<LoadedIdleAnimData> BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<LoadingIdleAnimData> BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<LoadingIdleAnimData> BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::end() const;
template void hkRefPtr<hkbAnimationBindingWithTriggers>::setAndDontIncrementRefCount(hkbAnimationBindingWithTriggers *);
template hkbAnimationBindingWithTriggers * hkRefPtr<hkbAnimationBindingWithTriggers>::val() const;

#ifdef BETAVERSION
template unsigned int BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::Add<BSFixedString const &, BSFixedString const &>(BSFixedString const &, BSFixedString const &);
template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::ConstructItems<BSFixedString const &, BSFixedString const &>(unsigned int, unsigned int, BSFixedString const &, BSFixedString const &);
#endif
