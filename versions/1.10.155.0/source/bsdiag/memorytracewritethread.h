#pragma once
#include "bscore/bseventflags.h"
#include "bscore/bsthread.h"
#include "bscore/bstsingleton.h"
#include "bsdiag/win32/pcpolicy.h"
#include "bsdiag/win32/pcwritepolicy.h"
#include "bssystem/bstmessagequeue.h"

class IMemoryManagerFile;
namespace StackTrace { struct StackFrameDatum; }

namespace StackTrace {

class MemoryTraceWrite : protected StackTrace::Win32WritePolicy, private BSThread, public BSTSingletonSDM<StackTrace::MemoryTraceWrite, BSTSingletonSDMOpStaticBuffer> {
public:
    enum FileState {
        FILE_CLOSED,
        FILE_OPENED,
        FILE_CLOSING,
    };
    MemoryTraceWrite();
    virtual ~MemoryTraceWrite();
    void OpenWriteFile(const char *apFileName);
    void CloseWriteFile();
    virtual unsigned int ThreadProc();
    bool Write(const StackTrace::StackFrameDatum &arTrace);
private:
    void WriteToFile(const StackTrace::StackFrameDatum &arTrace);
    static const unsigned int uiDestructSleepTime;
    static const unsigned int uiBufferSizeSC;
    BSEventFlag Progress;
    IMemoryManagerFile *pCaptureOutput;
    BSTCommonStaticMessageQueue<StackTrace::StackFrameDatum, 256> StackFrameQueue;
    StackTrace::MemoryTraceWrite::FileState eFileState;
    bool bRunThread;
    bool bWaitOnThread;
    unsigned char BufferA[10000];
};

}  // namespace StackTrace
