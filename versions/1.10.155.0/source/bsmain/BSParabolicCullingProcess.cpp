#include "bsmain/bscompoundfrustum.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/bsmultiboundshape.h"
#include "bsmain/bsparaboliccullingprocess.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niaccumulator.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nivisiblearray.h"

BSParabolicCullingProcess::~BSParabolicCullingProcess() {}

void BSParabolicCullingProcess::SetBackAccumulator(NiAccumulator *apBackAccumulator) {
    spBackAccumulator = apBackAccumulator;
}

unsigned int BSParabolicCullingProcess::TestParabolicCulling(const NiBound &arBound) {
    int iboundside = 0;
    NiPoint3 kDiff = arBound.m_kCenter - *reinterpret_cast<const NiPoint3A *>(&kCameraBound);
    float fplanedist = kDiff.Length() - arBound.m_fRadius - kCameraBound.m_fRadius;
    float fPlaneDist = arBound.m_kCenter * kCameraPlane.m_kNormal - kCameraPlane.m_fConstant;
    if (fplanedist < 0.0f) {
        if (fPlaneDist - arBound.m_fRadius < 0.0f) {
            iboundside = spBackAccumulator ? 3 : 1;
        } else {
            int iSide = fPlaneDist < 0.0f ? 2 : fPlaneDist > 0.0f;
            iboundside = iSide == 1 ? 1 : 2;
            if (!spBackAccumulator && iboundside == 2)
                iboundside = 0;
        }
    }
    return iboundside;
}

void BSParabolicCullingProcess::Process(NiAVObject *apObject) {
    if (kCullMode == BSCP_CULL_ALLPASS || kCullMode == BSCP_CULL_ALLFAIL) {
        if (kCullMode == BSCP_CULL_ALLPASS) {
            apObject->OnVisible(*this);
            if (bUpdateAccumulateFlag) {
                if (true)
                    apObject->SetFlags(apObject->QFlags() | 0x40000000000);
                else
                    apObject->SetFlags(apObject->QFlags() & ~0x40000000000);
            }
        } else if (bUpdateAccumulateFlag) {
            if (false)
                apObject->SetFlags(apObject->QFlags() | 0x40000000000);
            else
                apObject->SetFlags(apObject->QFlags() & ~0x40000000000);
        }
    } else if (apObject->QPreProcessedNode() && !bIgnorePreprocess) {
        if (!apObject->QNotVisible()) {
            apObject->OnVisible(*this);
            if (bUpdateAccumulateFlag) {
                if (true)
                    apObject->SetFlags(apObject->QFlags() | 0x40000000000);
                else
                    apObject->SetFlags(apObject->QFlags() & ~0x40000000000);
            }
        } else if (bUpdateAccumulateFlag) {
            if (false)
                apObject->SetFlags(apObject->QFlags() | 0x40000000000);
            else
                apObject->SetFlags(apObject->QFlags() & ~0x40000000000);
        }
    } else if (pCompoundFrustum && pCompoundFrustum->QOpCount() && kCullMode != BSCP_CULL_IGNOREMULTIBOUNDS) {
        if (!apObject->QAlwaysDraw()) {
            int puisaveActive[256];
            pCompoundFrustum->GetActivePlaneState(puisaveActive, 256);
            BSCompoundFrustum *frustum = pCompoundFrustum;
            if (frustum->QSkipViewFrustum()) {
                if (frustum->Process(apObject))
                    DoParabolicCulling(apObject);
            } else {
                unsigned int uivisres = TestParabolicCulling(apObject->GetWorldBound());
                if (uivisres && frustum->Process(apObject)) {
                    uiAppendState = uivisres;
                    apObject->OnVisible(*this);
                    if (bUpdateAccumulateFlag) {
                        if (true)
                            apObject->SetFlags(apObject->QFlags() | 0x40000000000);
                        else
                            apObject->SetFlags(apObject->QFlags() & ~0x40000000000);
                    }
                } else if (bUpdateAccumulateFlag) {
                    if (false)
                        apObject->SetFlags(apObject->QFlags() | 0x40000000000);
                    else
                        apObject->SetFlags(apObject->QFlags() & ~0x40000000000);
                }
            }
            pCompoundFrustum->SetActivePlaneState(puisaveActive, 256);
        } else {
            uiAppendState = 3;
            apObject->OnVisible(*this);
            if (bUpdateAccumulateFlag) {
                if (true)
                    apObject->SetFlags(apObject->QFlags() | 0x40000000000);
                else
                    apObject->SetFlags(apObject->QFlags() & ~0x40000000000);
            }
        }
    } else if (apObject->QAlwaysDraw()) {
        uiAppendState = 3;
        apObject->OnVisible(*this);
        if (bUpdateAccumulateFlag) {
            if (true)
                apObject->SetFlags(apObject->QFlags() | 0x40000000000);
            else
                apObject->SetFlags(apObject->QFlags() & ~0x40000000000);
        }
    } else {
        DoParabolicCulling(apObject);
    }
}

void BSParabolicCullingProcess::Process(const NiCamera *apCamera, NiAVObject *apScene, NiVisibleArray *apVisibleSet) {
    if (apCamera && apScene) {
        m_pkCamera = apCamera;
        SetFrustum(apCamera->GetViewFrustum());
        m_kPlanes.DisableAllPlanes();
        NiVisibleArray *pVisibleArray = 0;
        if (apVisibleSet) {
            NiVisibleArray *pPkVisibleSet = m_pkVisibleSet;
            m_pkVisibleSet = apVisibleSet;
            pVisibleArray = pPkVisibleSet;
        }
        if (!m_pkVisibleSet && spAccumulator)
            spAccumulator->StartAccumulating(apCamera);
        apScene->Cull(*this);
        if (apVisibleSet)
            m_pkVisibleSet = pVisibleArray;
    }
}

void BSParabolicCullingProcess::AppendVirtual(BSGeometry &kVisible) {
    if ((uiAppendState - 1 & ~0x2) == 0 && spAccumulator)
        spAccumulator->RegisterObject(&kVisible);
    if (uiAppendState >= 2 && uiAppendState <= 3 && spBackAccumulator)
        spBackAccumulator->RegisterObject(&kVisible);
}

void BSParabolicCullingProcess::DoParabolicCulling(NiAVObject *apObject) {
    unsigned int uiValue = TestParabolicCulling(apObject->GetWorldBound());
    uiAppendState = uiValue;
    if (uiValue) {
        apObject->OnVisible(*this);
        if (bUpdateAccumulateFlag)
            apObject->SetFlags(apObject->QFlags() | 0x40000000000);
    }
}

bool BSParabolicCullingProcess::TestBaseVisibility(const NiBound &aBound) const {
    float fplanedist = (aBound.m_kCenter - kCameraBound.m_kCenter).Length();
    float planeDistance = kCameraPlane.Distance(aBound.m_kCenter);
    if (fplanedist - aBound.m_fRadius - kCameraBound.m_fRadius < 0.0f) {
        if (planeDistance - aBound.m_fRadius < 0.0f)
            return true;
        int iboundside = planeDistance < 0.0f ? 2 : planeDistance > 0.0f;
        if (spBackAccumulator || iboundside == 1)
            return true;
    }
    return false;
}

bool BSParabolicCullingProcess::TestBaseVisibility(BSMultiBound &aBound) {
    BSMultiBoundShape *pShape = aBound.QShape();
    NiBound kBound;
    kBound.m_kCenter = NiPoint3::ZERO;
    kBound.m_iRadiusAsInt = 0;
    pShape->GetNiBound(kBound);
    return TestBaseVisibility(kBound);
}
