#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"

hknpCsJacRange *hknpConstraintSolver::allocateTemps(hknpCsJacRange *jacRange, hknpCsUint8Writer **writers) {
    unsigned char uiValue = jacRange->m_solverId;
    hknpCsJacRange *next = jacRange;
    do {
        next = static_cast<hknpCsJacRange *>(next->m_next);
    } while (next && next->m_solverId == uiValue);
    return next;
}
