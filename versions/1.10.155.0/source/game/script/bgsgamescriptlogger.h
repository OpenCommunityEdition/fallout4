#pragma once
#include "bsscript/bsscripterrorlogger.h"
#include "bssystem/bsfixedstring.h"

class BSLog;
namespace BSScript { class ICachedErrorMessage; }
namespace GameScript { class Logger; }

namespace GameScript {

class Logger : public BSScript::ErrorLogger {
protected:
    Logger(const GameScript::Logger &);
public:
    Logger(const char * asLogName, const char * asLogFolder);
    virtual ~Logger();
    void Flush();
protected:
    GameScript::Logger & operator=(const GameScript::Logger &);
    virtual void PostErrorImpl(const BSScript::ICachedErrorMessage & aErrMsg, BSScript::ErrorLogger::Severity aeSeverity);
private:
    BSLog * GetLog();
    BSFixedString sLogFolder;  // 0xa0
    BSLog * pLog;  // 0xa8
};

class NullLogger : public BSScript::ErrorLogger {
public:
    NullLogger(const char *);
    void Flush();
protected:
    virtual void PostErrorImpl(const BSScript::ICachedErrorMessage &, BSScript::ErrorLogger::Severity);
};

}  // namespace GameScript
