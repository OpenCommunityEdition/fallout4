#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/cloth/cloth/collide/shape/hclshape.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclConvexHeightFieldShape;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclConvexHeightFieldShape : public hclShape {
public:
    struct BoundingVolume {
        BoundingVolume(const hclConvexHeightFieldShape &, const hkSimdFloat32 &, const hkTransformf &);
        unsigned int containsPoint(const hkVector4f &) const;
        hkVector4f m_center;  // 0x0
        hkSimdFloat32 m_distanceSqr;  // 0x10
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclConvexHeightFieldShape(hkFinishLoadedObjectFlag);
    hclConvexHeightFieldShape();
    virtual ~hclConvexHeightFieldShape();
    void setResolution(int);
    void setLocalToMapBasis(const hkTransformf &, const hkVector4f &);
    void setHeight(int, int, int, unsigned char);
    unsigned char getHeight(int, int, int) const;
    int getResolution() const;
    int getResolutionIncBorder() const;
    const unsigned char * getAllHeights() const;
    unsigned char * accessHeights();
    unsigned char * getFace(int);
    const unsigned char * getFace(int) const;
    const hkVector4f & getLocalToMapScale() const;
    const hkTransformf & getLocalToMapTransform() const;
    hclConvexHeightFieldShape * createTransformedShape(const hkTransformf &, hclShape::hclShapeBufferStorage &) const;
    void getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    void getClosestPoint4(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;
    virtual hclShape * createTransformedShapeVirtual(const hkTransformf &, hclShape::hclShapeBufferStorage &) const;
    virtual void getClosestPointVirtual(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    virtual void getClosestPoint4Virtual(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;
protected:
    void _getClosestPointWithDist(const hkVector4f &, float, hkVector4f &, hkVector4f &) const;
    void _resolve(const hkVector4f &, unsigned int &, unsigned int &, unsigned int &, float &, float &) const;
public:
    static const hkInternalClassMember Members[0];
protected:
    unsigned short m_res;  // 0x18
    unsigned short m_resIncBorder;  // 0x1a
    hkVector4f m_floatCorrectionOffset;  // 0x20
    hkArray<unsigned char, hkContainerHeapAllocator> m_heights;  // 0x30
    int m_faces[6];  // 0x40
    hkTransformf m_localToMapTransform;  // 0x60
    hkVector4f m_localToMapScale;  // 0xa0
};
