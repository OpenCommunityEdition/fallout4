// The inline functions and templates of headers that the original's compiler wrote out for IAnimationGraphManagerHolder.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bsanimationgraphchannel.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"

template bool BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>::operator==<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>::operator!=<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> const &) const;
template NiAVObject *&& std::move<NiAVObject *&>(NiAVObject *&);
template BSScrapArray<NiAVObject *>::BSScrapArray(unsigned int);
template BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>>::BSScrapArray(unsigned int);
template BSTArray<NiAVObject *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSAnimationGraphManager *);
template BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::~BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>();
template BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>();
template BSStaticStringT<260> const & BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<NiAVObject *, BSScrapArrayAllocator>::Add(NiAVObject *&&);
template void BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<NiAVObject *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTSmartPointerIntrusiveRefCount<BSAnimationGraphChannel>::Release(BSAnimationGraphChannel *);
