#include "havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolver.h"
#include "havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolversetup.h"

void hknpMxContactSolver::initConstants(float linearErrorRecoveryVelocity, float exponentialErrorRecoveryVelocity) {
    hknpMxContactSolverSetup::initConstants(linearErrorRecoveryVelocity, exponentialErrorRecoveryVelocity);
}
