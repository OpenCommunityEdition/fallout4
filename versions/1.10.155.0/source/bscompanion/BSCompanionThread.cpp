#include "bscompanion/bscompanionthread.h"
#include "bscore/bsthread.h"

BSCompanionThread::BSCompanionThread() : pThreadFuncCb(0), pThreadFuncArg(0) {}

void BSCompanionThread::Start(unsigned int (*apThreadFuncCb)(void *), void *apThreadFuncArg, const char *apName) {
    pThreadFuncCb = apThreadFuncCb;
    pThreadFuncArg = apThreadFuncArg;
    Initialize(BSThread::SS_16K, apName);
}

void BSCompanionThread::Close() {
    BSThread::Close();
    m_ThreadID = 0;
    m_ParentID = 0;
}

void BSCompanionThread::Join() {}
