#include <windows.h>
#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/memorymanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bspreculledobjects.h"
#include "bsshader/visibility/bsprecomputedvisibility.h"
#include "bsshader/visibility/bsprecomputedvisibility.local.h"
#include "bssystem/bsfile.h"
#include "bssystem/bsjobs.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nifile.h"
#include "sdk/umbra/interface/runtime/umbraquery.hpp"
#include "sdk/umbra/interface/runtime/umbratome.hpp"
#include "sdk/umbra/interface/umbradefs.hpp"
#ifdef BETAVERSION
#include "bssystem/bsfixedstring.h"
#endif

namespace BSPrecomputedVisibility { template <class T, class U, class V> bool ExecuteDynamicObjectQueryImpl(NiAVObject *, const NiCamera *, const T *, bool, bool, U *, V *const); }
namespace BSPrecomputedVisibility { extern SettingT<INISettingCollection> fPreVisCameraZShift; }
namespace BSPrecomputedVisibility { extern bool bUseCameraBufferZone; }
namespace BSPrecomputedVisibility { extern bool bUseCameraZShift; }
namespace BSPrecomputedVisibility { extern float fAccurateOcclusionThreshold; }
namespace BSPrecomputedVisibility { extern float fUncertaintyDistance; }
namespace BSPrecomputedVisibility { namespace DoorStateData { extern Umbra::GateStateVector *pDoors; } }
namespace BSPrecomputedVisibility { namespace DoorStateData { extern bool bDoorStateChanged; } }
#undef BS_FILE
#define BS_FILE "Visibility\\BSPrecomputedVisibility.cpp"
namespace BSPrecomputedVisibility { extern SettingT<INISettingCollection> fAccurateOcclusionThresholdDefault; }

namespace {

void GetUmbraAABB(const NiBound &arBounds, Umbra::Vector3 &arOUTAABBMin, Umbra::Vector3 &arOUTAABBMax) {
    float fM_fRadius = arBounds.m_fRadius;
    arOUTAABBMin.v[0] = arBounds.m_kCenter.x - fM_fRadius;
    arOUTAABBMin.v[1] = arBounds.m_kCenter.y - fM_fRadius;
    arOUTAABBMin.v[2] = arBounds.m_kCenter.z - fM_fRadius;
    arOUTAABBMax.v[0] = fM_fRadius + arBounds.m_kCenter.x;
    arOUTAABBMax.v[1] = fM_fRadius + arBounds.m_kCenter.y;
    arOUTAABBMax.v[2] = fM_fRadius + arBounds.m_kCenter.z;
}

}  // namespace

namespace BSPrecomputedVisibility {

SettingT<INISettingCollection> bPreCulledObjectsEnabled("bPreCulledObjectsEnabled:General", true);
SettingT<INISettingCollection> fPreVisCameraBufferNear("fPreVisCameraBufferNear:General", 16.0f);
SettingT<INISettingCollection> fPreVisCameraZShift("fPreVisCameraZShift:General", 18.0f);
SettingT<INISettingCollection> DoMultithreadedVisQuery("bDoMultithreadedVisQuery:General", true);
SettingT<INISettingCollection> fAccurateOcclusionThresholdDefault("fAccurateOcclusionThreshold:General", 768.0f);

#ifdef BETAVERSION
static BSFixedString UmbraDebugNodeName("UmbraDebugVis");
#endif

void EnableCameraBufferZone(bool abEnable) {
    bUseCameraBufferZone = abEnable;
}

void EnableCameraZShift(bool abEnable) {
    bUseCameraZShift = abEnable;
}

float QDefaultAccurateOcclusionThreshold() {
    return fAccurateOcclusionThresholdDefault.Float();
}

void SetAccurateOcclusionThreshold(float aVal) {
    fAccurateOcclusionThreshold = aVal;
}

CellVisibilityData::CellVisibilityData() : pUmbraTome(0) {}

CellVisibilityData::CellVisibilityData(const Umbra::Tome *apUmbraTome) : pUmbraTome(apUmbraTome) {}

}  // namespace BSPrecomputedVisibility

