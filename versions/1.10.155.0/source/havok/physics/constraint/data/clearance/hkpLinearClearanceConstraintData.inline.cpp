// The inline functions and templates of headers that the original's compiler wrote out for hkpLinearClearanceConstraintData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkpLinearClearanceConstraintData;
#endif

#include "havok/source/physics/constraint/data/clearance/hkplinearclearanceconstraintdata.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<int (hkpLinearClearanceConstraintData::Atoms::*)() const, &hkpLinearClearanceConstraintData::Atoms::getSizeOfAllAtoms>;
