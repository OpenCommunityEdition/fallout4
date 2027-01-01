#include "bspathfinding/movementagentsaveloadcompatibility.local.h"

namespace {

MovementHandlerAgentAngleControllerLoadScrapper::~MovementHandlerAgentAngleControllerLoadScrapper() {}

unsigned char MovementHandlerAgentAngleControllerLoadScrapper::QClassAgentSaveType() {
    return 2;
}

MovementHandlerAgentLargeDeltaLoadScrapper::~MovementHandlerAgentLargeDeltaLoadScrapper() {}

unsigned char MovementHandlerAgentLargeDeltaLoadScrapper::QClassAgentSaveType() {
    return 6;
}

MovementHandlerAgentTranslationControllerLoadScrapper::~MovementHandlerAgentTranslationControllerLoadScrapper() {}

unsigned char MovementHandlerAgentTranslationControllerLoadScrapper::QClassAgentSaveType() {
    return 9;
}

}  // namespace
