// The inline functions and templates of headers that the original's compiler wrote out for HUDFloatingQuestMarkers.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <memory>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/interface/hud/hudfloatingquestmarkers.h"
#include "game/interface/hud/hudmarkerdata.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#include "bsmenu/components/bsgfxdisplayobject.h"
#endif

template unsigned int BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::Add<HUDFloatingQuestMarkers::QuestMarker *>(HUDFloatingQuestMarkers::QuestMarker *);
template unsigned int BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>, BSTArrayHeapAllocator>::Add<HUDFloatingQuestMarkers::QuestMarker *>(HUDFloatingQuestMarkers::QuestMarker *);
template void BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::ConstructItems<HUDFloatingQuestMarkers::QuestMarker *>(unsigned int, unsigned int, HUDFloatingQuestMarkers::QuestMarker *);
template void BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>, BSTArrayHeapAllocator>::ConstructItems<HUDFloatingQuestMarkers::QuestMarker *>(unsigned int, unsigned int, HUDFloatingQuestMarkers::QuestMarker *);
template HUDMarkerData *&& std::move<HUDMarkerData *&>(HUDMarkerData *&);
template HUDFloatingQuestMarkers::QuestMarker *&& std::move<HUDFloatingQuestMarkers::QuestMarker *&>(HUDFloatingQuestMarkers::QuestMarker *&);
template BSScrapArray<HUDMarkerData *>::BSScrapArray(unsigned int);
template BSScrapArray<HUDFloatingQuestMarkers::QuestMarker *>::BSScrapArray(unsigned int);
template BSTArray<HUDMarkerData *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<HUDFloatingQuestMarkers::QuestMarker *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<HUDMarkerData *>::BSTArrayConstIterator(HUDMarkerData *const *);
template BSTArrayConstIterator<HUDFloatingQuestMarkers::QuestMarker *>::BSTArrayConstIterator(HUDFloatingQuestMarkers::QuestMarker *const *);
template BSTArrayConstIterator<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>>::BSTArrayConstIterator(std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>> const *);
template BSTArrayIterator<HUDMarkerData *>::BSTArrayIterator(HUDMarkerData **);
template BSTArrayIterator<HUDFloatingQuestMarkers::QuestMarker *>::BSTArrayIterator(HUDFloatingQuestMarkers::QuestMarker **);
template BSTArrayIterator<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>>::BSTArrayIterator(std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>> *);
template std::_Unique_ptr_base<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>, 1>::_Unique_ptr_base(HUDFloatingQuestMarkers::QuestMarker *);
template std::default_delete<HUDFloatingQuestMarkers::QuestMarker>::default_delete();
template std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>::unique_ptr(HUDFloatingQuestMarkers::QuestMarker *);
template BSTArray<HUDMarkerData *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<HUDFloatingQuestMarkers::QuestMarker *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<HUDMarkerData *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<HUDFloatingQuestMarkers::QuestMarker *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>>::~BSTArrayConstIterator();
template BSTArrayIterator<HUDMarkerData *>::~BSTArrayIterator();
template BSTArrayIterator<HUDFloatingQuestMarkers::QuestMarker *>::~BSTArrayIterator();
template BSTArrayIterator<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>>::~BSTArrayIterator();
template std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>::~unique_ptr();
template bool BSTArrayConstIterator<HUDMarkerData *>::operator!=(BSTArrayConstIterator<HUDMarkerData *> const &) const;
template bool BSTArrayConstIterator<HUDFloatingQuestMarkers::QuestMarker *>::operator!=(BSTArrayConstIterator<HUDFloatingQuestMarkers::QuestMarker *> const &) const;
template bool BSTArrayConstIterator<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>>::operator!=(BSTArrayConstIterator<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>> const &) const;
template HUDMarkerData *& BSTArrayIterator<HUDMarkerData *>::operator*() const;
template HUDFloatingQuestMarkers::QuestMarker *& BSTArrayIterator<HUDFloatingQuestMarkers::QuestMarker *>::operator*() const;
template std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>> & BSTArrayIterator<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>>::operator*() const;
template HUDFloatingQuestMarkers::QuestMarker & std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>::operator*() const;
template BSTArrayIterator<HUDMarkerData *> & BSTArrayIterator<HUDMarkerData *>::operator++();
template BSTArrayIterator<HUDFloatingQuestMarkers::QuestMarker *> & BSTArrayIterator<HUDFloatingQuestMarkers::QuestMarker *>::operator++();
template BSTArrayIterator<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>> & BSTArrayIterator<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>>::operator++();
template void std::default_delete<HUDFloatingQuestMarkers::QuestMarker>::operator()(HUDFloatingQuestMarkers::QuestMarker *) const;
template unsigned int BSTArray<HUDMarkerData *, BSScrapArrayAllocator>::Add(HUDMarkerData *&&);
template unsigned int BSTArray<HUDFloatingQuestMarkers::QuestMarker *, BSScrapArrayAllocator>::Add(HUDFloatingQuestMarkers::QuestMarker *&&);
template unsigned int BSTArray<HUDMarkerData *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<HUDFloatingQuestMarkers::QuestMarker *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<HUDMarkerData *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<HUDFloatingQuestMarkers::QuestMarker *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<HUDMarkerData *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<HUDFloatingQuestMarkers::QuestMarker *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template HUDFloatingQuestMarkers::QuestMarker *& BSTArray<HUDFloatingQuestMarkers::QuestMarker *, BSScrapArrayAllocator>::GetLast();
template std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>> & BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>, BSTArrayHeapAllocator>::GetLast();
template bool BSTArray<HUDMarkerData *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<HUDFloatingQuestMarkers::QuestMarker *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTArray<HUDFloatingQuestMarkers::QuestMarker *, BSScrapArrayAllocator>::RemoveLast();
template void std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>::_Delete();
template BSTArrayIterator<HUDMarkerData *> BSTArray<HUDMarkerData *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<HUDFloatingQuestMarkers::QuestMarker *> BSTArray<HUDFloatingQuestMarkers::QuestMarker *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>> BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<HUDMarkerData *> BSTArray<HUDMarkerData *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<HUDFloatingQuestMarkers::QuestMarker *> BSTArray<HUDFloatingQuestMarkers::QuestMarker *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>> BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>, BSTArrayHeapAllocator>::end();
template HUDFloatingQuestMarkers::QuestMarker * std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>::get() const;
template std::default_delete<HUDFloatingQuestMarkers::QuestMarker> & std::_Unique_ptr_base<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>, 1>::get_deleter();

#ifdef BETAVERSION
template HUDFloatingQuestMarkers::QuestMarker & BSGFxDisplayObject::AddChild<BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>, BSTArrayHeapAllocator>, BSGFxDisplayObject::DisplayObjectInit>(BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>, BSTArrayHeapAllocator> &, BSGFxDisplayObject::DisplayObjectInit const &);
template HUDFloatingQuestMarkers::QuestMarker & mustDerefHelper::mustDerefT<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>>>(std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker>> const &, char const *);
template HUDMarkerData & mustDerefHelper::mustDerefT<HUDMarkerData>(HUDMarkerData *, char const *);
template HUDFloatingQuestMarkers::QuestMarker & mustDerefHelper::mustDerefT<HUDFloatingQuestMarkers::QuestMarker>(HUDFloatingQuestMarkers::QuestMarker *, char const *);
#endif
