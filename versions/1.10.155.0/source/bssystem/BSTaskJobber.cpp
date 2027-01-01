#include "bscore/memorymanager.h"
#include "bssystem/bsjobs.h"
#include "bssystem/bstaskjobber.h"

BSTaskJobber::Task::Task() : pNext(0), pOwner(0) {}

BSTaskJobber::Task::~Task() {}

void BSTaskJobber::Task::TaskYield() {
    pOwner->YieldTask(this);
}

BSTaskJobber::~BSTaskJobber() {
    BSTaskJobber::Task **ptr = pJobListAddingHeads;
    ourFree(ptr);
}

void BSTaskJobber::Shutdown() {
    Reset();
    BSJobs::JobList *pJobList = pJobListA[0];
    delete pJobList;
    BSJobs::JobList *pJobList2 = pJobListA[1];
    delete pJobList2;
}

void BSTaskJobber::SubmitCurrentJobListAndSwap() {
    if (uiAddedCount[uiWhichJoblistAdding] != 0) {
        pJobListA[uiWhichJoblistAdding]->Submit(0, false);
        uiWhichJoblistAdding ^= 1;
        uiAddedCount[uiWhichJoblistAdding] = 0;
    }
}
