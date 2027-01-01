#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/queuedfiles.local.h"

unsigned int QueuedChildren::QSize() const {
    return pChildrenA.QSize();
}

unsigned int QueuedChildren::GetChildCountFinished() const {
    return iNumChildrenFinished;
}

bool QueuedChildren::GetAllChildrenFinished() const {
    return pChildrenA.QSize() == iNumChildrenFinished;
}
