#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbvdbcommands.h"

extern hkClass hkbSimulationControlCommandClass;
extern hkClass hkbCharacterControlCommandClass;
extern hkClass hkbRaiseEventCommandClass;
extern hkClass hkbSetSelectedCharacterCommandClass;
extern hkClass hkbSetWordVariableCommandClass;
extern hkClass hkbSetLocalTimeOfClipGeneratorCommandClass;
extern hkClass hkbSetBehaviorCommandClass;
extern hkClass hkbSetNodePropertyCommandClass;
extern hkClass hkbRebuildScriptsCommandClass;
extern hkClass hkbCameraVariablesChangedCommandClass;
extern hkClass hkbAiControlPathToCommandClass;
extern hkClass hkbAiControlCancelPathCommandClass;
extern hkClass hkbToolNodeTypeClass;
extern hkClass hkbCharacterAddedInfoClass;
extern hkClass hkbCharacterInfoClass;
extern hkClass hkbCharacterSteppedInfoClass;
extern hkClass hkbCharacterSkinInfoClass;
extern hkClass hkbBehaviorInfoClass;
extern hkClass hkbBehaviorInfoIdToNamePairClass;
extern hkClass hkbBehaviorEventsInfoClass;
extern hkClass hkbEventRaisedInfoClass;
extern hkClass hkbSimulationStateInfoClass;
extern hkClass hkbLinkedSymbolInfoClass;
extern hkClass hkbAuxiliaryNodeInfoClass;
extern hkClass hkbBehaviorGraphInternalStateInfoClass;
extern hkClass hkbCharacterSelectedInfoClass;

const hkClass &hkbAiControlCancelPathCommand::staticClass() {
    return hkbAiControlCancelPathCommandClass;
}

const hkClass &hkbAiControlPathToCommand::staticClass() {
    return hkbAiControlPathToCommandClass;
}

const hkClass &hkbAuxiliaryNodeInfo::staticClass() {
    return hkbAuxiliaryNodeInfoClass;
}

const hkClass &hkbBehaviorEventsInfo::staticClass() {
    return hkbBehaviorEventsInfoClass;
}

const hkClass &hkbBehaviorGraphInternalStateInfo::staticClass() {
    return hkbBehaviorGraphInternalStateInfoClass;
}

const hkClass &hkbBehaviorInfo::IdToNamePair::staticClass() {
    return hkbBehaviorInfoIdToNamePairClass;
}

const hkClass &hkbBehaviorInfo::staticClass() {
    return hkbBehaviorInfoClass;
}

const hkClass &hkbCameraVariablesChangedCommand::staticClass() {
    return hkbCameraVariablesChangedCommandClass;
}

const hkClass &hkbCharacterAddedInfo::staticClass() {
    return hkbCharacterAddedInfoClass;
}

const hkClass &hkbCharacterControlCommand::staticClass() {
    return hkbCharacterControlCommandClass;
}

const hkClass &hkbCharacterInfo::staticClass() {
    return hkbCharacterInfoClass;
}

const hkClass &hkbCharacterSelectedInfo::staticClass() {
    return hkbCharacterSelectedInfoClass;
}

const hkClass &hkbCharacterSkinInfo::staticClass() {
    return hkbCharacterSkinInfoClass;
}

const hkClass &hkbCharacterSteppedInfo::staticClass() {
    return hkbCharacterSteppedInfoClass;
}

const hkClass &hkbEventRaisedInfo::staticClass() {
    return hkbEventRaisedInfoClass;
}

const hkClass &hkbLinkedSymbolInfo::staticClass() {
    return hkbLinkedSymbolInfoClass;
}

const hkClass &hkbRaiseEventCommand::staticClass() {
    return hkbRaiseEventCommandClass;
}

const hkClass &hkbRebuildScriptsCommand::staticClass() {
    return hkbRebuildScriptsCommandClass;
}

const hkClass &hkbSetBehaviorCommand::staticClass() {
    return hkbSetBehaviorCommandClass;
}

const hkClass &hkbSetLocalTimeOfClipGeneratorCommand::staticClass() {
    return hkbSetLocalTimeOfClipGeneratorCommandClass;
}

const hkClass &hkbSetNodePropertyCommand::staticClass() {
    return hkbSetNodePropertyCommandClass;
}

const hkClass &hkbSetSelectedCharacterCommand::staticClass() {
    return hkbSetSelectedCharacterCommandClass;
}

const hkClass &hkbSetWordVariableCommand::staticClass() {
    return hkbSetWordVariableCommandClass;
}

const hkClass &hkbSimulationControlCommand::staticClass() {
    return hkbSimulationControlCommandClass;
}

const hkClass &hkbSimulationStateInfo::staticClass() {
    return hkbSimulationStateInfoClass;
}

const hkClass &hkbToolNodeType::staticClass() {
    return hkbToolNodeTypeClass;
}
