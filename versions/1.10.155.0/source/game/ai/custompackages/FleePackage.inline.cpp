// The inline functions and templates of headers that the original's compiler wrote out for FleePackage.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "shared/misc/lipsynchanimdb.h"

template void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::SetAt(unsigned int, BSPathingAvoidNode const &);
template bool BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::SetSize(unsigned int);
