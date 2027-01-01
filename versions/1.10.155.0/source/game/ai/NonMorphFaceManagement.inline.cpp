// The inline functions and templates of headers that the original's compiler wrote out for NonMorphFaceManagement.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstpointerandflags.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/nonmorphfacemanagement.local.h"
#include "shared/misc/lipsynchanimdb.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template BSTArrayConstIterator<BSAnimationGraphManager::DependentManagerSmartPtr>::BSTArrayConstIterator(BSAnimationGraphManager::DependentManagerSmartPtr const *);
template BSTArrayIterator<BSAnimationGraphManager::DependentManagerSmartPtr>::BSTArrayIterator(BSAnimationGraphManager::DependentManagerSmartPtr *);
template BSTPointerAndFlags<BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>, 1>::BSTPointerAndFlags(BSTPointerAndFlags<BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>, 1> const &);
template BSTArrayConstIterator<BSAnimationGraphManager::DependentManagerSmartPtr>::~BSTArrayConstIterator();
template BSTArrayIterator<BSAnimationGraphManager::DependentManagerSmartPtr>::~BSTArrayIterator();
template BSTPointerAndFlags<BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>, 1>::~BSTPointerAndFlags();
template bool BSTArrayConstIterator<BSAnimationGraphManager::DependentManagerSmartPtr>::operator!=(BSTArrayConstIterator<BSAnimationGraphManager::DependentManagerSmartPtr> const &) const;
template struct EmitConversion<BSTPointerAndFlags<BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>, 1>, BSAnimationGraphManager *>;
template BSAnimationGraphManager::DependentManagerSmartPtr & BSTArrayIterator<BSAnimationGraphManager::DependentManagerSmartPtr>::operator*() const;
template BSAnimationGraphManager & BSTPointerAndFlags<BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>, 1>::operator*() const;
template BSTArrayIterator<BSAnimationGraphManager::DependentManagerSmartPtr> & BSTArrayIterator<BSAnimationGraphManager::DependentManagerSmartPtr>::operator++();
template BSTArrayIterator<BSAnimationGraphManager::DependentManagerSmartPtr> BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSAnimationGraphManager::DependentManagerSmartPtr> BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>::end();
