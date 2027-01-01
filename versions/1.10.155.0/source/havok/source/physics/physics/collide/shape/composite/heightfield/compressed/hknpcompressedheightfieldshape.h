#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
class hknpHeightFieldShapeCinfo;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hknpCompressedHeightFieldShape : public hknpHeightFieldShape {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpCompressedHeightFieldShape(hkFinishLoadedObjectFlag);
    hknpCompressedHeightFieldShape(const hknpHeightFieldShapeCinfo &, const hkArray<float, hkContainerHeapAllocator> &, hkArray<unsigned short, hkContainerHeapAllocator> *);
    hknpCompressedHeightFieldShape(const hknpHeightFieldShapeCinfo &, const hkArray<unsigned short, hkContainerHeapAllocator> &, float, float, hkArray<unsigned short, hkContainerHeapAllocator> *);
    hknpCompressedHeightFieldShape(const hknpHeightFieldShapeCinfo &, const hknpHeightFieldShape *);
    float decompress(unsigned short) const;
    unsigned short compress(float) const;
    virtual void getQuadInfoAt(int, int, hkVector4f *, unsigned short *, unsigned int *) const;
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    static const hkInternalClassMember Members[0];
    hkArray<unsigned short, hkContainerHeapAllocator> m_storage;  // 0xf0
    hkArray<unsigned short, hkContainerHeapAllocator> m_shapeTags;  // 0x100
    hkBool m_triangleFlip;  // 0x110
    float m_offset;  // 0x114
    float m_scale;  // 0x118
};
