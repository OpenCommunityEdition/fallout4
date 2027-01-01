#include <string.h>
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

void BSTaskJobber::SubmitCurrentJobListAndSwap() {
    unsigned int uiValue = uiWhichJoblistAdding;
    unsigned int uiValue2 = uiAddedCount[uiValue];
    if (uiValue2 == 0)
        return;
    BSJobs::JobList * pJobList = pJobListA[uiValue];
    pJobList->Submit(0, false);
    uiWhichJoblistAdding = uiWhichJoblistAdding ^ 1;
    unsigned int uiValue3 = uiWhichJoblistAdding;
    uiAddedCount[uiValue3] = 0;
}
