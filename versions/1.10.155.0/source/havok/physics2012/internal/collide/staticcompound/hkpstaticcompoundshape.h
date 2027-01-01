#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/shape/compound/tree/hkpbvtreeshape.h"
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/collide/shape/hkpshapecontainer.h"
#include "havok/physics2012/internal/collide/staticcompound/hkpshapekeytable.h"

class hkAabb;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
class hkpCdBody;
class hkpRayHitCollector;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkpAabbCastCollector;
struct hkpShapeBufferStorage;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;

class hkpStaticCompoundShape : public hkpBvTreeShape, public hkpShapeContainer {
public:
    struct Instance {
    protected:
        void setShapeSizeForSpu(unsigned int);
        void setFlags(unsigned int);
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Instance);
        static const hkClass &staticClass();
        const hkQsTransformf &getTransform() const { return m_transform; }
        const hkpShape *getShape() const { return m_shape; }
        unsigned int getShapeSizeForSpu() const;
        unsigned int getFlags() const;
        static const hkInternalClassMember Members[];
    protected:
        hkQsTransformf m_transform;
        const hkpShape *m_shape;
    public:
        unsigned int m_filterInfo;
        unsigned int m_childFilterInfoMask;
        unsigned __int64 m_userData;
    };
    enum Config {
        NUM_BYTES_FOR_TREE = 48,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpStaticCompoundShape);
    static const hkClass &staticClass();
    hkpStaticCompoundShape(hkFinishLoadedObjectFlag);
    hkpStaticCompoundShape(hkpShapeContainer::ReferencePolicy);
    virtual ~hkpStaticCompoundShape();
    int addInstance(const hkpShape *, const hkQsTransformf &);
    void bake();
    void decomposeShapeKey(unsigned int, int &, unsigned int &) const;
    unsigned int composeShapeKey(int, unsigned int) const;
    signed char getNumBitsForChildShapeKey() const;
    const hkArray<Instance, hkContainerHeapAllocator> &getInstances() const { return m_instances; }
    void setInstanceFilterInfo(int, unsigned int);
    unsigned int getInstanceFilterInfo(int) const;
    void setInstanceFilterInfoMask(int, unsigned int);
    unsigned int getInstanceFilterInfoMask(int) const;
    void setInstanceUserData(int, unsigned __int64);
    unsigned __int64 getInstanceUserData(int) const;
    void setInstanceExtraInfo(int, unsigned short);
    unsigned short getInstanceExtraInfo(int) const;
    const hkArray<unsigned short, hkContainerHeapAllocator> &getInstanceExtraInfos() const;
    void setInstanceEnabled(int, unsigned int);
    unsigned int isInstanceEnabled(int) const;
    void setShapeKeyEnabled(unsigned int, unsigned int);
    unsigned int isShapeKeyEnabled(unsigned int) const;
    void enableAllInstancesAndShapeKeys();
    void castAabb(const hkpShape *, const hkTransformf &, const hkVector4f &, hkpAabbCastCollector &, float) const;
    virtual const hkpShapeContainer *getContainer() const {
        if (this)
            return this;
        return 0;
    }
    virtual int calcSizeForSpu(const hkpShape::CalcSizeForSpuInput &, int) const;
    virtual float getMaximumProjection(const hkVector4f &) const;
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual hkBool castRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &) const;
    virtual void castRayWithCollector(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    virtual void queryAabb(const hkAabb &, hkArray<unsigned int, hkContainerHeapAllocator> &) const;
    virtual unsigned int queryAabbImpl(const hkAabb &, unsigned int *, int) const;
    virtual void castAabbImpl(const hkAabb &, const hkVector4f &, hkpAabbCastCollector &) const;
    virtual int getNumChildShapes() const;
    virtual unsigned int getFirstKey() const;
    virtual unsigned int getNextKey(unsigned int) const;
    virtual const hkpShape *getChildShape(unsigned int, hkpShapeBufferStorage &) const;
    virtual unsigned int getCollisionFilterInfo(unsigned int) const;
    static const hkInternalClassMember Members[];
protected:
    signed char m_numBitsForChildShapeKey;
    signed char m_referencePolicy;
    unsigned int m_childShapeKeyMask;
    hkArray<Instance, hkContainerHeapAllocator> m_instances;
    hkArray<unsigned short, hkContainerHeapAllocator> m_instanceExtraInfos;
    hkpShapeKeyTable m_disabledLargeShapeKeyTable;
    __declspec(align(16)) unsigned char m_tree[48];
};
