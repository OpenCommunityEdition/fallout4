#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/los/bgslosmanager.h"
#include "shared/los/bgslosquadindex.h"
#include "shared/sharedenums.h"

LOS_RESULT BGSLOSManager::CheckLOS(const NiPoint3 &arPoint1, const NiPoint3 &arPoint2) const {
    return LOS_RESULT_UNKNOWN;
}

LOS_RESULT BGSLOSManager::CheckLOS(const BGSLOSQuadIndex &arPoint1, const NiPoint3 &arPoint2) const {
    return LOS_RESULT_UNKNOWN;
}

bool BGSLOSManager::GetQuadIndex(const NiPoint3 &arPoint, BGSLOSQuadIndex &arQuadIndex) const {
    return false;
}
