#include <string.h>
#include "bscore/bsassert.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"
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

BSTaskJobber::BSTaskJobber(bool abSharedSlots, unsigned int auiMaxJobs) : pJobListAddingHeads(0), ppJobListAddingTails(0),
    pYieldingTaskHead(0), ppYieldingTaskTail(&pYieldingTaskHead), uiMaxJobs(auiMaxJobs), uiWhichJoblistAdding(0),
    bSharedSlots(abSharedSlots) {
    pJobListA[1] = 0;
    pJobListA[0] = 0;
    uiAddedCount[0] = 0;
    uiAddedCount[1] = 0;
    if (abSharedSlots) {
        unsigned __int64 uitotalsize = static_cast<unsigned __int64>(auiMaxJobs) * 16;
        Task **pMem = static_cast<Task **>(ourMalloc(uitotalsize));
        pJobListAddingHeads = pMem;
        ppJobListAddingTails = reinterpret_cast<Task ***>(&pMem[uiMaxJobs]);
        BSmemset(pMem, 0, uitotalsize);
    }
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
