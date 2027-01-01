#pragma once
#include "bscore/bsthashmap.h"

class IPipboyThrottledValue;
template <class T, class U> struct BSTDefaultScatterTable;

class PipboyThrottleManager {
public:
    PipboyThrottleManager();
    ~PipboyThrottleManager();
    void Register(IPipboyThrottledValue * apValue, unsigned int aId);
    void Unregister(IPipboyThrottledValue * apValue, unsigned int aId);
    void Update();
private:
    BSTHashMap<unsigned int, IPipboyThrottledValue *, BSTDefaultScatterTable> ValueMap;  // 0x0
};
