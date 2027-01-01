#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsaiopsmeter.h"

extern SettingT<INISettingCollection> iPathRequestsAllowedPerFrame;

SettingT<INISettingCollection> iPathRequestsAllowedPerFrame("iPathRequestsAllowedPerFrame:Pathfinding", 2);
SettingT<INISettingCollection> iMaxPathRequestsPerFrameTracked("iMaxPathRequestsPerFrameTracked:Pathfinding", 32);
SettingT<INISettingCollection> iEnumRefsAllowedPerFrame("iEnumRefsAllowedPerFrame:General", 1);
SettingT<INISettingCollection> iUpdateDetectionsAllowedPerFrame("iUpdateDetectionsAllowedPerFrame:General", 100);

void BGSAIOperationsMeter::NewFrame() {
    unsigned int uiallowedArraySize = uiPathRequestsAllowedThisFrame;
    if (uiMaxPathRequestsAllowed > uiallowedArraySize)
        uiallowedArraySize = uiMaxPathRequestsAllowed;
    uiMaxPathRequestsAllowed = uiallowedArraySize;
    if (uiPathRequestsDeniedThisFrame > 0)
        ++uiPathRequestsAllowedPerFrame;
    else
        uiPathRequestsAllowedPerFrame = iPathRequestsAllowedPerFrame.uValue.i;
    uiPathRequestsAllowedThisFrame = 0;
    uiPathRequestsDeniedThisFrame = 0;
    uiEnumRefsAllowedThisFrame = 0;
    uiEnumRefsDeniedThisFrame = 0;
    uiUpdateDetectionsAllowedThisFrame = 0;
}

bool BGSAIOperationsMeter::CheckPermissionForPathing() {
    if (uiPathRequestsAllowedThisFrame >= uiPathRequestsAllowedPerFrame) {
        if (!pPlayer->IsSleepingorResting()) {
            ++uiPathRequestsDeniedThisFrame;
            ++uiPathRequestsDeniedTotal;
            return false;
        }
    }
    return true;
}

void BGSAIOperationsMeter::LogPathing() {
    uiPathRequestsAllowedThisFrame++;
}

bool BGSAIOperationsMeter::CheckAndLogPermissionForPathing() {
    unsigned int cur = uiPathRequestsAllowedThisFrame;
    bool bresult = cur < uiPathRequestsAllowedPerFrame;
    if (bresult) {
        uiPathRequestsAllowedThisFrame = cur + 1;
    } else {
        uiPathRequestsDeniedThisFrame++;
        uiPathRequestsDeniedTotal++;
    }
    return bresult;
}

bool BGSAIOperationsMeter::CheckAndLogPermissionForEnumRefs() {
    bool bresult = uiEnumRefsAllowedThisFrame < uiEnumRefsAllowedPerFrame;
    if (bresult) {
        uiEnumRefsAllowedThisFrame++;
    } else {
        uiEnumRefsDeniedThisFrame++;
        uiEnumRefsDeniedTotal++;
    }
    return bresult;
}

bool BGSAIOperationsMeter::CheckPermissionForEnumRefs() {
    bool bresult = uiEnumRefsAllowedThisFrame < uiEnumRefsAllowedPerFrame;
    if (!bresult) {
        ++uiEnumRefsDeniedThisFrame;
        ++uiEnumRefsDeniedTotal;
    }
    return bresult;
}

void BGSAIOperationsMeter::LogEnumRefs() {
    uiEnumRefsAllowedThisFrame++;
}

bool BGSAIOperationsMeter::CheckPermissionForUpdateDetection() {
    return uiUpdateDetectionsAllowedThisFrame < uiUpdateDetectionsAllowedPerFrame;
}

void BGSAIOperationsMeter::LogUpdateDetection() {
    uiUpdateDetectionsAllowedThisFrame++;
}

void BGSAIOperationsMeter::LogWanderPointsTried(unsigned int auiPointsTried) {
    uiWanderRequestsMade++;
    uiWanderPointsTried += auiPointsTried;
    if (auiPointsTried > uiWanderWorstNumberOfPointsTried)
        uiWanderWorstNumberOfPointsTried = auiPointsTried;
    if (auiPointsTried * 2 > uiWanderWorstNumberOfPointsTried)
        uiWanderExpensiveRequestsMade++;
}
