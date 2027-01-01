#pragma once
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/kernel/sf_log.h"
#include "scaleform/kernel/sf_refcount.h"
#include <stdarg.h>

namespace Scaleform { class Log; class LogMessageId; }
namespace Scaleform { namespace GFx { class LogState; }}

namespace Scaleform {

namespace GFx {

enum LogConstants_GFx {
    Log_ScriptError = 0x34000,
    Log_ScriptWarning = 0x24000,
    Log_ScriptMessage = 0x4000,
    Log_Parse = 0x5000,
    Log_ParseShape,
    Log_ParseMorphShape,
    Log_ParseAction,
    Log_Action = 0x6000,
};

// Gives a class that has GetLog() the functions to write to its log. The movie parser's messages are not in this build.
template <class T>
class LogBase {
public:
    virtual ~LogBase() { }

protected:
    bool P_IsVerboseParse() const { return false; }
    bool P_IsVerboseParseShape() const { return false; }
    bool P_IsVerboseParseMorphShape() const { return false; }
    bool P_IsVerboseParseAction() const { return false; }
    bool P_IsVerboseAction() const { return false; }
    bool P_IsVerboseActionErrors() const { return static_cast<const T *>(this)->IsVerboseActionErrors(); }

    virtual bool IsVerboseActionErrors() const { return true; }

public:
    bool IsLogNotNull() const { return false; }

    void LogError(const char *pfmt, ...) const {
        va_list argList;
        va_start(argList, pfmt);
        logMessageVarg(Scaleform::Log_Error, pfmt, argList);
        va_end(argList);
    }

    void LogWarning(const char *pfmt, ...) const {
        va_list argList;
        va_start(argList, pfmt);
        logMessageVarg(Scaleform::Log_Warning, pfmt, argList);
        va_end(argList);
    }

    void LogMessage(const char *pfmt, ...) const {
        va_list argList;
        va_start(argList, pfmt);
        logMessageVarg(Scaleform::Log_Message, pfmt, argList);
        va_end(argList);
    }

    void LogParse(const char *pfmt, ...) const {
        va_list argList;
        va_start(argList, pfmt);
        if (P_IsVerboseParse())
            logMessageVarg(Log_Parse, pfmt, argList);
        va_end(argList);
    }

    void LogParseShape(const char *pfmt, ...) const {
        va_list argList;
        va_start(argList, pfmt);
        if (P_IsVerboseParseShape())
            logMessageVarg(Log_ParseShape, pfmt, argList);
        va_end(argList);
    }

    void LogParseMorphShape(const char *pfmt, ...) const {
        va_list argList;
        va_start(argList, pfmt);
        if (P_IsVerboseParseMorphShape())
            logMessageVarg(Log_ParseMorphShape, pfmt, argList);
        va_end(argList);
    }

    void LogParseAction(const char *pfmt, ...) const {
        va_list argList;
        va_start(argList, pfmt);
        if (P_IsVerboseParseAction())
            logMessageVarg(Log_ParseAction, pfmt, argList);
        va_end(argList);
    }

    void LogAction(const char *pfmt, ...) const {
        va_list argList;
        va_start(argList, pfmt);
        if (P_IsVerboseAction())
            logMessageVarg(Log_Action, pfmt, argList);
        va_end(argList);
    }

    void LogScriptError(const char *pfmt, ...) const {
        va_list argList;
        va_start(argList, pfmt);
        if (P_IsVerboseActionErrors())
            logMessageVarg(Log_ScriptError, pfmt, argList);
        va_end(argList);
    }

    void LogScriptWarning(const char *pfmt, ...) const {
        va_list argList;
        va_start(argList, pfmt);
        if (P_IsVerboseActionErrors())
            logMessageVarg(Log_ScriptWarning, pfmt, argList);
        va_end(argList);
    }

    void LogScriptMessage(const char *pfmt, ...) const {
        va_list argList;
        va_start(argList, pfmt);
        logMessageVarg(Log_ScriptMessage, pfmt, argList);
        va_end(argList);
    }

private:
    void logMessageVarg(LogMessageId messageType, const char *pfmt, va_list argList) const {
        Log *log = static_cast<const T *>(this)->GetLog();
        if (log)
            log->LogMessageVarg(messageType, pfmt, argList);
    }
};

class LogState : public State, public LogBase<LogState> {
public:
    virtual void LogMessageVarg(LogMessageId, const char *, char *);
    LogState(Log *log = 0) : State(State_Log), pLog(log) { }
    virtual ~LogState() { }
    void LogMessageByType(LogMessageId, const char *, ...);
    Log *GetLog() const { return pLog ? pLog.GetPtr() : Log::GetGlobalLog(); }
    bool IsLogNotNull() const { return true; }
private:
    Ptr<Log> pLog;
};

}  // namespace GFx

}  // namespace Scaleform
