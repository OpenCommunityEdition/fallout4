// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureStayAway.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bsmain/bstarrayptr.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/bgspackagedataobjectlist.h"
#include "shared/ai/bgsprocedurestayaway.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"

template AutoRegisterCreator<BGSProcedureStayAway, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAway, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList>::BGSPackageDataTypeCheck();
template BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>::BSTArrayRefCounted();
template BSTDerivedCreator<BGSProcedureStayAway, IProcedure>::BSTDerivedCreator();
template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template AutoRegisterCreator<BGSProcedureStayAway, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAway, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList>::~BGSPackageDataTypeCheck();
template BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<ObjectListItem>::~BSTArrayConstIterator();
template BSTArrayIterator<ObjectListItem>::~BSTArrayIterator();
template BSTDerivedCreator<BGSProcedureStayAway, IProcedure>::~BSTDerivedCreator();
template bool BSTArrayConstIterator<ObjectListItem>::operator!=(BSTArrayConstIterator<ObjectListItem> const &) const;
template unsigned int BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::Clear(bool);
template IProcedure * BSTDerivedCreator<BGSProcedureStayAway, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureStayAway, IProcedure>::Destroy(IProcedure const *) const;
template void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSFixedString const & BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList>::GetDefaultTypeName() const;
template BSFixedString const & BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList>::GetTypeName() const;
template BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList> const * BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList>::QInstanceS();
template BSFixedString const & BGSTypedItem<BGSProcedureStayAwayExecState, IProcedureTreeExecState>::QType() const;
template bool BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
