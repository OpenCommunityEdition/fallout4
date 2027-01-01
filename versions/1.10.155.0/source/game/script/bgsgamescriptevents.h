#pragma once

namespace GameScript { struct StatsEvent; }

namespace GameScript {

struct StatsEvent {
private:
    StatsEvent(const GameScript::StatsEvent &);
public:
    StatsEvent(unsigned int auiTimersCount, unsigned int auiLOSEventCount, unsigned int auiDistanceEventCount, unsigned int auiPersistCount, unsigned int auiPageMemSize);
private:
    GameScript::StatsEvent & operator=(const GameScript::StatsEvent &);
public:
    unsigned int uiTimersCount;  // 0x0
    unsigned int uiLOSEventCount;  // 0x4
    unsigned int uiDistanceEventCount;  // 0x8
    unsigned int uiPersistCount;  // 0xc
    unsigned int uiPageMemSize;  // 0x10
};

}  // namespace GameScript
