// The inline functions and templates of headers that the original's compiler wrote out for Sky.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsmain/bspointerhandle.h"
#include "game/magic/referenceeffect.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nibillboardnode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/formcomponents/tesform.h"
#include "shared/regions/tesregion.h"
#include "shared/sky/sky.h"
#include "shared/sky/sun.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#include "shared/tesforms/world/tesclimate.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesweather.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>::Add<NiTexture *>(NiTexture *);
template unsigned int BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>::Add<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>);
template TESWeather * BSBetaDyncast<TESWeather *, TESForm *>(TESForm *);
template void BSSwap<Sky::SKY_MODE>(Sky::SKY_MODE &, Sky::SKY_MODE &);
template void BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>::ConstructItems<NiTexture *>(unsigned int, unsigned int, NiTexture *);
template void BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(unsigned int, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>);
template unsigned int Find<Sky::SkyStaticRefData, ArrayEqualFunctor<Sky::SkyStaticRefData, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, unsigned int, ArrayEqualFunctor<Sky::SkyStaticRefData, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> const &);
template unsigned int Find<Sky::SkyStaticRefData, BSTArrayHeapAllocator, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template BSContainer::ForEachResult BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::ForEach<TESWeather::SkyStaticFunctor>(TESWeather::SkyStaticFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSMultiBoundNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTScatterTableEntry<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSMultiBoundNode *const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &) const;
template bool BGSLoadGameBuffer::LoadFormID<TESClimate>(TESClimate *&);
template bool BGSLoadGameBuffer::LoadFormID<TESRegion>(TESRegion *&);
template bool BGSLoadGameBuffer::LoadFormID<TESWeather>(TESWeather *&);
template Sky::SKY_MODE && std::move<Sky::SKY_MODE &>(Sky::SKY_MODE &);
template BSSimpleList<ReferenceEffect *>::BSSimpleList();
template BSSimpleList<SkySound *>::BSSimpleList(SkySound *const &);
template BSSimpleList<SkySound *>::BSSimpleList();
template BSTArray<TESRegion *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>::BSTArray();
template BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned char>::BSTTuple(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, unsigned char const &);
template NiPointer<ReferenceEffect>::NiPointer();
template BSSimpleList<ReferenceEffect *>::~BSSimpleList();
template BSSimpleList<SkySound *>::~BSSimpleList();
template BSTArray<TESRegion *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>::~BSTArray();
template NiPointer<ReferenceEffect>::~NiPointer();
template NiPointer<ReferenceEffect> & NiPointer<ReferenceEffect>::operator=(NiPointer<ReferenceEffect> const &);
template NiPointer<ReferenceEffect> & NiPointer<ReferenceEffect>::operator=(ReferenceEffect *);
template bool NiPointer<ReferenceEffect>::operator==(ReferenceEffect *) const;
template struct Emit<bool (Sky::SkyStaticRefData::*)(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >) const, &Sky::SkyStaticRefData::operator==>;
template NiPointer<NiTexture> & BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>::operator[](unsigned int);
template Sky::SkyStaticRefData & BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>::operator[](unsigned int);
template Sky::SkyStaticRefData const & BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template ReferenceEffect * NiPointer<ReferenceEffect>::operator->() const;
template TESObjectSTAT *const & BSTArrayConstIterator<TESObjectSTAT *>::operator*() const;
template BSTArrayConstIterator<TESObjectSTAT *> & BSTArrayConstIterator<TESObjectSTAT *>::operator++();
template bool ArrayEqualFunctor<Sky::SkyStaticRefData, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::operator()(Sky::SkyStaticRefData const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &) const;
template ReferenceEffect * NiPointer<ReferenceEffect>::Acquire(ReferenceEffect *);
template void BSSimpleList<SkySound *>::AddHead(SkySound *const &, BSSimpleList<SkySound *> * (*)(SkySound *, void *), void *);
template unsigned int BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<TESRegion *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESRegion *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTDefaultScatterTable<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>>>::GetAt(BSMultiBoundNode *const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &) const;
template BSTScatterTableEntry<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSMultiBoundNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSMultiBoundNode *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSMultiBoundNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSMultiBoundNode *const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &) const;
template ReferenceEffect *const & BSSimpleList<ReferenceEffect *>::GetItem() const;
template SkySound *const & BSSimpleList<SkySound *>::GetItem() const;
template BSSimpleList<SkySound *> * BSSimpleList<SkySound *>::GetNext() const;
template struct Emit<bool (BGSSaveLoadGame::*)() const, &BGSSaveLoadGame::GetPlayerLocationInvalid>;
template struct Emit<const NiPointer<BSTriShape> & (Sun::*)() const, &Sun::GetSunBaseGeo>;
template struct Emit<const NiPointer<NiBillboardNode> & (Sun::*)() const, &Sun::GetSunBaseNode>;
template struct Emit<const NiPointer<BSTriShape> & (Sun::*)() const, &Sun::GetSunGlareGeo>;
template struct Emit<const NiPointer<NiBillboardNode> & (Sun::*)() const, &Sun::GetSunGlareNode>;
template BSTScatterTableEntry<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSMultiBoundNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template struct Emit<bool (Sky::SkyStaticRefData::*)() const, &Sky::SkyStaticRefData::IsValidForCurrentWeather>;
template struct Emit<bool (Sky::SkyStaticRefData::*)() const, &Sky::SkyStaticRefData::IsValidForLastWeather>;
template void BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (Sky::SkyStaticRefData::*)() const, &Sky::SkyStaticRefData::QRefrHandle>;
template void NiPointer<ReferenceEffect>::Release(ReferenceEffect *);
template void BSSimpleList<ReferenceEffect *>::RemoveAll(void (*)(BSSimpleList<ReferenceEffect *> *, void *), void *);
template void BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template struct Emit<void (Sky::SkyStaticRefData::*)(bool), &Sky::SkyStaticRefData::SetValidForCurrentWeather>;
template struct Emit<void (Sky::SkyStaticRefData::*)(bool), &Sky::SkyStaticRefData::SetValidForLastWeather>;
template BSTArrayConstIterator<TESObjectSTAT *> BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<TESObjectSTAT *> BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template BSSimpleList<ReferenceEffect *> * BSSimpleList<ReferenceEffect *>::GetNext() const;
#endif
