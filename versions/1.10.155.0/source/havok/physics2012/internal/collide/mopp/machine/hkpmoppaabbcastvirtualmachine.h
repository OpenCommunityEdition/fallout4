#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/internal/collide/mopp/machine/hkpmoppvirtualmachine.h"

class hkpCdBody;
class hkpCdPointCollector;
class hkpMoppCode;
struct hkpLinearCastCollisionInput;

struct hkpMoppAabbCastVirtualMachineQueryInt {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppAabbCastVirtualMachineQueryInt);
    hkVector4f m_FtoBoffset;
    hkVector4f m_extents;
    float m_extentsSum3;
    int m_shift;
    float m_FtoBScale;
    unsigned int m_primitiveOffset;
    unsigned int m_properties[1];
};

struct hkpMoppAabbCastVirtualMachineQueryFloat {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppAabbCastVirtualMachineQueryFloat);
    hkVector4f m_rayEnds[2];
};

class hkpMoppAabbCastVirtualMachine : public hkpMoppVirtualMachine {
public:
    struct hkpAabbCastInput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAabbCastInput);
        hkVector4f m_from;
        hkVector4f m_to;
        hkVector4f m_extents;
        const hkpLinearCastCollisionInput *m_collisionInput;
        const hkpCdBody *m_castBody;
        const hkpCdBody *m_moppBody;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppAabbCastVirtualMachine);
    hkpMoppAabbCastVirtualMachine();
    ~hkpMoppAabbCastVirtualMachine() {}
    void aabbCast(const hkpAabbCastInput &, hkpCdPointCollector &, hkpCdPointCollector *);
protected:
    void queryRayOnTree(const hkpMoppAabbCastVirtualMachineQueryInt *, const unsigned char *, hkpMoppAabbCastVirtualMachineQueryFloat *const, int);
    void addHit(unsigned int, const unsigned int *, unsigned __int64);
    const hkpMoppCode *m_code;
    float m_ItoFScale;
    hkcdShapeType::ShapeTypeEnum m_castObjectType;
    float m_earlyOutFraction;
    float m_refEarlyOutFraction;
    hkpCdPointCollector *m_castCollector;
    hkpCdPointCollector *m_startPointCollector;
    const hkpAabbCastInput *m_input;
    int m_reindexingMask;
};
