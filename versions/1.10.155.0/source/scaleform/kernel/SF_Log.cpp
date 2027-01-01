#include "scaleform/kernel/sf_log.h"

namespace Scaleform { extern Log *volatile SF_GlobalLog; }

namespace Scaleform {

void Log::SetGlobalLog(Log *apLog) {
    SF_GlobalLog = apLog;
}

}  // namespace Scaleform
