#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshape.h"
#include "havok/physics/physics/collide/shape/hknpshapetype.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
class hknpHeightFieldShapeCinfo;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hknpCompressedHeightFieldShape : public hknpHeightFieldShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpCompressedHeightFieldShape);
    static const hkClass &staticClass();
    hknpCompressedHeightFieldShape(hkFinishLoadedObjectFlag);
    hknpCompressedHeightFieldShape(const hknpHeightFieldShapeCinfo &, const hkArray<float, hkContainerHeapAllocator> &, hkArray<unsigned short, hkContainerHeapAllocator> *);
    hknpCompressedHeightFieldShape(const hknpHeightFieldShapeCinfo &, const hkArray<unsigned short, hkContainerHeapAllocator> &, float, float, hkArray<unsigned short, hkContainerHeapAllocator> *);
    hknpCompressedHeightFieldShape(const hknpHeightFieldShapeCinfo &, const hknpHeightFieldShape *);
    float decompress(unsigned short comp) const;
    unsigned short compress(float uncomp) const;
    virtual void getQuadInfoAt(int, int, hkVector4f *, unsigned short *, unsigned int *) const;
    virtual hknpShapeType::Enum getType() const { return hknpShapeType::COMPRESSED_HEIGHT_FIELD; }
    virtual int calcSize() const;
    static const hkInternalClassMember Members[];
    hkArray<unsigned short, hkContainerHeapAllocator> m_storage;
    hkArray<unsigned short, hkContainerHeapAllocator> m_shapeTags;
    hkBool m_triangleFlip;
    float m_offset;
    float m_scale;
};

#include "havok/physics/physics/collide/shape/composite/heightfield/compressed/hknpcompressedheightfieldshape.inl"
