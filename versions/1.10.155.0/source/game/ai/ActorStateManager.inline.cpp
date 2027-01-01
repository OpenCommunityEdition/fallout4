// The inline functions and templates of headers that the original's compiler wrote out for ActorStateManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESIdleForm;

#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/aiprocess.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/character/tesidleform.h"

template void BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::ConstructItems<IDLE_REPLAY_DELAY const &>(unsigned int, unsigned int, IDLE_REPLAY_DELAY const &);
template unsigned int BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::Add(IDLE_REPLAY_DELAY const &);
template unsigned int BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::AddUninitialized();
