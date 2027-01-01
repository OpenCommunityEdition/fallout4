#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bssystem/bsfixedstring.h"

extern BSFixedString sInvalidSeverityC;
extern BSFixedString sFatalSeverityC;
extern BSFixedString sErrorSeverityC;
extern BSFixedString sWarningSeverityC;
extern BSFixedString sInfoSeverityC;

namespace BSScript { namespace {

BSFixedString sEmptyStackTraceC("<empty stack>");
BSFixedString sInfoSeverityC("info");
BSFixedString sErrorSeverityC("error");
BSFixedString sWarningSeverityC("warning");
BSFixedString sFatalSeverityC("fatal");
BSFixedString sInvalidSeverityC("invalid severity");

}}  // namespace BSScript

namespace BSScript {

ICachedErrorMessage::ICachedErrorMessage() {}

ICachedErrorMessage::~ICachedErrorMessage() {}

ErrorLogger::PerThreadErrorCounts::PerThreadErrorCounts() : uiFatalCount(0), uiErrorCount(0), uiWarningCount(0) {}

ErrorLogger::ErrorLogger(const char *asLogName) : sLogName(asLogName) {}

ErrorLogger::~ErrorLogger() {}

ErrorLogger::TotalFatalFunctor::TotalFatalFunctor() : uiTotal(0) {}

BSContainer::ForEachResult ErrorLogger::TotalFatalFunctor::operator()(unsigned int auiValue,
                                                                    const ErrorLogger::PerThreadErrorCounts &arPerThreadErrorCounts) {
    uiTotal += arPerThreadErrorCounts.uiFatalCount;
    return BSContainer::Continue;
}

ErrorLogger::TotalErrorFunctor::TotalErrorFunctor() : uiTotal(0) {}

BSContainer::ForEachResult ErrorLogger::TotalErrorFunctor::operator()(unsigned int auiValue,
                                                                    const ErrorLogger::PerThreadErrorCounts &arPerThreadErrorCounts) {
    uiTotal += arPerThreadErrorCounts.uiErrorCount;
    return BSContainer::Continue;
}

ErrorLogger::TotalWarningFunctor::TotalWarningFunctor() : uiTotal(0) {}

BSContainer::ForEachResult ErrorLogger::TotalWarningFunctor::operator()(unsigned int auiValue,
                                                                      const ErrorLogger::PerThreadErrorCounts &arPerThreadErrorCounts) {
    uiTotal += arPerThreadErrorCounts.uiWarningCount;
    return BSContainer::Continue;
}

void ErrorLogger::SeverityAsString(ErrorLogger::Severity aeSeverity, BSFixedString &arsString) {
    switch (aeSeverity) {
    case ERR_COUNT:
        arsString = sInvalidSeverityC;
        break;
    case ERR_FATAL:
        arsString = sFatalSeverityC;
        break;
    case ERR_ERROR:
        arsString = sErrorSeverityC;
        break;
    case ERR_WARNING:
        arsString = sWarningSeverityC;
        break;
    case ERR_INFO:
        arsString = sInfoSeverityC;
        break;
    }
}

}  // namespace BSScript
