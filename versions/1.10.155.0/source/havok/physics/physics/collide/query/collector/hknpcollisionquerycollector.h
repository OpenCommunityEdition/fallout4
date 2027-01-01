#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkbaseobject.h"

struct hknpCollisionResult;

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    enum Hints {
        HINT_STOP_AT_FIRST_HIT = 1,
    };
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult &) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult *getHits() const = 0;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCollisionQueryCollector);
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>(); }
    virtual ~hknpCollisionQueryCollector() {}
    const hkSimdFloat32 &getEarlyOutThreshold() const { return m_earlyOutThreshold; }
    int m_hints;
protected:
    hkSimdFloat32 m_earlyOutThreshold;
};
