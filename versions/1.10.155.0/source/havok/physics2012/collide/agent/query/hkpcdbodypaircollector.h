#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkpCdBody;

class hkpCdBodyPairCollector {
public:
    virtual ~hkpCdBodyPairCollector() {}
    virtual void addCdBodyPair(const hkpCdBody &, const hkpCdBody &) = 0;
    virtual void reset() { m_earlyOut = false; }
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCdBodyPairCollector);
    hkpCdBodyPairCollector() : m_earlyOut(false) {}
    hkBool getEarlyOut() const { return m_earlyOut; }
protected:
    hkBool m_earlyOut;
};
