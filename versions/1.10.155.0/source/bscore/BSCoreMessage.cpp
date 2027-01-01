#include <string.h>
#include "bscore/bscoremessage.h"
#include "bscore/bscoremessage.local.h"
#include "bscore/bsstring.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "shared/misc/message.h"

namespace BSCoreMessage { extern const char *WarningContextStrings[34]; }
namespace BSCoreMessage { extern bool bMessageEnabledA[10]; }
namespace BSCoreMessage { extern void (*pfnWarningPrefixFunc)(WARNING_TYPES, char *, unsigned int, const char *); }
namespace BSCoreMessage { extern bool bWarningDisabledA[34]; }
namespace BSCoreMessage { extern bool bConvertMessageNewlines; }
namespace BSCoreMessage { extern __declspec(thread) WARNING_TYPES sCurrentWarningContext; }

#ifdef BETAVERSION
extern bool bAssertsWithoutDebuggerS;
extern bool bNoBreaksForAsserts;
#endif

namespace BSCoreMessage {

void RegisterSink(BSTEventSink<Event> *apSink) {
    BSTSingletonImplicit<MessageSource>::QInstance().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    BSTSingletonImplicit<MessageSource>::QInstance().UnregisterSink(apSink);
}

void SetWarningDisabled(WARNING_TYPES aeType, bool abTF) {
    bWarningDisabledA[aeType] = abTF;
}

bool QWarningDisabled(WARNING_TYPES aeType) {
    return bWarningDisabledA[aeType];
}

void SetConvertNewlineMessages(bool abSet) {
    bConvertMessageNewlines = abSet;
}

#ifdef BETAVERSION
void SetAssertsWithoutDebugger(bool abAllowAssertsWithoutDebuggerC) {
    bAssertsWithoutDebuggerS = abAllowAssertsWithoutDebuggerC;
}

void SetNoBreaksForAsserts(bool abNoBreaksForAssertsC) {
    bNoBreaksForAsserts = abNoBreaksForAssertsC;
}
#endif

bool QMessageEnabled(MessageEventType aeType) {
    return bMessageEnabledA[aeType];
}

void Send(const Event &arEvent) {}

void VSend(Event &arEvent, const char *apMessage, char *const &arList) {}

WARNING_TYPES GetWarningContextFromName(const char *apName) {
    unsigned int eres = 0;
    const char **table = WarningContextStrings;
    do {
        if (!BSstricmp(*table, apName))
            break;
        ++eres;
        ++table;
    } while (eres < 34);
    return static_cast<WARNING_TYPES>(eres);
}

void SetWarningPrefixFunc(void (*apfnPrefixFunc)(WARNING_TYPES, char *, unsigned int, const char *)) {
    pfnWarningPrefixFunc = apfnPrefixFunc;
}

void DoWarning(WARNING_TYPES aeContext, const char *apMessage, char *const &arList) {}

void DoAssert(const char *apFileName, unsigned int aiLineNumber, const char *apMessage, char *const &arList) {}

void Warning(const char *apMessage, ...) {
}

void Warning(WARNING_TYPES aeContext, const char *apMessage, ...) {
}

void Assert(const char *apMessage, ...) {
}

void Assert(const char *apFileName, unsigned int aiLineNumber, const char *apMessage, ...) {
}

void Error(const char *apMessage, ...) {
}

void MemWarning(const char *apMessage, ...) {
}

void ProgramFlow(const char *apMessage, ...) {
}

void Message(MessageEventType aType, const char *apMessage, ...) {
}

void InitializationFlow(const char *apMessage, ...) {
}

void CrashTrace(const char *apMessage, ...) {
}

void DebugString(const char *apMessage, ...) {
}

void Command(const char *apMessage, unsigned __int64 aParam0, unsigned __int64 aParam1, unsigned __int64 aParam2) {}

void SetWarningContext(WARNING_TYPES aeWarningContext) {
    sCurrentWarningContext = aeWarningContext;
}

WARNING_TYPES QWarningContext() {
    return sCurrentWarningContext;
}

const char *GetWarningContextName(WARNING_TYPES aeType) {
    return WarningContextStrings[aeType];
}

}  // namespace BSCoreMessage