BSPrecomputedVisibility::CellVisibilityData::~CellVisibilityData() {
    if (pUmbraTome) {
        MemoryManager::Instance().DeallocateAligned(const_cast<Umbra::Tome *>(pUmbraTome));
        pUmbraTome = 0;
    }
}

void BSPrecomputedVisibility::CellVisibilityData::ClearData() {
    if (pUmbraTome) {
        MemoryManager::Instance().DeallocateAligned(const_cast<Umbra::Tome *>(pUmbraTome));
        pUmbraTome = 0;
    }
}

void BSPrecomputedVisibility::CellVisibilityData::Save(const char *apFilename) {
    if (pUmbraTome && apFilename && *apFilename) {
        unsigned int uisize = const_cast<Umbra::Tome *>(pUmbraTome)->getSize();
        if (uisize) {
            BSFile outfile(apFilename, NiFile::WRITE_ONLY, uisize, false);
            if (outfile.Open(false, false)) {
                outfile.Write(pUmbraTome, uisize);
                outfile.Close();
            }
        }
    }
}

namespace BSPrecomputedVisibility { namespace DoorStateData {

void ForceDoorStateUpdate() {
    bDoorStateChanged = true;
}

bool QDoorStateChanged() {
    return bDoorStateChanged;
}

void ClearDoorStateChanged() {
    bDoorStateChanged = false;
}

}}  // namespace BSPrecomputedVisibility::DoorStateData

namespace BSPrecomputedVisibility {

BackgroundShadowQuery::BackgroundShadowQuery() : pShadowCuller(0), pStaticCasterBuffer(0), ObjectCount(0), JobIndex(-1) {}

}  // namespace BSPrecomputedVisibility

BSPrecomputedVisibility::BackgroundShadowQuery::~BackgroundShadowQuery() {
    if (pStaticCasterBuffer)
        MemoryManager::Instance().DeallocateAligned(pStaticCasterBuffer);
}

namespace BSPrecomputedVisibility {

void BackgroundShadowQuery::SetJobIndex(int aJobIndex) {
    JobIndex = aJobIndex;
}

void BackgroundShadowQuery::Query() {
    QueryObject.queryStaticShadowCasters(*pShadowCuller, StaticCasters, 0, JobIndex, 5, 0);
}

void BackgroundQuery::SetJobIndex(int aJobIndex) {
    BSASSERT(1000, aJobIndex < 4, "aJobIndex < VisQueryJobCountSC");
    JobIndex = aJobIndex;
}

}  // namespace BSPrecomputedVisibility

void BSPrecomputedVisibility::BackgroundQuery::Query() {
    if (BSPrecomputedVisibility::DoorStateData::pDoors)
        QueryObject.setGateStates(BSPrecomputedVisibility::DoorStateData::pDoors);
    Umbra::Visibility visibility;
    visibility.setOutputBuffer(pOcclusionBuffer);
    visibility.setOutputObjectMask(static_cast<unsigned int *>(pBitMask));
    int mode = BSPrecomputedVisibility::bUseCameraBufferZone ? 2 : 0;
    LastError = QueryObject.queryPortalVisibility(mode, visibility, CameraTransform,
        BSPrecomputedVisibility::bUseCameraZShift ? BSPrecomputedVisibility::fPreVisCameraZShift.uValue.f : BSPrecomputedVisibility::fUncertaintyDistance, BSPrecomputedVisibility::fAccurateOcclusionThreshold, 0, JobIndex, 4, 0);
}

namespace BSPrecomputedVisibility {

Umbra::OcclusionBuffer *BackgroundQuery::SwapOcclusionBuffer(Umbra::OcclusionBuffer *apNewBuffer) {
    Umbra::OcclusionBuffer *pOcclusionBuffer2 = pOcclusionBuffer;
    pOcclusionBuffer = apNewBuffer;
    return pOcclusionBuffer2;
}

Umbra::Query::ErrorCode BackgroundQuery::GetLastError() {
    return LastError;
}

void MultiCellVisibilityData::LaunchQueryFn(void *apData) {
    BSASSERT(1095, apData != 0, "apData");
    static_cast<BackgroundQuery *>(apData)->Query();
}

bool MultiCellVisibilityData::GetQueryLaunched() const {
    if (pQueryJobList)
        return pQueryJobList->IsSubmitted();
    return false;
}

}  // namespace BSPrecomputedVisibility

