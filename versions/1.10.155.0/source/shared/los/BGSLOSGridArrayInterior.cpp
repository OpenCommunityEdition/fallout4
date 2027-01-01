#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/los/bgslosgridarrayinterior.h"
#include "shared/los/bgslosquadindex.h"
#include "shared/sharedenums.h"

LOS_RESULT BGSLOSGridArrayInterior::CheckLOS(const NiPoint3 &arPoint1, const NiPoint3 &arPoint2) const {
    return LOS_RESULT_UNKNOWN;
}

LOS_RESULT BGSLOSGridArrayInterior::CheckLOS(const BGSLOSQuadIndex &arPoint1, const NiPoint3 &arPoint2) const {
    return LOS_RESULT_UNKNOWN;
}

bool BGSLOSGridArrayInterior::GetQuadIndex(const NiPoint3 &arPoint, BGSLOSQuadIndex &arQuadIndex) const {
    return false;
}
