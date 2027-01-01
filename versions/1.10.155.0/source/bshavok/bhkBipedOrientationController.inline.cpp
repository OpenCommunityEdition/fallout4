// The inline functions and templates of headers that the original's compiler wrote out for bhkBipedOrientationController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) bhkICharOrientationController;
class __declspec(dllexport) bhkCharacterController;

#include "bscore/bstsingleton.h"
#include "bshavok/bhkbipedorientationcontroller.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkicharorientationcontroller.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template BSTSingletonSDM<bhkBipedOrientationController, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController, BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<bhkBipedOrientationController, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController, BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>::~BSTSingletonSDMOpStaticBuffer();

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
#endif
