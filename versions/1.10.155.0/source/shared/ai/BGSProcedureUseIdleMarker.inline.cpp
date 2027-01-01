// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureUseIdleMarker.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSIdleCollection;
class __declspec(dllexport) AITimeStamp;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "game/ai/aitimer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/formcomponents/bgsidlecollection.h"
#include "shared/tesforms/character/tesidleform.h"

template bool BGSLoadGameBuffer::LoadFormID<TESIdleForm>(TESIdleForm *&);
template BSScrapArray<TESIdleForm *>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<TESIdleForm *, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<TESIdleForm *, BSScrapArrayAllocator>::~BSTArray<TESIdleForm *, BSScrapArrayAllocator>();
template TESIdleForm *& BSTArray<TESIdleForm *, BSScrapArrayAllocator>::operator[](unsigned int);
template void BSTArray<TESIdleForm *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESIdleForm *, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<TESIdleForm *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<TESIdleForm *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<TESIdleForm *, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
