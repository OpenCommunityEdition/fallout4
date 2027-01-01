#include "bspathfinding/bspathingrequest.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsprocedureactivate.h"
#include "shared/ai/bgsproceduresleep.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iproceduretreeitem.h"

unsigned int BGSProcedureSit::GetNumParamsExpected() const {
    return 1;
}

bool BGSProcedureSit::GetCanSucceed() const {
    return true;
}

bool BGSProcedureSit::ValidateExecState(const IProcedureTreeExecState &arState) const {
    return arState.QType() == BGSTypedItem<BGSProcedureSitSleepExecState, IProcedureTreeExecState>::QTypeS();
}

bool BGSProcedureSit::GetContinueWhenDone() const {
    return true;
}

unsigned int BGSProcedureSleep::GetNumParamsExpected() const {
    return 1;
}

bool BGSProcedureSleep::GetCanSucceed() const {
    return true;
}

bool BGSProcedureSleep::ValidateExecState(const IProcedureTreeExecState &arState) const {
    return arState.QType() == BGSTypedItem<BGSProcedureSitSleepExecState, IProcedureTreeExecState>::QTypeS();
}

bool BGSProcedureSleep::GetContinueWhenDone() const {
    return true;
}

void BGSProcedureSitSleepExecState::InitLoadGame(BGSLoadFormBuffer *) {
    SetExternalTarget(pFurniture);
}

BGSProcedureSitSleepExecState::BGSProcedureSitSleepExecState() : pFurniture(0), pActivateExecState(0) {
    spPathRequest = 0;
    bSleep = true;
    bIgnoreReservations = false;
}

void BGSProcedureSitSleepExecState::SetPathRequest(const BSTSmartPointer<BSPathingRequest> &arNewPath) {
    spPathRequest = arNewPath;
    if (pActivateExecState)
        pActivateExecState->SetPathRequest(arNewPath);
}

BGSProcedureSitSleepExecState::~BGSProcedureSitSleepExecState() {
    BGSProcedureSitSleepExecState::RecycleChildren();
}
