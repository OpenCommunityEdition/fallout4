#include "bsmain/xinisetting.h"
#include "bsshader/visibility/bsprecomputedvisibility.h"
#include "bsshader/visibility/bsprecomputedvisibility.local.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "sdk/umbra/interface/runtime/umbraquery.hpp"
#include "sdk/umbra/interface/umbradefs.hpp"

namespace BSPrecomputedVisibility { namespace DoorStateData { extern bool bDoorStateChanged; } }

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

}  // namespace BSPrecomputedVisibility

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

void BackgroundShadowQuery::SetJobIndex(int aJobIndex) {
    JobIndex = aJobIndex;
}

void BackgroundQuery::SetJobIndex(int aJobIndex) {
    JobIndex = aJobIndex;
}

Umbra::OcclusionBuffer *BackgroundQuery::SwapOcclusionBuffer(Umbra::OcclusionBuffer *apNewBuffer) {
    Umbra::OcclusionBuffer *pOcclusionBuffer2 = pOcclusionBuffer;
    pOcclusionBuffer = apNewBuffer;
    return pOcclusionBuffer2;
}

Umbra::Query::ErrorCode BackgroundQuery::GetLastError() {
    return LastError;
}

bool TomeCollection::IsValid() const {
    return eBuildResult == 0;
}

}  // namespace BSPrecomputedVisibility
