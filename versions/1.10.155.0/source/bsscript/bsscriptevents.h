#pragma once
#include "bsscript/bsscripterrorlogger.h"
#include "bssystem/bsfixedstring.h"

namespace BSScript {
class ICachedErrorMessage;
struct LogEvent;
struct StatsEvent;
}

namespace BSScript {

struct LogEvent {
private:
    LogEvent(const LogEvent &);
public:
    LogEvent(const ICachedErrorMessage &aErrorMsg, ErrorLogger::Severity aeSeverity, const BSFixedString &asLogName)
        : ErrorMsg(aErrorMsg), eSeverity(aeSeverity), sLogName(asLogName) {}
private:
    LogEvent &operator=(const LogEvent &);
public:
    const ICachedErrorMessage &ErrorMsg;
    const ErrorLogger::Severity eSeverity;
    const BSFixedString sLogName;
};

struct StatsEvent {
private:
    StatsEvent(StatsEvent &);
public:
    StatsEvent(unsigned int auiRunningStacksCount, unsigned int auiSuspendedStacksCount, unsigned int auiFunctionMsgCount,
               unsigned int auiDetachedObjectCount)
        : uiRunningStacksCount(auiRunningStacksCount), uiSuspendedStacksCount(auiSuspendedStacksCount),
          uiFunctionMsgCount(auiFunctionMsgCount),
          uiDetachedObjectCount(auiDetachedObjectCount) {}
private:
    StatsEvent &operator=(StatsEvent &);
public:
    unsigned int uiRunningStacksCount;
    unsigned int uiSuspendedStacksCount;
    unsigned int uiFunctionMsgCount;
    unsigned int uiDetachedObjectCount;
};

}  // namespace BSScript
