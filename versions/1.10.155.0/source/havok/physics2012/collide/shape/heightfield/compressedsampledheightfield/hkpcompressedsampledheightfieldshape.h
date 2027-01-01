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

class hkpCompressedSampledHeightFieldShape : public hkpSampledHeightFieldShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpCompressedSampledHeightFieldShape);
    static const hkClass &staticClass();
    hkpCompressedSampledHeightFieldShape(const hkFinishLoadedObjectFlag);
    hkpCompressedSampledHeightFieldShape(const hkpSampledHeightFieldBaseCinfo &, hkArray<unsigned short, hkContainerHeapAllocator> &, float, float);
    hkpCompressedSampledHeightFieldShape(const hkpSampledHeightFieldShape *);
    virtual float getHeightAtImpl(int, int) const;
    virtual hkBool getTriangleFlipImpl() const;
    virtual void collideSpheres(const hkpHeightFieldShape::CollideSpheresInput &, hkVector4f *) const;
    virtual int calcSizeForSpu(const hkpShape::CalcSizeForSpuInput &, int) const;
protected:
    float _decompress(unsigned short) const;
    unsigned short _compress(float) const;
public:
    static const hkInternalClassMember Members[];
    hkArray<unsigned short, hkContainerHeapAllocator> m_storage;
    hkBool m_triangleFlip;
    float m_offset;
    float m_scale;
};
