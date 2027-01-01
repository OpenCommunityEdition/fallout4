// The inline functions and templates of headers that the original's compiler wrote out for hkpLinearClearanceConstraintData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpLinearClearanceConstraintData;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/physics/constraint/data/clearance/hkplinearclearanceconstraintdata.h"
#include "havok/source/physics/constraint/data/clearance/hkplinearclearanceconstraintdata.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template struct Emit<int (hkpLinearClearanceConstraintData::Atoms::*)() const, &hkpLinearClearanceConstraintData::Atoms::getSizeOfAllAtoms>;
