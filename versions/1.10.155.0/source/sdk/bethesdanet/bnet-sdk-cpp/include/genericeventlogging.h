#pragma once
#include <chrono>
#include <ratio>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/eventlog/eventlog.h"

namespace bnet {

namespace EventLog {

struct Event {
    EventLogType::EventType eventType;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > eventTime;
    const char *payload;
};

}  // namespace EventLog

}  // namespace bnet
