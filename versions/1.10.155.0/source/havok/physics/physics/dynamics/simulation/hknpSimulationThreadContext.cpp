#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

void hknpSimulationThreadContext::dispatchCommands(hkPrimaryCommandDispatcher *apPrimaryCommandDispatcher) {
    if (m_commandGrid) {
        if (m_commandWriter)
            m_commandWriter->m_writer.finalize();
        m_commandGrid->dispatchCommands(!apPrimaryCommandDispatcher ? m_world->m_commandDispatcher : apPrimaryCommandDispatcher);
    }
}
