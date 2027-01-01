#include "shared/los/bgslosgenlosarray.h"

BGSLOSGenLOSArray::~BGSLOSGenLOSArray() {
    Clear();
}

void BGSLOSGenLOSArray::ClearDebugCounters() {
    uiPickCount = 0;
    uiSimpleLOSCount = 0;
    uiOcclusionCheckCount = 0;
}

BGSLOSGenLOSArray::LOS_RESULT BGSLOSGenLOSArray::GetLOS(unsigned int auiLOSIndex1, unsigned int auiLOSIndex2) const {
    return static_cast<BGSLOSGenLOSArray::LOS_RESULT>(pLOSArray[auiLOSIndex1][auiLOSIndex2]);
}
