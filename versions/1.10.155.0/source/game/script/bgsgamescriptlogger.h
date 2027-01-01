#pragma once
#include "bsscript/bsscripterrorlogger.h"
#include "bssystem/bsfixedstring.h"

class BSLog;

namespace BSScript {
class ICachedErrorMessage;
}

namespace GameScript {
class Logger;
}

namespace GameScript {

class Logger : public BSScript::ErrorLogger {
protected:
    Logger(const Logger &);
public:
    Logger(const char *asLogName, const char *asLogFolder) : BSScript::ErrorLogger(asLogName), sLogFolder(asLogFolder), pLog(0) {}
    virtual ~Logger();
    void Flush();
protected:
    Logger &operator=(const Logger &);
    virtual void PostErrorImpl(const BSScript::ICachedErrorMessage &aErrMsg, BSScript::ErrorLogger::Severity aeSeverity);
private:
    BSLog *GetLog();
    BSFixedString sLogFolder;
    BSLog *pLog;
};

class NullLogger : public BSScript::ErrorLogger {
public:
    NullLogger(const char *);
    void Flush();
protected:
    virtual void PostErrorImpl(const BSScript::ICachedErrorMessage &, BSScript::ErrorLogger::Severity);
};

}  // namespace GameScript
