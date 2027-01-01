#include "havok/physics/internal/dynamics/solver/scheduler/hknpsolverscheduler.local.h"

namespace {

CellInfo::CellInfo() {}

CellInfo::CellInfo(int n, int i) {
    m_numElements = n;
    m_cellIndex = i;
}

}  // namespace
