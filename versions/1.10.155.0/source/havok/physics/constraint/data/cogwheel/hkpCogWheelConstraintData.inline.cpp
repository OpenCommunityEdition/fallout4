// The inline functions and templates of headers that the original's compiler wrote out for hkpCogWheelConstraintData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkpCogWheelConstraintAtom;

#include "havok/physics/constraint/data/cogwheel/hkpcogwheelconstraintdata.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<int (hkpCogWheelConstraintData::Atoms::*)() const, &hkpCogWheelConstraintData::Atoms::getSizeOfAllAtoms>;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
#endif
