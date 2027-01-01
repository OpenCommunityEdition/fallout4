#pragma once

class FR2TimerC {
public:
    FR2TimerC();
    void start();
    void resume();
    void stop();
    float elapsed() const;
private:
    long startClock;  // 0x0
    long endClock;  // 0x4
    long elap;  // 0x8
};
