#pragma once
#include "bscore/bstsmallarray.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class QueuedFile;

class QueuedChildren {
public:
    QueuedChildren();
    ~QueuedChildren();
    void Add(NiPointer<QueuedFile> pthing);
    unsigned int QSize() const;
    QueuedFile *GetAt(unsigned int i) const;
    void AddFinishedChild();
    unsigned int GetChildCountFinished() const;
    bool GetAllChildrenFinished() const;
private:
    volatile unsigned int iNumChildrenFinished;
    BSTSmallArray<NiPointer<QueuedFile>, 5> pChildrenA;
};
