// The inline functions and templates of headers that the original's compiler wrote out for BSDirectAtModifierInterface.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/aiprocess.h"
#include "game/ai/animation/bsdirectatmodifierinterface.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template BSTSingletonSDM<BSDirectAtModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSDirectAtModifierInterface, BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<BSDirectAtModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSDirectAtModifierInterface, BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface>::~BSTSingletonSDMOpStaticBuffer();

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
#endif
