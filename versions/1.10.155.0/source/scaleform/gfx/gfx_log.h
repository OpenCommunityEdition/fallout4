#pragma once
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/kernel/sf_refcount.h"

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

template <class T>
class LogBase {
public:
    virtual ~LogBase();
protected:
    virtual bool IsVerboseActionErrors() const;
    bool P_IsVerboseParse() const;
    bool P_IsVerboseParseShape() const;
    bool P_IsVerboseParseMorphShape() const;
    bool P_IsVerboseParseAction() const;
    bool P_IsVerboseAction() const;
    bool P_IsVerboseActionErrors() const;
public:
    bool IsLogNotNull() const;
    void LogError(const char *, ...) const;
    void LogWarning(const char *, ...) const;
    void LogMessage(const char *, ...) const;
    void LogParse(const char *, ...) const;
    void LogParseShape(const char *, ...) const;
    void LogParseMorphShape(const char *, ...) const;
    void LogParseAction(const char *, ...) const;
    void LogAction(const char *, ...) const;
    void LogScriptError(const char *, ...) const;
    void LogScriptWarning(const char *, ...) const;
    void LogScriptMessage(const char *, ...) const;
};

class LogState : public Scaleform::GFx::State, public Scaleform::GFx::LogBase<Scaleform::GFx::LogState> {
public:
    virtual void LogMessageVarg(Scaleform::LogMessageId, const char *, char *);
    LogState(Scaleform::Log *);
    virtual ~LogState();
    void LogMessageByType(Scaleform::LogMessageId, const char *, ...);
    Scaleform::Log * GetLog() const;
    bool IsLogNotNull() const { return true; }
private:
    Scaleform::Ptr<Scaleform::Log> pLog;  // 0x20
};

}  // namespace GFx

}  // namespace Scaleform
