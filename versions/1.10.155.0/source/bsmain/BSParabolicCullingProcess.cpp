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
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nivisiblearray.h"

BSParabolicCullingProcess::~BSParabolicCullingProcess() {}

void BSParabolicCullingProcess::SetBackAccumulator(NiAccumulator *apBackAccumulator) {
    spBackAccumulator = apBackAccumulator;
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

bool BSParabolicCullingProcess::TestBaseVisibility(BSMultiBound &aBound) {
    BSMultiBoundShape *pShape = aBound.QShape();
    NiBound kBound;
    kBound.m_kCenter = NiPoint3::ZERO;
    kBound.m_iRadiusAsInt = 0;
    pShape->GetNiBound(kBound);
    return TestBaseVisibility(kBound);
}
