#include "bsanimation/bshkfloatcontroller.h"
#include "bsanimation/bshknontransformcontroller.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/facegen/bgshkphonemecontroller.local.h"
#include "shared/facegen/bsfacegenninode.h"

namespace BSFaceGenUtils { unsigned int GetFaceGenMorphFromText(const char *); }

BGShkPhonemeController::BGShkPhonemeController() : iTargetState(6) {
}

BSFaceGenNiNode *BGShkPhonemeController::QFaceGenNiNodeTarget() const {
    return static_cast<BSFaceGenNiNode *>(spTarget.getPtr());
}

bool BGShkPhonemeController::Init(BShkNonTransformController::ConstructionInfo &arCInfo) {
    uiSource = arCInfo.uiSource;
    FindTarget(arCInfo.cTargetA, arCInfo.pRoot);
    if (arCInfo.cParamA[0] != 0) {
        nTarget = static_cast<unsigned short>(BSFaceGenUtils::GetFaceGenMorphFromText(arCInfo.cParamA));
        return true;
    }
    return false;
}
