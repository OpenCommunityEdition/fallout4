#include "bsmain/xinisetting.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/imovementsettweener.h"
#include "bspathfinding/movementtweeneragentfixeddelta.h"
#include "bssystem/bsfixedstring.h"

SettingT<INISettingCollection> fTweenerAnimDurationOffsetS("fTweenerAnimDurationOffset:Pathfinding", 0.1f);

IMovementSetCorrectionData::~IMovementSetCorrectionData() {}

IMovementQueryTweenerState::~IMovementQueryTweenerState() {}

void MovementTweenerAgentFixedDelta::UnregisterWithController() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementSetCorrectionData::TypeString);
        pRegisterInterface->UnregisterInterface(IMovementQueryTweenerState::TypeString);
        pRegisterInterface = 0;
    }
}

const BSFixedString &MovementTweenerAgentFixedDelta::GetAgentType() const {
    static BSFixedString typeString("Fixed Delta");
    return typeString;
}

const BSFixedString &MovementTweenerAgentFixedDelta::QClassAgentType() {
    static BSFixedString typeString("Fixed Delta");
    return typeString;
}

unsigned char MovementTweenerAgentFixedDelta::GetAgentSaveType() const {
    return 19;
}

unsigned char MovementTweenerAgentFixedDelta::QClassAgentSaveType() {
    return 19;
}
