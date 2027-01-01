#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nifrustum.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirect.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

NiCamera::~NiCamera() {
}

void NiCamera::SetViewFrustum(const NiFrustum &kFrustum) {
    float fNear = kFrustum.m_fNear;
    m_kViewFrustum.m_fNear = fNear;
    if (fNear < kFrustum.m_fFar / m_fMaxFarNearRatio)
        m_kViewFrustum.m_fNear = kFrustum.m_fFar / m_fMaxFarNearRatio;
    if (m_fMinNearPlaneDist > m_kViewFrustum.m_fNear)
        m_kViewFrustum.m_fNear = m_fMinNearPlaneDist;
    m_kViewFrustum.m_fLeft = kFrustum.m_fLeft;
    m_kViewFrustum.m_fRight = kFrustum.m_fRight;
    m_kViewFrustum.m_fTop = kFrustum.m_fTop;
    m_kViewFrustum.m_fBottom = kFrustum.m_fBottom;
    m_kViewFrustum.m_fFar = kFrustum.m_fFar;
    m_kViewFrustum.m_bOrtho = kFrustum.m_bOrtho;
}

void NiCamera::AdjustAspectRatio(float fTargetAspectRatio, bool bAdjustVerticalDims) {
    if (bAdjustVerticalDims) {
        float fHoriz = (m_kViewFrustum.m_fTop + m_kViewFrustum.m_fBottom) * 0.5f + (m_kViewFrustum.m_fRight - m_kViewFrustum.m_fLeft) / fTargetAspectRatio * 0.5f;
        m_kViewFrustum.m_fBottom = (m_kViewFrustum.m_fTop + m_kViewFrustum.m_fBottom) * 0.5f - (m_kViewFrustum.m_fRight - m_kViewFrustum.m_fLeft) / fTargetAspectRatio * 0.5f;
        m_kViewFrustum.m_fTop = fHoriz;
        return;
    }
    float fCenter = (m_kViewFrustum.m_fLeft + m_kViewFrustum.m_fRight) * 0.5f + (m_kViewFrustum.m_fTop - m_kViewFrustum.m_fBottom) * fTargetAspectRatio * 0.5f;
    m_kViewFrustum.m_fLeft = (m_kViewFrustum.m_fLeft + m_kViewFrustum.m_fRight) * 0.5f - (m_kViewFrustum.m_fTop - m_kViewFrustum.m_fBottom) * fTargetAspectRatio * 0.5f;
    m_kViewFrustum.m_fRight = fCenter;
}

void NiCamera::UpdateWorldData(NiUpdateData *apData) {
    NiAVObject::UpdateWorldData(apData);
    WorldToCameraMatrix();
}

void NiCamera::UpdateWorldBound() {
    m_kWorldBound.SetCenter(m_kWorld.m_Translate);
}

namespace CreateNS_NiCamera {

NiObject *Create() {
    return NiCamera::CreateObject();
}

}  // namespace CreateNS_NiCamera

void NiCamera::LinkObject(NiStream &kStream) {
    NiAVObject::LinkObject(kStream);
    NiObject *pObjectFromLinkID = kStream.GetObjectFromLinkID();
    if (pObjectFromLinkID)
        pObjectFromLinkID->IncRefCount();
    unsigned int uiNumberOfLinkIDs = kStream.GetNumberOfLinkIDs();
    for (unsigned int i = 0; i < uiNumberOfLinkIDs; ++i) {
        NiObject *pObjectFromLinkID2 = kStream.GetObjectFromLinkID();
        if (pObjectFromLinkID2) {
            pObjectFromLinkID2->IncRefCount();
            pObjectFromLinkID2->DecRefCount();
        }
    }
    unsigned int uiNumberOfLinkIDs2 = kStream.GetNumberOfLinkIDs();
    for (unsigned int j = 0; j < uiNumberOfLinkIDs2; ++j) {
        NiObject *pObjectFromLinkID3 = kStream.GetObjectFromLinkID();
        if (pObjectFromLinkID3) {
            pObjectFromLinkID3->IncRefCount();
            pObjectFromLinkID3->DecRefCount();
        }
    }
    if (pObjectFromLinkID)
        pObjectFromLinkID->DecRefCount();
}

bool NiCamera::RegisterStreamables(NiStream &kStream) {
    return NiAVObject::RegisterStreamables(kStream);
}

bool NiCamera::IsEqual(NiObject *pkObject) {
    if (!NiAVObject::IsEqual(pkObject))
        return false;
    if (m_kViewFrustum.m_fLeft == static_cast<NiCamera *>(pkObject)->m_kViewFrustum.m_fLeft
        && m_kViewFrustum.m_fRight == static_cast<NiCamera *>(pkObject)->m_kViewFrustum.m_fRight
        && m_kViewFrustum.m_fTop == static_cast<NiCamera *>(pkObject)->m_kViewFrustum.m_fTop
        && m_kViewFrustum.m_fBottom == static_cast<NiCamera *>(pkObject)->m_kViewFrustum.m_fBottom
        && m_kViewFrustum.m_fNear == static_cast<NiCamera *>(pkObject)->m_kViewFrustum.m_fNear
        && m_kViewFrustum.m_fFar == static_cast<NiCamera *>(pkObject)->m_kViewFrustum.m_fFar
        && m_kPort.m_left == static_cast<NiCamera *>(pkObject)->m_kPort.m_left
        && m_kPort.m_right == static_cast<NiCamera *>(pkObject)->m_kPort.m_right
        && m_kPort.m_top == static_cast<NiCamera *>(pkObject)->m_kPort.m_top
        && m_kPort.m_bottom == static_cast<NiCamera *>(pkObject)->m_kPort.m_bottom
        && m_fLODAdjust == static_cast<NiCamera *>(pkObject)->m_fLODAdjust)
        return true;
    return false;
}
