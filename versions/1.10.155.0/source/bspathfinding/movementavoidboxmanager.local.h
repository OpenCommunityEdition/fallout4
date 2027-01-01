#pragma once
#include "bspathfinding/movementavoidboxquery.h"

class MovementAvoidBoxOperation;
class MovementAvoidBoxResultSignal;

class MovementAvoidBoxOperation {
public:
    ~MovementAvoidBoxOperation();
    MovementAvoidBoxOperation(const MovementAvoidBoxOperation & arOperation);
    MovementAvoidBoxOperation(unsigned int aiSenderID, const MovementAvoidBoxQuery & arQuery, MovementAvoidBoxResultSignal & arResult);
    const MovementAvoidBoxOperation & operator=(const MovementAvoidBoxOperation &);
    unsigned int QSenderID() const;
    const MovementAvoidBoxQuery & QQuery() const;
    MovementAvoidBoxResultSignal & QResult();
private:
    unsigned int iSenderID;  // 0x0
    MovementAvoidBoxQuery Query;  // 0x8
    MovementAvoidBoxResultSignal * pResult;  // 0x48
};

struct FindAvoidBoxOperationByNumericID {
    bool operator()(const MovementAvoidBoxOperation & arOperation, unsigned int aiSenderID) const;
};
