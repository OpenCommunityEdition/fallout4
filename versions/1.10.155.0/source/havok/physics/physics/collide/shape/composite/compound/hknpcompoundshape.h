#pragma once
#include "havok/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/shape/composite/hknpcompositeshape.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/physics/physics/collide/shape/hknpshapekeymask.h"
#include "havok/physics/physics/collide/shape/hknpshapesignals.h"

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
template <class T, T U, class V> struct hkHandle;

struct hknpCompoundShapeCinfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCompoundShapeCinfo);
    hknpCompoundShapeCinfo(const hknpShapeInstance *, int, const hknpShape::MassConfig *);
    hknpCompoundShapeCinfo();
    const hknpShapeInstance *m_instances;
    int m_numInstances;
    int m_capacity;
    bool m_isMutable;
    const hknpShape::MassConfig *m_massConfig;
    hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> *m_instanceIdsOut;
};

class hknpCompoundShape : public hknpCompositeShape {
public:
    typedef hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance> InstanceFreeListArray;
    virtual bool updateAabb() = 0;
    virtual void getInstanceAabb(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, hkAabb &) const = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hknpCompoundShape);
    static const hkClass &staticClass();
    int getCapacity() const { return m_instances.getCapacity(); }
    void getAllInstanceIds(hkArray<hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, hkContainerHeapAllocator> &instanceIdsOut) const {
        const int capacity = m_instances.getCapacity();
        instanceIdsOut.reserve(capacity);
        for (int i = 0; i < capacity; i++) {
            const hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> id(i);
            if (m_instances.isAllocated(id)) {
                instanceIdsOut.pushBackUnchecked(id);
            }
        }
    }
    hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance>::Iterator getShapeInstanceIterator() const {
        return hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance>::Iterator(m_instances);
    }
    hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> getInstanceIdFromShapeKey(unsigned int shapeKey) const {
        return hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>(shapeKey >> (32 - getNumShapeKeyBits()));
    }
    unsigned int getShapeKeyFromInstanceId(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> id) const {
        return ((id.value() + 1) << (32 - getNumShapeKeyBits())) - 1;
    }
    const hknpShapeInstance &getInstance(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> instanceId) const {
        return m_instances[instanceId];
    }
    void setInstanceEnabled(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, bool);
    void setInstanceShapeTag(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, unsigned short);
    unsigned int getChildShape(unsigned int, hknpShapeCollector *) const;
    static void postFinish(void *);
    virtual void calcAabb(const hkTransformf &, hkAabb &) const;
    virtual int getLeafShapes(const unsigned int *, int, hknpShapeCollector *) const;
    virtual hknpShapeSignals *getMutationSignals();
    virtual int getShapeKeys(unsigned int *, int, unsigned int, const hknpShape::GetShapeKeysConfig &) const;
    virtual void buildMassProperties(const hknpShape::MassConfig &, hkDiagonalizedMassProperties &) const;
    virtual hkResult buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig &, hkGeometry *) const;
    virtual void checkConsistency() const;
    virtual const hkClass *getClassType() const;
protected:
    hknpCompoundShape(hkFinishLoadedObjectFlag);
    hknpCompoundShape(const hknpCompoundShapeCinfo &);
    static unsigned char calcNumShapeKeyBits(int capacity) {
        unsigned char numBits = 0;
        for (; capacity; capacity >>= 1) {
            numBits++;
        }
        return hkMath::max2<unsigned char>(numBits, 1);
    }
    virtual int selectLevelOfDetail(const hknpSolverInfo &, const hknpCdBody &, int) const;
    virtual ~hknpCompoundShape();
public:
    static const hkInternalClassMember Members[];
protected:
    hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;
};

struct hknpCompoundShapeKeyMask : public hknpShapeKeyMask {
    virtual unsigned int isInstanceEnabled(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>) const = 0;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCompoundShapeKeyMask);
    static const hkClass &staticClass();
    hknpCompoundShapeKeyMask(hkFinishLoadedObjectFlag flag) : hknpShapeKeyMask(flag) {}
    hknpCompoundShapeKeyMask();
    static const hkInternalClassMember Members[];
};
