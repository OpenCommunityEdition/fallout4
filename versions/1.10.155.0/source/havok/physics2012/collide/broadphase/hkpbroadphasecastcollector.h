#pragma once

class hkpBroadPhaseHandle;

class hkpBroadPhaseCastCollector {
public:
    virtual ~hkpBroadPhaseCastCollector() {}
    virtual float addBroadPhaseHandle(const hkpBroadPhaseHandle *, int) = 0;
};
