#pragma once
#include <xmmintrin.h>
#include "havok/cloth/cloth/collide/shape/hclshape.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hclShape;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
class hkTransformf;
class hkVector4f;
struct hkInternalClassMember;

class hclShape : public hkReferencedObject {
public:
    struct hclShapeBufferStorage {
        char m_storage[512];  // 0x0
    };
    struct BoundingVolume {
        BoundingVolume(const hclShape &, const hkSimdFloat32 &, const hkTransformf &);
        unsigned int containsPoint(const hkVector4f &) const;
    };
    typedef hclShape::hclShapeBufferStorage hclShapeBuffer;
    virtual hclShape * createTransformedShapeVirtual(const hkTransformf &, hclShape::hclShapeBufferStorage &) const = 0;
    virtual void getClosestPointVirtual(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const = 0;
    virtual void getClosestPoint4Virtual(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hclShape);
    static const hkClass & staticClass();
    hclShape(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hclShape(hclShapeType type) : m_type(type) {}
    virtual ~hclShape();
    void * fixUpSpu() { return 0; }
    void resetSpu(void *) {}
protected:
    static void _batchNormalizeWithLength3(hkVector4f &, hkVector4f &, hkVector4f &, hkVector4f &, hkVector4f &);
public:
    static const hkInternalClassMember Members[0];
    static __m128 s_kEpsilon;
    hkEnum<hclShapeType, int> m_type;  // 0x10
};
