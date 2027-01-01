#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/ipipelinestageinterface.h"
#include "bspathfinding/movementagentsaveloadcompatibility.local.h"
#include "bssystem/bsfixedstring.h"

namespace {

MovementHandlerAgentAngleControllerLoadScrapper::MovementHandlerAgentAngleControllerLoadScrapper() {}

MovementHandlerAgentAngleControllerLoadScrapper::~MovementHandlerAgentAngleControllerLoadScrapper() {}

unsigned char MovementHandlerAgentAngleControllerLoadScrapper::QClassAgentSaveType() {
    return 2;
}

unsigned char MovementHandlerAgentAngleControllerLoadScrapper::GetAgentSaveType() const {
    return 2;
}

IPipelineStageInterface *MovementHandlerAgentAngleControllerLoadScrapper::GetPipelineStageInterface(const BSFixedString &arFixedString) {
    return 0;
}

void MovementHandlerAgentAngleControllerLoadScrapper::LoadGame(BSPathingStreamRead &arPathingStreamRead) {}

MovementHandlerAgentLargeDeltaLoadScrapper::MovementHandlerAgentLargeDeltaLoadScrapper() {}

MovementHandlerAgentLargeDeltaLoadScrapper::~MovementHandlerAgentLargeDeltaLoadScrapper() {}

unsigned char MovementHandlerAgentLargeDeltaLoadScrapper::QClassAgentSaveType() {
    return 6;
}

unsigned char MovementHandlerAgentLargeDeltaLoadScrapper::GetAgentSaveType() const {
    return 6;
}

IPipelineStageInterface *MovementHandlerAgentLargeDeltaLoadScrapper::GetPipelineStageInterface(const BSFixedString &arFixedString) {
    return 0;
}

MovementHandlerAgentTranslationControllerLoadScrapper::MovementHandlerAgentTranslationControllerLoadScrapper() {}

MovementHandlerAgentTranslationControllerLoadScrapper::~MovementHandlerAgentTranslationControllerLoadScrapper() {}

unsigned char MovementHandlerAgentTranslationControllerLoadScrapper::QClassAgentSaveType() {
    return 9;
}

unsigned char MovementHandlerAgentTranslationControllerLoadScrapper::GetAgentSaveType() const {
    return 9;
}

IPipelineStageInterface *MovementHandlerAgentTranslationControllerLoadScrapper::GetPipelineStageInterface(const BSFixedString &arFixedString) {
    return 0;
}

}  // namespace
