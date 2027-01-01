#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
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
    virtual const hknpCollisionResult * getHits() const = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpCollisionQueryCollector();
    virtual ~hknpCollisionQueryCollector();
    const hkSimdFloat32 & getEarlyOutThreshold() const;
    int m_hints;  // 0x8
protected:
    hkSimdFloat32 m_earlyOutThreshold;  // 0x10
};
