// The inline functions and templates of headers that the original's compiler wrote out for BGSMod_Container.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BGSMod { namespace Property { class __declspec(dllexport) Mod; } }
class __declspec(dllexport) Setting;
namespace BGSMod { class __declspec(dllexport) Container; }
namespace BGSMod { namespace Attachment { class __declspec(dllexport) Mod; } }
#ifdef BETAVERSION
class __declspec(dllexport) TESForm;
class __declspec(dllexport) TESBoundObject;
class __declspec(dllexport) BGSKeyword;
#endif

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsrandom.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsdatabuffer.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsbasicstreamer.h"
#include "shared/formcomponents/bgsmod_container.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/bgsmod_property.h"
#ifdef BETAVERSION
#include "shared/tesforms/objects/tesobject.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><unsigned char>(unsigned char &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><bool>(bool &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<<unsigned char>(unsigned char);
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<<unsigned int>(unsigned int);
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<<bool>(bool);
template bool operator==<BGSKeyword const *, unsigned int>(BSTTuple<BGSKeyword const *, unsigned int> const &, BSTTuple<BGSKeyword const *, unsigned int> const &);
template unsigned int AddUnique<BGSKeyword const *, BSScrapArrayAllocator>(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> &, BGSKeyword const *const &);
template unsigned int AddUnique<BSTTuple<BGSKeyword const *, unsigned int>, BSScrapArrayAllocator>(BSTArray<BSTTuple<BGSKeyword const *, unsigned int>, BSScrapArrayAllocator> &, BSTTuple<BGSKeyword const *, unsigned int> const &);
template BGSMod::Attachment::Instance * BSTDataBuffer<2, BSDataBufferHeapAllocator>::AllocateBlock<BGSMod::Attachment::Instance>(unsigned char, unsigned int);
template BGSMod::Property::Mod * BSTDataBuffer<2, BSDataBufferHeapAllocator>::AllocateBlock<BGSMod::Property::Mod>(unsigned char, unsigned int);
template void BSTArray<unsigned int, BSScrapArrayAllocator>::ConstructItems<unsigned int const &>(unsigned int, unsigned int, unsigned int const &);
template void BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::ConstructItems<BGSKeyword const *const &>(unsigned int, unsigned int, BGSKeyword const *const &);
template void BSTArray<BSTTuple<BGSKeyword const *, unsigned int>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<BGSKeyword const *, unsigned int> const &>(unsigned int, unsigned int, BSTTuple<BGSKeyword const *, unsigned int> const &);
template void BSTArray<BGSMod::Attachment::Instance, BSScrapArrayAllocator>::ConstructItems<BGSMod::Attachment::Instance const &>(unsigned int, unsigned int, BGSMod::Attachment::Instance const &);
template unsigned int Find<BSTTuple<BGSKeyword const *, unsigned int>, ArrayEqualFunctor<BSTTuple<BGSKeyword const *, unsigned int>, BSTTuple<BGSKeyword const *, unsigned int>>, BSScrapArrayAllocator, BSTTuple<BGSKeyword const *, unsigned int>>(BSTArray<BSTTuple<BGSKeyword const *, unsigned int>, BSScrapArrayAllocator> const &, BSTTuple<BGSKeyword const *, unsigned int> const &, unsigned int, ArrayEqualFunctor<BSTTuple<BGSKeyword const *, unsigned int>, BSTTuple<BGSKeyword const *, unsigned int>> const &);
template unsigned int Find<BSTTuple<BGSKeyword const *, unsigned int>, BSScrapArrayAllocator, BSTTuple<BGSKeyword const *, unsigned int>>(BSTArray<BSTTuple<BGSKeyword const *, unsigned int>, BSScrapArrayAllocator> const &, BSTTuple<BGSKeyword const *, unsigned int> const &);
template BGSMod::Attachment::Instance * BSTDataBuffer<2, BSDataBufferHeapAllocator>::GetBuffer<BGSMod::Attachment::Instance>(unsigned char, unsigned int &) const;
template bool TESForm::InitItemT<BGSMod::Attachment::Mod>(BGSMod::Attachment::Mod *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSMod::Attachment::Mod, TESForm::DefaultFormIDResolver<BGSMod::Attachment::Mod>>(BGSMod::Attachment::Mod *&, unsigned int &, TESForm *);
template BGSKeyword * BGSDefaultObject::QFormT<BGSKeyword>() const;
template bool RemoveFirstEqual<BGSKeyword const *, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword const *>, BSScrapArrayAllocator, BGSKeyword const *>(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> &, BGSKeyword const *const &, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword const *> const &);
template bool RemoveFirstEqual<BGSKeyword const *, BSScrapArrayAllocator, BGSKeyword const *>(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> &, BGSKeyword const *const &);
template BGSMod::Attachment::Instance * BSTDataBuffer<2, BSDataBufferHeapAllocator>::_GetBuffer<BGSMod::Attachment::Instance>(unsigned int) const;
template BSScrapArray<unsigned int>::BSScrapArray(unsigned int);
template BSScrapArray<BSTTuple<BGSKeyword const *, unsigned int>>::BSScrapArray();
template BSScrapArray<BGSMod::Attachment::Instance>::BSScrapArray();
template BSTArray<unsigned int, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<BGSKeyword const *, unsigned int>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BGSMod::Attachment::Instance, BSScrapArrayAllocator>::BSTArray();
template BSTDataBuffer<2, BSDataBufferHeapAllocator>::BSTDataBuffer(unsigned int);
template BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTTuple<BGSKeyword const *, unsigned int>::BSTTuple(BGSKeyword const *const &, unsigned int const &);
template BSTTuple<BGSKeyword const *, unsigned int>::BSTTuple(BSTTuple<BGSKeyword const *, unsigned int> const &);
template SettingT<GameSettingCollection>::SettingT(char const *, int);
template BSTDataBuffer<2, BSDataBufferHeapAllocator>::Block::Block(unsigned char, unsigned int);
template BSTDataBuffer<2, BSDataBufferHeapAllocator>::Block::Block();
template BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BGSMod::Attachment::Instance *, BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<BSTTuple<BGSKeyword const *, unsigned int>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BGSMod::Attachment::Instance, BSScrapArrayAllocator>::~BSTArray();
template BSTDataBuffer<2, BSDataBufferHeapAllocator>::~BSTDataBuffer();
template BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template bool BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template unsigned int const & BSTArray<unsigned int, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BGSMod::Container const *const & BSTArray<BGSMod::Container const *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<BGSKeyword const *, unsigned int> const & BSTArray<BSTTuple<BGSKeyword const *, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BGSMod::Attachment::Instance & BSTArray<BGSMod::Attachment::Instance, BSScrapArrayAllocator>::operator[](unsigned int);
template unsigned int const & BSTArrayConstIterator<unsigned int>::operator*() const;
template BGSMod::Attachment::Instance & BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayConstIterator<unsigned int> & BSTArrayConstIterator<unsigned int>::operator++();
template BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool ArrayEqualFunctor<BSTTuple<BGSKeyword const *, unsigned int>, BSTTuple<BGSKeyword const *, unsigned int>>::operator()(BSTTuple<BGSKeyword const *, unsigned int> const &, BSTTuple<BGSKeyword const *, unsigned int> const &) const;
template BGSMod::Attachment::Mod * TESForm::DefaultFormIDResolver<BGSMod::Attachment::Mod>::operator()(unsigned int &);
template unsigned int BSTArray<unsigned int, BSScrapArrayAllocator>::Add(unsigned int const &);
template unsigned int BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::Add(BGSKeyword const *const &);
template unsigned int BSTArray<BSTTuple<BGSKeyword const *, unsigned int>, BSScrapArrayAllocator>::Add(BSTTuple<BGSKeyword const *, unsigned int> const &);
template unsigned int BSTArray<BGSMod::Attachment::Instance, BSScrapArrayAllocator>::Add(BGSMod::Attachment::Instance const &);
template unsigned int BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Add(BGSMod::Attachment::Instance const &);
template unsigned int BSTArray<unsigned int, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BGSKeyword const *, unsigned int>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSMod::Attachment::Instance, BSScrapArrayAllocator>::AddUninitialized();
template struct Emit<unsigned int (*)(unsigned int, unsigned char), &BSMAX>;
template BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<BSTTuple<BGSKeyword const *, unsigned int>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSMod::Attachment::Instance, BSScrapArrayAllocator>::Clear(bool);
template void BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTArray<BSTTuple<BGSKeyword const *, unsigned int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSMod::Attachment::Instance, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::End() const;
template void BSTDataBuffer<2, BSDataBufferHeapAllocator>::FreeBuffer();
template void BSTArray<BGSMod::Attachment::Instance, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template char const * BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BGSMod::Attachment::Instance const * BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned short BSStreamer::BaseT<BSStreamer::ScrapAllocator>::QVersion() const;
template struct Emit<int (*)(int, int), &RandomInt>;
template void BSTArray<BGSMod::Attachment::Instance, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template void BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Reserve();
template bool BSTDataBuffer<2, BSDataBufferHeapAllocator>::SetSize(unsigned int);
template void BSStreamer::BaseT<BSStreamer::ScrapAllocator>::Write(unsigned char const *, unsigned int);
template void BSTDataBuffer<2, BSDataBufferHeapAllocator>::_AllocateBuffer(unsigned int);
template BSTArrayConstIterator<unsigned int> BSTArray<unsigned int, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<unsigned int> BSTArray<unsigned int, BSScrapArrayAllocator>::end() const;

#ifdef BETAVERSION
template BSTTuple<BGSKeyword *, unsigned int> const & BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int) const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BGSMod::Container::Data(); }
void EmitCall2(void *p) { ::new (p) BGSMod::Attachment::Mod::Data(); }
#pragma inline_depth()
