#include "bssystemmonitor/bssystemmonitormessage.h"

namespace {

void Swap(char *apcA, char *apcB) {
    char cValue = *apcA;
    *apcA = *apcB;
    *apcB = cValue;
}

}  // namespace

BSSystemMonitorStackTrace::BSSystemMonitorStackTrace() : uiNumFrames(0) {}

void BSSystemMonitorStackTrace::ExecuteTrace() {}

void BSSystemMonitorStackTrace::ExecuteTrace(unsigned __int64 auiThreadID) {}
