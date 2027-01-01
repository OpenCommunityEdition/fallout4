#pragma once

class hkpCdBody;
struct hkpShapeRayCastCollectorOutput;

class hkpRayHitCollector {
public:
    virtual void addRayHit(const hkpCdBody &, const hkpShapeRayCastCollectorOutput &) = 0;
    virtual ~hkpRayHitCollector();
    hkpRayHitCollector();
    void reset();
    static int shapeKeysFromCdBody(unsigned int *, int, const hkpCdBody &);
    float m_earlyOutHitFraction;
};
