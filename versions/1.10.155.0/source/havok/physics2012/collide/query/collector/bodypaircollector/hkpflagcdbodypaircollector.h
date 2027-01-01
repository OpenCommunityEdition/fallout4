#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent/query/hkpcdbodypaircollector.h"

class hkBool;
class hkpCdBody;

class hkpFlagCdBodyPairCollector : public hkpCdBodyPairCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpFlagCdBodyPairCollector);
    hkpFlagCdBodyPairCollector();
    virtual ~hkpFlagCdBodyPairCollector() {}
    hkBool hasHit() const { return m_earlyOut; }
protected:
    virtual void addCdBodyPair(const hkpCdBody &, const hkpCdBody &);
};
