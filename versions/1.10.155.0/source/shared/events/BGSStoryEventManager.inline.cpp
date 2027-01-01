// The inline functions and templates of headers that the original's compiler wrote out for BGSStoryEventManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSStoryEventMember;
#ifdef BETAVERSION
class __declspec(dllexport) BGSStoryEventDebugText;
#endif

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/events/bgsstoryevent.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/events/bgsstoryeventmember.h"
#ifdef BETAVERSION
#include "bscore/bstarrayalg.h"
#endif

template unsigned int BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::Add<unsigned int, void const *>(unsigned int, void const *);
template void BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::ConstructItems<unsigned int, void const *>(unsigned int, unsigned int, unsigned int, void const *);
template BGSRegisteredStoryEvent && std::move<BGSRegisteredStoryEvent &>(BGSRegisteredStoryEvent &);
template BSStringT<char, -1, ::DynamicMemoryManagementPol>::BSStringT(BSStringT<char, -1, ::DynamicMemoryManagementPol> const &);
template BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::BSTArray();
template BSTSingletonImplicit<BGSStoryEventManager>::BSTSingletonImplicit();
template BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::~BSTArray();
template BSTSingletonImplicit<BGSStoryEventManager>::~BSTSingletonImplicit();
template BGSRegisteredStoryEvent const & BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSStoryEvent & BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSStoryEvent const & BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSStoryEventMember const & BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator>::Add(BGSRegisteredStoryEvent &&);
template unsigned int BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::SetSize(unsigned int);

#ifdef BETAVERSION
template unsigned int BSTArray<BGSStoryEventDebugText, BSTArrayHeapAllocator>::Add<BGSStoryEvent, unsigned __int64>(BGSStoryEvent, unsigned __int64);
template void AllocateSufficient<BGSStoryEventDebugText, BSTArrayHeapAllocator>(BSTArray<BGSStoryEventDebugText, BSTArrayHeapAllocator> &, unsigned int);
template void BSTArray<BGSStoryEventDebugText, BSTArrayHeapAllocator>::ConstructItems<BGSStoryEvent, unsigned __int64>(unsigned int, unsigned int, BGSStoryEvent, unsigned __int64);
template BSTArray<BGSStoryEventDebugText, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSStoryEventDebugText, BSTArrayHeapAllocator>::~BSTArray();
template BGSStoryEventDebugText & BSTArray<BGSStoryEventDebugText, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<BGSStoryEventDebugText, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSStoryEventDebugText, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSStoryEventDebugText, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSStoryEventDebugText, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<BGSStoryEventDebugText, BSTArrayHeapAllocator>::QAllocSize() const;
template void BSTArray<BGSStoryEventDebugText, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTArray<BGSStoryEventDebugText, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
#endif
