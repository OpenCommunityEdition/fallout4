// The inline functions and templates of headers that the original's compiler wrote out for HelpMessageManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSMessage;

#include <new>
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstscattertable.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/helpmessagemanager.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/gameplay/bgsmessage.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::ConstructItems<HelpMessageManager::Data const &>(unsigned int, unsigned int, HelpMessageManager::Data const &);
template unsigned int Find<HelpMessageManager::Data, ArrayEqualFunctor<HelpMessageManager::Data, BGSMessage const *>, BSTArrayHeapAllocator, BGSMessage const *>(BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator> const &, BGSMessage const *const &, unsigned int, ArrayEqualFunctor<HelpMessageManager::Data, BGSMessage const *> const &);
template unsigned int Find<HelpMessageManager::Data, ArrayEqualFunctor<HelpMessageManager::Data, BSFixedString>, BSTArrayHeapAllocator, BSFixedString>(BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator> const &, BSFixedString const &, unsigned int, ArrayEqualFunctor<HelpMessageManager::Data, BSFixedString> const &);
template unsigned int Find<HelpMessageManager::Data, BSTArrayHeapAllocator, BGSMessage const *>(BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator> const &, BGSMessage const *const &);
template unsigned int Find<HelpMessageManager::Data, BSTArrayHeapAllocator, BSFixedString>(BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator> const &, BSFixedString const &);
template unsigned int HelpMessageManager::FindDataAndPreventCompletionEvent<BGSMessage const *>(BGSMessage const *const &);
template unsigned int HelpMessageManager::FindDataAndPreventCompletionEvent<BSFixedString>(BSFixedString const &);
template bool BGSLoadGameBuffer::LoadFormID<BGSMessage const>(BGSMessage const *&);
template BSTArrayConstIterator<HelpMessageManager::Data>::BSTArrayConstIterator(HelpMessageManager::Data const *);
template BSTArrayIterator<HelpMessageManager::Data>::BSTArrayIterator(HelpMessageManager::Data *);
template BSTArrayConstIterator<HelpMessageManager::Data>::~BSTArrayConstIterator();
template BSTArrayIterator<HelpMessageManager::Data>::~BSTArrayIterator();
template struct Emit<bool (HelpMessageManager::Data::*)(const BSFixedString &) const, &HelpMessageManager::Data::operator==>;
template struct Emit<bool (HelpMessageManager::Data::*)(const BGSMessage *) const, &HelpMessageManager::Data::operator==>;
template bool BSTArrayConstIterator<HelpMessageManager::Data>::operator!=(BSTArrayConstIterator<HelpMessageManager::Data> const &) const;
template HelpMessageManager::Data & BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::operator[](unsigned int);
template HelpMessageManager::Data const & BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template HelpMessageManager::Data & BSTArrayIterator<HelpMessageManager::Data>::operator*() const;
template BSTArrayIterator<HelpMessageManager::Data> & BSTArrayIterator<HelpMessageManager::Data>::operator++();
template bool ArrayEqualFunctor<HelpMessageManager::Data, BGSMessage const *>::operator()(HelpMessageManager::Data const &, BGSMessage const *const &) const;
template bool ArrayEqualFunctor<HelpMessageManager::Data, BSFixedString>::operator()(HelpMessageManager::Data const &, BSFixedString const &) const;
template unsigned int BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::Add(HelpMessageManager::Data const &);
template unsigned int BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<unsigned int (HelpMessageManager::Data::*)() const, &HelpMessageManager::Data::QMessageConversionFailures>;
template void BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<HelpMessageManager::Data> BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<HelpMessageManager::Data> BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::end();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) HelpMessageManager::Data(); }
#pragma inline_depth()
