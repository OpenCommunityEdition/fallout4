#include "havok/animation/animation/motionanalysis/hkafootstepanalysisinfo.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkaFootstepAnalysisInfoClass;
extern hkClass hkaFootstepAnalysisInfoContainerClass;

const hkClass &hkaFootstepAnalysisInfo::staticClass() {
    return hkaFootstepAnalysisInfoClass;
}

const hkClass &hkaFootstepAnalysisInfoContainer::staticClass() {
    return hkaFootstepAnalysisInfoContainerClass;
}
