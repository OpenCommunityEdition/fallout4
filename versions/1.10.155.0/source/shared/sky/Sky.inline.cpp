// The inline functions and templates of headers that the original's compiler wrote out for Sky.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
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
#include "shared/misc/xgamesetting.h"
#include "shared/regions/tesregion.h"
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
template TESWeather * BSBetaDyncast<TESWeather *, TESForm *>(TESForm *);
template void BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>::ConstructItems<NiTexture *>(unsigned int, unsigned int, NiTexture *);
template BSContainer::ForEachResult BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::ForEach<TESWeather::SkyStaticFunctor>(TESWeather::SkyStaticFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSMultiBoundNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTScatterTableEntry<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSMultiBoundNode *const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &) const;
template bool BGSLoadGameBuffer::LoadFormID<TESClimate>(TESClimate *&);
template bool BGSLoadGameBuffer::LoadFormID<TESRegion>(TESRegion *&);
template bool BGSLoadGameBuffer::LoadFormID<TESWeather>(TESWeather *&);
template BSSimpleList<ReferenceEffect *>::BSSimpleList();
template BSTArray<TESRegion *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>::BSTArray();
template BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned char>::BSTTuple(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, unsigned char const &);
template NiPointer<ReferenceEffect>::NiPointer();
template BSSimpleList<ReferenceEffect *>::~BSSimpleList();
template BSTArray<TESRegion *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>::~BSTArray();
template NiPointer<ReferenceEffect>::~NiPointer();
template NiPointer<ReferenceEffect> & NiPointer<ReferenceEffect>::operator=(NiPointer<ReferenceEffect> const &);
template NiPointer<ReferenceEffect> & NiPointer<ReferenceEffect>::operator=(ReferenceEffect *);
template bool NiPointer<ReferenceEffect>::operator==(ReferenceEffect *) const;
template NiPointer<NiTexture> & BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>::operator[](unsigned int);
template ReferenceEffect * NiPointer<ReferenceEffect>::operator->() const;
template TESObjectSTAT *const & BSTArrayConstIterator<TESObjectSTAT *>::operator*() const;
template BSTArrayConstIterator<TESObjectSTAT *> & BSTArrayConstIterator<TESObjectSTAT *>::operator++();
template ReferenceEffect * NiPointer<ReferenceEffect>::Acquire(ReferenceEffect *);
template unsigned int BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<TESRegion *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESRegion *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTDefaultScatterTable<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>>>::GetAt(BSMultiBoundNode *const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &) const;
template BSTScatterTableEntry<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSMultiBoundNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSMultiBoundNode *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSMultiBoundNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSMultiBoundNode *const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &) const;
template ReferenceEffect *const & BSSimpleList<ReferenceEffect *>::GetItem() const;
template struct Emit<bool (BGSSaveLoadGame::*)() const, &BGSSaveLoadGame::GetPlayerLocationInvalid>;
template struct Emit<const NiPointer<BSTriShape> & (Sun::*)() const, &Sun::GetSunBaseGeo>;
template struct Emit<const NiPointer<NiBillboardNode> & (Sun::*)() const, &Sun::GetSunBaseNode>;
template struct Emit<const NiPointer<BSTriShape> & (Sun::*)() const, &Sun::GetSunGlareGeo>;
template struct Emit<const NiPointer<NiBillboardNode> & (Sun::*)() const, &Sun::GetSunGlareNode>;
template BSTScatterTableEntry<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSMultiBoundNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template void NiPointer<ReferenceEffect>::Release(ReferenceEffect *);
template void BSSimpleList<ReferenceEffect *>::RemoveAll(void (*)(BSSimpleList<ReferenceEffect *> *, void *), void *);
template BSTArrayConstIterator<TESObjectSTAT *> BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<TESObjectSTAT *> BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template BSSimpleList<ReferenceEffect *> * BSSimpleList<ReferenceEffect *>::GetNext() const;
#endif
