#include "bshavok/bhkvisualdebugger.h"
#include "bshavok/bhkworld.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

namespace { extern bhkVisualDebugger::ColorQueryI *pColorQuery; }

namespace {

SettingT<INISettingCollection> bregisterAllVDBViewersS("bRegisterAllVDBViewers:HAVOK", false);

void UpdateDebugColor() {}

}  // namespace

SettingT<INISettingCollection> bhavokDebugS("bHavokDebug:HAVOK", true);
SettingT<INISettingCollection> bshowDisabledAsserts("bshowDisabledAsserts:HAVOK", false);

namespace bhkVisualDebugger {

void SetPortNumber(int aiPort) {}

int QPortNumber() {
    return -1;
}

bool QIsActive() {
    return false;
}

bool QShowDisabledAsserts() {
    return false;
}

void InitSDM() {}

void KillSDM() {}

void SetColorQuery(ColorQueryI *apColorQuery) {
    pColorQuery = apColorQuery;
}

void AddWorld(bhkWorld &arWorld) {}

void RemoveWorld(bhkWorld &arWorld) {}

void Step() {}

void AddThread() {}

void RemoveThread() {}

void UpdateCamera(const hkVector4f &arhkvFrom, const hkVector4f &arhkvTo, const hkVector4f &arhkvUp, float afNearPlane, float afFarPlane,
                  float afFov, const char *apName) {}

void CaptureMovie(const char *apFilename, unsigned int auiCaptureTimeSec) {}

void EndCurrentCapture() {}

void DrawFootIKGeometry(hkbCharacter &arCharacter, const hkQsTransformf &arGameWorldFromModel) {}

void SetDebugDisplayNode(NiNode *apNode, const bhkWorld *apDisplayWorld) {}

void UpdateDebugDisplay(const bhkWorld *apDisplayWorld) {}

void RefreshBody(const hknpBSWorld &arWorld, hknpBodyId aBodyId) {}

void ToggleLocalProcess(int aiProcessTag) {}

}  // namespace bhkVisualDebugger
