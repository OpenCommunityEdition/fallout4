#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"

class BSFixedString;
template <class T, class U> struct BSTDefaultScatterTable;
namespace BSScript { class ICachedErrorMessage; struct LogEvent; }
namespace BSScript { namespace Internal { template <class T> class CachedErrorMessageImpl; }}

namespace BSScript {

class ICachedErrorMessage {
public:
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString &) const = 0;
private:
    ICachedErrorMessage(const BSScript::ICachedErrorMessage &);
public:
    ICachedErrorMessage();
private:
    BSScript::ICachedErrorMessage & operator=(const BSScript::ICachedErrorMessage &);
};

class ErrorLogger : public BSTEventSource<BSScript::LogEvent> {
public:
    enum Severity {
        ERR_INFO,
        ERR_WARNING,
        ERR_ERROR,
        ERR_FATAL,
        ERR_COUNT,
    };
    class TotalFatalFunctor {
    public:
        TotalFatalFunctor();
        BSContainer::ForEachResult operator()(unsigned int, const BSScript::ErrorLogger::PerThreadErrorCounts &);
        unsigned int uiTotal;  // 0x0
    };
    struct PerThreadErrorCounts {
        PerThreadErrorCounts();
        unsigned int uiFatalCount;  // 0x0
        unsigned int uiErrorCount;  // 0x4
        unsigned int uiWarningCount;  // 0x8
    };
    class TotalErrorFunctor {
    public:
        TotalErrorFunctor();
        BSContainer::ForEachResult operator()(unsigned int, const BSScript::ErrorLogger::PerThreadErrorCounts &);
        unsigned int uiTotal;  // 0x0
    };
    class TotalWarningFunctor {
    public:
        TotalWarningFunctor();
        BSContainer::ForEachResult operator()(unsigned int, const BSScript::ErrorLogger::PerThreadErrorCounts &);
        unsigned int uiTotal;  // 0x0
    };
    virtual ~ErrorLogger();
private:
    virtual void PostErrorImpl(const BSScript::ICachedErrorMessage &, BSScript::ErrorLogger::Severity) = 0;
    virtual void ResetImpl();
public:
    ErrorLogger(const char * asLogName);
    unsigned int GetThreadFatalCount() const;
    unsigned int GetThreadErrorCount() const;
    unsigned int GetThreadWarningCount() const;
    unsigned int GetGlobalFatalCount() const;
    unsigned int GetGlobalErrorCount() const;
    unsigned int GetGlobalWarningCount() const;
    const BSFixedString & QName() const;
    void Reset();
    static void SeverityAsString(BSScript::ErrorLogger::Severity aeSeverity, BSFixedString & arsString);
private:
    void PostCachedError(const BSScript::ICachedErrorMessage & aErrorFunctor, const char * aFilename, unsigned int aLineNumber, BSScript::ErrorLogger::Severity aSeverity);
    void PostCachedError(const BSScript::ICachedErrorMessage & aErrorFunctor, const char * aFilename, BSScript::ErrorLogger::Severity aSeverity);
    void PostCachedError(const BSScript::ICachedErrorMessage & aErrorFunctor, BSScript::ErrorLogger::Severity aeSeverity);
    const BSFixedString sLogName;  // 0x60
    BSSpinLock DataLock;  // 0x68
    BSTHashMap<unsigned int, BSScript::ErrorLogger::PerThreadErrorCounts, BSTDefaultScatterTable> ThreadErrors;  // 0x70
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public BSScript::ICachedErrorMessage {
    CachedErrorMessageImpl(const BSScript::Internal::CachedErrorMessageImpl<T> & aFunctor);
public:
    CachedErrorMessageImpl(const char * aFunctor);
    virtual void GetErrorMsg(BSFixedString & arMessage) const;
private:
    BSScript::Internal::CachedErrorMessageImpl<T> & operator=(const BSScript::Internal::CachedErrorMessageImpl<T> &);
    const char * Message;
    BSFixedString sCachedValue;
};

}  // namespace Internal

}  // namespace BSScript
