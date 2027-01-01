#include "game/ai/refrinteraction.h"
#include "game/ai/tesactiondata.h"

SyncQueueObj::~SyncQueueObj() {}

bool RefrInteraction::EndInteractionHelper(TESActionData &arActionData, bool abInstant) {
    return EndInteractionImpl(arActionData, abInstant);
}

bool RefrInteraction::EndInteractionImpl(TESActionData &arActionData, bool abValue) {
    DesyncImpl(true, true);
    return true;
}
