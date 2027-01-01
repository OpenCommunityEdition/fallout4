#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkpCdBody;

class hkpCdBodyPairCollector {
public:
    virtual ~hkpCdBodyPairCollector();
    virtual void addCdBodyPair(const hkpCdBody &, const hkpCdBody &) = 0;
    virtual void reset();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCdBodyPairCollector);
    hkpCdBodyPairCollector();
    hkBool getEarlyOut() const;
protected:
    hkBool m_earlyOut;
};
