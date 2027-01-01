#include "game/ai/movement/gamemovementagentsaveloadcompatibility.local.h"

namespace {

MovementPlannerAgentHorseControlsLoadScrapper::~MovementPlannerAgentHorseControlsLoadScrapper() {}

unsigned char MovementPlannerAgentHorseControlsLoadScrapper::QClassAgentSaveType() {
    return 137;
}

MovementPlannerAgentKeepOffsetLoadScrapper::~MovementPlannerAgentKeepOffsetLoadScrapper() {}

unsigned char MovementPlannerAgentKeepOffsetLoadScrapper::QClassAgentSaveType() {
    return 138;
}

}  // namespace
