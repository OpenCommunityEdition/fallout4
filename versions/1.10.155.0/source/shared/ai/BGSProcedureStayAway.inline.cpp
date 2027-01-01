// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureStayAway.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/bgspackagedataobjectlist.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/ipackagedata.h"

template BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList>::BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList>();
template BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>();
template BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const &);
template BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList>::~BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList>();
template BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::~BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<ObjectListItem>::~BSTArrayConstIterator<ObjectListItem>();
template BSTArrayIterator<ObjectListItem>::~BSTArrayIterator<ObjectListItem>();
template bool BSTArrayConstIterator<ObjectListItem>::operator!=(BSTArrayConstIterator<ObjectListItem> const &) const;
template ObjectListItem * BSTArrayIterator<ObjectListItem>::operator->() const;
template BSTArrayIterator<ObjectListItem> & BSTArrayIterator<ObjectListItem>::operator++();
template unsigned int BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSFixedString const & BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList>::GetDefaultTypeName() const;
template BSFixedString const & BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList>::GetTypeName() const;
template BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList> const * BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList>::QInstanceS();
template bool BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
