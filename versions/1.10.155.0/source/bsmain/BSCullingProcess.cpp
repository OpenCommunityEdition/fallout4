#include <directxmath.h>
#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bsmain/bscompoundfrustum.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bscullingprocess.local.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/bsmultiboundshape.h"
#include "bsmain/bsocclusionplane.h"
#include "bsmain/bsportalgraph.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshaderaccumulator.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niaccumulator.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/nimain/nivisiblearray.h"

namespace CullingJob { namespace INI { extern SettingT<INISettingCollection> bBatchEnabled; } }
namespace BSPreCulledObjects { bool QEnabled(); }
namespace CullingJob { void InitSDM(); }
namespace CullingJob { void KillSDM(); }
#undef BS_FILE
#define BS_FILE "BSCullingProcess.cpp"

BSCuller::~BSCuller() {}

void BSCuller::Process(bool abUsePreviousResults) {
    if (uiSize > 0 && (!BSPreCulledObjects::QEnabled() || bIgnorePrecull)) {
        if (pCompoundFrustum && pCompoundFrustum->QOpCount() != 0)
            ProcessCompoundFrustum(abUsePreviousResults);
        else
            ProcessVectorFrustum(abUsePreviousResults);
    }
}

bool BSCuller::TestBaseVisibility(const DirectX::XMFLOAT4A &aBound) {
    bool bResult = true;
    for (unsigned int i = 0; i < 6; ++i) {
        if (!bResult)
            break;
        float fY = kPlanes[i].y;
        float fX = kPlanes[i].x;
        float fZ = kPlanes[i].z;
        float fW = kPlanes[i].w;
        bResult = fY * aBound.y + fX * aBound.x + aBound.z * fZ - fW + aBound.w > 0.0f;
    }
    return bResult;
}

CullingJob::BatchCull::BatchParam::BatchParam() : pGroup(nullptr), pCustomCamera(nullptr), pCustomClipPlanes(nullptr), uiFetchP1Lock(0), bUseExistingVis(true), bFirstStageOnly(false) {}

namespace CullingJob {

BatchCull::~BatchCull() {}

void BatchCull::BeginBatch() {
    BatchList.Wait();
}

void BatchCull::AddGroupToBatch(BSCullingGroup *apGroup, bool abFirstStageOnly, bool abUseExistingVis, BSShaderAccumulator *apAccumulator,
                                const NiCamera *apCustomCamera, const NiFrustumPlanes *apCustomPlanes) {
    if (BatchParamA.QSize() < BatchParamA.QAllocSize()) {
        BatchCull::BatchParam &kValue = BatchParamA[BatchParamA.Add()];
        kValue.pCustomCamera = apCustomCamera;
        kValue.pGroup = apGroup;
        kValue.pCustomClipPlanes = apCustomPlanes;
        kValue.spAccumulator = apAccumulator;
        kValue.bFirstStageOnly = abFirstStageOnly;
        kValue.bUseExistingVis = abUseExistingVis;
    } else {
        BSASSERT(896, false, "Out of culling batch parameters.");
    }
}

}  // namespace CullingJob

namespace CullingJob { namespace INI {

SettingT<INISettingCollection> bBatchEnabled("bCullingBatch:General", false);

}}  // namespace CullingJob::INI

namespace CullingJob {

SubGroupScrapHeap::~SubGroupScrapHeap() {}

void *SubGroupAlloc::Allocate(unsigned int auiSize) {
    return SubGroupScrapHeap::QInstance().Allocate(auiSize);
}

void SubGroupAlloc::Deallocate(void *apBlock) {
    SubGroupScrapHeap::QInstance().Deallocate(apBlock);
}

}  // namespace CullingJob

CullingJob::SubGroup::SubGroup() : pCurP1(nullptr) {}

namespace CullingJob {

bool QBatchEnabled() {
    return INI::bBatchEnabled.Bool();
}

void AddGroupToBatch(BSCullingGroup *apGroup, bool abFirstStageOnly, bool abUseExistingVis, BSShaderAccumulator *apAccumulator,
                     const NiCamera *apCustomCamera, const NiFrustumPlanes *apCustomPlanes) {
    BatchCull::QInstance().AddGroupToBatch(apGroup, abFirstStageOnly, abUseExistingVis, apAccumulator, apCustomCamera, apCustomPlanes);
}

void EndBatch() {
    BatchCull::QInstance().EndBatch();
}

void WaitBatch() {
    BatchCull::QInstance().WaitBatch();
}

}  // namespace CullingJob

