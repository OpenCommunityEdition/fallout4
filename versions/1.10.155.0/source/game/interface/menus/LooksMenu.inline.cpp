// The inline functions and templates of headers that the original's compiler wrote out for LooksMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ButtonEvent;
class __declspec(dllexport) InputEvent;
class __declspec(dllexport) LooksMenuEvent;
class __declspec(dllexport) BGSChargenUtils;
class __declspec(dllexport) IDEvent;
class __declspec(dllexport) MenuCursor;
struct __declspec(dllexport) LooksInputRepeatHandler;
class __declspec(dllexport) LooksMenuEventHelper;
class __declspec(dllexport) ActorState;
class __declspec(dllexport) PlayerCharacter;

#include <memory>
#include <new>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bsdevices/bsinputevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmain/setting.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/imenu.h"
#include "bsmenu/menucursor.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsresource/bsresourceutil.h"
#include "bsscript/bsscriptconstants.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "game/dialogue/menutopic.h"
#include "game/interface/menus/looksmenu.h"
#include "game/misc/chargenutils.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/gameplay/bgscolorform.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSCRC32::CRC<BGSHeadPart::HeadPartType>(BGSHeadPart::HeadPartType const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSHeadPart::HeadPartType>(BGSHeadPart::HeadPartType const &, unsigned int, BSIntToType<4>);
template void BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ChargenCharacterUpdateEvent> *const &>(unsigned int, unsigned int, BSTEventSink<ChargenCharacterUpdateEvent> *const &);
template void BSTArray<BSTEventSink<LooksMenuEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<LooksMenuEvent> *const &>(unsigned int, unsigned int, BSTEventSink<LooksMenuEvent> *const &);
template void BSTHashMapBase<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>>::CopyTo<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>>(BSTHashMapBase<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>> &) const;
template unsigned int Find<BSTEventSink<ChargenCharacterUpdateEvent> *, ArrayEqualFunctor<BSTEventSink<ChargenCharacterUpdateEvent> *, BSTEventSink<ChargenCharacterUpdateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ChargenCharacterUpdateEvent> *>(BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ChargenCharacterUpdateEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ChargenCharacterUpdateEvent> *, BSTEventSink<ChargenCharacterUpdateEvent> *> const &);
template unsigned int Find<BSTEventSink<ChargenCharacterUpdateEvent> *, BSTArrayHeapAllocator, BSTEventSink<ChargenCharacterUpdateEvent> *>(BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ChargenCharacterUpdateEvent> *const &);
template unsigned int Find<BSTEventSink<LooksMenuEvent> *, ArrayEqualFunctor<BSTEventSink<LooksMenuEvent> *, BSTEventSink<LooksMenuEvent> *>, BSTArrayHeapAllocator, BSTEventSink<LooksMenuEvent> *>(BSTArray<BSTEventSink<LooksMenuEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<LooksMenuEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<LooksMenuEvent> *, BSTEventSink<LooksMenuEvent> *> const &);
template unsigned int Find<BSTEventSink<LooksMenuEvent> *, BSTArrayHeapAllocator, BSTEventSink<LooksMenuEvent> *>(BSTArray<BSTEventSink<LooksMenuEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<LooksMenuEvent> *const &);
template void BSTHashMapBase<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>>::ForEach<BSTHashMapBase<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>>::CopyKV<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>>>(BSTHashMapBase<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>>::CopyKV<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>> const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ForEachImpl<BSTHashMapBase<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>>::CopyKV<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>>>(BSTHashMapBase<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>>::CopyKV<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>> const &) const;
template bool IsInArray<BSTEventSink<ChargenCharacterUpdateEvent> *, ArrayEqualFunctor<BSTEventSink<ChargenCharacterUpdateEvent> *, BSTEventSink<ChargenCharacterUpdateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ChargenCharacterUpdateEvent> *>(BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ChargenCharacterUpdateEvent> *const &, ArrayEqualFunctor<BSTEventSink<ChargenCharacterUpdateEvent> *, BSTEventSink<ChargenCharacterUpdateEvent> *> const &);
template bool IsInArray<BSTEventSink<ChargenCharacterUpdateEvent> *, BSTArrayHeapAllocator, BSTEventSink<ChargenCharacterUpdateEvent> *>(BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ChargenCharacterUpdateEvent> *const &);
template bool IsInArray<BSTEventSink<LooksMenuEvent> *, ArrayEqualFunctor<BSTEventSink<LooksMenuEvent> *, BSTEventSink<LooksMenuEvent> *>, BSTArrayHeapAllocator, BSTEventSink<LooksMenuEvent> *>(BSTArray<BSTEventSink<LooksMenuEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<LooksMenuEvent> *const &, ArrayEqualFunctor<BSTEventSink<LooksMenuEvent> *, BSTEventSink<LooksMenuEvent> *> const &);
template bool IsInArray<BSTEventSink<LooksMenuEvent> *, BSTArrayHeapAllocator, BSTEventSink<LooksMenuEvent> *>(BSTArray<BSTEventSink<LooksMenuEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<LooksMenuEvent> *const &);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BGSHeadPart::HeadPartType const &, unsigned int const &)>(void (&)(BGSHeadPart::HeadPartType const &, unsigned int const &), bool);
template bool BSResource::QFailed<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>>(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSHeadPart::HeadPartType const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BGSHeadPart::HeadPartType const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[46]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[46]);
template BSTArray<unsigned char, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<LooksMenuEvent> *>::BSTArrayConstIterator(BSTEventSink<LooksMenuEvent> *const *);
template BSTArrayIterator<BSTEventSink<LooksMenuEvent> *>::BSTArrayIterator(BSTEventSink<LooksMenuEvent> **);
template BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>::BSTDefaultScatterTable();
template BSTHashMap<BGSHeadPart::HeadPartType, unsigned int, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>>::BSTHashMapBase();
template BSTScatterTable<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BGSHeadPart::HeadPartType, unsigned int>::BSTScatterTableDefaultKVStorage(BGSHeadPart::HeadPartType const &, unsigned int const &);
template BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BGSHeadPart::HeadPartType const &, unsigned int const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTHashMapBase<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>>::CopyKV<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>>::CopyKV(BSTHashMapBase<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>> *);
template TMenuFactory<LooksMenu, g_pLooksMenuNameA>::TMenuFactory(void (*)());
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> const *);
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> const *);
#endif
template BSTArray<unsigned char, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<LooksMenuEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<LooksMenuEvent> *>::~BSTArrayIterator();
template BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>::~BSTDefaultScatterTable();
template BSTEventSink<ChargenCharacterUpdateEvent>::~BSTEventSink();
template BSTHashMap<BGSHeadPart::HeadPartType, unsigned int, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>>::~BSTHashMapBase();
template BSTScatterTable<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::~Iterator();
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned int const &);
template bool BSTArrayConstIterator<BSTEventSink<LooksMenuEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<LooksMenuEvent> *> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template unsigned char & BSTArray<unsigned char, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTEventSink<ChargenCharacterUpdateEvent> *const & BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<LooksMenuEvent> *const & BSTArray<BSTEventSink<LooksMenuEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSColorForm *const & BSTArray<BGSColorForm *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<LooksMenuEvent> *& BSTArrayIterator<BSTEventSink<LooksMenuEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<LooksMenuEvent> *> & BSTArrayIterator<BSTEventSink<LooksMenuEvent> *>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template bool ArrayEqualFunctor<BSTEventSink<ChargenCharacterUpdateEvent> *, BSTEventSink<ChargenCharacterUpdateEvent> *>::operator()(BSTEventSink<ChargenCharacterUpdateEvent> *const &, BSTEventSink<ChargenCharacterUpdateEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<LooksMenuEvent> *, BSTEventSink<LooksMenuEvent> *>::operator()(BSTEventSink<LooksMenuEvent> *const &, BSTEventSink<LooksMenuEvent> *const &) const;
template BSContainer::ForEachResult BSTHashMapBase<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>>::CopyKV<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>>::operator()(BGSHeadPart::HeadPartType const &, unsigned int const &) const;
template unsigned int BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ChargenCharacterUpdateEvent> *const &);
template unsigned int BSTArray<BSTEventSink<LooksMenuEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<LooksMenuEvent> *const &);
template unsigned int BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<LooksMenuEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>>::Begin();
template BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl();
template BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<unsigned char, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<LooksMenuEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>>::Clear(bool);
template struct Emit<void (LooksMenu::QueuedPresetIntensityChangeData::*)(), &LooksMenu::QueuedPresetIntensityChangeData::Clear>;
template struct Emit<void (LooksMenu::QueuedSaveData::*)(), &LooksMenu::QueuedSaveData::Clear>;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTArray<unsigned char, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BGSHeadPart::HeadPartType const &, unsigned int const &);
template IMenu * TMenuFactory<LooksMenu, g_pLooksMenuNameA>::CreateMenu(UIMessage const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<unsigned char, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<LooksMenuEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> const *);
template unsigned int BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>::Hash(BGSHeadPart::HeadPartType const &) const;
template BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<LooksMenuEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BGSHeadPart::HeadPartType const &, unsigned int const &);
template void BSTEventSource<LooksMenuEvent>::Notify(LooksMenuEvent const &);
template bool BSTSingletonSDMBase<BSTSDMTraits<BSInputDeviceManager, BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<MenuCursor, BSTSingletonSDMOpStaticBuffer<MenuCursor>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager, BSTSingletonSDMOpStaticBuffer<MenuTopicManager>>>::QInitialized();
template LooksMenuEventHelper & BSTSingletonSDM<LooksMenuEventHelper, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template LooksMenuEventHelper & BSTSingletonSDMBase<BSTSDMTraits<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>>>::QInstance();
template LooksMenuEventHelper *& BSTSingletonSDMBase<BSTSDMTraits<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>>>::QInstancePtr();
template BGSHeadPart::HeadPartType const & BSTScatterTableDefaultKVStorage<BGSHeadPart::HeadPartType, unsigned int>::QKey() const;
template BGSHeadPart::HeadPartType const & BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template unsigned int const & BSTScatterTableDefaultKVStorage<BGSHeadPart::HeadPartType, unsigned int>::QValue() const;
template unsigned int const & BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTEventSource<ChargenCharacterUpdateEvent>::RegisterSink(BSTEventSink<ChargenCharacterUpdateEvent> *);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<LooksMenuEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, unsigned int>>>::SetAt(BGSHeadPart::HeadPartType const &, unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BGSHeadPart::HeadPartType const &, unsigned int const &);
template bool BSTArray<unsigned char, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BGSHeadPart::HeadPartType, unsigned int>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>::SetValue(unsigned int const &);
template void BSTEventSource<ChargenCharacterUpdateEvent>::UnregisterSink(BSTEventSink<ChargenCharacterUpdateEvent> *);
template BSTArrayIterator<BSTEventSink<LooksMenuEvent> *> BSTArray<BSTEventSink<LooksMenuEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<LooksMenuEvent> *> BSTArray<BSTEventSink<LooksMenuEvent> *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSHeadPart::HeadPartType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSHeadPart::HeadPartType, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) LooksMenu::QueuedPresetIntensityChangeData(); }
void EmitCall2(void *p) { ::new (p) LooksMenu::QueuedSaveData(); }
#pragma inline_depth()
