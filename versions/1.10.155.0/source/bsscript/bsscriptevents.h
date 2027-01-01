#pragma once
#include "bsscript/bsscripterrorlogger.h"
#include "bssystem/bsfixedstring.h"

namespace BSScript { class ICachedErrorMessage; struct LogEvent; struct StatsEvent; }

namespace BSScript {

struct LogEvent {
private:
    LogEvent(const BSScript::LogEvent &);
public:
    LogEvent(const BSScript::ICachedErrorMessage & aErrorMsg, BSScript::ErrorLogger::Severity aeSeverity, const BSFixedString & asLogName);
private:
    BSScript::LogEvent & operator=(const BSScript::LogEvent &);
public:
    const BSScript::ICachedErrorMessage & ErrorMsg;  // 0x0
    const BSScript::ErrorLogger::Severity eSeverity;  // 0x8
    const BSFixedString sLogName;  // 0x10
};

struct StatsEvent {
private:
    StatsEvent(BSScript::StatsEvent &);
public:
    StatsEvent(unsigned int auiRunningStacksCount, unsigned int auiSuspendedStacksCount, unsigned int auiFunctionMsgCount, unsigned int auiDetachedObjectCount);
private:
    BSScript::StatsEvent & operator=(BSScript::StatsEvent &);
public:
    unsigned int uiRunningStacksCount;  // 0x0
    unsigned int uiSuspendedStacksCount;  // 0x4
    unsigned int uiFunctionMsgCount;  // 0x8
    unsigned int uiDetachedObjectCount;  // 0xc
};

}  // namespace BSScript
