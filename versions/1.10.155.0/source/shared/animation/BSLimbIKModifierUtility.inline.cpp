// The inline functions and templates of headers that the original's compiler wrote out for BSLimbIKModifierUtility.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSLimbIKModifierUtilityCastInfo;
class __declspec(dllexport) BShkbAnimationGraph;
class __declspec(dllexport) hkbCharacter;

#include <xmmintrin.h>
#include "bsanimation/bshkbanimationgraph.h"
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
#include "bsshader/visibility/bsvisdb.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "shared/animation/bslimbikmodifierutility.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template BSTSingletonSDM<BSLimbIKModifierUtility, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSLimbIKModifierUtility, BSTSingletonSDMOpStaticBuffer<BSLimbIKModifierUtility>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSLimbIKModifierUtility>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<BSLimbIKModifierUtility, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSLimbIKModifierUtility, BSTSingletonSDMOpStaticBuffer<BSLimbIKModifierUtility>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSLimbIKModifierUtility>::~BSTSingletonSDMOpStaticBuffer();
template struct EmitConversion<hkRefPtr<hkbBehaviorGraph>, hkbBehaviorGraph *>;
template hkbBehaviorGraph * hkRefPtr<hkbBehaviorGraph>::val() const;
