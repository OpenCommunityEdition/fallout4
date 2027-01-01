#pragma once
#include "bscore/bstsmallarray.h"

class QueuedFile;
template <class T> class NiPointer;

class QueuedChildren {
public:
    QueuedChildren();
    ~QueuedChildren();
    void Add(NiPointer<QueuedFile> pthing);
    unsigned int QSize() const;
    QueuedFile * GetAt(unsigned int i) const;
    void AddFinishedChild();
    unsigned int GetChildCountFinished() const;
    bool GetAllChildrenFinished() const;
private:
    volatile unsigned int iNumChildrenFinished;  // 0x0
    BSTSmallArray<NiPointer<QueuedFile>, 5> pChildrenA;  // 0x8
};
