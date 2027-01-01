#pragma once
#include "bscore/bscoretypes.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// The waiting of a spin: gives up the time slice at first, and sleeps when that did not help for long.
class BSSafeSleep {
public:
    BSSafeSleep() : uiCounter(0) {}

    void Reset() { uiCounter = 0; }

    void Sleep() {
        if (uiCounter < 10000) {
            ++uiCounter;
            ::Sleep(0);
        } else {
            ::Sleep(1);
        }
    }

private:
    unsigned int uiCounter;
};
