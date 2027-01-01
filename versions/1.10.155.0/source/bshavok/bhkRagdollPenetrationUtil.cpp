#include "bshavok/bhkragdollpenetrationutil.h"
#include "bshavok/bhkragdollpenetrationutil.local.h"
#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> bhkRagdollPenetrationUtil::fDesiredVel("fDesiredVel:RagdollAnim", 1.5f);
SettingT<INISettingCollection> bhkRagdollPenetrationUtil::fImpulseLimit("fImpulseLimit:RagdollAnim", 15.0f);
SettingT<INISettingCollection> bhkRagdollPenetrationUtil::fDetectionUpdateTimeSec("fDetectionUpdateTimeSec:RagdollAnim", 5.0f);

namespace {

hknpRagdollPenetrationHitCollector::~hknpRagdollPenetrationHitCollector() {}

}  // namespace
