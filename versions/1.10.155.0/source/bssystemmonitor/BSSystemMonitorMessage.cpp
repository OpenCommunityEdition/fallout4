#include <string.h>
#include "bscore/win32/bsstring_win32.h"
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

BSSystemMonitorMessageTargetInfo::BSSystemMonitorMessageTargetInfo(const char *apcVersionString) : BSSystemMonitorMessage(44,
    TYPE_TARGET_INFO) {
    cVersionString[0] = '\0';
    if (apcVersionString)
        BSstrcpy(cVersionString, 32, apcVersionString);
}

BSSystemMonitorMessageNewSession::BSSystemMonitorMessageNewSession() : BSSystemMonitorMessage(12,
                                                                   BSSystemMonitorMessage::TYPE_SESSION_NEW) {}

BSSystemMonitorMessagePageFault::BSSystemMonitorMessagePageFault(unsigned __int64 auiThreadID, unsigned __int64 auiAddress,
                                                                 unsigned __int64 auiAddressSpaceStart) : BSSystemMonitorMessage(240,
                                                                 BSSystemMonitorMessage::TYPE_PAGE_FAULT), uiThreadID(auiThreadID),
                                                                 uiAddress(auiAddress), uiAddressSpaceStart(auiAddressSpaceStart) {}
