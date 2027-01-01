#include "bsmain/xinisetting.h"
#include "bspathfinding/movementavoidboxmanager.local.h"
#include "bspathfinding/movementavoidboxquery.h"
#include "bspathfinding/movementavoidboxresultsignal.h"

SettingT<INISettingCollection> iMaxAvoidBoxCheckPerFrame("iMaxAvoidBoxCheckPerFrame:Pathfinding", 2);

MovementAvoidBoxOperation::~MovementAvoidBoxOperation() {}

unsigned int MovementAvoidBoxOperation::QSenderID() const {
    return iSenderID;
}

const MovementAvoidBoxQuery &MovementAvoidBoxOperation::QQuery() const {
    return Query;
}

MovementAvoidBoxResultSignal &MovementAvoidBoxOperation::QResult() {
    return *pResult;
}

bool FindAvoidBoxOperationByNumericID::operator()(const MovementAvoidBoxOperation &arOperation, unsigned int aiSenderID) const {
    return arOperation.QSenderID() == aiSenderID;
}
