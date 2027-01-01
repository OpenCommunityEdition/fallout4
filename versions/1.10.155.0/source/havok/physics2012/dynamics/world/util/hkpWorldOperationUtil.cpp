#include "havok/physics2012/dynamics/world/hkpsimulationisland.h"
#include "havok/physics2012/dynamics/world/hkpworld.h"
#include "havok/physics2012/dynamics/world/util/hkpworldoperationutil.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkpWorldOperationUtil::removeIslandFromDirtyList(hkpWorld *apWorld, hkpSimulationIsland *apSimulationIsland) {
    if (apSimulationIsland->m_dirtyListIndex != 0xFFFF) {
        apWorld->m_dirtySimulationIslands[apSimulationIsland->m_dirtyListIndex] = 0;
        apSimulationIsland->m_dirtyListIndex = 0xFFFF;
    }
}
