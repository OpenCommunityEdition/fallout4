#include "game/interface/pipboyvalue.h"

PipboyValue::PipboyValue(PipboyValue *apparentValue) {
    unsigned int uiNextId = uiNextIdS;
    IsDirtyToGame = true;
    IsDirtyToCompanion = true;
    uiId = uiNextId;
    pParentValue = apparentValue;
    ++uiNextIdS;
}

PipboyValue::~PipboyValue() {}

unsigned int PipboyValue::GetId() const {
    return uiId;
}

void PipboyValue::SetDirty() {
    PipboyValue *pPipboyValue = this;
    do {
        if (pPipboyValue->IsDirtyToGame && pPipboyValue->IsDirtyToCompanion)
            return;
        pPipboyValue->IsDirtyToGame = true;
        pPipboyValue->IsDirtyToCompanion = true;
        pPipboyValue = pPipboyValue->pParentValue;
    } while (pPipboyValue);
}

void PipboyValue::SetDirtyToGame() {
    if (!IsDirtyToGame) {
        PipboyValue *pPipboyValue = this;
        do {
            pPipboyValue->IsDirtyToGame = true;
            pPipboyValue = pPipboyValue->pParentValue;
        } while (pPipboyValue && !pPipboyValue->IsDirtyToGame);
    }
}

void PipboyValue::SetDirtyToCompanion() {
    if (!IsDirtyToCompanion) {
        PipboyValue *pPipboyValue = this;
        do {
            pPipboyValue->IsDirtyToCompanion = true;
            pPipboyValue = pPipboyValue->pParentValue;
        } while (pPipboyValue && !pPipboyValue->IsDirtyToCompanion);
    }
}
