#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141b41190
// NiSystemSDM::Init   nisystemsdm.cpp:45
namespace f4m_141b411a0 {
extern bool NiSystemSDM_ms_bInitialized;

void NiMemManager_SDMInit();
void NiSystemDesc_InitSystemDesc();

void NiSystemSDM_Init()
{
    if (!NiSystemSDM_ms_bInitialized) {
        NiSystemSDM_ms_bInitialized = true;
        NiMemManager_SDMInit();
        NiSystemDesc_InitSystemDesc();
    }
}
}   // namespace f4m_141b411a0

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
