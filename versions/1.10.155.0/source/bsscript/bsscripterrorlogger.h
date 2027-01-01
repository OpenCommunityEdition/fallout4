#pragma once
#include <type_traits>
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

namespace BSScript {
class ICachedErrorMessage;
class Stack;
struct LogEvent;
}

namespace BSScript {

class ICachedErrorMessage {
public:
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString &) const = 0;
private:
    ICachedErrorMessage(const ICachedErrorMessage &);
public:
    ICachedErrorMessage();
private:
    ICachedErrorMessage &operator=(const ICachedErrorMessage &);
};

class ErrorLogger : public BSTEventSource<LogEvent> {
public:
    enum Severity {
        ERR_INFO,
        ERR_WARNING,
        ERR_ERROR,
        ERR_FATAL,
        ERR_COUNT,
    };
    struct PerThreadErrorCounts {
        PerThreadErrorCounts();
        unsigned int uiFatalCount;
        unsigned int uiErrorCount;
        unsigned int uiWarningCount;
    };
    class TotalFatalFunctor {
    public:
        TotalFatalFunctor();
        BSContainer::ForEachResult operator()(unsigned int, const PerThreadErrorCounts &);
        unsigned int uiTotal;
    };
    class TotalErrorFunctor {
    public:
        TotalErrorFunctor();
        BSContainer::ForEachResult operator()(unsigned int, const PerThreadErrorCounts &);
        unsigned int uiTotal;
    };
    class TotalWarningFunctor {
    public:
        TotalWarningFunctor();
        BSContainer::ForEachResult operator()(unsigned int, const PerThreadErrorCounts &);
        unsigned int uiTotal;
    };
    virtual ~ErrorLogger();
private:
    virtual void PostErrorImpl(const ICachedErrorMessage &, Severity) = 0;
    virtual void ResetImpl() {}
public:
    ErrorLogger(const char *asLogName);
    unsigned int GetThreadFatalCount() const;
    unsigned int GetThreadErrorCount() const;
    unsigned int GetThreadWarningCount() const;
    unsigned int GetGlobalFatalCount() const;
    unsigned int GetGlobalErrorCount() const;
    unsigned int GetGlobalWarningCount() const;
    const BSFixedString &QName() const { return sLogName; }
    void Reset();

    // The message is a string or a functor that writes it to a BSFixedString.
    template <class T>
    void PostError(const T &aFunctorOrString, Severity aSeverity);
    template <class T>
    void PostError(const T &aFunctorOrString, const char *apFilename, Severity aSeverity);

    static void SeverityAsString(Severity aeSeverity, BSFixedString &arsString);
private:
    void PostCachedError(const ICachedErrorMessage &aErrorFunctor, const char *aFilename, unsigned int aLineNumber, Severity aSeverity);
    void PostCachedError(const ICachedErrorMessage &aErrorFunctor, const char *aFilename, Severity aSeverity);
    void PostCachedError(const ICachedErrorMessage &aErrorFunctor, Severity aeSeverity);
    const BSFixedString sLogName;
    BSSpinLock DataLock;
    BSTHashMap<unsigned int, PerThreadErrorCounts, BSTDefaultScatterTable> ThreadErrors;
};

// Writes an error with what the stack was calling. apStack can be null.
void FormatError(Stack *apStack, const char *asText, ErrorLogger::Severity aeSeverity, char *apOut, unsigned int auiOutSize);

inline void FormatError(const BSTSmartPointer<Stack> &apStack, const char *asText, ErrorLogger::Severity aeSeverity, char *apOut,
                        unsigned int auiOutSize) {
    FormatError(apStack.GetPtr(), asText, aeSeverity, apOut, auiOutSize);
}

namespace Internal {

// A message that is made when something asks for it: by a functor, which writes it to the string that it gets, or of a plain string.
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(const T &aFunctor) : Functor(aFunctor) {}

    virtual void GetErrorMsg(BSFixedString &arMessage) const {
        if (sCachedValue == BSFixedString::QEmptyString())
            Functor(sCachedValue);
        arMessage = sCachedValue;
    }

private:
    CachedErrorMessageImpl(const CachedErrorMessageImpl<T> &);
    CachedErrorMessageImpl<T> &operator=(const CachedErrorMessageImpl<T> &);

    const T &Functor;
    mutable BSFixedString sCachedValue;
};

template <>
class CachedErrorMessageImpl<char *> : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(const char *aMessage) : Message(aMessage) {}

    virtual void GetErrorMsg(BSFixedString &arMessage) const {
        if (sCachedValue == BSFixedString::QEmptyString())
            sCachedValue << Message;
        arMessage = sCachedValue;
    }

private:
    CachedErrorMessageImpl(const CachedErrorMessageImpl<char *> &);
    CachedErrorMessageImpl<char *> &operator=(const CachedErrorMessageImpl<char *> &);

    const char *Message;
    mutable BSFixedString sCachedValue;
};

template <>
class CachedErrorMessageImpl<const char *> : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(const char *aMessage) : Message(aMessage) {}

    virtual void GetErrorMsg(BSFixedString &arMessage) const {
        if (sCachedValue == BSFixedString::QEmptyString())
            sCachedValue << Message;
        arMessage = sCachedValue;
    }

private:
    CachedErrorMessageImpl(const CachedErrorMessageImpl<const char *> &);
    CachedErrorMessageImpl<const char *> &operator=(const CachedErrorMessageImpl<const char *> &);

    const char *Message;
    mutable BSFixedString sCachedValue;
};

}  // namespace Internal

template <class T>
void ErrorLogger::PostError(const T &aFunctorOrString, Severity aSeverity) {
    PostCachedError(Internal::CachedErrorMessageImpl<typename std::decay<T>::type>(aFunctorOrString), aSeverity);
}

template <class T>
void ErrorLogger::PostError(const T &aFunctorOrString, const char *apFilename, Severity aSeverity) {
    PostCachedError(Internal::CachedErrorMessageImpl<typename std::decay<T>::type>(aFunctorOrString), apFilename, aSeverity);
}

}  // namespace BSScript
