#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsquestobjective.h"

void BGSQuestObjective::ClearData() {
    ClearTargetList();
}

SettingT<GameSettingCollection> uQuestTargetRepathInterval("uQuestTargetRepathInterval", 5u);
