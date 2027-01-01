#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/ipipelinestageinterface.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/movement/gamemovementagentsaveloadcompatibility.local.h"

namespace {

MovementPlannerAgentHorseControlsLoadScrapper::MovementPlannerAgentHorseControlsLoadScrapper() {}

MovementPlannerAgentHorseControlsLoadScrapper::~MovementPlannerAgentHorseControlsLoadScrapper() {}

unsigned char MovementPlannerAgentHorseControlsLoadScrapper::QClassAgentSaveType() {
    return 137;
}

unsigned char MovementPlannerAgentHorseControlsLoadScrapper::GetAgentSaveType() const {
    return 137;
}

IPipelineStageInterface *MovementPlannerAgentHorseControlsLoadScrapper::GetPipelineStageInterface(const BSFixedString &arFixedString) {
    return 0;
}

void MovementPlannerAgentHorseControlsLoadScrapper::LoadGame(BSPathingStreamRead &arPathingStreamRead) {}

MovementPlannerAgentKeepOffsetLoadScrapper::MovementPlannerAgentKeepOffsetLoadScrapper() {}

MovementPlannerAgentKeepOffsetLoadScrapper::~MovementPlannerAgentKeepOffsetLoadScrapper() {}

unsigned char MovementPlannerAgentKeepOffsetLoadScrapper::QClassAgentSaveType() {
    return 138;
}

unsigned char MovementPlannerAgentKeepOffsetLoadScrapper::GetAgentSaveType() const {
    return 138;
}

IPipelineStageInterface *MovementPlannerAgentKeepOffsetLoadScrapper::GetPipelineStageInterface(const BSFixedString &arFixedString) {
    return 0;
}

}  // namespace
