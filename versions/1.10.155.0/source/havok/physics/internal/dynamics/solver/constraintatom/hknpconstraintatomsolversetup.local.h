#pragma once

namespace hknpConstraintAtomSolverSetup { struct ConstraintGroup; struct ConstraintState; }

namespace hknpConstraintAtomSolverSetup {

struct SortConstraintState {
    bool operator()(const hknpConstraintAtomSolverSetup::ConstraintState &, const hknpConstraintAtomSolverSetup::ConstraintState &);
};

struct SortReactivatedConstraintState {
    bool operator()(const hknpConstraintAtomSolverSetup::ConstraintState & a, const hknpConstraintAtomSolverSetup::ConstraintState & b);
};

struct SortConstraintGroup {
    bool operator()(const hknpConstraintAtomSolverSetup::ConstraintGroup & a, const hknpConstraintAtomSolverSetup::ConstraintGroup & b);
};

}  // namespace hknpConstraintAtomSolverSetup
