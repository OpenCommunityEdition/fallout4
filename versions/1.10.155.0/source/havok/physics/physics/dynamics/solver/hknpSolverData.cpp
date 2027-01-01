#include "havok/common/base/container/blockstream/allocator/hkthreadlocalblockstreamallocator.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverdata.h"
#include "havok/source/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"

hknpSingleThreadedSolverData::hknpSingleThreadedSolverData(const hknpSimulationThreadContext &arHknpSimulationThreadContext,
                                                           hkThreadLocalBlockStreamAllocator *apThreadLocalBlockStreamAllocator,
                                                           hkThreadLocalBlockStreamAllocator *apThreadLocalBlockStreamAllocator2) :
                                                           hknpSolverData(arHknpSimulationThreadContext, apThreadLocalBlockStreamAllocator,
                                                           apThreadLocalBlockStreamAllocator2, 1, 1, 1) {}
