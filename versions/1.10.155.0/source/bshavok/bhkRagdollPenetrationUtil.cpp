#include "bscore/bsprecisiontimer.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bshavok/bhkphysicssystem.h"
#include "bshavok/bhkragdollpenetrationutil.h"
#include "bshavok/bhkragdollpenetrationutil.local.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "havok/source/animation/physicsbridge/penetration/hkanpragdollpenetrationdetector.h"
#include "havok/source/common/base/container/array/hkarray.h"

#undef BS_FILE
#define BS_FILE "bhkRagdollPenetrationUtil.cpp"

SettingT<INISettingCollection> bhkRagdollPenetrationUtil::fDesiredVel("fDesiredVel:RagdollAnim", 1.5f);
SettingT<INISettingCollection> bhkRagdollPenetrationUtil::fImpulseLimit("fImpulseLimit:RagdollAnim", 15.0f);
SettingT<INISettingCollection> bhkRagdollPenetrationUtil::fDetectionUpdateTimeSec("fDetectionUpdateTimeSec:RagdollAnim", 5.0f);

bhkRagdollPenetrationUtil::ConstrainedSystem::ConstrainedSystem() : pRoot3d(0), pDetectionUtil(0), bPenetrating(true) {}

namespace {

hknpRagdollPenetrationHitCollector::~hknpRagdollPenetrationHitCollector() {}

}  // namespace

void bhkRagdollPenetrationUtil::Clear() {
    AutoMemContext tempMemContext(MC_HAVOK_CONTROLLER, true, BS_FILE, 484);
    for (unsigned int ui = 0; ui < ActiveSystems.QSize(); ++ui)
        delete ActiveSystems[ui];
    ActiveSystems.Clear(true);
    DetectionTimer.Clear();
}

void bhkRagdollPenetrationUtil::ResetSystems() {
    for (unsigned int ui = 0; ui < ActiveSystems.QSize(); ++ui) {
        (&ActiveSystems.GetFirst())[ui]->bPenetrating = true;
        (&ActiveSystems.GetFirst())[ui]->pDetectionUtil->resetBoneStates();
    }
    float scaledUpdateTime = 1000.0f * fDetectionUpdateTimeSec.uValue.f;
    DetectionTimer.Reset(scaledUpdateTime);
}
