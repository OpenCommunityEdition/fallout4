#pragma once
#include "bscore/bseventflags.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsthread.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorydefs.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssocketserver.h"
#include "bssystemmonitor/bssystemmonitormessage.h"

class BSSystemMonitor;
class BSSystemMonitorMessage;
struct BSSysMonFrameCaptured;
template <class T> class BSTEventSink;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

struct BSSysMonFrameCaptured {
    BSSysMonFrameCaptured(float aTime) : Time(aTime) {}
    float QFrameTimeMS() const { return Time; }
protected:
    float Time;  // 0x0
};

class BSSystemMonitor : public BSTSingletonSDM<BSSystemMonitor, BSTSingletonSDMOpStaticBuffer> {
public:
    enum TIMER {
        TIMER_FRAME_DURATION,
        TIMER_FRAME_DURATION_CPU,
        TIMER_FRAME_DURATION_GPU,
        NUM_TIMERS,
    };
    class SocketThread : public BSThread {
    public:
        virtual unsigned int ThreadProc();
        BSSystemMonitor * pMonitor;  // 0x50
    };
    class MemOpsThread : public BSThread {
    public:
        virtual unsigned int ThreadProc();
        BSSystemMonitor * pMonitor;  // 0x50
    };
    typedef void (*RequireScreenShot)();
    BSSystemMonitor();
    void Initialize();
    void Destroy();
    bool QSendCellInfoMessages() const;
    void SetScreenshotCallback(void (*apScreenshotCallback)());
    void SendScreenshot(unsigned int aWidth, unsigned int aHeight, void * apData);
    void SetVersionString(const char * apVersionStringC);
    void SendClientMessage(const BSSystemMonitorMessage & arMsgC);
    void SendClientMemOpMessage(BSSystemMonitorMessageMemOps::MemOp::TYPE aeType, const void * apAddressC, unsigned __int64 auiSize, MEM_CONTEXT aeContext);
    void SendMemoryCapture();
    static void StartTimer(const BSSystemMonitor::TIMER aeTimerC);
    static void StopTimer(const BSSystemMonitor::TIMER aeTimerC);
    static void PauseTimer(const BSSystemMonitor::TIMER aeTimerC);
    static void ResumeTimer(const BSSystemMonitor::TIMER aeTimerC);
    static float QTimerDuration(const BSSystemMonitor::TIMER aeTimerC);
    static void RegisterSink(BSTEventSink<BSSysMonFrameCaptured> * apSink);
    static void UnregisterSink(BSTEventSink<BSSysMonFrameCaptured> * apSink);
private:
    void ForceCrash();
    void CreateThreads();
    void TerminateThreads();
    unsigned __int64 ProcessSocketBuffer(const unsigned char * apSocketBufferC, unsigned __int64 auiSocketBufferSize);
    void ProcessClientMessage(const BSSystemMonitorMessage & arMsgC);
    void DoSocketThreadProc();
    void DoMemOpsThreadProc();
public:
    static const unsigned int uiSocketPortSC;
    static const unsigned __int64 uiSocketBufferSizeSC;
private:
    static const unsigned int uiMaxQueueMemOpsC;
    BSEventFlag ClientMemOpMessageEvent;  // 0x8
    BSEventFlag MessageAvailEvent;  // 0x10
    BSSystemMonitor::SocketThread ThreadSocket;  // 0x18
    BSSocketServer Socket;  // 0x70
    BSSpinLock SocketSendLock;  // 0x88
    BSFixedString VersionString;  // 0x90
    BSSystemMonitor::MemOpsThread ThreadMemOps;  // 0x98
    BSTLocklessQueue::ObjMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 1024, 0> MemOpsQueue;  // 0x100
    bool bSendMemOpMessages;  // 0x90500
    bool SendCellInfoMessages;  // 0x90501
    void (*pScreenshotCallback)();  // 0x90508
};
