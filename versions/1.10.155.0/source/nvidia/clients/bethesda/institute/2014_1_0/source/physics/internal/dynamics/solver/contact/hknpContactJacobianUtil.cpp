#include "havok/source/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolvertypes.h"
#include "havok/source/physics/physics/hknptypes.h"

struct hknpContactJacobian;

namespace hknpContactJacobianUtil {

int getTotalSize(hknpContactSolverType::Enum solverType, const hknpContactJacobian *jac) {
    if (solverType == hknpContactSolverType::MX)
        return 336;
    return hknpStreamContactJacobianUtil::getTotalSize(reinterpret_cast<const hknpStreamContactJacobian *>(jac));
}

}  // namespace hknpContactJacobianUtil
