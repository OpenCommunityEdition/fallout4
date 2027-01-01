// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureAcquire.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcessContext;
class __declspec(dllexport) AITargetContext;

#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/iaitarget.h"
#include "shared/tesforms/character/tesfaction.h"

template BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>(unsigned int);
template BSTSmallArray<TESFaction *, 128>::BSTSmallArray(unsigned int);
template bool BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::InitialReserve(unsigned int);
