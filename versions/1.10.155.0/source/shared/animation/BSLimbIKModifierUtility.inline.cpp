// The inline functions and templates of headers that the original's compiler wrote out for BSLimbIKModifierUtility.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSLimbIKModifierUtilityCastInfo;
class __declspec(dllexport) BShkbAnimationGraph;
class __declspec(dllexport) hkbCharacter;

#include "bsanimation/bshkbanimationgraph.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "shared/animation/bslimbikmodifierutility.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template BSTSingletonSDM<BSLimbIKModifierUtility, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSLimbIKModifierUtility, BSTSingletonSDMOpStaticBuffer<BSLimbIKModifierUtility>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSLimbIKModifierUtility>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<BSLimbIKModifierUtility, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSLimbIKModifierUtility, BSTSingletonSDMOpStaticBuffer<BSLimbIKModifierUtility>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSLimbIKModifierUtility>::~BSTSingletonSDMOpStaticBuffer();
template hkRefPtr<hkbBehaviorGraph>::operator hkbBehaviorGraph *() const;
template hkbBehaviorGraph * hkRefPtr<hkbBehaviorGraph>::val() const;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
#endif