bool BSPrecomputedVisibility::MultiCellVisibilityData::ExecuteDynamicObjectQuery(NiAVObject *ap3D, const NiCamera *apCamera,
    const Umbra::OcclusionBuffer *apUmbraObject, bool abUpdateFadeNodes, bool aUpdateTrackVisibility,
    BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> *apOUTVisibleObjects,
    BSScrapArray<Umbra::Vector3> *const apOUTDynamicObjectBoundsA) {
    return BSPrecomputedVisibility::ExecuteDynamicObjectQueryImpl(ap3D, apCamera, apUmbraObject, abUpdateFadeNodes,
        aUpdateTrackVisibility, apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
}

bool BSPrecomputedVisibility::MultiCellVisibilityData::ExecuteDynamicObjectQuery(NiAVObject *ap3D, const NiCamera *apCamera,
    const Umbra::OcclusionBuffer *apUmbraObject, bool abUpdateFadeNodes, bool aUpdateTrackVisibility,
    BSTArray<BSPreCulledObjects::ObjectRecord> *apOUTVisibleObjects, BSTArray<Umbra::Vector3> *const apOUTDynamicObjectBoundsA) {
    return BSPrecomputedVisibility::ExecuteDynamicObjectQueryImpl(ap3D, apCamera, apUmbraObject, abUpdateFadeNodes,
        aUpdateTrackVisibility, apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
}

bool BSPrecomputedVisibility::MultiCellVisibilityData::ExecuteDynamicObjectQuery(NiAVObject *ap3D, const NiCamera *apCamera,
    const Umbra::ShadowCullerExt *apUmbraObject, bool abUpdateFadeNodes, bool aUpdateTrackVisibility,
    BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> *apOUTVisibleObjects,
    BSScrapArray<Umbra::Vector3> *const apOUTDynamicObjectBoundsA) {
    return BSPrecomputedVisibility::ExecuteDynamicObjectQueryImpl(ap3D, apCamera, apUmbraObject, abUpdateFadeNodes,
        aUpdateTrackVisibility, apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
}

bool BSPrecomputedVisibility::MultiCellVisibilityData::ExecuteDynamicObjectQuery(NiAVObject *ap3D, const NiCamera *apCamera,
    const Umbra::ShadowCullerExt *apUmbraObject, bool abUpdateFadeNodes, bool aUpdateTrackVisibility,
    BSTArray<BSPreCulledObjects::ObjectRecord> *apOUTVisibleObjects, BSTArray<Umbra::Vector3> *const apOUTDynamicObjectBoundsA) {
    return BSPrecomputedVisibility::ExecuteDynamicObjectQueryImpl(ap3D, apCamera, apUmbraObject, abUpdateFadeNodes,
        aUpdateTrackVisibility, apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
}

namespace BSPrecomputedVisibility {

void MultiCellVisibilityData::Pause() {
    BSAutoLock<BSCriticalSection> autoLock(kUpdateAllLock);
    bIsPaused = true;
}

void MultiCellVisibilityData::Resume() {
    bIsPaused = false;
}

void MultiCellVisibilityData::StageTomeBuildJobResult() {
    if (spTomeCollectionBuildTask->spTomeCollection) {
        BSAutoLock<BSSpinLock> autoLock(kUpdateTomeLock);
        spPendingUmbraTomeCollection = spTomeCollectionBuildTask->spTomeCollection;
    }
    spTomeCollectionBuildTask = 0;
}

void MultiCellVisibilityData::TomeCollectionBuildTask::Finish() {}

bool TomeCollection::IsValid() const {
    return eBuildResult == 0;
}

}  // namespace BSPrecomputedVisibility
