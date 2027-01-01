#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkSimdFloat32;
class hkpCdBody;
class hkpConstraintOwner;
class hkpContactMgr;
struct hkpExtendedGskOut;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;

class hkpClosestPointManifold {
public:
    class hkpAgentContactPoint {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAgentContactPoint);
        const hkSimdFloat32 getDistance() const;
        void setDistance(const hkSimdFloat32 &);
        const hkVector4f &getSeparatingNormal() const;
        const hkSimdFloat32 getPointAWeight() const;
        void setPointAWeight(const hkSimdFloat32 &);
        unsigned int getContactPointId() const;
        void setContactPointId(int);
        hkVector4f m_pointA;
        hkVector4f m_pointB;
        hkVector4f m_normal;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpClosestPointManifold);
    hkpClosestPointManifold();
    static void addPoint(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &, const hkpExtendedGskOut &, float, hkpContactMgr *, hkpConstraintOwner &, hkpAgentContactPoint *, int &);
    static void getPoints(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, float, hkpAgentContactPoint *, int &, hkpProcessCollisionOutput &, hkpContactMgr *, hkpConstraintOwner &);
    static void cleanup(hkpAgentContactPoint *, int &, hkpContactMgr *, hkpConstraintOwner &);
    static int findRedundant5thPoint(const hkVector4f **);
    int m_numPoints;
    hkpAgentContactPoint m_contactPoints[4];
};
