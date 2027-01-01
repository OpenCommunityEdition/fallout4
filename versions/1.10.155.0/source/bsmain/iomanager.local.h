#pragma once
#include "bsmain/iomanager.h"

class IOManager;
class IOTask;

class IOManagerThread : public BSTaskThread {
public:
    IOManagerThread(IOManager * apOwner);
    virtual ~IOManagerThread();
    void WaitExit();
    virtual unsigned int ThreadProc();
private:
    static const unsigned int PausedArenaElemPerPage;
    IOManager * pOwner;  // 0xc0
    volatile bool bExited;  // 0xc8
};

struct IOManagerScheduleAccess {
    static bool IsBlack(const IOTask * apTask);
    static bool IsRed(const IOTask * apTask);
    static void SetBlack(IOTask * apTask, bool abBlack);
    static void SetRed(IOTask * apTask, bool abRed);
    static IOTask * QParent(const IOTask * apTask);
    static void SetParent(IOTask * apTask, IOTask * apParent);
    static IOTask * QLeftChild(const IOTask * apTask);
    static IOTask * QRightChild(const IOTask * apTask);
    static void SetLeftChild(IOTask * apTask, IOTask * apChild);
    static void SetRightChild(IOTask * apTask, IOTask * apChild);
    static IOTask ** QRootPtr(const IOTask * apTask);
    static void SetRootPtr(IOTask * apTask, IOTask ** appRoot);
    static unsigned __int64 QMaxKeyValue();
    static unsigned __int64 QKey(const IOTask * apTask);
    static const unsigned __int64 uiBlackBitMaskC;
    static const unsigned __int64 uiMaxKeyValueC;
};
