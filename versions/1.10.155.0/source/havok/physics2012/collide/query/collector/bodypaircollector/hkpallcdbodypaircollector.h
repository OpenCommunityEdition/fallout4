#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent/query/hkpcdbodypaircollector.h"
#include "havok/physics2012/collide/query/collector/bodypaircollector/hkprootcdbodypair.h"

class hkpCdBody;
template <class T, class U> class hkArray;

class hkpAllCdBodyPairCollector : public hkpCdBodyPairCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAllCdBodyPairCollector);
    hkpAllCdBodyPairCollector();
    virtual void reset();
    virtual ~hkpAllCdBodyPairCollector();
    const hkArray<hkpRootCdBodyPair, hkContainerHeapAllocator> &getHits() const;
protected:
    virtual void addCdBodyPair(const hkpCdBody &, const hkpCdBody &);
    hkInplaceArray<hkpRootCdBodyPair, 16, hkContainerHeapAllocator> m_hits;
};
