#include "bshavok/bhkworld.h"
#include "bshavok/bhkworld.local.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

SettingT<INISettingCollection> fHavokWindMultiplier("fHavokWindMultiplier:HAVOK", 1500.0f);
SettingT<INISettingCollection> bEnableThreadSafetyChecks("bEnableThreadSafetyChecks:HAVOK", false);

namespace {

SettingT<INISettingCollection> bDebugMultithreaded("bDebugMultithreaded:HAVOK", false);
SettingT<INISettingCollection> bUseWorldLockS("bUseWorldLock:HAVOK", true);
SettingT<INISettingCollection> bEnableContactCaching("bEnableContactCaching:HAVOK", true);

bhkTaskSchedule::~bhkTaskSchedule() {}

unsigned int bhkTaskSchedule::QTotalRuns() const {
    return TotalRuns;
}

}  // namespace

namespace BSClothJobs {

SettingT<INISettingCollection> uNumSimSettleSteps("uNumSimSettleSteps:Cloth", 10u);

}  // namespace BSClothJobs

SettingT<INISettingCollection> bhkWorld::bFindContactPointsOnAddS("bFindContactPointsOnAdd:HAVOK", false);
SettingT<INISettingCollection> fMaxWindActionTimingDifference("fMaxWindActionTimingDifference:HAVOK", 0.8f);
SettingT<INISettingCollection> fMaxRandomDelay("fMaxRandomDelay:HAVOK", -1.0f);

void bhkWorld::ClearPickData() {
    iCurrentPickCount = 0;
    fCurrentPickTime = 0.0f;
}

hknpBodyId bhkPickData::QBodyId() const {
    return hknpBodyId(static_cast<hknpBodyId::Preset>(npResult.m_hitBodyInfo.m_bodyId.value()));
}

void bhkWorld::DoObjects(NiAVObject *apObject, bhkWorldNS::ObjectRecData &arData) {
    if (pRecFunctionA[arData.eAction])
        DoObjectRec(apObject, arData, pRecFunctionA[arData.eAction]);
}

void bhkWorld::SetBodyAdditionMode(hknpWorld::AdditionMode aeAdditionMode) {
    eAdditionMode = aeAdditionMode;
}

namespace DeferredPhysicsWorld {

void hknpBSScaleConvexShapeCommand::printCommand(hknpWorld *apHknpWorld, hkOstream &arOstream) const {}

}  // namespace DeferredPhysicsWorld
