#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nifrustum.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nivisiblearray.h"

const NiRTTI NiCullingProcess::ms_RTTI("NiCullingProcess", 0);

NiCullingProcess::NiCullingProcess(NiVisibleArray *pkVisibleSet) : m_bUseVirtualAppend(false), m_pkVisibleSet(pkVisibleSet),
    m_pkCamera(0), m_kFrustum(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, false), m_bCameraRelatedUpdates(true), bUpdateAccumulateFlag(false),
    bIgnorePreprocess(false), bCustomCullPlanes(false) {
}

NiCullingProcess::NiCullingProcess(NiVisibleArray *pkVisibleSet, bool bUseVirtualAppend) : m_bUseVirtualAppend(bUseVirtualAppend),
    m_pkVisibleSet(pkVisibleSet), m_pkCamera(0), m_kFrustum(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, false), m_bCameraRelatedUpdates(true),
    bUpdateAccumulateFlag(false), bIgnorePreprocess(false), bCustomCullPlanes(false) {
    m_pkVisibleSet = pkVisibleSet;
    m_pkCamera = 0;
}

NiCullingProcess::~NiCullingProcess() {
}

void NiCullingProcess::Process(const NiCamera *pkCamera, NiAVObject *pkScene, NiVisibleArray *pkVisibleSet) {
}

void NiCullingProcess::Process(NiAVObject *pkObject) {
    unsigned __int64 flags = pkObject->QFlags();
    bool hasBit = pkObject->QPreProcessedNode();
    if (hasBit && !bIgnorePreprocess) {
        bool bResult = pkObject->QNotVisible();
        if (bResult)
            return;
    } else {
        bool otherHasBit = pkObject->QAlwaysDraw();
        if (!otherHasBit && m_kPlanes.IsAnyPlaneActive()) {
            DoCulling(pkObject);
            return;
        }
    }
    pkObject->OnVisible(*this);
}

void NiCullingProcess::SetFrustum(const NiFrustum &kFrustum) {
    if (m_pkCamera) {
        m_kFrustum = kFrustum;
        m_kPlanes.Set(m_kFrustum, m_pkCamera->GetWorldTransform());
        m_kPlanes.EnableAllPlanes();
    }
}

void NiCullingProcess::DoCulling(NiAVObject *apObject) {
    const NiBound &bound = apObject->GetWorldBound();
    if (bound.m_iRadiusAsInt) {
        unsigned int uiSaveActive = m_kPlanes.GetActivePlaneState();
        unsigned int i;
        for (i = 0; i < 6; ++i) {
            if (m_kPlanes.IsPlaneActive(i)) {
                const NiPlane &plane = m_kPlanes.GetPlane(i);
                float fDistance = plane.Distance(bound.m_kCenter);
                if (fDistance <= -bound.m_fRadius)
                    break;
                if (fDistance >= bound.m_fRadius)
                    m_kPlanes.DisablePlane(i);
            }
        }
        if (i == 6) {
            apObject->OnVisible(*this);
            if (bUpdateAccumulateFlag)
                apObject->SetFlags(apObject->QFlags() | 0x40000000000);
        } else if (bUpdateAccumulateFlag)
            apObject->SetFlags(apObject->QFlags() & ~0x40000000000);
        m_kPlanes.SetActivePlaneState(uiSaveActive);
    } else {
        return;
    }
}
