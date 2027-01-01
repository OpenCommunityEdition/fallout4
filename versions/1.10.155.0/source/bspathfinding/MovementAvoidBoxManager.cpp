#include "bsmain/xinisetting.h"
#include "bspathfinding/movementavoidboxmanager.h"
#include "bspathfinding/movementavoidboxmanager.local.h"
#include "bspathfinding/movementavoidboxquery.h"
#include "bspathfinding/movementavoidboxresultsignal.h"

SettingT<INISettingCollection> iMaxAvoidBoxCheckPerFrame("iMaxAvoidBoxCheckPerFrame:Pathfinding", 2);

MovementAvoidBoxOperation::~MovementAvoidBoxOperation() {}

MovementAvoidBoxOperation::MovementAvoidBoxOperation(unsigned int aiSenderID, const MovementAvoidBoxQuery &arQuery,
    MovementAvoidBoxResultSignal &arResult) : iSenderID(aiSenderID), Query(arQuery), pResult(&arResult) {
}

MovementAvoidBoxOperation::MovementAvoidBoxOperation(const MovementAvoidBoxOperation &arOperation) : iSenderID(arOperation.iSenderID),
    Query(arOperation.Query), pResult(arOperation.pResult) {
}

unsigned int MovementAvoidBoxOperation::QSenderID() const {
    return iSenderID;
}

const MovementAvoidBoxQuery &MovementAvoidBoxOperation::QQuery() const {
    return Query;
}

MovementAvoidBoxResultSignal &MovementAvoidBoxOperation::QResult() {
    return *pResult;
}

MovementAvoidBoxManager::MovementAvoidBoxManager() {
}

bool FindAvoidBoxOperationByNumericID::operator()(const MovementAvoidBoxOperation &arOperation, unsigned int aiSenderID) const {
    return arOperation.QSenderID() == aiSenderID;
}
