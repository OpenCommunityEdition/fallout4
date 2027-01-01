#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bspathfinding/movementavoidboxresultsignal.h"

class BSTArrayHeapAllocator;
class MovementAvoidBoxManager;
class MovementAvoidBoxOperation;
class MovementAvoidBoxQuery;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class MovementAvoidBoxManager : public BSTSingletonSDM<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer> {
    MovementAvoidBoxManager(const MovementAvoidBoxManager &);
public:
    MovementAvoidBoxManager();
    ~MovementAvoidBoxManager();
    bool AddOperation(unsigned int aiSenderID, const MovementAvoidBoxQuery & arQuery, MovementAvoidBoxResultSignal & arResult);
    bool RemoveOperation(unsigned int aiSenderID);
    void RemoveAllPendingOperations(MovementAvoidBoxResultSignal::RESULT_TYPE aeResultToSend);
    void Update();
private:
    const MovementAvoidBoxManager & operator=(const MovementAvoidBoxManager &);
    bool CheckAvoidBox(const MovementAvoidBoxQuery & arQuery, MovementAvoidBoxResultSignal::Result & arRetResult);
    BSSpinLock PendingOperationsLock;  // 0x4
    BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator> PendingOperationsA;  // 0x10
};
