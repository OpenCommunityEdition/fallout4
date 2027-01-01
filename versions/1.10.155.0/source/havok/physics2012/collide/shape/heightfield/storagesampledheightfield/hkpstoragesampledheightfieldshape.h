#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/shape/heightfield/hkpheightfieldshape.h"
#include "havok/physics2012/collide/shape/heightfield/sampledheightfield/hkpsampledheightfieldshape.h"
#include "havok/physics2012/collide/shape/hkpshape.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
class hkpSampledHeightFieldBaseCinfo;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkpStorageSampledHeightFieldShape : public hkpSampledHeightFieldShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpStorageSampledHeightFieldShape);
    static const hkClass &staticClass();
    hkpStorageSampledHeightFieldShape(hkFinishLoadedObjectFlag);
    hkpStorageSampledHeightFieldShape(const hkpSampledHeightFieldBaseCinfo &, hkArray<float, hkContainerHeapAllocator> &);
    hkpStorageSampledHeightFieldShape(const hkpSampledHeightFieldShape *);
    virtual float getHeightAtImpl(int, int) const;
    virtual hkBool getTriangleFlipImpl() const { return m_triangleFlip; }
    virtual void collideSpheres(const hkpHeightFieldShape::CollideSpheresInput &, hkVector4f *) const;
    virtual int calcSizeForSpu(const hkpShape::CalcSizeForSpuInput &, int) const;
    static const hkInternalClassMember Members[];
    hkArray<float, hkContainerHeapAllocator> m_storage;
    hkBool m_triangleFlip;
};
