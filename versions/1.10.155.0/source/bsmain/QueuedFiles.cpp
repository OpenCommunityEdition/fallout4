#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bscore/memorydefs.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/queuedfiles.local.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

QueuedChildren::QueuedChildren() : iNumChildrenFinished(0) {}

QueuedChildren::~QueuedChildren() {}

unsigned int QueuedChildren::QSize() const {
    return pChildrenA.QSize();
}

QueuedFile *QueuedChildren::GetAt(unsigned int i) const { return pChildrenA.GetAt(i); }

void QueuedChildren::AddFinishedChild() { BSAtomicIncrement(iNumChildrenFinished); }

unsigned int QueuedChildren::GetChildCountFinished() const {
    return iNumChildrenFinished;
}

bool QueuedChildren::GetAllChildrenFinished() const {
    return pChildrenA.QSize() == iNumChildrenFinished;
}

void QueuedFile::SetParent(QueuedFile *apParent) {
    spParent = apParent;
    if (spParent)
        spParent->AddChild(this);
}

QueuedFile::QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile *apParent, bool abPausable) : IOTask(aePriority, abPausable) {
    spParent = 0;
    pChildren = 0;
    uiState = 0;
    spParent = apParent;
    if (spParent)
        spParent->AddChild(this);
    eContext = etMemContextS;
}

void QueuedFile::Run() {}

void QueuedFile::Finish() {
    CheckFinished();
}

unsigned int QueuedFile::GetChildCount() const {
    if (pChildren)
        return pChildren->QSize();
    return 0;
}

unsigned int QueuedFile::GetChildCountFinished() const {
    if (pChildren)
        return pChildren->GetChildCountFinished();
    return 0;
}

bool QueuedFile::QQueueing() const {
    return uiState == 1;
}

void QueuedFile::DoOnQueueMe() {}

void QueuedFile::DoOnChildrenFinished() {}

void QueuedFile::DoOnTaskFinished() {}

QueuedNamedFile::~QueuedNamedFile() {}

void QueuedNamedFile::SetFileName(const char *apFileName) {
    if (apFileName)
        FileName << apFileName;
}
