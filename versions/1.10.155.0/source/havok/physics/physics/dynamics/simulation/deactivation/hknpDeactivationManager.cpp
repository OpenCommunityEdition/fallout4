#include "havok/common/base/algorithm/unionfind/hkunionfind.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.local.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/hknptypes.h"

hknpDeactivationThreadData &hknpDeactivationStepInfo::getThreadData(int index) {
    return m_data[index];
}

void hknpDeactivationStepInfo::addActiveBodyPairsBegin() {
    m_unionFind->m_isCollapsed = 0;
}

void hknpDeactivationStepInfo::addActiveBodyPairsEnd() {
    m_canAddEdges = false;
}

void hknpDeactivationStepInfo_checkConsistencyOfDeactivationBitFieldForCompoundBody(const hknpWorld &arHknpWorld,
                                                                                    hkHandle<unsigned int, 2147483647,
                                                                                    hknpSolverIdDiscriminant> &arHandle,
                                                                                    const hkBitField &arBitField) {}

void hknpDeactivationStepInfo_checkConsistencyOfGlobalSolverId(const hknpWorld &arHknpWorld, int aiValue,
                                                               hkInplaceArray<int, 256, hkContainerHeapAllocator> &arInplaceArray,
                                                               int aiValue2, bool abValue, hknpGrid<hknpIdxRange> *apHknpGrid) {}

namespace {

unsigned int CompareIslands::operator()(hknpDeactivatedIsland *apHknpDeactivatedIsland, hknpDeactivatedIsland *apHknpDeactivatedIsland2) {
    return apHknpDeactivatedIsland->m_islandId.value() < apHknpDeactivatedIsland2->m_islandId.value();
}

}  // namespace
