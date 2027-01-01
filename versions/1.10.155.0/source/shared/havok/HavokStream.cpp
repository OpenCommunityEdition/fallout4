#include "bsmain/xinisetting.h"
#include "shared/havok/havokstream.local.h"

SettingT<INISettingCollection> bDisableHavokAsserts("bDisableHavokAsserts:HAVOK", false);

namespace HavokSystem {

void SetDebugStairQuery() {}

void SetDebugCollisionQuery() {}

void SetDebugMaterialQuery() {}

void SetDebugHiResQuery() {}

}  // namespace HavokSystem

namespace HavokSystem { namespace {

ApplyEditorDataFunctor::ApplyEditorDataFunctor() {
    ulTriggerLayer = 0;
    ulSensorLayer = 0;
}

}}  // namespace HavokSystem
