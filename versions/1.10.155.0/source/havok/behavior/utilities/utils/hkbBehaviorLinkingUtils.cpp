#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/linker/hkbsymbollinker.h"
#include "havok/source/behavior/utilities/utils/hkbbehaviorlinkingutils.h"

void hkbBehaviorLinkingUtils::linkCharacterAndBehaviors(hkbCharacter &arHkbCharacter, hkbSymbolLinker *apHkbSymbolLinker,
                                                        hkbSymbolLinker *apHkbSymbolLinker2, hkbSymbolLinker *apHkbSymbolLinker3,
                                                        hkbSymbolLinker *apHkbSymbolLinker4) {
    linkCharacterAndBehaviors(arHkbCharacter, arHkbCharacter.getBehavior(), apHkbSymbolLinker, apHkbSymbolLinker2, apHkbSymbolLinker3,
        apHkbSymbolLinker4);
}

void hkbBehaviorLinkingUtils::unlinkCharacterAndBehaviors(hkbCharacter &arHkbCharacter) {
    unlinkCharacterAndBehaviors(arHkbCharacter, arHkbCharacter.getBehavior());
}

void hkbBehaviorLinkingUtils::unlinkCharacterAndBehaviors(hkbCharacter &arHkbCharacter, hkbBehaviorGraph *apHkbBehaviorGraph) {
    if (apHkbBehaviorGraph && apHkbBehaviorGraph->isLinked())
        unlinkBehavior(*apHkbBehaviorGraph);
}
