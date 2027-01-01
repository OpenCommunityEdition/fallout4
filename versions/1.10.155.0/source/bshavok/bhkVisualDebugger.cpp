#include "bscore/bsspinlock.h"
#include "bshavok/bhkvisualdebugger.h"
#include "bshavok/bhkworld.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#ifdef BETAVERSION
#include "bshavok/bhkvisualdebugger.local.h"
#include "bsmain/bsgeometryconstructor.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"
#endif

namespace { extern bhkVisualDebugger::ColorQueryI *pColorQuery; }

namespace {

SettingT<INISettingCollection> bregisterAllVDBViewersS("bRegisterAllVDBViewers:HAVOK", false);
BSSpinLock ColorLock;
BSSpinLock WorldLock;

void UpdateDebugColor() {}

#ifdef BETAVERSION
BSGeometryConstructor &BSFrameLocalGeometry::QFrameGeomConstructor() {
    return FrameGeomConstructor;
}

void BSFrameLocalGeometry::AddGeometry(BSGeometry &arGeometry) {
    PreConstructedGeomA.Add(&arGeometry);
}

void bhkDebugDisplayHandler::SetDisplayNode(NiNode *apNode) {
    if (spFrameGeometry && spFrameGeometry->GetParent())
        spFrameGeometry->GetParent()->DetachChild(spFrameGeometry);
    spDisplayNode = apNode;
    if (spDisplayNode && spFrameGeometry)
        spDisplayNode->AttachChild(spFrameGeometry, true);
}

hkResult bhkDebugDisplayHandler::addGeometryInstance(unsigned __int64 aiValue, const hkTransformf &arTransformf, unsigned __int64 aiValue2,
                                                     int aiValue3, unsigned __int64 aiValue4) {
    return hkResult(HK_FAILURE);
}

hkResult bhkDebugDisplayHandler::setGeometryPickable(hkBool aBool, unsigned __int64 aiValue, int aiValue2) {
    return hkResult(HK_SUCCESS);
}

hkResult bhkDebugDisplayHandler::setGeometryVisibility(int aiValue, bool abValue, unsigned __int64 aiValue2, int aiValue3) {
    return hkResult(HK_SUCCESS);
}

hkResult bhkDebugDisplayHandler::setGeometryTransparency(float afValue, unsigned __int64 aiValue, int aiValue2) {
    return hkResult(HK_SUCCESS);
}

hkResult bhkDebugDisplayHandler::skinGeometry(unsigned __int64 *apValue, int aiValue, const hkMatrix4f *apMatrix4f, int aiValue2,
                                              const hkMatrix4f &arMatrix4f, int aiValue3) {
    return hkResult(HK_SUCCESS);
}

hkResult bhkDebugDisplayHandler::updateCamera(const hkVector4f &arVector4f, const hkVector4f &arVector4f2, const hkVector4f &arVector4f3,
                                              float afValue, float afValue2, float afValue3, const char *apString) {
    return hkResult(HK_SUCCESS);
}

hkResult bhkDebugDisplayHandler::displayPoint(const hkVector4f &arVector4f, unsigned int auiValue, int aiValue, int aiValue2) {
    return hkResult(HK_SUCCESS);
}

hkResult bhkDebugDisplayHandler::displayTriangle(const hkVector4f &arVector4f, const hkVector4f &arVector4f2,
                                                 const hkVector4f &arVector4f3, unsigned int auiValue, int aiValue, int aiValue2) {
    return hkResult(HK_SUCCESS);
}

hkResult bhkDebugDisplayHandler::displayText(const char *apString, unsigned int auiValue, int aiValue, int aiValue2) {
    return hkResult(HK_SUCCESS);
}

hkResult bhkDebugDisplayHandler::display3dText(const char *apString, const hkVector4f &arVector4f, unsigned int auiValue, int aiValue,
                                               int aiValue2) {
    return hkResult(HK_SUCCESS);
}

hkResult bhkDebugDisplayHandler::displayPoint2d(const hkVector4f &arVector4f, unsigned int auiValue, int aiValue, int aiValue2) {
    return hkResult(HK_SUCCESS);
}

hkResult bhkDebugDisplayHandler::displayLine2d(const hkVector4f &arVector4f, const hkVector4f &arVector4f2, unsigned int auiValue,
                                               int aiValue, int aiValue2) {
    return hkResult(HK_SUCCESS);
}

hkResult bhkDebugDisplayHandler::displayTriangle2d(const hkVector4f &arVector4f, const hkVector4f &arVector4f2,
                                                   const hkVector4f &arVector4f3, unsigned int auiValue, int aiValue, int aiValue2) {
    return hkResult(HK_SUCCESS);
}

hkResult bhkDebugDisplayHandler::displayText2d(const char *apString, const hkVector4f &arVector4f, float afValue, unsigned int auiValue,
                                               int aiValue, int aiValue2) {
    return hkResult(HK_SUCCESS);
}

hkResult bhkDebugDisplayHandler::displayGeometry(const hkArrayBase<hkDisplayGeometry *> &arArrayBase, const hkTransformf &arTransformf,
                                                 unsigned int auiValue, int aiValue, int aiValue2) {
    return hkResult(HK_SUCCESS);
}

hkResult bhkDebugDisplayHandler::sendMemStatsDump(const char *apString, int aiValue) {
    return hkResult(HK_SUCCESS);
}

hkResult bhkDebugDisplayHandler::holdImmediate() {
    return hkResult(HK_SUCCESS);
}

NiNode *bhkDebugDisplayHandler::QDisplayNode() const {
    return spDisplayNode;
}

const bhkWorld *bhkDebugDisplayHandler::QDisplayWorld() const {
    return pDisplayWorld;
}
#endif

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
