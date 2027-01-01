#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/physics/physics/collide/shape/composite/hknpcompositeshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapekeymask.h"
#include "havok/source/physics/physics/collide/shape/hknpshapesignals.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
struct hkContainerHeapAllocator;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
struct hkInternalClassMember;
struct hkResult;
struct hknpCdBody;
struct hknpCompoundShapeCinfo;
struct hknpShapeCollector;
struct hknpShapeInstance;
struct hknpShapeInstanceIdDiscriminant;
struct hknpSolverInfo;
template <class T, class U> class hkArray;
template <class T, int U, class V> struct hkHandle;

struct hknpCompoundShapeCinfo {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpCompoundShapeCinfo(const hknpShapeInstance *, int, const hknpShape::MassConfig *);
    hknpCompoundShapeCinfo();
    const hknpShapeInstance * m_instances;  // 0x0
    int m_numInstances;  // 0x8
    int m_capacity;  // 0xc
    bool m_isMutable;  // 0x10
    const hknpShape::MassConfig * m_massConfig;  // 0x18
    hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> * m_instanceIdsOut;  // 0x20
};

class hknpCompoundShape : public hknpCompositeShape {
public:
    typedef hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance> InstanceFreeListArray;
    virtual bool updateAabb() = 0;
    virtual void getInstanceAabb(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, hkAabb &) const = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    int getCapacity() const;
    void getAllInstanceIds(hkArray<hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, hkContainerHeapAllocator> & instanceIdsOut) const;
    hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance>::Iterator getShapeInstanceIterator() const;
    hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> getInstanceIdFromShapeKey(unsigned int) const;
    unsigned int getShapeKeyFromInstanceId(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> id) const;
    const hknpShapeInstance & getInstance(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> instanceId) const;
    void setInstanceEnabled(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, bool);
    void setInstanceShapeTag(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, unsigned short);
    unsigned int getChildShape(unsigned int, hknpShapeCollector *) const;
    static void postFinish(void *);
    virtual void calcAabb(const hkTransformf &, hkAabb &) const;
    virtual int getLeafShapes(const unsigned int *, int, hknpShapeCollector *) const;
    virtual hknpShapeSignals * getMutationSignals();
    virtual int getShapeKeys(unsigned int *, int, unsigned int, const hknpShape::GetShapeKeysConfig &) const;
    virtual void buildMassProperties(const hknpShape::MassConfig &, hkDiagonalizedMassProperties &) const;
    virtual hkResult buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig &, hkGeometry *) const;
    virtual void checkConsistency() const;
    virtual const hkClass * getClassType() const;
protected:
    hknpCompoundShape(hkFinishLoadedObjectFlag);
    hknpCompoundShape(const hknpCompoundShapeCinfo &);
    static unsigned char calcNumShapeKeyBits(int);
    virtual int selectLevelOfDetail(const hknpSolverInfo &, const hknpCdBody &, int) const;
    virtual ~hknpCompoundShape();
public:
    static const hkInternalClassMember Members[0];
protected:
    hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance> m_instances;  // 0x60
    hkAabb m_aabb;  // 0x80
    hkBool m_isMutable;  // 0xa0
    hknpShapeSignals m_mutationSignals;  // 0xa8
};

struct hknpCompoundShapeKeyMask : public hknpShapeKeyMask {
    virtual unsigned int isInstanceEnabled(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>) const = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpCompoundShapeKeyMask(hkFinishLoadedObjectFlag f);
    hknpCompoundShapeKeyMask();
    static const hkInternalClassMember Members[0];
};
