#include "game/script/eventhandlers/bgsgamescriptcombateventhandler.h"

namespace GameScript { namespace {

CombatEventHandler::BoolFilter ConvertCombatBoolFilter(int aiBoolFilter) {
    if (aiBoolFilter < 0)
        return CombatEventHandler::FILTER_DO_NOT_CARE;
    return aiBoolFilter != 0 ? CombatEventHandler::FILTER_TRUE_ONLY : CombatEventHandler::FILTER_FALSE_ONLY;
}

}}  // namespace GameScript
