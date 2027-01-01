#include "bscore/bsassert.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsjobs.h"
#include "bssystem/bstaskjobber.h"

#undef BS_FILE
#define BS_FILE "BSTaskJobber.cpp"

BSTaskJobber::Task::Task() : pNext(0), pOwner(0) {}

BSTaskJobber::Task::~Task() {}

void BSTaskJobber::Task::TaskYield() {
    BSASSERT(35, pOwner != 0, "Shouldn't be yielding without an owner.");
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
