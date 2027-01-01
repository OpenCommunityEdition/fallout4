#include "bscore/bscoremessage.h"

namespace BSCoreMessage { extern bool bMessageEnabledA[10]; }
namespace BSCoreMessage { extern void (*pfnWarningPrefixFunc)(WARNING_TYPES, char *, unsigned int, const char *); }

namespace BSCoreMessage {

bool QMessageEnabled(MessageEventType aeType) {
    return bMessageEnabledA[aeType];
}

void Send(const Event &arEvent) {}

void VSend(Event &arEvent, const char *apMessage, char *const &arList) {}

void SetWarningPrefixFunc(void (*apfnPrefixFunc)(WARNING_TYPES, char *, unsigned int, const char *)) {
    pfnWarningPrefixFunc = apfnPrefixFunc;
}

}  // namespace BSCoreMessage
