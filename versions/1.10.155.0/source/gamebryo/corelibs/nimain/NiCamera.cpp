#include <float.h>
#include <windows.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nifrustum.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "gamebryo/corelibs/nimain/nirect.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiCamera.cpp"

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

bool NiCamera::FitNearAndFarToBound(const NiBound &kBound) {
    NiPoint3 scratch = kBound.GetCenter();
    scratch -= GetWorldLocation();
    float fDistToCenter = GetWorldDirection().Dot(scratch);
    float fMaxDist = fDistToCenter - kBound.GetRadius();
    float fMinDist = fDistToCenter + kBound.GetRadius();
    if (fMinDist <= 0.0f)
        return false;
    float b = fMinDist / m_fMaxFarNearRatio;
    fMaxDist = fMaxDist >= b ? fMaxDist : b;
    fMaxDist = fMaxDist >= m_fMinNearPlaneDist ? fMaxDist : m_fMinNearPlaneDist;
    m_kViewFrustum.m_fNear = fMaxDist;
    m_kViewFrustum.m_fFar = fMinDist;
    NiUpdateData UpdateData;
    UpdateWorldData(&UpdateData);
    UpdateWorldBound();
    return true;
}

void NiCamera::ScreenSpaceBoundSize(const NiBound &kSBound, NiPoint2 &kBoundSize, float fZeroTolerance) const {
    NiPoint3 scratch = kSBound.m_kCenter;
    scratch -= m_kWorld.m_Translate;
    NiPoint3 kCol;
    m_kWorld.m_Rotate.GetCol(0, kCol);
    NiPoint3 kDir = kCol;
    float fBoundViewDist = scratch * kDir;
    if (fBoundViewDist < fZeroTolerance) {
        if (fBoundViewDist > -fZeroTolerance) {
            kBoundSize.x = FLT_MAX;
            kBoundSize.y = FLT_MAX;
            return;
        }
        fBoundViewDist = -fBoundViewDist;
    }
    float fRatio = kSBound.GetRadius();
    if (!m_kViewFrustum.m_bOrtho)
        fRatio /= fBoundViewDist;
    fRatio *= 2.0f;
    kBoundSize.x = fRatio / (m_kViewFrustum.m_fRight - m_kViewFrustum.m_fLeft);
    kBoundSize.y = fRatio / (m_kViewFrustum.m_fTop - m_kViewFrustum.m_fBottom);
}

void NiCamera::UpdateWorldData(NiUpdateData *apData) {
    NiAVObject::UpdateWorldData(apData);
    WorldToCameraMatrix();
}

void NiCamera::UpdateWorldBound() {
    m_kWorldBound.SetCenter(m_kWorld.m_Translate);
}

NiObject *NiCamera::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 859);
    NiCamera *pkObject = new NiCamera;
    CopyMembers(pkObject, kCloning);
    return pkObject;
}

void NiCamera::CopyMembers(NiCamera *pkDest, NiCloningProcess &kCloning) {
    NiAVObject::CopyMembers(pkDest, kCloning);
    memcpy_s(pkDest->m_aafWorldToCam, 64, m_aafWorldToCam, 64);
    pkDest->m_kWorld.m_Translate = m_kWorld.m_Translate;
    pkDest->m_kViewFrustum = m_kViewFrustum;
    pkDest->m_kPort = m_kPort;
    pkDest->m_fLODAdjust = m_fLODAdjust;
    pkDest->m_fMinNearPlaneDist = m_fMinNearPlaneDist;
    pkDest->m_fMaxFarNearRatio = m_fMaxFarNearRatio;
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

void NiCamera::SaveBinary(NiStream &kStream) {
    NiAVObject::SaveBinary(kStream);
    unsigned short usObsolete = 0;
    NiStreamSaveBinary(kStream, usObsolete);
    kStream.Ostr().Write(&m_kViewFrustum, 4);
    NiStreamSaveBinary(kStream, m_kViewFrustum.m_fRight);
    NiStreamSaveBinary(kStream, m_kViewFrustum.m_fTop);
    NiStreamSaveBinary(kStream, m_kViewFrustum.m_fBottom);
    NiStreamSaveBinary(kStream, m_kViewFrustum.m_fNear);
    NiStreamSaveBinary(kStream, m_kViewFrustum.m_fFar);
    bool projection = m_kViewFrustum.m_bOrtho;
    NiStreamSaveBinary(kStream, projection);
    kStream.Ostr().Write(&m_kPort, 4);
    NiStreamSaveBinary(kStream, m_kPort.m_right);
    NiStreamSaveBinary(kStream, m_kPort.m_top);
    NiStreamSaveBinary(kStream, m_kPort.m_bottom);
    NiStreamSaveBinary(kStream, m_fLODAdjust);
    kStream.SaveLinkID(0);
    unsigned int uiSize = 0;
    NiStreamSaveBinary(kStream, uiSize);
    NiStreamSaveBinary(kStream, uiSize);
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
