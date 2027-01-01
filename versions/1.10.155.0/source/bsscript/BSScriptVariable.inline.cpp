// The inline functions and templates of headers that the original's compiler wrote out for BSScriptVariable.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { class __declspec(dllexport) TypeInfo; }

#include <functional>
#include <xtr1common>
#include "bscore/bscoretypes.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscrapset.h"
#include "bsscript/bsscriptarray.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptstruct.h"
#include "bsscript/bsscriptstructtypeinfo.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

template void BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, unsigned __int64 const &, unsigned __int64 const &, BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(unsigned __int64 const &, unsigned __int64 const &, BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSScript::ErrorLogger::PostError<std::function<void (BSFixedString &)>>(std::function<void (BSFixedString &)> const &, BSScript::ErrorLogger::Severity);
template bool BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Search<BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node const *, unsigned __int64 const &, BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SearchAtRoot<BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(unsigned __int64 const &, BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &) const;
template bool BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl<BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(unsigned __int64 const &, unsigned __int64 const &, BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTBTree<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree();
template BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, unsigned __int64, BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase();
template BSTScrapSet<unsigned __int64>::BSTScrapSet();
template BSTSmartPointer<BSScript::Array, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSScript::Array *);
template BSTSmartPointer<BSScript::Struct, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSScript::Struct *);
template BSScript::Internal::CachedErrorMessageImpl<std::function<void (BSFixedString &)>>::CachedErrorMessageImpl(std::function<void (BSFixedString &)> const &);
template BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTScrapSet<unsigned __int64>::Entry::Entry(BSTScrapSet<unsigned __int64>::Entry const &);
template BSTScrapSet<unsigned __int64>::Entry::Entry();
template BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSTBTree<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree();
template BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, unsigned __int64, BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase();
template BSTScrapSet<unsigned __int64>::~BSTScrapSet();
template BSScript::Internal::CachedErrorMessageImpl<std::function<void (BSFixedString &)>>::~CachedErrorMessageImpl();
template BSTScrapSet<unsigned __int64>::Entry::~Entry();
template BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(unsigned __int64 const &);
template BSTScrapSet<unsigned __int64>::Entry const & BSTScrapSet<unsigned __int64>::Entry::operator=(BSTScrapSet<unsigned __int64>::Entry const &);
template BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(unsigned __int64 const &);
template bool BSTSmartPointer<BSScript::Struct, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSScript::Array, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSScript::Array const *) const;
template bool BSTSmartPointer<BSScript::StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSScript::StructTypeInfo const *) const;
template bool BSTSmartPointer<BSScript::Array, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSScript::Array const *) const;
template bool std::_Func_class<bool, BSScript::Object const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(BSScript::Object const &) const;
template BSContainer::ForEachResult BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(unsigned __int64 const &, unsigned __int64 const &);
template void BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(unsigned __int64 const &);
template BSScript::Struct * BSTSmartPointerIntrusiveRefCount<BSScript::Struct>::Acquire(BSScript::Struct *);
template bool BSTScrapSet<unsigned __int64>::AddElement(unsigned __int64 const &);
template void BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template void BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template void BSScript::Internal::CachedErrorMessageImpl<std::function<void (BSFixedString &)>>::GetErrorMsg(BSFixedString &) const;
template bool BSTScrapSet<unsigned __int64>::GetIsElement(unsigned __int64 const &) const;
template BSScript::Array * BSTSmartPointer<BSScript::Array, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template BSScript::Struct * BSTSmartPointer<BSScript::Struct, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template void BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, unsigned __int64, BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::QContainsKey(unsigned __int64 const &) const;
template bool BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::QContainsKeyImpl(unsigned __int64 const &) const;
template unsigned __int64 const & BSTScrapSet<unsigned __int64>::Entry::QKey() const;
template BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template unsigned __int64 const & BSTScrapSet<unsigned __int64>::Entry::QValue() const;
template void BSTScrapSet<unsigned __int64>::Entry::Set(unsigned __int64 const &, unsigned __int64 const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, unsigned __int64, BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAt(unsigned __int64 const &, unsigned __int64 const &);
template bool BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl(unsigned __int64 const &, unsigned __int64 const &);
template void BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTScrapSet<unsigned __int64>::Entry::SetValue(unsigned __int64 const &);
template void BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<unsigned __int64, unsigned __int64, BSTScrapSet<unsigned __int64>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
