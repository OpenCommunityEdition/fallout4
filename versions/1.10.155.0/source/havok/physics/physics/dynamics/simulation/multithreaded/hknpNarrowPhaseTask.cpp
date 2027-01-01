#include "havok/common/base/container/blockstream/allocator/hkthreadlocalblockstreamallocator.h"
#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpcollisionpair.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpnarrowphasetask.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpnarrowphasetask.local.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/source/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"

void hknpNarrowPhaseTask::getName(hkStringBuf &arStringBuf, hkStringBuf *apStringBuf) const {
    arStringBuf = m_inputType == EXISTING_PAIRS ? "Collide Existing Pairs" : "Collide New Pairs";
}

hknpNarrowPhaseWriters::~hknpNarrowPhaseWriters() {
    if (m_crossGridCacheWriter.m_blockStream) {
        m_crossGridCacheWriter.finalize();
        m_crossGridChildCacheWriter.finalize();
        m_crossGridJacobianWriter.finalize();
    }
    m_cacheWriter.finalize();
    m_childCacheWriter.finalize();
    m_inactiveCacheWriter.finalize();
    m_inactiveChildCacheWriter.finalize();
    m_movingJacobianWriter.finalize();
    m_fixedJacobianWriter.finalize();
    m_activePairWriter.finalize();
}

void hknpNarrowPhaseTask::ThreadOutput::init(const hknpSimulationThreadContext &arHknpSimulationThreadContext,
                                             hknpNarrowPhaseTask::InputType aeInputType) {
    m_isInitialized = true;
    m_cacheStream.initBlockStream(arHknpSimulationThreadContext.m_heapAllocator, true);
    m_childCacheStream.initBlockStream(arHknpSimulationThreadContext.m_heapAllocator, true);
    m_inactiveCacheStream.initBlockStream(arHknpSimulationThreadContext.m_heapAllocator, false);
    m_inactiveChildCacheStream.initBlockStream(arHknpSimulationThreadContext.m_heapAllocator, false);
    if (aeInputType == hknpNarrowPhaseTask::EXISTING_PAIRS) {
        m_crossGridCacheStream.initBlockStream(arHknpSimulationThreadContext.m_heapAllocator, false);
        m_crossGridChildCacheStream.initBlockStream(arHknpSimulationThreadContext.m_heapAllocator, false);
        m_crossGridJacobianStream.initBlockStream(arHknpSimulationThreadContext.m_jacobianAllocator,
            static_cast<unsigned char>(aeInputType) != 0);
    }
}
