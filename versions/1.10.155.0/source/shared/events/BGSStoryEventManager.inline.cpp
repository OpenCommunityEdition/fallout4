// The inline functions and templates of headers that the original's compiler wrote out for BGSStoryEventManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSStoryEventMember;

#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "shared/events/bgsstoryevent.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/events/bgsstoryeventmember.h"

template unsigned int BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::Add<unsigned int, void const *>(unsigned int, void const *);
template void BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::ConstructItems<unsigned int, void const *>(unsigned int, unsigned int, unsigned int, void const *);
template BGSRegisteredStoryEvent && std::move<BGSRegisteredStoryEvent &>(BGSRegisteredStoryEvent &);
template BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator>::BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator>();
template BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>();
template BSTSingletonImplicit<BGSStoryEventManager>::BSTSingletonImplicit<BGSStoryEventManager>();
template BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator>::~BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator>();
template BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::~BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>();
template BSTSingletonImplicit<BGSStoryEventManager>::~BSTSingletonImplicit<BGSStoryEventManager>();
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
