#include "bshavok/bhkphysicssystem.h"
#include "bshavok/bhkragdollpenetrationutil.h"
#include "bshavok/bhkragdollpenetrationutil.local.h"
#include "bsmain/xinisetting.h"
#include "havok/source/animation/physicsbridge/penetration/hkanpragdollpenetrationdetector.h"
#include "havok/source/common/base/container/array/hkarray.h"

SettingT<INISettingCollection> bhkRagdollPenetrationUtil::fDesiredVel("fDesiredVel:RagdollAnim", 1.5f);
SettingT<INISettingCollection> bhkRagdollPenetrationUtil::fImpulseLimit("fImpulseLimit:RagdollAnim", 15.0f);
SettingT<INISettingCollection> bhkRagdollPenetrationUtil::fDetectionUpdateTimeSec("fDetectionUpdateTimeSec:RagdollAnim", 5.0f);

bhkRagdollPenetrationUtil::ConstrainedSystem::ConstrainedSystem() : pRoot3d(0), pDetectionUtil(0), bPenetrating(true) {}

namespace {

hknpRagdollPenetrationHitCollector::~hknpRagdollPenetrationHitCollector() {}

}  // namespace
