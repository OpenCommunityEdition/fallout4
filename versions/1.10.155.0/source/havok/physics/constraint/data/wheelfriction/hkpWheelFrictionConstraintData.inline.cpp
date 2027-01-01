// The inline functions and templates of headers that the original's compiler wrote out for hkpWheelFrictionConstraintData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkpWheelFrictionConstraintAtom;

#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics/constraint/data/wheelfriction/hkpwheelfrictionconstraintdata.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<const hkpConstraintAtom * (hkpWheelFrictionConstraintData::Atoms::*)() const, &hkpWheelFrictionConstraintData::Atoms::getAtoms>;
template struct Emit<int (hkpWheelFrictionConstraintData::Atoms::*)() const, &hkpWheelFrictionConstraintData::Atoms::getSizeOfAllAtoms>;
template struct Emit<void (hkpWheelFrictionConstraintAtom::Axle::*)(float, float), &hkpWheelFrictionConstraintAtom::Axle::setImpulseScaling>;
