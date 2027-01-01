// The inline functions and templates of headers that the original's compiler wrote out for hkpRackAndPinionConstraintData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkpRackAndPinionConstraintAtom;

#include "havok/physics/constraint/data/rackandpinion/hkprackandpinionconstraintdata.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<int (hkpRackAndPinionConstraintData::Atoms::*)() const, &hkpRackAndPinionConstraintData::Atoms::getSizeOfAllAtoms>;
