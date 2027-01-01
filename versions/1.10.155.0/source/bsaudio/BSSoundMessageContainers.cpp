#include "bsaudio/bssoundmessage.h"
#include "bsaudio/bssoundmessagecontainers.h"

SoundMessageList::~SoundMessageList() {
    Clear();
}

void SoundMessageList::AddHead(BSSoundMessage *apMsg) {
    if (!pHead && pTail == pHead) {
        pTail = apMsg;
    } else {
        apMsg->SetNext(pHead);
        apMsg->SetPrev(0);
        pHead->SetPrev(apMsg);
    }
    pHead = apMsg;
}

void SoundMessageList::SwapContents(SoundMessageList &apSwapList) {
    BSSoundMessage *pHead2 = apSwapList.pHead;
    BSSoundMessage *pTail2 = apSwapList.pTail;
    apSwapList.pHead = pHead;
    apSwapList.pTail = pTail;
    pHead = pHead2;
    pTail = pTail2;
}

SoundMessageStack::~SoundMessageStack() {
    Clear();
}
