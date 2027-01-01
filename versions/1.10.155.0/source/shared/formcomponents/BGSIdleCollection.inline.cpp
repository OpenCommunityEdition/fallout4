// The inline functions and templates of headers that the original's compiler wrote out for BGSIdleCollection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/tesforms/character/tesidleform.h"

template void BSTArray<TESIdleForm *, BSScrapArrayAllocator>::ConstructItems<TESIdleForm *const &>(unsigned int, unsigned int, TESIdleForm *const &);
template unsigned int BSTArray<TESIdleForm *, BSScrapArrayAllocator>::Add(TESIdleForm *const &);
template unsigned int BSTArray<TESIdleForm *, BSScrapArrayAllocator>::AddUninitialized();
