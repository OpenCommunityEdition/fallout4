#pragma once
#include <stdarg.h>
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { class Log; class LogMessageId; }

namespace Scaleform {

enum LogMessageType {
    LogMessage_Text,
    LogMessage_Warning = 0x20000,
    LogMessage_Error = 0x30000,
    LogMessage_Assert = 0x40000,
    LogMessage_Report = 0x50000,
    LogMessage_Mask = 0xf0000,
};

enum LogChannel {
    LogChannel_General = 0x1000,
    LogChannel_Debug = 0x2000,
    LogChannel_Render = 0x3000,
    LogChannel_Script = 0x4000,
    LogChannel_Parse = 0x5000,
    LogChannel_Action = 0x6000,
    LogChannel_Memory = 0x7000,
    LogChannel_Performance = 0x8000,
    LogChannel_Mask = 0xf000,
};

class LogMessageId {
public:
    LogMessageId(int id) : Id(id) { }
    LogMessageId(const LogMessageId &src) : Id(src.Id) { }
    Scaleform::LogMessageId & operator=(Scaleform::LogMessageId &);
    LogMessageId &operator=(int id) { Id = id; return *this; }
    operator int() const;
    Scaleform::LogMessageType GetMessageType() const { return static_cast<Scaleform::LogMessageType>(Id & 0xF0000); }
    Scaleform::LogChannel GetChannel() const;
private:
    int Id;  // 0x0
};

enum LogConstants {
    Log_Message = 0x1000,
    Log_Warning = 0x21000,
    Log_Error = 0x31000,
    Log_DebugMessage = 0x2000,
    Log_DebugWarning = 0x22000,
    Log_DebugError = 0x32000,
    Log_DebugAssert = 0x42000,
};

class Log : public Scaleform::RefCountBase<Scaleform::Log, 2> {
public:
    virtual void LogMessageVarg(Scaleform::LogMessageId, const char *, char *);
    Log() {}
    virtual ~Log();
    void LogMessageById(Scaleform::LogMessageId, const char *, ...);
    static void FormatLog(char *, unsigned int, Scaleform::LogMessageId, const char *, char *);
    static void DefaultLogMessageVarg(Scaleform::LogMessageId, const char *, char *);
    void LogMessage(const char *fmt, ...) {
        va_list args;
        va_start(args, fmt);
        LogMessageVarg(Log_Message, fmt, args);
        va_end(args);
    }
    void LogError(const char *fmt, ...) {
        va_list args;
        va_start(args, fmt);
        LogMessageVarg(Log_Error, fmt, args);
        va_end(args);
    }
    void LogWarning(const char *fmt, ...) {
        va_list args;
        va_start(args, fmt);
        LogMessageVarg(Log_Warning, fmt, args);
        va_end(args);
    }
    static void SetGlobalLog(Scaleform::Log *);
    static Scaleform::Log * GetGlobalLog();
    static Scaleform::Log * GetDefaultLog();
};

}  // namespace Scaleform
