// The inline functions and templates of headers that the original's compiler wrote out for hknpConstraintSetupTask.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpBuildConstraintJacobiansTask;
class __declspec(dllexport) hknpPrepareConstraintsTask;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpconstraintsetuptask.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverdata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/internal/dynamics/solver/constraintatom/hknpconstraintatomsolversetup.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkPadSpu<hknpSolverData **>::hkPadSpu(hknpSolverData **);
template hknpConstraintAtomSolverSetup::ConstraintGroup const & hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintGroup>::operator[](int) const;
template struct EmitConversion<hkPadSpu<hknpSolverData **>, hknpSolverData **>;
