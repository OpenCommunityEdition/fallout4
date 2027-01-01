#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

void NiPoint3::_SDMInit() {
    ms_pSqrtTable = InitSqrtTable();
}

void NiPoint3::_SDMShutdown() {
    _NiFree(ms_pSqrtTable);
    ms_pSqrtTable = 0;
}
