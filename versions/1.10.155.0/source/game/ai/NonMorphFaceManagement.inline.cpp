// The inline functions and templates of headers that the original's compiler wrote out for NonMorphFaceManagement.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bsanimationgraphmanager.h"
#include "bscore/bstarray.h"
#include "bssystem/bstpointerandflags.h"
#include "bssystem/bstsmartpointer.h"

template BSTArrayConstIterator<BSAnimationGraphManager::DependentManagerSmartPtr>::BSTArrayConstIterator(BSAnimationGraphManager::DependentManagerSmartPtr const *);
template BSTArrayIterator<BSAnimationGraphManager::DependentManagerSmartPtr>::BSTArrayIterator(BSAnimationGraphManager::DependentManagerSmartPtr *);
template BSTPointerAndFlags<BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>, 1>::BSTPointerAndFlags(BSTPointerAndFlags<BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>, 1> const &);
template BSTArrayConstIterator<BSAnimationGraphManager::DependentManagerSmartPtr>::~BSTArrayConstIterator<BSAnimationGraphManager::DependentManagerSmartPtr>();
template BSTArrayIterator<BSAnimationGraphManager::DependentManagerSmartPtr>::~BSTArrayIterator<BSAnimationGraphManager::DependentManagerSmartPtr>();
template BSTPointerAndFlags<BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>, 1>::~BSTPointerAndFlags<BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>, 1>();
template bool BSTArrayConstIterator<BSAnimationGraphManager::DependentManagerSmartPtr>::operator!=(BSTArrayConstIterator<BSAnimationGraphManager::DependentManagerSmartPtr> const &) const;
template BSAnimationGraphManager::DependentManagerSmartPtr & BSTArrayIterator<BSAnimationGraphManager::DependentManagerSmartPtr>::operator*() const;
template BSAnimationGraphManager & BSTPointerAndFlags<BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>, 1>::operator*() const;
template BSTArrayIterator<BSAnimationGraphManager::DependentManagerSmartPtr> & BSTArrayIterator<BSAnimationGraphManager::DependentManagerSmartPtr>::operator++();
template BSTArrayIterator<BSAnimationGraphManager::DependentManagerSmartPtr> BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSAnimationGraphManager::DependentManagerSmartPtr> BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>::end();
