// The inline functions and templates of headers that the original's compiler wrote out for HUDRadiationModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) CurrentRadiationSourceCount;
struct __declspec(dllexport) CurrentRadsDisplayMagnitude;
struct __declspec(dllexport) CurrentRadsPercentOfLethal;
class __declspec(dllexport) ActiveEffect;
#ifdef BETAVERSION
class __declspec(dllexport) CountdownTimer;
#endif

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstcachedcalculation.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bstvalueevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/hud/hudradiationmodel.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magictarget.h"
#include "shared/misc/lipsynchanimdb.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#include "bscore/bstobjectarena.h"
#include "bsmenu/uidebug.h"
#include "game/interface/countdowntimer.h"
#include "shared/magic/effectsetting.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int ArrayPartitionRecursive<float, ArrayQuickSortFunctor<float>, BSTSmallArrayHeapAllocator<104>>(BSTArray<float, BSTSmallArrayHeapAllocator<104>> &, ArrayQuickSortFunctor<float> const &, unsigned int, unsigned int);
template void ArrayQuickSortRecursive<float, ArrayQuickSortFunctor<float>, BSTSmallArrayHeapAllocator<104>>(BSTArray<float, BSTSmallArrayHeapAllocator<104>> &, ArrayQuickSortFunctor<float> const &, unsigned int, unsigned int);
template bool ConditionalClearValue<BSTValueEventSource<CurrentRadsDisplayMagnitude>>(BSTValueEventSource<CurrentRadsDisplayMagnitude> &, ClearValueCondition);
template bool ConditionalSetValue<BSTValueEventSource<CurrentRadiationSourceCount>>(BSTValueEventSource<CurrentRadiationSourceCount> &, unsigned int const &, SetValueCondition);
template bool ConditionalSetValue<BSTValueEventSource<CurrentRadsDisplayMagnitude>>(BSTValueEventSource<CurrentRadsDisplayMagnitude> &, float const &, SetValueCondition);
template bool ConditionalSetValue<BSTValueEventSource<CurrentRadsPercentOfLethal>>(BSTValueEventSource<CurrentRadsPercentOfLethal> &, float const &, SetValueCondition);
template void BSTArray<float, BSTSmallArrayHeapAllocator<104>>::ConstructItems<float const &>(unsigned int, unsigned int, float const &);
template void BSTArray<BSTEventSink<CurrentRadiationSourceCount> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<CurrentRadiationSourceCount> *const &>(unsigned int, unsigned int, BSTEventSink<CurrentRadiationSourceCount> *const &);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *const &);
template void BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128>>::ConstructItems<PlayerRadiationDamageData const &>(unsigned int, unsigned int, PlayerRadiationDamageData const &);
template BSTGlobalEvent::EventSource<CurrentRadiationSourceCount> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<CurrentRadiationSourceCount> *, ArrayEqualFunctor<BSTEventSink<CurrentRadiationSourceCount> *, BSTEventSink<CurrentRadiationSourceCount> *>, BSTArrayHeapAllocator, BSTEventSink<CurrentRadiationSourceCount> *>(BSTArray<BSTEventSink<CurrentRadiationSourceCount> *, BSTArrayHeapAllocator> const &, BSTEventSink<CurrentRadiationSourceCount> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<CurrentRadiationSourceCount> *, BSTEventSink<CurrentRadiationSourceCount> *> const &);
template unsigned int Find<BSTEventSink<CurrentRadiationSourceCount> *, BSTArrayHeapAllocator, BSTEventSink<CurrentRadiationSourceCount> *>(BSTArray<BSTEventSink<CurrentRadiationSourceCount> *, BSTArrayHeapAllocator> const &, BSTEventSink<CurrentRadiationSourceCount> *const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *const &);
template unsigned int FindFirstGreaterEqualSorted<float, ArrayQuickSortFunctor<float>, BSTSmallArrayHeapAllocator<104>, float>(BSTArray<float, BSTSmallArrayHeapAllocator<104>> const &, float const &, ArrayQuickSortFunctor<float> const &, bool &);
template unsigned int FindFirstGreaterEqualSorted<float, BSTSmallArrayHeapAllocator<104>>(BSTArray<float, BSTSmallArrayHeapAllocator<104>> const &, float const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<CurrentRadiationSourceCount> *, ArrayEqualFunctor<BSTEventSink<CurrentRadiationSourceCount> *, BSTEventSink<CurrentRadiationSourceCount> *>, BSTArrayHeapAllocator, BSTEventSink<CurrentRadiationSourceCount> *>(BSTArray<BSTEventSink<CurrentRadiationSourceCount> *, BSTArrayHeapAllocator> const &, BSTEventSink<CurrentRadiationSourceCount> *const &, ArrayEqualFunctor<BSTEventSink<CurrentRadiationSourceCount> *, BSTEventSink<CurrentRadiationSourceCount> *> const &);
template bool IsInArray<BSTEventSink<CurrentRadiationSourceCount> *, BSTArrayHeapAllocator, BSTEventSink<CurrentRadiationSourceCount> *>(BSTArray<BSTEventSink<CurrentRadiationSourceCount> *, BSTArrayHeapAllocator> const &, BSTEventSink<CurrentRadiationSourceCount> *const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *const &);
template void BSTGlobalEvent::Notify<CurrentRadiationSourceCount>(CurrentRadiationSourceCount const &);
template void BSTGlobalEvent::Notify<CurrentRadsDisplayMagnitude>(CurrentRadsDisplayMagnitude const &);
template void BSTGlobalEvent::Notify<CurrentRadsPercentOfLethal>(CurrentRadsPercentOfLethal const &);
template void QuickSort<float, ArrayQuickSortFunctor<float>, BSTSmallArrayHeapAllocator<104>>(BSTArray<float, BSTSmallArrayHeapAllocator<104>> &, ArrayQuickSortFunctor<float> const &);
template void QuickSort<float, BSTSmallArrayHeapAllocator<104>>(BSTArray<float, BSTSmallArrayHeapAllocator<104>> &);
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>(BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *);
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>(BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *);
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>(BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>(BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>(BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>(BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *);
template BSStaticStringT<22>::BSStaticStringT();
template BSStringT<char, 22, ::FixedLengthMemoryManagementPol>::BSStringT();
template BSTArray<float, BSTSmallArrayHeapAllocator<104>>::BSTArray();
template BSTArray<BSTEventSink<CurrentRadiationSourceCount> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128>>::BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<104> *);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<128> *);
template BSTArrayConstIterator<BSTEventSink<CurrentRadiationSourceCount> *>::BSTArrayConstIterator(BSTEventSink<CurrentRadiationSourceCount> *const *);
template BSTArrayConstIterator<BSTEventSink<CurrentRadsDisplayMagnitude> *>::BSTArrayConstIterator(BSTEventSink<CurrentRadsDisplayMagnitude> *const *);
template BSTArrayConstIterator<BSTEventSink<CurrentRadsPercentOfLethal> *>::BSTArrayConstIterator(BSTEventSink<CurrentRadsPercentOfLethal> *const *);
template BSTArrayConstIterator<PlayerRadiationDamageData>::BSTArrayConstIterator(PlayerRadiationDamageData const *);
template BSTArrayConstIterator<PlayerRadiationDamageData>::BSTArrayConstIterator(BSTArrayConstIterator<PlayerRadiationDamageData> const &);
template BSTArrayIterator<BSTEventSink<CurrentRadiationSourceCount> *>::BSTArrayIterator(BSTEventSink<CurrentRadiationSourceCount> **);
template BSTArrayIterator<BSTEventSink<CurrentRadsDisplayMagnitude> *>::BSTArrayIterator(BSTEventSink<CurrentRadsDisplayMagnitude> **);
template BSTArrayIterator<BSTEventSink<CurrentRadsPercentOfLethal> *>::BSTArrayIterator(BSTEventSink<CurrentRadsPercentOfLethal> **);
template BSTArrayIterator<PlayerRadiationDamageData>::BSTArrayIterator(PlayerRadiationDamageData *);
template BSTArrayIterator<PlayerRadiationDamageData>::BSTArrayIterator(BSTArrayIterator<PlayerRadiationDamageData> const &);
template BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>::BSTEventSink();
template BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>::BSTEventSink();
template BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>::BSTEventSink();
template BSTEventSource<CurrentRadiationSourceCount>::BSTEventSource();
template BSTEventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>::BSTEventSource();
template BSTOptional<unsigned int>::BSTOptional(unsigned int const &);
template BSTOptional<float>::BSTOptional(float const &);
template BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>>::BSTSingletonSDMOpStaticBuffer();
template BSTSmallArray<float, 26>::BSTSmallArray();
template BSTSmallArray<PlayerRadiationDamageData, 16>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<104>::BSTSmallArrayHeapAllocator();
template BSTValueEvent<unsigned int>::BSTValueEvent(unsigned int const &);
template BSTValueEvent<unsigned int>::BSTValueEvent();
template BSTValueEvent<float>::BSTValueEvent(float const &);
template BSTValueEvent<float>::BSTValueEvent();
template BSTValueEventSource<CurrentRadiationSourceCount>::BSTValueEventSource();
template BSTValueEventSource<CurrentRadsDisplayMagnitude>::BSTValueEventSource();
template BSTValueEventSource<CurrentRadsPercentOfLethal>::BSTValueEventSource();
template BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template FixedLengthMemoryManagementPol<char, 22>::FixedLengthMemoryManagementPol();
template BSStringT<char, 22, ::FixedLengthMemoryManagementPol>::~BSStringT();
template BSTArray<float, BSTSmallArrayHeapAllocator<104>>::~BSTArray();
template BSTArray<BSTEventSink<CurrentRadiationSourceCount> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128>>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104>>::~BSTArrayAllocatorFunctor();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128>>::~BSTArrayAllocatorFunctor();
template BSTArrayConstIterator<BSTEventSink<CurrentRadiationSourceCount> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<CurrentRadsDisplayMagnitude> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<CurrentRadsPercentOfLethal> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<PlayerRadiationDamageData>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<CurrentRadiationSourceCount> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<CurrentRadsDisplayMagnitude> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<CurrentRadsPercentOfLethal> *>::~BSTArrayIterator();
template BSTArrayIterator<PlayerRadiationDamageData>::~BSTArrayIterator();
template BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>::~BSTEventSink();
template BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>::~BSTEventSink();
template BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>::~BSTEventSink();
template BSTEventSource<CurrentRadiationSourceCount>::~BSTEventSource();
template BSTEventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>::~BSTEventSource();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>>::~BSTSingletonSDMOpStaticBuffer();
template BSTValueEvent<unsigned int>::~BSTValueEvent();
template BSTValueEvent<float>::~BSTValueEvent();
template BSTValueEventSource<CurrentRadiationSourceCount>::~BSTValueEventSource();
template BSTValueEventSource<CurrentRadsDisplayMagnitude>::~BSTValueEventSource();
template BSTValueEventSource<CurrentRadsPercentOfLethal>::~BSTValueEventSource();
template BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>::~EventSource();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>::~EventSource();
template FixedLengthMemoryManagementPol<char, 22>::~FixedLengthMemoryManagementPol();
template BSTArrayIterator<PlayerRadiationDamageData> const & BSTArrayIterator<PlayerRadiationDamageData>::operator=(BSTArrayIterator<PlayerRadiationDamageData> const &);
template bool BSTArrayConstIterator<BSTEventSink<CurrentRadiationSourceCount> *>::operator!=(BSTArrayConstIterator<BSTEventSink<CurrentRadiationSourceCount> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<CurrentRadsDisplayMagnitude> *>::operator!=(BSTArrayConstIterator<BSTEventSink<CurrentRadsDisplayMagnitude> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<CurrentRadsPercentOfLethal> *>::operator!=(BSTArrayConstIterator<BSTEventSink<CurrentRadsPercentOfLethal> *> const &) const;
template bool BSTArrayConstIterator<PlayerRadiationDamageData>::operator!=(BSTArrayConstIterator<PlayerRadiationDamageData> const &) const;
template float & BSTArray<float, BSTSmallArrayHeapAllocator<104>>::operator[](unsigned int);
template float const & BSTArray<float, BSTSmallArrayHeapAllocator<104>>::operator[](unsigned int) const;
template BSTEventSink<CurrentRadiationSourceCount> *const & BSTArray<BSTEventSink<CurrentRadiationSourceCount> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template PlayerRadiationDamageData const & BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128>>::operator[](unsigned int) const;
template BSTEventSink<CurrentRadiationSourceCount> *& BSTArrayIterator<BSTEventSink<CurrentRadiationSourceCount> *>::operator*() const;
template BSTEventSink<CurrentRadsDisplayMagnitude> *& BSTArrayIterator<BSTEventSink<CurrentRadsDisplayMagnitude> *>::operator*() const;
template BSTEventSink<CurrentRadsPercentOfLethal> *& BSTArrayIterator<BSTEventSink<CurrentRadsPercentOfLethal> *>::operator*() const;
template PlayerRadiationDamageData & BSTArrayIterator<PlayerRadiationDamageData>::operator*() const;
template ActiveEffect & BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSTArrayIterator<BSTEventSink<CurrentRadiationSourceCount> *> & BSTArrayIterator<BSTEventSink<CurrentRadiationSourceCount> *>::operator++();
template BSTArrayIterator<BSTEventSink<CurrentRadsDisplayMagnitude> *> & BSTArrayIterator<BSTEventSink<CurrentRadsDisplayMagnitude> *>::operator++();
template BSTArrayIterator<BSTEventSink<CurrentRadsPercentOfLethal> *> & BSTArrayIterator<BSTEventSink<CurrentRadsPercentOfLethal> *>::operator++();
template BSTArrayIterator<PlayerRadiationDamageData> & BSTArrayIterator<PlayerRadiationDamageData>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<CurrentRadiationSourceCount> *, BSTEventSink<CurrentRadiationSourceCount> *>::operator()(BSTEventSink<CurrentRadiationSourceCount> *const &, BSTEventSink<CurrentRadiationSourceCount> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *>::operator()(BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *const &, BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *const &) const;
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<104>>::Add(float const &);
template unsigned int BSTArray<BSTEventSink<CurrentRadiationSourceCount> *, BSTArrayHeapAllocator>::Add(BSTEventSink<CurrentRadiationSourceCount> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *const &);
template unsigned int BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128>>::Add(PlayerRadiationDamageData const &);
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<104>>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<CurrentRadiationSourceCount> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128>>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104>>::Allocate(unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<104>::Allocate(unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<128>::Allocate(unsigned int, unsigned int);
template unsigned __int64 FixedLengthMemoryManagementPol<char, 22>::Allocate(unsigned __int64, char *&);
template struct Emit<double (*)(const char *, char **), &BSstrtod>;
template void BSTValueEventSource<CurrentRadiationSourceCount>::BroadcastEvent();
template void BSTValueEventSource<CurrentRadsDisplayMagnitude>::BroadcastEvent();
template void BSTValueEventSource<CurrentRadsPercentOfLethal>::BroadcastEvent();
template void BSTArray<float, BSTSmallArrayHeapAllocator<104>>::Clear(bool);
template void BSTArray<BSTEventSink<CurrentRadiationSourceCount> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128>>::Clear(bool);
template void BSTValueEventSource<CurrentRadiationSourceCount>::ClearValue();
template void BSTValueEventSource<CurrentRadsDisplayMagnitude>::ClearValue();
template void BSTValueEventSource<CurrentRadsPercentOfLethal>::ClearValue();
template void BSStringT<char, 22, ::FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104>>::Deallocate() const;
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<104>::Deallocate();
template void FixedLengthMemoryManagementPol<char, 22>::Deallocate(char *&);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>>::Destroy(BSTGlobalEvent::EventSource<CurrentRadiationSourceCount> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>> *);
template void BSTArray<float, BSTSmallArrayHeapAllocator<104>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<CurrentRadiationSourceCount> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128>>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128>>::GetIndex(BSTArrayIterator<PlayerRadiationDamageData>);
template void BSStringT<char, 22, ::FixedLengthMemoryManagementPol>::Init();
template bool BSTOptional<float>::IsEqualValue(float const &) const;
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>>>>::KillSDM();
template void BSTArray<BSTEventSink<CurrentRadiationSourceCount> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128>>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<CurrentRadiationSourceCount>::Notify(CurrentRadiationSourceCount const &);
template void BSTEventSource<CurrentRadsDisplayMagnitude>::Notify(CurrentRadsDisplayMagnitude const &);
template void BSTEventSource<CurrentRadsPercentOfLethal>::Notify(CurrentRadsPercentOfLethal const &);
template BSEventNotifyControl BSTValueEventSource<CurrentRadiationSourceCount>::ProcessEvent(BSTValueRequestEvent<CurrentRadiationSourceCount> const &, BSTEventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>> *);
template BSEventNotifyControl BSTValueEventSource<CurrentRadsDisplayMagnitude>::ProcessEvent(BSTValueRequestEvent<CurrentRadsDisplayMagnitude> const &, BSTEventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *);
template BSEventNotifyControl BSTValueEventSource<CurrentRadsPercentOfLethal>::ProcessEvent(BSTValueRequestEvent<CurrentRadsPercentOfLethal> const &, BSTEventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template unsigned int BSTSmallArrayHeapAllocator<104>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<128>::QAllocSize() const;
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>>::QBuffer();
template void * BSTSmallArrayHeapAllocator<104>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<128>::QBuffer() const;
template bool BSTValueEventSource<CurrentRadsDisplayMagnitude>::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>>>>::QInitialized();
template BSTGlobalEvent::EventSource<CurrentRadiationSourceCount> & BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<CurrentRadiationSourceCount> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>>>>::QInstance();
template BSTGlobalEvent::EventSource<CurrentRadiationSourceCount> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>>>>::QInstancePtr();
template unsigned __int64 BSStringT<char, 22, ::FixedLengthMemoryManagementPol>::QMaxLength() const;
template char const * BSStringT<char, 22, ::FixedLengthMemoryManagementPol>::QString() const;
template float const & BSTValueEventSource<CurrentRadsDisplayMagnitude>::QValue() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<104>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<128>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *);
template void BSTEventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *);
template void BSTEventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *);
template void BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128>>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<PlayerRadiationDamageData> BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128>>::RemoveAt(BSTArrayIterator<PlayerRadiationDamageData>);
template void BSTArray<BSTEventSink<CurrentRadiationSourceCount> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<PlayerRadiationDamageData> BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128>>::RemoveFast(BSTArrayIterator<PlayerRadiationDamageData>);
template void BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128>>::RemoveFast(unsigned int, unsigned int);
template int BSStringT<char, 22, ::FixedLengthMemoryManagementPol>::SPrintF(char const *, ...);
template bool BSStringT<char, 22, ::FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template void BSStringT<char, 22, ::FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 22, ::FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
template void BSTValueEventSource<CurrentRadiationSourceCount>::SetValue(unsigned int const &);
template void BSTValueEventSource<CurrentRadsDisplayMagnitude>::SetValue(float const &);
template void BSTValueEventSource<CurrentRadsPercentOfLethal>::SetValue(float const &);
template bool BSTOptional<float>::SetValueIfDifferent(float const &);
template bool BSTValueEventSource<CurrentRadiationSourceCount>::SetValueIfDifferent(unsigned int const &);
template bool BSTValueEventSource<CurrentRadsDisplayMagnitude>::SetValueIfDifferent(float const &);
template bool BSTValueEventSource<CurrentRadsPercentOfLethal>::SetValueIfDifferent(float const &);
template void BSTArray<float, BSTSmallArrayHeapAllocator<104>>::Swap(unsigned int, unsigned int);
template void BSTEventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *);
template void BSTEventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *);
template void BSTEventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *);
template int BSStringT<char, 22, ::FixedLengthMemoryManagementPol>::VSPrintF(char const *, char *);
template BSTArrayIterator<BSTEventSink<CurrentRadiationSourceCount> *> BSTArray<BSTEventSink<CurrentRadiationSourceCount> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<CurrentRadsDisplayMagnitude> *> BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<CurrentRadsPercentOfLethal> *> BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<PlayerRadiationDamageData> BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128>>::begin();
template BSTArrayIterator<BSTEventSink<CurrentRadiationSourceCount> *> BSTArray<BSTEventSink<CurrentRadiationSourceCount> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<CurrentRadsDisplayMagnitude> *> BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<CurrentRadsPercentOfLethal> *> BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<PlayerRadiationDamageData> BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128>>::end();

#ifdef BETAVERSION
template nsUIDebug::DebugStringMaker<float> nsUIDebug::ConstructDebugStringMaker<float>(float const &);
template nsUIDebug::DebugStringMaker<PlayerRadiationDamageData> nsUIDebug::ConstructDebugStringMaker<PlayerRadiationDamageData>(PlayerRadiationDamageData const &);
template unsigned int Find<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128>, PlayerRadiationDamageData>(BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128>> const &, PlayerRadiationDamageData const &);
template void BSTGlobalEvent::Notify<nsUIDebug::OverlayEventT<HUDRadiationOverlay>>(nsUIDebug::OverlayEventT<HUDRadiationOverlay> const &);
template ActiveEffect & mustDerefHelper::mustDerefT<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>>(BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> const &, char const *);
template ActiveEffect & mustDerefHelper::mustDerefT<ActiveEffect>(ActiveEffect *, char const *);
template EffectSetting & mustDerefHelper::mustDerefT<EffectSetting>(EffectSetting *, char const *);
template BSTArrayConstIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDRadiationOverlay>> *>::BSTArrayConstIterator(BSTEventSink<nsUIDebug::OverlayEventT<HUDRadiationOverlay>> *const *);
template BSTArrayIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDRadiationOverlay>> *>::BSTArrayIterator(BSTEventSink<nsUIDebug::OverlayEventT<HUDRadiationOverlay>> **);
template nsUIDebug::DebugStringMaker<float>::DebugStringMaker(float const &);
template nsUIDebug::DebugStringMaker<PlayerRadiationDamageData>::DebugStringMaker(PlayerRadiationDamageData const &);
template nsUIDebug::OverlayEventT<HUDRadiationOverlay>::OverlayEventT(BSTObjectArena<BSStaticStringT<384>, BSTObjectArenaHeapAlloc, 64> const &);
template nsUIDebug::UIDebugLoggerT<nsUIDebug::OverlayEventT<HUDRadiationOverlay>>::UIDebugLoggerT();
template BSTArrayConstIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDRadiationOverlay>> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDRadiationOverlay>> *>::~BSTArrayIterator();
template nsUIDebug::DebugStringMaker<float>::~DebugStringMaker();
template nsUIDebug::DebugStringMaker<PlayerRadiationDamageData>::~DebugStringMaker();
template nsUIDebug::UIDebugLoggerT<nsUIDebug::OverlayEventT<HUDRadiationOverlay>>::~UIDebugLoggerT();
template bool BSTArrayConstIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDRadiationOverlay>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDRadiationOverlay>> *> const &) const;
template BSTEventSink<nsUIDebug::OverlayEventT<HUDRadiationOverlay>> *& BSTArrayIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDRadiationOverlay>> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDRadiationOverlay>> *> & BSTArrayIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDRadiationOverlay>> *>::operator++();
template void nsUIDebug::UIDebugLoggerT<nsUIDebug::OverlayEventT<HUDRadiationOverlay>>::ClearLogStrings();
template void BSTEventSource<nsUIDebug::OverlayEventT<HUDRadiationOverlay>>::Notify(nsUIDebug::OverlayEventT<HUDRadiationOverlay> const &);
template void nsUIDebug::UIDebugLoggerT<nsUIDebug::OverlayEventT<HUDRadiationOverlay>>::SendDebugLogEvent();
template BSTArrayIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDRadiationOverlay>> *> BSTArray<BSTEventSink<nsUIDebug::OverlayEventT<HUDRadiationOverlay>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDRadiationOverlay>> *> BSTArray<BSTEventSink<nsUIDebug::OverlayEventT<HUDRadiationOverlay>> *, BSTArrayHeapAllocator>::end();
#endif
