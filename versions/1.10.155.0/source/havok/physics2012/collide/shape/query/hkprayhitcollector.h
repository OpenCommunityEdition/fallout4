#pragma once

class hkpCdBody;
struct hkpShapeRayCastCollectorOutput;

class hkpRayHitCollector {
public:
    virtual void addRayHit(const hkpCdBody &, const hkpShapeRayCastCollectorOutput &) = 0;
    virtual ~hkpRayHitCollector() {}
    hkpRayHitCollector() : m_earlyOutHitFraction(1.0f) {}
    void reset() { m_earlyOutHitFraction = 1.0f; }
    static int shapeKeysFromCdBody(unsigned int *, int, const hkpCdBody &);
    float m_earlyOutHitFraction;
};
