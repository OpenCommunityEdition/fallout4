// The inline functions and templates of headers that the original's compiler wrote out for ActorStateManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESIdleForm;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/tesidleform.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::ConstructItems<IDLE_REPLAY_DELAY const &>(unsigned int, unsigned int, IDLE_REPLAY_DELAY const &);
template unsigned int BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::Add(IDLE_REPLAY_DELAY const &);
template unsigned int BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::AddUninitialized();
template struct Emit<unsigned int (*)(unsigned short, unsigned int), &BSMIN>;
