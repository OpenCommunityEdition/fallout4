#include "bssystem/bsfixedstring.h"
#include "game/interface/hud/hudnotificationevents.h"
#include "game/interface/menus/hudtypes.h"
#include "shared/tesforms/character/bgsquestobjective.h"

namespace HUDCRC32 { extern BSFixedString HDT_OBJECTIVE_ADDED; }

nsHUDTypes::ObjectiveData::ObjectiveData(const HUDNotificationEvent &arEvent) : strObjectiveName(arEvent.MessageTitle),
    bCompleted(operator!=(arEvent.MessageType, HUDCRC32::HDT_OBJECTIVE_ADDED)) {
    if (operator==(arEvent.MessageType, HUDCRC32::HDT_OBJECTIVE_ADDED) && arEvent.pObjective->QOrWithPrevious()) {
        OrWithPrevious = true;
        return;
    }
    OrWithPrevious = false;
}
