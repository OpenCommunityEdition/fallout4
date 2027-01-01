// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureStayAway.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureStayAway;
class __declspec(dllexport) BSPathingAvoidNode;
class __declspec(dllexport) TESPackage;
class __declspec(dllexport) BGSPackageDataObjectList;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstarrayptr.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgspackagedataobjectlist.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedurestayaway.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/ai/package.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &>(unsigned int, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template unsigned int Find<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ArrayEqualFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, unsigned int, ArrayEqualFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> const &);
template unsigned int Find<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template bool IsInArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ArrayEqualFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, ArrayEqualFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> const &);
template bool IsInArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template AutoRegisterCreator<BGSProcedureStayAway, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAway, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList>::BGSPackageDataTypeCheck();
template BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::BGSProcedureTyped();
template BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::BSTArrayConstIterator(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const *);
template BSTArrayIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::BSTArrayIterator(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> *);
template BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>::BSTArrayRefCounted();
template BSTDerivedCreator<BGSProcedureStayAway, IProcedure>::BSTDerivedCreator();
template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template AutoRegisterCreator<BGSProcedureStayAway, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAway, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList>::~BGSPackageDataTypeCheck();
template BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::~BGSProcedureTyped();
template BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<ObjectListItem>::~BSTArrayConstIterator();
template BSTArrayIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::~BSTArrayIterator();
template BSTArrayIterator<ObjectListItem>::~BSTArrayIterator();
template BSTDerivedCreator<BGSProcedureStayAway, IProcedure>::~BSTDerivedCreator();
template bool BSTArrayConstIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::operator!=(BSTArrayConstIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> const &) const;
template bool BSTArrayConstIterator<ObjectListItem>::operator!=(BSTArrayConstIterator<ObjectListItem> const &) const;
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> & BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const & BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template ObjectListItem * BSTArrayIterator<ObjectListItem>::operator->() const;
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> & BSTArrayIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::operator*() const;
template BSTArrayIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> & BSTArrayIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::operator++();
template BSTArrayIterator<ObjectListItem> & BSTArrayIterator<ObjectListItem>::operator++();
template bool ArrayEqualFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &) const;
template unsigned int BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::Add(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template unsigned int BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template IProcedure * BSTDerivedCreator<BGSProcedureStayAway, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureStayAway, IProcedure>::Destroy(IProcedure const *) const;
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSFixedString const & BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList>::GetDefaultTypeName() const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::GetParamRequired(unsigned int) const;
template BSFixedString const & BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList>::GetTypeName() const;
template bool BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList> const * BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList>::QInstanceS();
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureStayAwayExecState, IProcedureTreeExecState>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::QTypeS();
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::end();
