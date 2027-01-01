// The inline functions and templates of headers that the original's compiler wrote out for TESObjectBOOK.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BooksRead { struct __declspec(dllexport) Event; }
class __declspec(dllexport) TESObjectBOOK;
struct __declspec(dllexport) OBJ_BOOK;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgsmessage.h"
#include "shared/tesforms/objects/tesobjectbook.h"
#include "shared/tesforms/objects/tesobjectbook.local.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/objects/tesobjectstat.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void BSTArray<BSTEventSink<BooksRead::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BooksRead::Event> *const &>(unsigned int, unsigned int, BSTEventSink<BooksRead::Event> *const &);
template unsigned int Find<BSTEventSink<BooksRead::Event> *, ArrayEqualFunctor<BSTEventSink<BooksRead::Event> *, BSTEventSink<BooksRead::Event> *>, BSTArrayHeapAllocator, BSTEventSink<BooksRead::Event> *>(BSTArray<BSTEventSink<BooksRead::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<BooksRead::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BooksRead::Event> *, BSTEventSink<BooksRead::Event> *> const &);
template unsigned int Find<BSTEventSink<BooksRead::Event> *, BSTArrayHeapAllocator, BSTEventSink<BooksRead::Event> *>(BSTArray<BSTEventSink<BooksRead::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<BooksRead::Event> *const &);
template bool TESFile::GetChunkDataStructStream<OBJ_BOOK>(OBJ_BOOK &);
template bool TESFile::GetChunkFormID<BGSMessage>(BGSMessage *&);
template bool TESForm::InitItemT<TESObjectSTAT>(TESObjectSTAT *&, unsigned int &);
template bool TESForm::InitItemT<TESObjectSTAT>(TESObjectSTAT *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESObjectSTAT, TESForm::DefaultFormIDResolver<TESObjectSTAT>>(TESObjectSTAT *&, unsigned int &, TESForm *);
template bool IsInArray<BSTEventSink<BooksRead::Event> *, ArrayEqualFunctor<BSTEventSink<BooksRead::Event> *, BSTEventSink<BooksRead::Event> *>, BSTArrayHeapAllocator, BSTEventSink<BooksRead::Event> *>(BSTArray<BSTEventSink<BooksRead::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<BooksRead::Event> *const &, ArrayEqualFunctor<BSTEventSink<BooksRead::Event> *, BSTEventSink<BooksRead::Event> *> const &);
template bool IsInArray<BSTEventSink<BooksRead::Event> *, BSTArrayHeapAllocator, BSTEventSink<BooksRead::Event> *>(BSTArray<BSTEventSink<BooksRead::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<BooksRead::Event> *const &);
template BSTArray<BSTEventSink<BooksRead::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BooksRead::Event> *>::BSTArrayConstIterator(BSTEventSink<BooksRead::Event> *const *);
template BSTArrayIterator<BSTEventSink<BooksRead::Event> *>::BSTArrayIterator(BSTEventSink<BooksRead::Event> **);
template BSTEventSource<BooksRead::Event>::BSTEventSource();
template ConcreteFormFactory<TESObjectBOOK, 30>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESObjectBOOK, 30, 2, 1>::ConcreteObjectFormFactory(char const *);
template BSTArray<BSTEventSink<BooksRead::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BooksRead::Event> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BooksRead::Event> *>::~BSTArrayIterator();
template ConcreteFormFactory<TESObjectBOOK, 30>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESObjectBOOK, 30, 2, 1>::~ConcreteObjectFormFactory();
template bool BSTArrayConstIterator<BSTEventSink<BooksRead::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BooksRead::Event> *> const &) const;
template BSTEventSink<BooksRead::Event> *const & BSTArray<BSTEventSink<BooksRead::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<BSStringT<char, -1, ::DynamicMemoryManagementPol>, char const *>;
template BSTEventSink<BooksRead::Event> *& BSTArrayIterator<BSTEventSink<BooksRead::Event> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BooksRead::Event> *> & BSTArrayIterator<BSTEventSink<BooksRead::Event> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BooksRead::Event> *, BSTEventSink<BooksRead::Event> *>::operator()(BSTEventSink<BooksRead::Event> *const &, BSTEventSink<BooksRead::Event> *const &) const;
template TESObjectSTAT * TESForm::DefaultFormIDResolver<TESObjectSTAT>::operator()(unsigned int &);
template unsigned int BSTArray<BSTEventSink<BooksRead::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BooksRead::Event> *const &);
template unsigned int BSTArray<BSTEventSink<BooksRead::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BooksRead::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template TESForm * ConcreteFormFactory<TESObjectBOOK, 30>::Create();
template void BSTArray<BSTEventSink<BooksRead::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template ENUM_FORM_ID ConcreteFormFactory<TESObjectBOOK, 30>::GetFormID() const;
template char const * ConcreteFormFactory<TESObjectBOOK, 30>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESObjectBOOK, 30, 2, 1>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESObjectBOOK, 30, 2, 1>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESObjectBOOK, 30, 2, 1>::GetObjectType() const;
template void BSTArray<BSTEventSink<BooksRead::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BooksRead::Event>::Notify(BooksRead::Event const &);
template void BSTEventSource<BooksRead::Event>::RegisterSink(BSTEventSink<BooksRead::Event> *);
template void BSTArray<BSTEventSink<BooksRead::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<BooksRead::Event>::UnregisterSink(BSTEventSink<BooksRead::Event> *);
template BSTArrayIterator<BSTEventSink<BooksRead::Event> *> BSTArray<BSTEventSink<BooksRead::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BooksRead::Event> *> BSTArray<BSTEventSink<BooksRead::Event> *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template bool TESFile::GetChunkDataStructStream<OLD_DATA>(OLD_DATA &);
#endif
