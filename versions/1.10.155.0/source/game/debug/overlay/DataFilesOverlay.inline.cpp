// The inline functions and templates of headers that the original's compiler wrote out for DataFilesOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) MenuCursor;
#endif

#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/menucursor.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bssystemdir.h"
#include "shared/fileio/tesfile.h"
#endif

#ifdef BETAVERSION
template TESFile *& BSTArray<TESFile *, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int & BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>>::operator[](unsigned int);
template BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>> & BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>>::operator-=(BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>> const &);
template void BSTPointDefaultOps<unsigned int>::ComponentSub(BSTPoint2Base<unsigned int> &, BSTPoint2Base<unsigned int> const &, BSTPoint2Base<unsigned int> const &);
template MenuCursor & BSTSingletonSDM<MenuCursor, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template MenuCursor & BSTSingletonSDMBase<BSTSDMTraits<MenuCursor, BSTSingletonSDMOpStaticBuffer<MenuCursor>>>::QInstance();
template MenuCursor *& BSTSingletonSDMBase<BSTSDMTraits<MenuCursor, BSTSingletonSDMOpStaticBuffer<MenuCursor>>>::QInstancePtr();
template void BSTArray<TESFile *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template BSTArrayIterator<TESFile *> BSTArray<TESFile *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<TESFile *> BSTArray<TESFile *, BSTArrayHeapAllocator>::end();
#endif
