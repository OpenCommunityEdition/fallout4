#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "shared/havok/testraplistener.h"
#include "shared/havok/testraplistener.local.h"

SettingT<INISettingCollection> fTrapHitEventDelayMS("fTrapHitEventDelayMS:Havok", 500.0f);
SettingT<INISettingCollection> fTriggerEventDelayMS("fTriggerEventDelayMS:Havok", 500.0f);

namespace ActiveTriggers {

bool FindTrigger(const TrapTriggerInfo &arOne, const TrapTriggerInfo &arTwo) {
    return arOne.hTriggerRef == arTwo.hTriggerRef;
}

bool FindHitRef(const TrapTriggerInfo &arOne, const TrapTriggerInfo &arTwo) {
    return arOne.hHitRef == arTwo.hHitRef;
}

}  // namespace ActiveTriggers

namespace ActiveTriggers { namespace {

hknpBSSpecificBodiesCollector::~hknpBSSpecificBodiesCollector() {}

}}  // namespace ActiveTriggers

TESTrapListener::~TESTrapListener() {}
