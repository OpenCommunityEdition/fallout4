#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

void NiPoint3::_SDMInit() {
    ms_pSqrtTable = InitSqrtTable();
}

void NiPoint3::_SDMShutdown() {
    _NiFree(ms_pSqrtTable);
    ms_pSqrtTable = 0;
}

void NiPoint3::PointsPlusEqualFloatTimesPoints(NiPoint3 *pkDst, float f, const NiPoint3 *pkSrc, unsigned int uiVerts) {
    for (unsigned int i = 0; i < uiVerts; ++i)
        pkDst[i] += f * pkSrc[i];
}
