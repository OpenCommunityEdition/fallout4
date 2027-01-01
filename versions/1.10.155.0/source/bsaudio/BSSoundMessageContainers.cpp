#include <windows.h>
#include "bsaudio/bssoundmessage.h"
#include "bsaudio/bssoundmessagecontainers.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/niavobject.h"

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

void SoundMessageList::Clear() {
    while (pHead) {
        BSSoundMessage *ptmp = pHead;
        pHead = pHead->GetNext();
        BSSoundMessage *pMessage = ptmp;
        delete pMessage;
    }
    pTail = 0;
}

SoundMessageStack::~SoundMessageStack() {
    Clear();
}

void SoundMessageStack::Push(BSSoundMessage *&apMsg) {
    if (!apMsg)
        return;
    if (bBottomless && uiCount > 512 && GetTickCount64() - uiTimeLastAllocated > 1000) {
        delete apMsg;
        apMsg = 0;
        return;
    }
    apMsg->SetNext(pTop);
    pTop = apMsg;
    ++uiCount;
    apMsg = 0;
}

BSSoundMessage *SoundMessageStack::Pop() {
    BSSoundMessage *presult = 0;
    if (pTop) {
        presult = pTop;
        pTop = presult->GetNext();
        presult->SetNext(0);
        --uiCount;
    } else if (bBottomless) {
        presult = new BSSoundMessage;
        presult->SetNext(0);
        uiTimeLastAllocated = GetTickCount64();
    }
    return presult;
}
