#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/shape/query/hkpshaperaycastinput.h"
#include "havok/physics2012/internal/collide/mopp/machine/hkpmoppvirtualmachine.h"

class hkBool;
class hkpCdBody;
class hkpMoppCode;
class hkpRayHitCollector;
class hkpShapeContainer;
struct hkpShapeRayCastOutput;

class hkpMoppLongRayVirtualMachine : public hkpMoppVirtualMachine {
public:
    struct QueryInt {
        hkVector4f m_FtoBoffset;
        int m_shift;
        float m_FtoBScale;
        unsigned int m_primitiveOffset;
        unsigned int m_properties[1];
    };
    struct QueryFloat {
        hkVector4f m_rayEnds[2];
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppLongRayVirtualMachine);
    hkpMoppLongRayVirtualMachine();
    ~hkpMoppLongRayVirtualMachine() {}
    void queryLongRay(const hkpShapeContainer *, const hkpMoppCode *, const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &);
    hkBool queryLongRay(const hkpShapeContainer *, const hkpMoppCode *, const hkpShapeRayCastInput &, hkpShapeRayCastOutput &);
protected:
    void queryRayOnTree(const QueryInt *, const unsigned char *, QueryFloat *const, int);
    void addHit(unsigned int, const unsigned int *);
    void queryLongRaySub(const hkpMoppCode *, const hkpShapeRayCastInput &);
    const hkpMoppCode *m_code;
    float m_ItoFScale;
    hkpShapeRayCastInput m_ray;
    bool m_hitFound;
    float m_earlyOutHitFraction;
    hkpShapeRayCastOutput *m_rayResultPtr;
    hkpRayHitCollector *m_collector;
    const hkpCdBody *m_body;
    const hkpShapeContainer *m_collection;
    int m_reindexingMask;
};
