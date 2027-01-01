// The inline functions and templates of headers that the original's compiler wrote out for ControlMap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IDEvent;

#include <iosfwd>
#include <xmemory0>
#include <xstring>
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputevent.h"
#include "bsdevices/controlmap.h"
#include "bsdevices/usereventdefines.h"

template void BSTArray<ControlMap::LinkedMapping, BSTArrayHeapAllocator>::ConstructItems<ControlMap::LinkedMapping const &>(unsigned int, unsigned int, ControlMap::LinkedMapping const &);
template void BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>::ConstructItems<ControlMap::UserEventMapping const &>(unsigned int, unsigned int, ControlMap::UserEventMapping const &);
template void BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::ConstructItems<UserEvents::INPUT_CONTEXT_ID const &>(unsigned int, unsigned int, UserEvents::INPUT_CONTEXT_ID const &);
template BSTArray<ControlMap::LinkedMapping, BSTArrayHeapAllocator>::BSTArray<ControlMap::LinkedMapping, BSTArrayHeapAllocator>();
template BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>::BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>();
template BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<ControlMap::LinkedMapping>::BSTArrayConstIterator(ControlMap::LinkedMapping const *);
template BSTArrayConstIterator<UserEvents::INPUT_CONTEXT_ID>::BSTArrayConstIterator(UserEvents::INPUT_CONTEXT_ID const *);
template BSTArrayConstIterator<UserEvents::INPUT_CONTEXT_ID>::BSTArrayConstIterator(BSTArrayConstIterator<UserEvents::INPUT_CONTEXT_ID> const &);
template BSTArrayIterator<ControlMap::LinkedMapping>::BSTArrayIterator(ControlMap::LinkedMapping *);
template BSTArrayIterator<UserEvents::INPUT_CONTEXT_ID>::BSTArrayIterator(UserEvents::INPUT_CONTEXT_ID *);
template BSTArrayIterator<UserEvents::INPUT_CONTEXT_ID>::BSTArrayIterator(BSTArrayIterator<UserEvents::INPUT_CONTEXT_ID> const &);
template BSTSingletonSDM<ControlMap, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<ControlMap, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<ControlMap, BSTSingletonSDMOpStaticBuffer<ControlMap>>>::BSTSingletonSDMBase<BSTSDMTraits<ControlMap, BSTSingletonSDMOpStaticBuffer<ControlMap>>>();
template BSTSingletonSDMOpStaticBuffer<ControlMap>::BSTSingletonSDMOpStaticBuffer<ControlMap>();
template BSTArray<ControlMap::LinkedMapping, BSTArrayHeapAllocator>::~BSTArray<ControlMap::LinkedMapping, BSTArrayHeapAllocator>();
template BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>::~BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>();
template BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::~BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<ControlMap::LinkedMapping>::~BSTArrayConstIterator<ControlMap::LinkedMapping>();
template BSTArrayConstIterator<UserEvents::INPUT_CONTEXT_ID>::~BSTArrayConstIterator<UserEvents::INPUT_CONTEXT_ID>();
template BSTArrayIterator<ControlMap::LinkedMapping>::~BSTArrayIterator<ControlMap::LinkedMapping>();
template BSTArrayIterator<UserEvents::INPUT_CONTEXT_ID>::~BSTArrayIterator<UserEvents::INPUT_CONTEXT_ID>();
template BSTSingletonSDM<ControlMap, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<ControlMap, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<ControlMap, BSTSingletonSDMOpStaticBuffer<ControlMap>>>::~BSTSingletonSDMBase<BSTSDMTraits<ControlMap, BSTSingletonSDMOpStaticBuffer<ControlMap>>>();
template BSTSingletonSDMOpStaticBuffer<ControlMap>::~BSTSingletonSDMOpStaticBuffer<ControlMap>();
template bool BSTArrayConstIterator<ControlMap::LinkedMapping>::operator!=(BSTArrayConstIterator<ControlMap::LinkedMapping> const &) const;
template bool BSTArrayConstIterator<UserEvents::INPUT_CONTEXT_ID>::operator!=(BSTArrayConstIterator<UserEvents::INPUT_CONTEXT_ID> const &) const;
template ControlMap::UserEventMapping & BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>::operator[](unsigned int);
template ControlMap::UserEventMapping const & BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template UserEvents::INPUT_CONTEXT_ID const & BSTArrayConstIterator<UserEvents::INPUT_CONTEXT_ID>::operator*() const;
template ControlMap::LinkedMapping & BSTArrayIterator<ControlMap::LinkedMapping>::operator*() const;
template UserEvents::INPUT_CONTEXT_ID & BSTArrayIterator<UserEvents::INPUT_CONTEXT_ID>::operator*() const;
template BSTArrayIterator<ControlMap::LinkedMapping> & BSTArrayIterator<ControlMap::LinkedMapping>::operator++();
template BSTArrayConstIterator<UserEvents::INPUT_CONTEXT_ID> & BSTArrayConstIterator<UserEvents::INPUT_CONTEXT_ID>::operator--();
template BSTArrayIterator<UserEvents::INPUT_CONTEXT_ID> & BSTArrayIterator<UserEvents::INPUT_CONTEXT_ID>::operator--();
template unsigned int BSTArray<ControlMap::LinkedMapping, BSTArrayHeapAllocator>::Add(ControlMap::LinkedMapping const &);
template unsigned int BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::Add(UserEvents::INPUT_CONTEXT_ID const &);
template unsigned int BSTArray<ControlMap::LinkedMapping, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<ControlMap::LinkedMapping, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<ControlMap::LinkedMapping, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<UserEvents::INPUT_CONTEXT_ID>);
template UserEvents::INPUT_CONTEXT_ID & BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::GetLast();
template bool BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>::Insert(unsigned int, ControlMap::UserEventMapping const &);
template bool BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::Insert(unsigned int, UserEvents::INPUT_CONTEXT_ID const &);
template bool BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template bool BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BSTArrayIterator<UserEvents::INPUT_CONTEXT_ID> BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::RBegin();
template BSTArrayIterator<UserEvents::INPUT_CONTEXT_ID> BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::REnd();
template void BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<UserEvents::INPUT_CONTEXT_ID> BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<UserEvents::INPUT_CONTEXT_ID>);
template bool BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template BSTArrayIterator<int> BSTArray<int, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<ControlMap::LinkedMapping> BSTArray<ControlMap::LinkedMapping, BSTArrayHeapAllocator>::begin();
template void std::basic_string<char, std::char_traits<char>, std::allocator<char>>::clear();
template BSTArrayIterator<int> BSTArray<int, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<ControlMap::LinkedMapping> BSTArray<ControlMap::LinkedMapping, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<UserEvents::INPUT_CONTEXT_ID> BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::end();
template unsigned __int64 std::basic_string<char, std::char_traits<char>, std::allocator<char>>::find(char, unsigned __int64) const;
