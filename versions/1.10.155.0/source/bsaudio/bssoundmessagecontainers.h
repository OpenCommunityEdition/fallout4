#pragma once
#include "bscore/bscoretypes.h"

class BSSoundMessage;
class SoundMessageList;

class SoundMessageList {
public:
    SoundMessageList() : pHead(0), pTail(0) {}
    ~SoundMessageList();
    BSSoundMessage * RemoveHead();
    BSSoundMessage * GetHead() const;
    void AddHead(BSSoundMessage * apMsg);
    BSSoundMessage * RemoveTail();
    BSSoundMessage * GetTail() const;
    void AddTail(BSSoundMessage * apMsg);
    void SwapContents(SoundMessageList & apSwapList);
    bool IsEmpty() const { return !pHead && !pTail; }
    void Clear();

    template <class Functor>
    void ForEach(Functor &aFunctor) {
        BSSoundMessage *pcurr = pHead;
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        while (pcurr && eresult == BSContainer::Continue) {
            eresult = aFunctor(pcurr);
            pcurr = pcurr->GetNext();
        }
    }

protected:
    BSSoundMessage * pHead;  // 0x0
    BSSoundMessage * pTail;  // 0x8
};

class SoundMessageStack {
public:
    SoundMessageStack() : pTop(0), uiTimeLastAllocated(0), uiCount(0), bBottomless(false) {}
    ~SoundMessageStack();
    void Push(BSSoundMessage *& apMsg);
    BSSoundMessage * Pop();
    void SetBottomless(bool abBtmless) { bBottomless = abBtmless; }
    void Clear();
protected:
    BSSoundMessage * pTop;  // 0x0
    unsigned __int64 uiTimeLastAllocated;  // 0x8
    unsigned int uiCount;  // 0x10
    bool bBottomless;  // 0x14
};
