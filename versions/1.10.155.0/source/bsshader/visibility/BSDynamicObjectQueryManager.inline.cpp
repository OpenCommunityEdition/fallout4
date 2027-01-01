// The inline functions and templates of headers that the original's compiler wrote out for BSDynamicObjectQueryManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bsshader/bspreculledobjects.h"
#include "bsshader/visibility/bsdynamicobjectquerymanager.local.h"
#include "sdk/umbra/interface/umbradefs.hpp"

template BSDynamicObjectQueryManager::QueryData && std::move<BSDynamicObjectQueryManager::QueryData &>(BSDynamicObjectQueryManager::QueryData &);
template BSScrapArray<BSDynamicObjectQueryManager::QueryData>::BSScrapArray<BSDynamicObjectQueryManager::QueryData>();
template BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>::BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>();
template BSTArray<BSDynamicObjectQueryManager::QueryData, BSScrapArrayAllocator>::BSTArray<BSDynamicObjectQueryManager::QueryData, BSScrapArrayAllocator>();
template BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>::BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>();
template BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512>::BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512>();
template BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512>::BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512>();
template BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512>::Page::Page(BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512>::Page **&);
template BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512>::Page::Page(BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512>::Page **&);
template BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>::~BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>();
template BSTArray<BSDynamicObjectQueryManager::QueryData, BSScrapArrayAllocator>::~BSTArray<BSDynamicObjectQueryManager::QueryData, BSScrapArrayAllocator>();
template BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>::~BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>();
template BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512>::~BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512>();
template BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512>::~BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512>();
template BSPreCulledObjects::ObjectRecord const & BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSDynamicObjectQueryManager::QueryData & BSTArray<BSDynamicObjectQueryManager::QueryData, BSScrapArrayAllocator>::operator[](unsigned int);
template Umbra::Vector3 const & BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<BSDynamicObjectQueryManager::QueryData, BSScrapArrayAllocator>::Add(BSDynamicObjectQueryManager::QueryData &&);
template unsigned int BSTArray<BSDynamicObjectQueryManager::QueryData, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSDynamicObjectQueryManager::QueryData, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512>::Clear(bool);
template void BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512>::Clear(bool);
template void BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSDynamicObjectQueryManager::QueryData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template char const * BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512>::PageEnd(BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512>::Page const *);
template char const * BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512>::PageEnd(BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512>::Page const *);
template BSDynamicObjectQueryManager::AddFadeNodeToLightTask const * BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512>::PageEndT(BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512>::Page const *);
template BSDynamicObjectQueryManager::RemoveFencedLightsTask const * BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512>::PageEndT(BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512>::Page const *);
template bool BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512>::QEmpty() const;
template bool BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512>::QEmpty() const;
template unsigned int BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512>::QSize() const;
template unsigned int BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512>::QSize() const;
template void BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512>::RemoveHeadPage(bool);
template void BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512>::Reserve();
template void * BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512>::Reserve();
template bool BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSDynamicObjectQueryManager::QueryData, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);

#ifdef BETAVERSION
template void BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512>::ClearFront(bool);
template void BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512>::ClearFront(bool);
#endif
