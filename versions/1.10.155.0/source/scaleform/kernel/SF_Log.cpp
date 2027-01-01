#include "scaleform/kernel/sf_log.h"

namespace Scaleform { extern Log *volatile SF_GlobalLog; }

namespace Scaleform {

Log::~Log() {
    if (this == SF_GlobalLog)
        SF_GlobalLog = 0;
}

void Log::LogMessageVarg(LogMessageId aLogMessageId, const char *apString, char *apString2) {}

void Log::DefaultLogMessageVarg(LogMessageId aLogMessageId, const char *apString, char *apString2) {}

void Log::SetGlobalLog(Log *apLog) {
    SF_GlobalLog = apLog;
}

Log *Log::GetGlobalLog() {
    return SF_GlobalLog;
}

}  // namespace Scaleform
