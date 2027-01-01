#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/internal/collide/mopp/machine/hkpmoppvirtualmachine.h"

class hkpCdBody;
class hkpMoppCode;
class hkpRayHitCollector;
class hkpShapeContainer;
struct hkpShapeRayBundleCastInput;
struct hkpShapeRayBundleCastOutput;

struct RayPointBundle {
    hkVector4f m_vec[3];
};

class hkpMoppRayBundleVirtualMachine : public hkpMoppVirtualMachine {
public:
    struct QueryInt {
        hkVector4f m_FtoBoffset;
        int m_shift;
        hkVector4f m_FtoBScale;
        unsigned int m_primitiveOffset;
        unsigned int m_properties[1];
    };
    struct QueryBundle {
        RayPointBundle m_rayEnds[2];
        hkVector4fComparison m_activeMask;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppRayBundleVirtualMachine);
    hkpMoppRayBundleVirtualMachine();
    ~hkpMoppRayBundleVirtualMachine() {}
    hkVector4fComparison queryRayBundle(const hkpShapeContainer *, const hkpMoppCode *, const hkpShapeRayBundleCastInput &, hkpShapeRayBundleCastOutput &, const hkVector4fComparison &);
protected:
    void queryRayOnTree(const QueryInt *, const unsigned char *, QueryBundle *const, int);
    void addHit(unsigned int, const unsigned int *, QueryBundle *);
    void queryRayBundleSub(const hkpMoppCode *, const hkpShapeRayBundleCastInput &, const hkVector4fComparison &);
    const hkpMoppCode *m_code;
    hkVector4f m_ItoFScale;
    const hkpShapeRayBundleCastInput *m_rays;
    RayPointBundle m_to;
    RayPointBundle m_from;
    hkVector4fComparison m_hitsFound;
    hkVector4f m_earlyOutHitFraction;
    hkpShapeRayBundleCastOutput *m_rayResultPtr;
    hkpRayHitCollector *m_collector;
    const hkpCdBody *m_body;
    const hkpShapeContainer *m_collection;
    int m_reindexingMask;
};
