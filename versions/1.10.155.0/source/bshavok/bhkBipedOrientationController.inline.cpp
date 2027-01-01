// The inline functions and templates of headers that the original's compiler wrote out for bhkBipedOrientationController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) bhkICharOrientationController;
class __declspec(dllexport) bhkCharacterController;

#include <xmmintrin.h>
#include "bscore/bstsingleton.h"
#include "bshavok/bhkbipedorientationcontroller.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkicharorientationcontroller.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template BSTSingletonSDM<bhkBipedOrientationController, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController, BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<bhkBipedOrientationController, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController, BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>::~BSTSingletonSDMOpStaticBuffer();
