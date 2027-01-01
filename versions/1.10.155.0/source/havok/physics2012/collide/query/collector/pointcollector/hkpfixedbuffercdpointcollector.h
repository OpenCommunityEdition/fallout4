#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/agent/query/hkpcdpointcollector.h"

class hkBool;
struct hkpCdPoint;
struct hkpRootCdPoint;

class hkpFixedBufferCdPointCollector : public hkpCdPointCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpFixedBufferCdPointCollector);
    hkpFixedBufferCdPointCollector(hkpRootCdPoint *, int);
    virtual void reset();
    const hkpRootCdPoint *getHits() const;
    int getNumHits() const;
    void removeFirstHitAndCopy();
    void removeHit(int);
    hkBool hasHit() const;
    void sortHits();
    static void registerDefaultAddCdPointFunction();
    static void registerCustomAddCdPointFunction(void (*)(const hkpCdPoint &, hkpFixedBufferCdPointCollector *));
    static void addCdPointImplementation(const hkpCdPoint &, hkpFixedBufferCdPointCollector *);
protected:
    virtual void addCdPoint(const hkpCdPoint &);
public:
    hkPadSpu<hkpRootCdPoint *> m_pointsArrayBase;
    hkPadSpu<int> m_capacity;
    hkPadSpu<int> m_numPoints;
};
