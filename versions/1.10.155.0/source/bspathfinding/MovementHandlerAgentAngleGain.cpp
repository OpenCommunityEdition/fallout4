#include "bsmain/xinisetting.h"
#include "bspathfinding/movementhandleragentanglegain.h"
#include "bspathfinding/movementhandleragentupdatedata.h"
#include "bssystem/bsfixedstring.h"

SettingT<INISettingCollection> fAngleGainSpeedMinScaleC("fAngleGainSpeedMinScale:Pathfinding", 0.75f);
SettingT<INISettingCollection> fAngleGainRotationSpeedScaleC("fAngleGainRotationSpeedMinScale:Pathfinding", 0.5f);

MovementHandlerAgentAngleGain::MovementHandlerAgentAngleGain() {}

const BSFixedString &MovementHandlerAgentAngleGain::GetAgentType() const {
    static BSFixedString typeString("Angle Gain");
    return typeString;
}

const BSFixedString &MovementHandlerAgentAngleGain::QClassAgentType() {
    static BSFixedString typeString("Angle Gain");
    return typeString;
}

unsigned char MovementHandlerAgentAngleGain::GetAgentSaveType() const {
    return 3;
}

unsigned char MovementHandlerAgentAngleGain::QClassAgentSaveType() {
    return 3;
}

void MovementHandlerAgentAngleGain::UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &arMovementHandlerAgentUpdateDataLargeDelta) {}
