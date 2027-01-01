#include "havok/behavior/utilities/visualdebugger/server/hkbbehaviorserver.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbbehaviorcontext.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbvdbcommands.h"
#include "havok/source/behavior/utilities/visualdebugger/viewer/hkbworldviewerbase.h"
#include "havok/source/common/base/object/hksingleton.h"

void hkbBehaviorServer::registerProcess() {
    m_tag = hkSingleton<hkProcessFactory>::s_instance->registerProcess("BehaviorServer", create);
}

void hkbBehaviorServer::handleRebuildScriptsCommand(hkbRebuildScriptsCommand &arHkbRebuildScriptsCommand) {
    hkbCharacter *pFindCharacter = m_context->findCharacter(arHkbRebuildScriptsCommand.m_characterId);
    if (pFindCharacter)
        pFindCharacter->rebuildLuaScripts();
}

void hkbBehaviorServer::handleAiControlPathToCommand(hkbAiControlPathToCommand &arHkbAiControlPathToCommand) {}

void hkbBehaviorServer::handleAiControlCancelPathCommand(hkbAiControlCancelPathCommand &arHkbAiControlCancelPathCommand) {}
