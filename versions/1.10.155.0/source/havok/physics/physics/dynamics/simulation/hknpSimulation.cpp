#include "havok/physics/physics/dynamics/simulation/hknpsimulation.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

void hknpSimulation::checkConsistencyOfJacobians(hknpWorld *apHknpWorld, int aiValue, hknpCsContactJacGrid *apHknpCsContactJacGrid) {}

void hknpSimulation::checkConsistencyOfCacheStream(hknpWorld *apHknpWorld, int aiValue,
                                                   hknpCollisionCacheStream &arHknpCollisionCacheStream) {}

void hknpSimulation::checkConsistencyOfCacheGrids(hknpWorld *apHknpWorld, int aiValue, hkBlockStream<hknpCollisionCache> &arBlockStream,
                                                  hknpCollisionCacheStream &arHknpCollisionCacheStream,
                                                  hknpGrid<hkBlockStreamBase::Range> *apHknpGrid,
                                                  hknpGrid<hkBlockStreamBase::Range> *apHknpGrid2, bool abValue) {}

void hknpSimulation::checkConsistencyOfCacheStream(hknpWorld *apHknpWorld, int aiValue, hkBlockStream<hknpCollisionCache> &arBlockStream,
                                                   hknpCollisionCacheStream &arHknpCollisionCacheStream, bool abValue) {}
