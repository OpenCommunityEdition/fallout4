#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/physics/internal/dynamics/solver/scheduler/hknpsolverscheduler.h"
#include "havok/physics/internal/dynamics/solver/scheduler/hknpsolverscheduler.local.h"
#include "havok/source/common/base/types/hkbasetypes.h"

namespace {

CellInfo::CellInfo() {}

CellInfo::CellInfo(int n, int i) {
    m_numElements = n;
    m_cellIndex = i;
}

}  // namespace

void hknpSolverSchedulerTask::getName(hkStringBuf &nameOut, hkStringBuf *nodeAttributesOut) const {
    const char *attributes = "shape=box";
    const char *type;
    switch (m_data.m_processType.val()) {
    case 0:
        switch (m_data.m_grid) {
        case 0:
            type = "JC";
            attributes = "shape=diamond,style=rounded";
            break;
        case 1:
            type = "MC";
            attributes = "shape=ellipse";
            break;
        case 2:
            type = "FC";
            attributes = "shape=ellipse";
            break;
        default:
            type = "?C";
            break;
        }
        break;
    case 1:
        type = "IN";
        break;
    case 2:
        type = "GC";
        break;
    case 3:
        type = "AB";
        break;
    default:
        type = "??";
        break;
    }
    nameOut.printf("%s(%d,%d)", type, static_cast<int>(m_data.m_cellA), static_cast<int>(m_data.m_cellB));
    if (nodeAttributesOut)
        *nodeAttributesOut = attributes;
}
