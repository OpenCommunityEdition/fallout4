// The inline functions and templates of headers that the original's compiler wrote out for BSDirectAtModifierInterface.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/animation/bsdirectatmodifierinterface.h"
#include "shared/misc/lipsynchanimdb.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template BSTSingletonSDM<BSDirectAtModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSDirectAtModifierInterface, BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<BSDirectAtModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSDirectAtModifierInterface, BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface>::~BSTSingletonSDMOpStaticBuffer();
