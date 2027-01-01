#pragma once
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"

class hknpBody;
class hknpCollisionCacheWriter;
class hknpWorld;

struct hknpTriggerCollisionCache : public hknpCollisionCache {
    enum States {
        NO_EVENTS_RAISED,
        ENTER_EVENT_RAISED,
        EXIT_EVENT_RAISED,
    };
    typedef unsigned char State;
    static void construct(const hknpWorld &, const hknpBody &, const hknpBody &, hknpCollisionCacheWriter *);
    unsigned char getState() const;
    void setState(unsigned char);
protected:
    hknpTriggerCollisionCache();
};
