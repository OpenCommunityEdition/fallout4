// The inline functions and templates of headers that the original's compiler wrote out for BSLookAtModifierInterface.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BShkbAnimationGraph;
class __declspec(dllexport) hkQsTransformf;
class __declspec(dllexport) hkQuaternionf;
class __declspec(dllexport) hkVector4f;
#endif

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
#include "game/ai/animation/bslookatmodifierinterface.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "game/ai/animation/bslookatmodifierinterface.local.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/custom/modifier/bslookat/bslookatmodifier.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#endif

template BSTSingletonSDM<BSLookAtModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSLookAtModifierInterface, BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<BSLookAtModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSLookAtModifierInterface, BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface>::~BSTSingletonSDMOpStaticBuffer();
template BSLookAtModifierInterface *& BSTSingletonSDMBase<BSTSDMTraits<BSLookAtModifierInterface, BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface>>>::QInstancePtr();

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template unsigned int BSTArray<BSLookAtModifier const *, BSScrapArrayAllocator>::Add<BSLookAtModifier *>(BSLookAtModifier *);
template void BSTArray<BSLookAtModifier const *, BSScrapArrayAllocator>::ConstructItems<BSLookAtModifier *>(unsigned int, unsigned int, BSLookAtModifier *);
template BSScrapArray<BSLookAtModifier const *>::BSScrapArray(unsigned int);
template BSTArray<BSLookAtModifier const *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSLookAtModifier const *, BSScrapArrayAllocator>::~BSTArray();
template BSLookAtModifier const *& BSTArray<BSLookAtModifier const *, BSScrapArrayAllocator>::operator[](unsigned int);
template unsigned int BSTArray<BSLookAtModifier const *, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BSLookAtModifier const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSLookAtModifier const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSLookAtModifier const *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
#endif
