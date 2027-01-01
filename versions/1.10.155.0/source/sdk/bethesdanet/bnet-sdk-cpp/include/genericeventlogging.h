#pragma once
#include <chrono>
#include <ratio>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/eventlog/eventlog.h"

namespace bnet {

namespace EventLog {

struct Event {
    bnet::EventLogType::EventType eventType;  // 0x0
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > eventTime;  // 0x8
    const char * payload;  // 0x10
};

}  // namespace EventLog

}  // namespace bnet
