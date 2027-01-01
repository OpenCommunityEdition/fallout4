#pragma once
#include "havok/physics2012/collide/agent/util/symmetric/hkpsymmetricagentlinearcast.h"

class hkpCdBody;
class hkpCdPointCollector;
class hkpContactMgr;
struct hkpCollisionInput;
struct hkpLinearCastCollisionInput;

template <class T>
class hkpSymmetricAgent : public hkpSymmetricAgentLinearCast<T> {
public:
    hkpSymmetricAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    hkpSymmetricAgent(hkpContactMgr *);
    virtual void linearCast(const hkpCdBody &, const hkpCdBody &, const hkpLinearCastCollisionInput &, hkpCdPointCollector &, hkpCdPointCollector *);
};
