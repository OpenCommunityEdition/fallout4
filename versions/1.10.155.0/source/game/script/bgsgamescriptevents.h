#pragma once

namespace GameScript {
struct StatsEvent;
}

namespace GameScript {

struct StatsEvent {
private:
    StatsEvent(const StatsEvent &);
public:
    StatsEvent(unsigned int auiTimersCount, unsigned int auiLOSEventCount, unsigned int auiDistanceEventCount, unsigned int auiPersistCount,
               unsigned int auiPageMemSize)
        : uiTimersCount(auiTimersCount), uiLOSEventCount(auiLOSEventCount), uiDistanceEventCount(auiDistanceEventCount),
          uiPersistCount(auiPersistCount),
          uiPageMemSize(auiPageMemSize) {}
private:
    StatsEvent &operator=(const StatsEvent &);
public:
    unsigned int uiTimersCount;
    unsigned int uiLOSEventCount;
    unsigned int uiDistanceEventCount;
    unsigned int uiPersistCount;
    unsigned int uiPageMemSize;
};

}  // namespace GameScript
