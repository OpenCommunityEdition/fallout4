// The inline functions and templates of headers that the original's compiler wrote out for hkpRotationalConstraintData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/physics/constraint/data/rotational/hkprotationalconstraintdata.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<const hkpConstraintAtom * (hkpRotationalConstraintData::Atoms::*)() const, &hkpRotationalConstraintData::Atoms::getAtoms>;
template struct Emit<int (hkpRotationalConstraintData::Atoms::*)() const, &hkpRotationalConstraintData::Atoms::getSizeOfAllAtoms>;
