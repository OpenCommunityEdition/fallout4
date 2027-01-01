// The inline functions and templates of headers that the original's compiler wrote out for BSTSmartPointer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/win32/bscoreutils_win32.inl"
#ifdef BETAVERSION
#include "bssystem/bstsmartpointer.h"
#include "bssystem/bstsmartpointer.local.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<void (*)(), &BSDebugBreak>;

#ifdef BETAVERSION
template BSTSmartPointer<TestObjectBase, ::BSTSmartPointerAutoPtr>::BSTSmartPointer(BSTSmartPointer<TestObjectDerived, ::BSTSmartPointerAutoPtr> &&);
template bool BSTSmartPointer<TestObjectBase, ::BSTSmartPointerAutoPtr>::operator==<TestObjectBase, ::BSTSmartPointerAutoPtr>(BSTSmartPointer<TestObjectBase, ::BSTSmartPointerAutoPtr> const &) const;
template bool BSTSmartPointer<TestObjectBase, ::BSTSmartPointerGamebryoRefCount>::operator==<TestObjectBase, ::BSTSmartPointerGamebryoRefCount>(BSTSmartPointer<TestObjectBase, ::BSTSmartPointerGamebryoRefCount> const &) const;
template bool BSTSmartPointer<TestObjectBase, ::BSTSmartPointerIntrusiveRefCount>::operator==<TestObjectBase, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<TestObjectBase, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<TestObjectBase, ::BSTSmartPointerAutoPtr>::operator==<TestObjectDerived>(TestObjectDerived const *) const;
template bool BSTSmartPointer<TestObjectBase, ::BSTSmartPointerGamebryoRefCount>::operator==<TestObjectDerived>(TestObjectDerived const *) const;
template bool BSTSmartPointer<TestObjectBase, ::BSTSmartPointerIntrusiveRefCount>::operator==<TestObjectDerived>(TestObjectDerived const *) const;
template bool BSTSmartPointer<TestObjectBase, ::BSTSmartPointerAutoPtr>::operator==<TestObjectDerived, ::BSTSmartPointerAutoPtr>(BSTSmartPointer<TestObjectDerived, ::BSTSmartPointerAutoPtr> const &) const;
template bool BSTSmartPointer<TestObjectBase, ::BSTSmartPointerGamebryoRefCount>::operator==<TestObjectDerived, ::BSTSmartPointerGamebryoRefCount>(BSTSmartPointer<TestObjectDerived, ::BSTSmartPointerGamebryoRefCount> const &) const;
template bool BSTSmartPointer<TestObjectBase, ::BSTSmartPointerIntrusiveRefCount>::operator==<TestObjectDerived, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<TestObjectDerived, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<TestObjectBase, ::BSTSmartPointerAutoPtr>::operator!=<TestObjectBase, ::BSTSmartPointerAutoPtr>(BSTSmartPointer<TestObjectBase, ::BSTSmartPointerAutoPtr> const &) const;
template bool BSTSmartPointer<TestObjectBase, ::BSTSmartPointerAutoPtr>::operator!=<TestObjectDerived, ::BSTSmartPointerAutoPtr>(BSTSmartPointer<TestObjectDerived, ::BSTSmartPointerAutoPtr> const &) const;
template BSTSmartPointer<TestObjectBase, ::BSTSmartPointerAutoPtr>::BSTSmartPointer(TestObjectBase *);
template BSTSmartPointer<TestObjectDerived, ::BSTSmartPointerAutoPtr>::BSTSmartPointer(TestObjectDerived *);
template BSTSmartPointer<TestObjectBase, ::BSTSmartPointerAutoPtr>::~BSTSmartPointer();
template BSTSmartPointer<TestObjectDerived, ::BSTSmartPointerAutoPtr>::~BSTSmartPointer();
template BSTSmartPointer<TestObjectBase, ::BSTSmartPointerAutoPtr> const & BSTSmartPointer<TestObjectBase, ::BSTSmartPointerAutoPtr>::operator=(BSTSmartPointer<TestObjectBase, ::BSTSmartPointerAutoPtr> &&);
template BSTSmartPointer<TestObjectBase, ::BSTSmartPointerAutoPtr> const & BSTSmartPointer<TestObjectBase, ::BSTSmartPointerAutoPtr>::operator=(TestObjectBase *);
template bool BSTSmartPointer<TestObjectBase, ::BSTSmartPointerAutoPtr>::operator==(TestObjectBase const *) const;
template bool BSTSmartPointer<TestObjectDerived, ::BSTSmartPointerAutoPtr>::operator==(TestObjectDerived const *) const;
template void BSTSmartPointerAutoPtr<TestObjectBase>::Release(TestObjectBase *);
template void BSTSmartPointerAutoPtr<TestObjectDerived>::Release(TestObjectDerived *);
#endif
