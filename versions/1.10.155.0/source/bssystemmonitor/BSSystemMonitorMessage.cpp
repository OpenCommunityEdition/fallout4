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

BSSystemMonitorMessageNewSession::BSSystemMonitorMessageNewSession() : BSSystemMonitorMessage(12,
                                                                   BSSystemMonitorMessage::TYPE_SESSION_NEW) {}

BSSystemMonitorMessagePageFault::BSSystemMonitorMessagePageFault(unsigned __int64 auiThreadID, unsigned __int64 auiAddress,
                                                                 unsigned __int64 auiAddressSpaceStart) : BSSystemMonitorMessage(240,
                                                                 BSSystemMonitorMessage::TYPE_PAGE_FAULT), uiThreadID(auiThreadID),
                                                                 uiAddress(auiAddress), uiAddressSpaceStart(auiAddressSpaceStart) {}
