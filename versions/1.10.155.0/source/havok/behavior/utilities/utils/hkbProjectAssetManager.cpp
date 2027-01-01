#include "havok/behavior/utilities/utils/hkbprojectassetmanager.h"
#include "havok/behavior/utilities/utils/hkbscriptassetloader.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"
#include "havok/source/behavior/utilities/utils/hkbassetloader.h"
#include "havok/source/behavior/utilities/utils/hkbbehaviorlinkingutils.h"
#include "havok/source/common/base/container/stringmap/hkcachedhashmap.h"
#include "havok/source/common/base/container/stringmap/hkstringmap.h"

hkbProjectAssetManager::CharacterInfo::CharacterInfo() : m_projectName(0) {}

hkbProjectAssetManager::~hkbProjectAssetManager() {
    clearAssets();
}

void hkbProjectAssetManager::linkBehavior(const char *apString, hkbWorld *apHkbWorld) {
    hkbBehaviorGraph *pFindBehavior = findBehavior(apString);
    unlinkBehavior(pFindBehavior);
    if (!pFindBehavior->isLinked()) {
        hkbBehaviorLinkingUtils::linkBehavior(*pFindBehavior, &apHkbWorld->accessAttributeLinker(), &apHkbWorld->accessVariableLinker(),
            &apHkbWorld->accessEventLinker(), &apHkbWorld->accessCharacterPropertyLinker());
        int iValue = 0;
        pFindBehavior->computeUniqueNodeIds(iValue);
    }
    pFindBehavior->initializeGlobalTransitionData();
}

void hkbProjectAssetManager::linkAll(hkbWorld *apHkbWorld) {
    linkAll(&apHkbWorld->accessEventLinker(), &apHkbWorld->accessVariableLinker(), &apHkbWorld->accessAttributeLinker(),
        &apHkbWorld->accessCharacterPropertyLinker());
}

void hkbProjectAssetManager::unlinkBehavior(hkbBehaviorGraph *apHkbBehaviorGraph) {
    if (apHkbBehaviorGraph && apHkbBehaviorGraph->isLinked())
        hkbBehaviorLinkingUtils::unlinkBehavior(*apHkbBehaviorGraph);
}

hkbBehaviorGraph *hkbProjectAssetManager::findBehavior(const char *apArg2) const {
    return m_behaviorGraphs.getWithDefault(apArg2, 0);
}

hkbAssetLoader *hkbProjectAssetManager::accessAssetLoader() const {
    return m_behaviorAssetLoader;
}

void hkbProjectAssetManager::setAssetLoader(hkbAssetLoader *apHkbAssetLoader) {
    m_behaviorAssetLoader = apHkbAssetLoader;
}

hkbScriptAssetLoader *hkbProjectAssetManager::accessScriptAssetLoader() const {
    return m_scriptLoader;
}

void hkbProjectAssetManager::setScriptAssetLoader(hkbScriptAssetLoader *apHkbScriptAssetLoader) {
    m_scriptLoader = apHkbScriptAssetLoader;
}

void hkbProjectAssetManager::setPhysicsInterface(hkbPhysicsInterface *apHkbPhysicsInterface) {
    m_physicsInterface = apHkbPhysicsInterface;
}
