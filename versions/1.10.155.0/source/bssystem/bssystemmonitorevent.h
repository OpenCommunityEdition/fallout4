#pragma once
#include "bscore/bsprecisiontimer.h"
#include "bssystemmonitor/bssystemmonitormessage.h"

namespace BSSystemMonitorEvent {

class FileEvent {
public:
    class AutoSetFileName {
    public:
        AutoSetFileName(const char *);
        ~AutoSetFileName();
    private:
        const char * pPrevious;  // 0x0
    };
    FileEvent(const char *, BSSystemMonitorMessageFileOp::OP_TYPE, __int64);
    FileEvent();
    void Start(const char *, BSSystemMonitorMessageFileOp::OP_TYPE, __int64);
    void Stop();
    static void SetAllowMessages(bool);
    static void SetFileNameOverride(const char *);
    static const char * QFileNameOverride();
private:
    static bool bAllowMessagesS;
    static const char * pFileNameOverrideS;
    const char * pFileName;  // 0x0
    BSSystemMonitorMessageFileOp::OP_TYPE eType;  // 0x8
    unsigned __int64 uiStartTime;  // 0x10
    __int64 iSize;  // 0x18
    BSPrecisionTimer Timer;  // 0x20
};

}  // namespace BSSystemMonitorEvent