void BSCullingGroup::InitSDM() {
    CullingJob::InitSDM();
}

void BSCullingGroup::KillSDM() {
    CullingJob::KillSDM();
}

void *BSCullingGroup::CullerArenaAlloc::Allocate(unsigned int aSize) {
    return CullerArenaScrapHeap::QInstance().Allocate(aSize);
}

void BSCullingGroup::CullerArenaAlloc::Deallocate(void *apBlock) {
    CullerArenaScrapHeap::QInstance().Deallocate(apBlock);
}

BSCullingProcess::BSCullingProcess(NiVisibleArray *apVisibleSet) : NiCullingProcess(apVisibleSet), pPortalGraphEntry(0),
                                   kCullMode(BSCP_CULL_NORMAL), iCTStackIndex(0), pCompoundFrustum(0), bRecurseToGeometry(true) {}

BSCullingProcess::~BSCullingProcess() {
    delete pPortalGraphEntry;
}

void BSCullingProcess::SetAccumulator(NiAccumulator *apAccumulator) {
    spAccumulator = apAccumulator;
}

void BSCullingProcess::Process(const NiCamera *apCamera, NiAVObject *apScene, NiVisibleArray *apVisibleSet) {
    if (!apCamera)
        return;
    if (!apScene)
        return;
    m_pkCamera = apCamera;
    SetFrustum(apCamera->GetViewFrustum());
    if (bCustomCullPlanes)
        m_kPlanes = kCustomCullPlanes;
    NiVisibleArray *pkSaveVisibleSet = 0;
    if (apVisibleSet) {
        pkSaveVisibleSet = m_pkVisibleSet;
        m_pkVisibleSet = apVisibleSet;
    }
    NiPointer<NiAccumulator> spSorter;
    if (!m_pkVisibleSet) {
        if (spAccumulator) {
            spSorter = spAccumulator;
            spSorter->StartAccumulating(apCamera);
        }
    }
    apScene->Cull(*this);
    if (apVisibleSet)
        m_pkVisibleSet = pkSaveVisibleSet;
}

void BSCullingProcess::ProcessNonRecurse(const NiCamera *apCamera, NiAVObject *apScene) {
    if (apCamera && apScene) {
        m_pkCamera = apCamera;
        SetFrustum(apCamera->GetViewFrustum());
        if (bCustomCullPlanes)
            m_kPlanes = kCustomCullPlanes;
        NiAccumulator *pAccumulator = spAccumulator;
        if (pAccumulator) {
            pAccumulator->IncRefCount();
            pAccumulator->StartAccumulating(apCamera);
        }
        ProcessNonRecurse(apScene);
        if (pAccumulator)
            pAccumulator->DecRefCount();
    }
}

void BSCullingProcess::AppendVirtual(BSGeometry &kVisible) {
    if (spAccumulator)
        spAccumulator->RegisterObject(&kVisible);
}

void BSCullingProcess::AppendNonAccum(NiAVObject &arAVObject) {}

void BSCullingProcess::PushCullMode(BSCullingProcess::BSCPCullingType aeType) {
    eTypeStackA[iCTStackIndex] = kCullMode;
    ++iCTStackIndex;
    kCullMode = aeType;
}

void BSCullingProcess::PopCullMode() {
    --iCTStackIndex;
    kCullMode = eTypeStackA[iCTStackIndex];
}

bool BSCullingProcess::TestBaseVisibility(BSOcclusionPlane &aBound) {
    return aBound.WithinFrustumDistFirst(m_kPlanes, m_pkCamera->GetWorldTransform().m_Translate);
}

bool BSCullingProcess::TestBaseVisibility(BSMultiBound &aBound) {
    return aBound.QShape()->WithinFrustum(m_kPlanes);
}

bool BSCullingProcess::TestBaseVisibility(BSMultiBoundShape &aBound) {
    return aBound.WithinFrustum(m_kPlanes);
}
