#pragma once

class BSSoundMessage;
class SoundMessageList;

class SoundMessageList {
public:
    SoundMessageList();
    ~SoundMessageList();
    BSSoundMessage * RemoveHead();
    BSSoundMessage * GetHead() const;
    void AddHead(BSSoundMessage * apMsg);
    BSSoundMessage * RemoveTail();
    BSSoundMessage * GetTail() const;
    void AddTail(BSSoundMessage * apMsg);
    void SwapContents(SoundMessageList & apSwapList);
    bool IsEmpty() const;
    void Clear();
protected:
    BSSoundMessage * pHead;  // 0x0
    BSSoundMessage * pTail;  // 0x8
};

class SoundMessageStack {
public:
    SoundMessageStack();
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
