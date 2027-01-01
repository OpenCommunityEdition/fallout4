#include "bsanimation/bshkfloatcontroller.h"
#include "bsanimation/bshknontransformcontroller.h"
#include "shared/facegen/bgshkphonemecontroller.local.h"

namespace BSFaceGenUtils { unsigned int GetFaceGenMorphFromText(const char *); }

bool BGShkPhonemeController::Init(BShkNonTransformController::ConstructionInfo &arCInfo) {
    uiSource = arCInfo.uiSource;
    FindTarget(arCInfo.cTargetA, arCInfo.pRoot);
    if (arCInfo.cParamA[0] != 0) {
        nTarget = static_cast<unsigned short>(BSFaceGenUtils::GetFaceGenMorphFromText(arCInfo.cParamA));
        return true;
    }
    return false;
}
