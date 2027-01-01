#include <string.h>
#include "bscore/memorymanager.h"
#include "bssystem/bsjobs.h"
#include "bssystem/bstaskjobber.h"

BSTaskJobber::Task::Task() {
    memset(&pNext, 0, 16);
}

BSTaskJobber::Task::~Task() {
}

void BSTaskJobber::Task::TaskYield() {
    pOwner->YieldTask(this);
}

BSTaskJobber::~BSTaskJobber() {
    BSTaskJobber::Task **ptr = pJobListAddingHeads;
    ourFree(ptr);
}

void BSTaskJobber::Shutdown() {
    Reset();
    BSJobs::JobList *p1 = pJobListA[0];
    if (p1) {
        p1->~JobList();
        MemoryManager::Instance().Deallocate(p1);
    }
    BSJobs::JobList *p2 = pJobListA[1];
    if (p2) {
        p2->~JobList();
        MemoryManager::Instance().Deallocate(p2);
    }
}

void BSTaskJobber::SubmitCurrentJobListAndSwap() {
    unsigned int uiValue = uiWhichJoblistAdding;
    unsigned int uiValue2 = uiAddedCount[uiValue];
    if (!uiValue2)
        return;
    BSJobs::JobList *pJobList = pJobListA[uiValue];
    pJobList->Submit(0, false);
    uiWhichJoblistAdding ^= 1;
    unsigned int uiValue3 = uiWhichJoblistAdding;
    uiAddedCount[uiValue3] = 0;
}
