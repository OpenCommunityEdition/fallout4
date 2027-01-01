#pragma once

class hkpTypedBroadPhaseHandlePair;

class hkpBroadPhaseListener {
public:
    virtual ~hkpBroadPhaseListener() {}
    virtual void addCollisionPair(hkpTypedBroadPhaseHandlePair &) = 0;
    virtual void removeCollisionPair(hkpTypedBroadPhaseHandlePair &) = 0;
};
