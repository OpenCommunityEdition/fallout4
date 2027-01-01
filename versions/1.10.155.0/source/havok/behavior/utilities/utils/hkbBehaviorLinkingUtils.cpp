#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphstringdata.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/character/hkbcharacterdata.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"
#include "havok/source/behavior/behavior/character/hkbcharacterstringdata.h"
#include "havok/source/behavior/behavior/linker/hkbsymbolidmap.h"
#include "havok/source/behavior/behavior/linker/hkbsymbollinker.h"
#include "havok/source/behavior/utilities/utils/hkbbehaviorlinkingutils.h"
#include "havok/source/common/base/container/array/hkarray.h"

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

void hkbBehaviorLinkingUtils::allocateBehaviorDataAndStringData(hkbBehaviorGraph &graph) {
    hkbBehaviorGraphData *data = graph.getData();
    if (!data) {
        data = new hkbBehaviorGraphData;
        graph.setData(data);
        data->removeReference();
    }
    if (!data->getStringData()) {
        hkbBehaviorGraphStringData *stringData = new hkbBehaviorGraphStringData;
        data->setStringData(stringData);
        stringData->removeReference();
    }
}

void hkbBehaviorLinkingUtils::linkBehaviorAttributes(hkbBehaviorGraph &arHkbBehaviorGraph, hkbSymbolLinker &arHkbSymbolLinker) {
    hkbSymbolIdMap *pLink = arHkbSymbolLinker.link(&arHkbBehaviorGraph.getData()->getStringData()->m_attributeNames[0],
        arHkbBehaviorGraph.getData()->getStringData()->m_attributeNames.getSize());
    arHkbBehaviorGraph.setAttributeIdMap(pLink);
    if (pLink)
        pLink->removeReference();
}

void hkbBehaviorLinkingUtils::linkBehaviorVariables(hkbBehaviorGraph &arHkbBehaviorGraph, hkbSymbolLinker &arHkbSymbolLinker) {
    hkbSymbolIdMap *pLink = arHkbSymbolLinker.link(&arHkbBehaviorGraph.getData()->getStringData()->m_variableNames[0],
        arHkbBehaviorGraph.getData()->getStringData()->m_variableNames.getSize());
    arHkbBehaviorGraph.setVariableIdMap(pLink);
    if (pLink)
        pLink->removeReference();
}

void hkbBehaviorLinkingUtils::linkBehaviorEvents(hkbBehaviorGraph &arHkbBehaviorGraph, hkbSymbolLinker &arHkbSymbolLinker) {
    hkbSymbolIdMap *pLink = arHkbSymbolLinker.link(&arHkbBehaviorGraph.getData()->getStringData()->m_eventNames[0],
        arHkbBehaviorGraph.getData()->getStringData()->m_eventNames.getSize());
    arHkbBehaviorGraph.setEventIdMap(pLink);
    if (pLink)
        pLink->removeReference();
}

void hkbBehaviorLinkingUtils::linkBehaviorCharacterProperties(hkbBehaviorGraph &arHkbBehaviorGraph, hkbSymbolLinker &arHkbSymbolLinker) {
    hkbSymbolIdMap *pLink = arHkbSymbolLinker.link(&arHkbBehaviorGraph.getData()->getStringData()->m_characterPropertyNames[0],
        arHkbBehaviorGraph.getData()->getStringData()->m_characterPropertyNames.getSize());
    arHkbBehaviorGraph.setCharacterPropertyIdMap(pLink);
    if (pLink)
        pLink->removeReference();
}

void hkbBehaviorLinkingUtils::linkCharacterProperties(hkbCharacterSetup &arHkbCharacterSetup, hkbSymbolLinker &arHkbSymbolLinker) {
    hkbSymbolIdMap *pLink = arHkbSymbolLinker.link(&arHkbCharacterSetup.getData()->m_stringData->m_characterPropertyNames[0],
        arHkbCharacterSetup.getData()->m_stringData->m_characterPropertyNames.getSize());
    arHkbCharacterSetup.setCharacterPropertyIdMap(pLink);
    if (pLink)
        pLink->removeReference();
}
