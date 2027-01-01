#include <windows.h>
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nisystem/nisystemdesc.h"

void NiSystemDesc::InitSystemDesc() {
    NiSystemDesc *info = static_cast<NiSystemDesc *>(MemoryManager::Instance().Allocate(8));
    if (info) {
        _SYSTEM_INFO kInfo;
        GetSystemInfo(&kInfo);
        info->m_uiNumLogicalProcessors = kInfo.dwNumberOfProcessors;
        _LARGE_INTEGER ticksPerSec;
        QueryPerformanceFrequency(&ticksPerSec);
        info->m_fPCCyclesPerSecond = ticksPerSec.QuadPart;
        ms_pkSystemDesc = info;
    } else {
        ms_pkSystemDesc = 0;
    }
}

void NiSystemDesc::ShutdownSystemDesc() {
    NiSystemDesc *pSystemDesc = ms_pkSystemDesc;
    MemoryManager::Instance().Deallocate(pSystemDesc);
}

NiSystemDesc::NiSystemDesc(const NiSystemDesc &arSystemDesc) {}
