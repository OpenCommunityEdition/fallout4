#pragma once
#include "bscore/bsthread.h"

class BSCompanionThread : public BSThread {
public:
    typedef unsigned int (*ThreaFuncCb)(void *);
    BSCompanionThread();
    void Start(unsigned int (*apThreadFuncCb)(void *), void * apThreadFuncArg, const char * apName);
    void Close();
    void Join();
private:
    virtual unsigned int ThreadProc() { return pThreadFuncCb(pThreadFuncArg); }
    unsigned int (*pThreadFuncCb)(void *);  // 0x50
    void * pThreadFuncArg;  // 0x58
};
