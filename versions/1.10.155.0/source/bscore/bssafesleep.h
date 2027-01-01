#pragma once

class BSSafeSleep {
public:
    BSSafeSleep();
    void Reset();
    void Sleep();
private:
    unsigned int uiCounter;  // 0x0
};
