#include "havok/source/physics/physics/dynamics/world/hknpworldcinfo.h"

void hknpWorldCinfo::setSolverType(hknpWorldCinfo::SolverType level) {
    switch (level - 1) {
    case 0:
        m_solverTau = 0.3f;
        m_solverDamp = 0.9f;
        m_solverIterations = 2;
        return;
    case 1:
        m_solverTau = 0.6f;
        m_solverDamp = 1.0f;
        m_solverIterations = 2;
        return;
    case 2:
        m_solverIterations = 2;
        m_solverTau = 0.9f;
        m_solverDamp = 1.1f;
        return;
    case 3:
        m_solverTau = 0.3f;
        m_solverDamp = 0.9f;
        m_solverIterations = 4;
        return;
    case 4:
        m_solverTau = 0.6f;
        m_solverDamp = 1.0f;
        m_solverIterations = 4;
        return;
    case 5:
        m_solverIterations = 4;
        m_solverTau = 0.9f;
        m_solverDamp = 1.1f;
        return;
    case 6:
        m_solverTau = 0.3f;
        m_solverDamp = 0.9f;
        m_solverIterations = 8;
        return;
    case 7:
        m_solverTau = 0.6f;
        m_solverDamp = 1.0f;
        m_solverIterations = 8;
        return;
    case 8:
        m_solverIterations = 8;
        m_solverTau = 0.9f;
        m_solverDamp = 1.1f;
        return;
    }
}
