// The inline functions and templates of headers that the original's compiler wrote out for Sky.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nibillboardnode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/formcomponents/tesform.h"
#include "shared/regions/tesregion.h"
#include "shared/sky/sun.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#include "shared/tesforms/world/tesclimate.h"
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
template bool BGSLoadGameBuffer::LoadFormID<TESClimate>(TESClimate *&);
template bool BGSLoadGameBuffer::LoadFormID<TESRegion>(TESRegion *&);
template bool BGSLoadGameBuffer::LoadFormID<TESWeather>(TESWeather *&);
template BSTArray<TESRegion *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<TESRegion *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>::~BSTArray();
template NiPointer<NiTexture> & BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<TESRegion *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESRegion *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template struct Emit<bool (BGSSaveLoadGame::*)() const, &BGSSaveLoadGame::GetPlayerLocationInvalid>;
template struct Emit<const NiPointer<BSTriShape> & (Sun::*)() const, &Sun::GetSunBaseGeo>;
template struct Emit<const NiPointer<NiBillboardNode> & (Sun::*)() const, &Sun::GetSunBaseNode>;
template struct Emit<const NiPointer<BSTriShape> & (Sun::*)() const, &Sun::GetSunGlareGeo>;
template struct Emit<const NiPointer<NiBillboardNode> & (Sun::*)() const, &Sun::GetSunGlareNode>;
template BSTArrayConstIterator<TESObjectSTAT *> BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<TESObjectSTAT *> BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::end() const;
