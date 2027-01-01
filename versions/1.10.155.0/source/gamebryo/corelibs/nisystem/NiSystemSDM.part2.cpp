#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141b411c0
// NiSystemSDM::Shutdown   nisystemsdm.cpp:60
namespace f4m_141b411d0 {
extern uint8_t NiSystemSDM_ms_bInitialized;

void NiMemManager_SDMShutdown();
void NiSystemDesc_ShutdownSystemDesc();

void NiSystemSDM_Shutdown()
{
    if (NiSystemSDM_ms_bInitialized != 0) {
        NiSystemSDM_ms_bInitialized = 0;
        NiSystemDesc_ShutdownSystemDesc();
        NiMemManager_SDMShutdown();
    }
}
}   // namespace f4m_141b411d0
