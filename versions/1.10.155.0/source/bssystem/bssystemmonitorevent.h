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
        const char *pPrevious;
    };
    FileEvent(const char *, BSSystemMonitorMessageFileOp::OP_TYPE, __int64);
    FileEvent();
    void Start(const char *, BSSystemMonitorMessageFileOp::OP_TYPE, __int64);
    void Stop();
    static void SetAllowMessages(bool);
    static void SetFileNameOverride(const char *);
    static const char *QFileNameOverride();
private:
    static bool bAllowMessagesS;
    static const char *pFileNameOverrideS;
    const char *pFileName;
    BSSystemMonitorMessageFileOp::OP_TYPE eType;
    unsigned __int64 uiStartTime;
    __int64 iSize;
    BSPrecisionTimer Timer;
};

}
