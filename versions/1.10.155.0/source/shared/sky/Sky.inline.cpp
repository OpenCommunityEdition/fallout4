// The inline functions and templates of headers that the original's compiler wrote out for Sky.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) SkyEffectController;
class __declspec(dllexport) BGSSaveLoadBufferPointer;
class __declspec(dllexport) NiColor;
class __declspec(dllexport) BGSSaveLoadBuffer;
class __declspec(dllexport) BGSSaveLoadScrapBuffer;
class __declspec(dllexport) ImageSpaceEffectHDR;
class __declspec(dllexport) PlayerRegionState;
class __declspec(dllexport) BGSLoadGameBuffer;
class __declspec(dllexport) SkySound;
class __declspec(dllexport) TESWeather;
class __declspec(dllexport) Clouds;
class __declspec(dllexport) Sky;
class __declspec(dllexport) BGSSaveGameBuffer;
class __declspec(dllexport) TESClimate;
class __declspec(dllexport) BSSkyShaderProperty;
class __declspec(dllexport) BSShaderManager;
class __declspec(dllexport) ImageSpaceManager;
class __declspec(dllexport) BGSGodRays;
class __declspec(dllexport) BGSTerrainManager;
class __declspec(dllexport) Precipitation;
class __declspec(dllexport) ReferenceEffect;
class __declspec(dllexport) BSImagespaceShaderLensFlare;

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/imagespaceeffecthdr.h"
#include "bsshader/imagespacemanager.h"
#include "bsshader/shaders/bsimagespaceshaderlensflare.h"
#include "bsshader/shaders/bsskyshaderproperty.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/playerregionstate.h"
#include "game/magic/referenceeffect.h"
#include "game/magic/referenceeffectcontrollers.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nibillboardnode.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/distantterrain/bgsterrainmanager.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/formcomponents/tesform.h"
#include "shared/regions/tesregion.h"
#include "shared/sky/clouds.h"
#include "shared/sky/precipitation.h"
#include "shared/sky/sky.h"
#include "shared/sky/sun.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#include "shared/tesforms/world/bgsgodrays.h"
#include "shared/tesforms/world/tesclimate.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesweather.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/ninode.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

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
template struct EmitConversion<NiPointer<ReferenceEffect>, ReferenceEffect *>;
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
template struct Emit<const NiColor & (Sky::*)() const, &Sky::GetAmbientLightColor>;
template struct Emit<Clouds * (Sky::*)() const, &Sky::GetClouds>;
template struct Emit<bool (Sky::*)() const, &Sky::GetHideSky>;
template struct Emit<NiNode * (Sky::*)() const, &Sky::GetMoonsRoot>;
template BSSimpleList<ReferenceEffect *> * BSSimpleList<ReferenceEffect *>::GetNext() const;
template struct Emit<const NiColor & (Sky::*)() const, &Sky::GetSunLightColor>;
template struct Emit<bool (Sky::*)() const, &Sky::GetUseCachedSkyStaticData>;
template struct Emit<bool (Sky::*)() const, &Sky::QIsSkyBlending>;
template struct Emit<void (Sky::*)(), &Sky::RestoreSavedWeatherState>;
template struct Emit<void (Sky::*)(), &Sky::SaveWeatherState>;
template struct Emit<void (Sky::*)(bool), &Sky::SetUseCachedSkyStaticData>;
template struct Emit<void (Sky::*)(bool), &Sky::UpdateMoonPhase>;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) PlayerRegionState::Data(); }
void EmitCall2(void *p, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > a0) { ::new (p) Sky::SkyStaticRefData(a0); }
#pragma inline_depth()
