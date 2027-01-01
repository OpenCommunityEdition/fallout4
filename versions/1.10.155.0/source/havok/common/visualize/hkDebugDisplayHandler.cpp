#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"
#include <emmintrin.h>
#include <windows.h>
#include <cstdint>
#include <Windows.h>

// @f4 0x1419cf670
// hkDebugDisplayHandler::updateGeometry   hkdebugdisplayhandler.cpp:38
namespace f4m_1419cf680 {
// src: Havok 2014.1.0 SDK, Common/Visualize/hkDebugDisplayHandler.h, Common/Base/Math/Matrix/hkMatrix4f.h,
// Common/Base/Math/Vector/hkVector4f.h, Common/Base/Math/Types/Sse/hkSseMathTypes.h, Common/Base/Types/hkBaseTypes.h,
// Common/Base/Types/hkBaseDefs.h, Common/Base/Types/Color/hkColor.h, Common/Base/Types/Geometry/hkGeometry.h

typedef unsigned __int64 hkUlong;
typedef __m128 hkQuadFloat32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

class hkBool;
class hkTransformf;
class hkQsTransformf;
class hkDisplayGeometry;
template <typename T>
class hkArrayBase;

class hkColor
{
public:
    typedef unsigned int Argb;
};

struct hkGeometry
{
    enum GeometryType
    {
        GEOMETRY_STATIC,
        GEOMETRY_DYNAMIC_VERTICES,
    };
};

class hkVector4f
{
public:
    hkQuadFloat32 m_quad;
};

class hkMatrix4f
{
public:
    hkMatrix4f() {}

    // src: PC_PDB_2019 0x14197d8d0
    void set(const hkQsTransformf& qt);

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler() {}

    virtual hkResult addGeometry(hkDisplayGeometry* geometry, hkUlong id, int tag, hkUlong shapeIdHint);
    virtual hkResult addGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform,
                                 hkUlong id, int tag, hkUlong shapeIdHint,
                                 hkGeometry::GeometryType createDyanamicGeometry) = 0;
    virtual hkResult addGeometryInstance(hkUlong origianalGeomId, const hkTransformf& transform, hkUlong id, int tag,
                                         hkUlong shapeIdHint) = 0;
    virtual hkResult setGeometryPickable(hkBool isPickable, hkUlong id, int tag) = 0;
    virtual hkResult setGeometryVisibility(int geometryIndex, bool isEnabled, hkUlong id, int tag) = 0;
    virtual hkResult setGeometryColor(hkColor::Argb color, hkUlong id, int tag) = 0;
    virtual hkResult setGeometryTransparency(float alpha, hkUlong id, int tag) = 0;
    virtual hkResult updateGeometry(const hkTransformf& transform, hkUlong id, int tag) = 0;
    virtual hkResult updateGeometry(const hkMatrix4f& transform, hkUlong id, int tag) = 0;
    // src: PC_PDB_2019 0x1419cf680
    hkResult updateGeometry(const hkQsTransformf& transform, hkUlong id, int tag);
};

// src: PC_PDB_2019 0x1419cf680 (function name)
// src: PDB 1.10.155 (local name)
hkResult hkDebugDisplayHandler::updateGeometry(const hkQsTransformf& transform, hkUlong id, int tag)
{
    hkMatrix4f transformAsMatrix;
    transformAsMatrix.set(transform);
    return updateGeometry(transformAsMatrix, id, tag);
}
}   // namespace f4m_1419cf680

// @f4 0x1419cf6d0
// hkDebugDisplayHandler::updateGeometries   hkdebugdisplayhandler.cpp:26
namespace f4m_1419cf6e0 {
// src: Havok 2014.1.0 SDK, Common/Visualize/hkDebugDisplayHandler.h, Common/Base/Math/Matrix/hkTransformf.h,
// Common/Base/Math/Matrix/hkRotationf.h, Common/Base/Math/Matrix/hkMatrix3f.h, Common/Base/Math/Vector/hkVector4f.h,
// Common/Base/Math/Types/Sse/hkSseMathTypes.h, Common/Base/Types/hkBaseTypes.h, Common/Base/Types/hkBaseDefs.h,
// Common/Base/Types/Color/hkColor.h, Common/Base/Types/Geometry/hkGeometry.h

typedef unsigned __int64 hkUlong;
typedef __m128 hkQuadFloat32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    bool operator==(hkResultEnum e) const { return m_enum == e; }

    hkResultEnum m_enum;
};

class hkBool;
class hkMatrix4f;
class hkDisplayGeometry;
template <typename T>
class hkArrayBase;

class hkColor
{
public:
    typedef unsigned int Argb;
};

struct hkGeometry
{
    enum GeometryType
    {
        GEOMETRY_STATIC,
        GEOMETRY_DYNAMIC_VERTICES,
    };
};

class hkVector4f
{
public:
    hkQuadFloat32 m_quad;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler() {}

    virtual hkResult addGeometry(hkDisplayGeometry* geometry, hkUlong id, int tag, hkUlong shapeIdHint);
    virtual hkResult addGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform,
                                 hkUlong id, int tag, hkUlong shapeIdHint,
                                 hkGeometry::GeometryType createDyanamicGeometry) = 0;
    virtual hkResult addGeometryInstance(hkUlong origianalGeomId, const hkTransformf& transform, hkUlong id, int tag,
                                         hkUlong shapeIdHint) = 0;
    virtual hkResult setGeometryPickable(hkBool isPickable, hkUlong id, int tag) = 0;
    virtual hkResult setGeometryVisibility(int geometryIndex, bool isEnabled, hkUlong id, int tag) = 0;
    virtual hkResult setGeometryColor(hkColor::Argb color, hkUlong id, int tag) = 0;
    virtual hkResult setGeometryTransparency(float alpha, hkUlong id, int tag) = 0;
    virtual hkResult updateGeometry(const hkTransformf& transform, hkUlong id, int tag) = 0;
    virtual hkResult updateGeometry(const hkMatrix4f& transform, hkUlong id, int tag) = 0;
    // src: PC_PDB_2019 0x1419cf6e0
    virtual hkResult updateGeometries(const hkTransformf* transforms, const hkUlong* ids, int numIds, int tag);
};

// src: PC_PDB_2019 0x1419cf6e0 (function name)
// src: PDB 1.10.155 (parameter names)
hkResult hkDebugDisplayHandler::updateGeometries(const hkTransformf* transforms, const hkUlong* ids, int numIds, int tag)
{
    for (int i = 0; i < numIds; i++)
    {
        if (updateGeometry(transforms[i], ids[i], tag) == HK_FAILURE)
        {
            return HK_FAILURE;
        }
    }
    return HK_SUCCESS;
}
}   // namespace f4m_1419cf6e0

// @f4 0x1419cf780
// hkDebugDisplayHandler::skinGeometry   hkdebugdisplayhandler.cpp:46
namespace f4m_1419cf790 {
class hkDebugDisplayHandler {
public:
    virtual hkResult v0() = 0;
    virtual hkResult v1() = 0;
    virtual hkResult v2() = 0;
    virtual hkResult v3() = 0;
    virtual hkResult v4() = 0;
    virtual hkResult v5() = 0;
    virtual hkResult v6() = 0;
    virtual hkResult v7() = 0;
    virtual hkResult v8() = 0;
    virtual hkResult v9() = 0;
    virtual hkResult v10() = 0;
    virtual hkResult skinGeometry(hkUint64* ids, int numIds, const hkMatrix4f* poseModel, int numPoseModel, const hkMatrix4f& worldFromModel, int tag) = 0;

    hkResult skinGeometry(hkUint64* ids, int numIds, const hkQsTransformf* poseModel, int numPoseModel, const hkQsTransformf& worldFromModel, int tag);
};

// src: PC_PDB_2019 0x1419cf790
hkResult hkDebugDisplayHandler::skinGeometry(hkUint64* ids, int numIds, const hkQsTransformf* poseModel, int numPoseModel, const hkQsTransformf& worldFromModel, int tag)
{
    hkMatrix4f* poseModelAsMatrix = hkAllocateStack<hkMatrix4f>(numPoseModel);
    for (int i = 0; i < numPoseModel; i++)
        poseModelAsMatrix[i].set(poseModel[i]);
    hkMatrix4f worldFromModelAsMatrix;
    worldFromModelAsMatrix.set(worldFromModel);
    hkResult res = skinGeometry(ids, numIds, poseModelAsMatrix, numPoseModel, worldFromModelAsMatrix, tag);
    hkDeallocateStack(poseModelAsMatrix, numPoseModel);
    return res;
}
}   // namespace f4m_1419cf790

// @f4 0x1419cf920
// hkDebugDisplayHandler::displayFrame   hkdebugdisplayhandler.cpp:61
namespace f4m_1419cf930 {
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
};

namespace hkColor
{
    typedef hkUint32 Argb;
}

class hkTransformf;
class hkQsTransformf;

class hkVector4f
{
public:
    void setTransformedPos(const hkTransformf& t, const hkVector4f& v);
    void setTransformedPos(const hkQsTransformf& t, const hkVector4f& v);

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void setZero() { m_quad = _mm_setzero_ps(); }
    __forceinline void set(float a, float b, float c, float d) { m_quad = _mm_setr_ps(a, b, c, d); }
    __forceinline float& operator()(int i) { return m_quad.m128_f32[i]; }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    // hkQsTransformf::setFromTransformNoScale
    void hkQsTransformf_setFromTransform(const hkTransformf& t);

    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

// hkColor::RED, hkColor::GREEN, hkColor::BLUE
extern const hkColor::Argb hkColor_RED;
extern const hkColor::Argb hkColor_GREEN;
extern const hkColor::Argb hkColor_BLUE;

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);

    void displayArrow(const hkVector4f& from, const hkVector4f& dir, hkColor::Argb color, int id, int tag);
    void displayFrame(const hkQsTransformf& worldFromLocal, float size, int id, int tag);

};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);

    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
};

// The three local axes of the frame as red, green and blue arrows of the given length.
// src: PC_PDB_2019 0x1419cf930
void hkDebugDisplayHandler::displayFrame(const hkQsTransformf& worldFromLocal, float size, int id, int tag)
{
    hkVector4f v;
    v.setZero();
    hkVector4f pt0; pt0.setTransformedPos(worldFromLocal, v);
    v.set(size, 0, 0, 0);
    hkVector4f pt1; pt1.setTransformedPos(worldFromLocal, v);
    v.set(0, size, 0, 0);
    hkVector4f pt2; pt2.setTransformedPos(worldFromLocal, v);
    v.set(0, 0, size, 0);
    hkVector4f pt3; pt3.setTransformedPos(worldFromLocal, v);

    hkVector4f dir1; dir1.setSub(pt1, pt0);
    hkVector4f dir2; dir2.setSub(pt2, pt0);
    hkVector4f dir3; dir3.setSub(pt3, pt0);

    displayArrow(pt0, dir1, hkColor_RED, id, tag);
    displayArrow(pt0, dir2, hkColor_GREEN, id, tag);
    displayArrow(pt0, dir3, hkColor_BLUE, id, tag);
}
}   // namespace f4m_1419cf930

// @f4 0x1419cfa80
// hkDebugDisplayHandler::displayFrame   hkdebugdisplayhandler.cpp:86
namespace f4m_1419cfa90 {
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
};

namespace hkColor
{
    typedef hkUint32 Argb;
}

class hkTransformf;
class hkQsTransformf;

class hkVector4f
{
public:
    void setTransformedPos(const hkTransformf& t, const hkVector4f& v);
    void setTransformedPos(const hkQsTransformf& t, const hkVector4f& v);

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void setZero() { m_quad = _mm_setzero_ps(); }
    __forceinline float& operator()(int i) { return m_quad.m128_f32[i]; }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    // hkQsTransformf::setFromTransformNoScale
    void hkQsTransformf_setFromTransform(const hkTransformf& t);

    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayFrame(const hkQsTransformf& worldFromLocal, float size, int id, int tag);
    void displayFrame(const hkTransformf& worldFromLocal, float size, int id, int tag);
};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);


    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
};

// src: PC_PDB_2019 0x1419cfa90
void hkDebugDisplayHandler::displayFrame(const hkTransformf& worldFromLocal, float size, int id, int tag)
{
    hkQsTransformf t;
    t.hkQsTransformf_setFromTransform(worldFromLocal);
    displayFrame(t, size, id, tag);
}
}   // namespace f4m_1419cfa90

// @f4 0x1419cfae0
// hkDebugDisplayHandler::displayArrow   hkdebugdisplayhandler.cpp:93
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419cfaf0 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkDisplayGeometry;
class hkDebugDisplayHandler {
public:
    virtual ~hkDebugDisplayHandler();
    virtual hkResult addGeometry(hkDisplayGeometry*, hkUlong, int, hkUlong);
    virtual hkResult addGeometry(const hkArrayBase<hkDisplayGeometry*>&, const hkTransformf&, hkUlong, int, hkUlong, int);
    virtual hkResult addGeometryInstance(hkUlong,const hkTransformf&,hkUlong,int,hkUlong);
    virtual hkResult setGeometryPickable(hkBool,hkUlong,int);
    virtual hkResult setGeometryVisibility(int,bool,hkUlong,int);
    virtual hkResult setGeometryColor(unsigned,hkUlong,int);
    virtual hkResult setGeometryTransparency(float,hkUlong,int);
    virtual hkResult updateGeometry(const hkTransformf&,hkUlong,int);
    virtual hkResult updateGeometry(const hkMatrix4f&,hkUlong,int);
    virtual hkResult updateGeometries(const hkTransformf*,const hkUlong*,int,int);
    virtual hkResult skinGeometry(hkUlong*,int,const hkMatrix4f*,int,const hkMatrix4f&,int);
    virtual void addTextureSearchPath(const char*);
    virtual void displayOperation13();
    virtual hkResult removeGeometry(hkUlong,int,hkUlong);
    virtual hkResult updateCamera(const hkVector4f&,const hkVector4f&,const hkVector4f&,float,float,float,const char*);
    virtual hkResult displayPoint(const hkVector4f&,unsigned,int,int);
    virtual hkResult displayLine(const hkVector4f&,const hkVector4f&,unsigned,int,int)=0;
    void displayArrow(const hkVector4f&,const hkVector4f&,unsigned,int,int);
};
// src: PC_PDB_2019 0x1419cfaf0
void hkDebugDisplayHandler::displayArrow(const hkVector4f& from, const hkVector4f& dir, unsigned color, int id, int tag) {
    if (dir.lengthSquared<3>().getReal() >= 1.192092896e-7f) {
        hkVector4f to, perp, cross, center, p0, p1, p2, p3;
        to.setAdd(from,dir);
        hkVector4fUtil::calculatePerpendicularVector(dir,perp);
        perp.normalize<3>();
        cross.setCross(dir,perp);
        perp.mul(dir.length<3>());
        hkSimdFloat32 fraction=hkSimdFloat32::fromFloat(0.85f);
        hkSimdFloat32 width=hkSimdFloat32::fromFloat(1.0f-0.85f);
        center.setInterpolate(from,to,fraction);
        p0.setAddMul(center,perp,width);
        p1.setAddMul(center,perp,-width);
        p2.setAddMul(center,cross,width);
        p3.setAddMul(center,cross,-width);
        displayLine(from,to,color,id,tag);
        displayLine(to,p0,color,id,tag);
        displayLine(to,p1,color,id,tag);
        displayLine(to,p2,color,id,tag);
        displayLine(to,p3,color,id,tag);
    }
}
}   // namespace f4m_1419cfaf0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419cfe50
// hkDebugDisplayHandler::displayStar   hkdebugdisplayhandler.cpp:123
namespace f4m_1419cfe60 {
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
};

namespace hkColor
{
    typedef hkUint32 Argb;
}

class hkVector4f
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void setZero() { m_quad = _mm_setzero_ps(); }
    __forceinline float& operator()(int i) { return m_quad.m128_f32[i]; }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);

    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
};

// Three axis-aligned lines of length 2*scale crossing at position.
// src: PC_PDB_2019 0x1419cfe60
void hkDebugDisplayHandler::displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag)
{
    for (int k = 0; k < 3; k++)
    {
        hkVector4f star;
        star.setZero();
        star(k) = scale;
        hkVector4f pt1;
        pt1.setAdd(position, star);
        hkVector4f pt2;
        pt2.setSub(position, star);
        displayLine(pt1, pt2, color, id, tag);
    }
}
}   // namespace f4m_1419cfe60

// @f4 0x1419d07a0
// hkDebugDisplayHandler::addGeometryHash   hkdebugdisplayhandler.cpp:247
namespace f4m_1419d07b0 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;

struct hkResult
{
    int m_enum;
};

namespace hkColor
{
    typedef hkUint32 Argb;
}

class hkReferencedObject;
class hkDisplayGeometryBuilder;

class hkVector4f
{
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) : m_quad(v.m_quad) {}
    hkVector4f& operator=(const hkVector4f& v)
    {
        m_quad = v.m_quad;
        return *this;
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void setNeg4(const hkVector4f& v)
    {
        __m128i mask = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        mask = _mm_shuffle_epi32(mask, 0);
        m_quad = _mm_xor_ps(_mm_castsi128_ps(mask), v.m_quad);
    }

    __m128 m_quad;
};

class hkTransformf
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_translation;
};

// hkVector4f constant HK_QUADREAL_MAX and hkTransformf::getIdentity()
extern const hkVector4f DAT_143828660;
extern const hkTransformf DAT_143828620;

class hkAabb
{
public:
    void setEmpty()
    {
        m_min = DAT_143828660;
        m_max.setNeg4(DAT_143828660);
    }

    hkVector4f m_min;
    hkVector4f m_max;
};

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    // Slot 35: adds geometry built on demand by the builder, keyed by hash, with its bounds, color and transform.
    virtual hkResult addGeometryHashWithBounds(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkUlong& hash,
                                               const hkAabb& aabb, hkColor::Argb color, const hkTransformf& transform, hkUlong id, int tag);

    hkResult addGeometryHash(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkUlong& hash, hkUlong id, int tag);
};

// Adds hashed lazily-built geometry with empty bounds, no color and the identity transform.
// src: PC_PDB_2019 0x1419d07b0
hkResult hkDebugDisplayHandler::addGeometryHash(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkUlong& hash, hkUlong id, int tag)
{
    hkAabb dummy;
    dummy.setEmpty();
    return addGeometryHashWithBounds(source, builder, hash, dummy, 0, DAT_143828620, id, tag);
}
}   // namespace f4m_1419d07b0

// @f4 0x1419d0840
// hkAllocateStack<hkMatrix4f>   hkmemoryrouter.h:372
namespace f4m_1419d0850 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_1419d0850 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_f(int count)
{
    hkLifoAllocator_1419d0850* stack = (hkLifoAllocator_1419d0850*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(count * 64);
}
}   // namespace f4m_1419d0850

// @f4 0x1419d0890
// hkDeallocateStack<hkMatrix4f>   hkmemoryrouter.h:385
namespace f4m_1419d08a0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

class hkLifoAllocator
{
public:
    inline void blockFree(void* p, int rounded)
    {
        int size = (rounded + 15) & 0xfffffff0;
        if (rounded > m_slabSize || (char*)p + size != (char*)m_cur || m_firstNonLifoEnd == p)
            slowBlockFree(p, size);
        else
            m_cur = p;
    }
protected:
    void slowBlockFree(void* p, int numBytes);
    char _pad[0x10];
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

struct hkMatrix4f
{
    float m[16];
};

template<typename T>
void hkDeallocateStack(T* ptr, int n);

// src: PC_PDB_2019 0x1419d08a0
template<>
void hkDeallocateStack<hkMatrix4f>(hkMatrix4f* ptr, int n)
{
    int rounded = (n * (int)sizeof(hkMatrix4f) + 127) & 0xffffff80;
    static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(ptr, rounded);
}
}   // namespace f4m_1419d08a0

// @f4 0x1419d09a0
// hkLocalBuffer<hkMatrix4f>::hkLocalBuffer<hkMatrix4f>   hklocalbuffer.h:69
namespace f4m_1419d09b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMatrix4f {
    float elements[16];
};

class hkLifoAllocator {
public:
    void* blockAlloc(int numBytes) {
        char* current = m_cur;
        const int alignedSize = (numBytes + 127) & ~127;
        char* next = current + alignedSize;
        if (alignedSize > m_slabSize || next > m_end) {
            return allocateFromNewSlab(alignedSize);
        }
        m_cur = next;
        return current;
    }

protected:
    void* allocateFromNewSlab(int numBytes);

private:
    char allocatorPrefix[0x10];
    int m_slabSize;
    char* m_cur;
    char* m_end;
};

template <class T>
class hkFixedArray {
protected:
    T* m_data;
    int m_size;
};

template <class T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    hkLocalBuffer(int capacity, const char* what);
};

// src: PC_PDB_2019 0x1419d09b0
template <>
hkLocalBuffer<hkMatrix4f>::hkLocalBuffer(int capacity, const char*) {
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    m_data = static_cast<hkMatrix4f*>(allocator->blockAlloc(capacity * static_cast<int>(sizeof(hkMatrix4f))));
    m_size = capacity;
}
}   // namespace f4m_1419d09b0

// @f4 0x1419d0a10
// hkArray<hkDisplayGeometry *,hkContainerHeapAllocator>::~hkArray<hkDisplayGeometry *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1419d0a20 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419d0a20)

struct hkMemoryAllocator_1419d0a20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419d0a20 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419d0a20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419d0a20*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419d0a20<Elem_1419d0a20>;
}   // namespace f4m_1419d0a20

// @f4 0x1419d0a80
// hkInplaceArray<hkDisplayGeometry *,1,hkContainerHeapAllocator>::~hkInplaceArray<hkDisplayGeometry *,1,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1419d0a90 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419d0a90)

struct hkMemoryAllocator_1419d0a90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419d0a90 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419d0a90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419d0a90*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419d0a90<Elem_1419d0a90>;
}   // namespace f4m_1419d0a90

// @f4 0x1419d0ae0
// hkInplaceArray<hkDisplayGeometry *,8,hkContainerHeapAllocator>::~hkInplaceArray<hkDisplayGeometry *,8,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1419d0af0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419d0af0)

struct hkMemoryAllocator_1419d0af0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419d0af0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419d0af0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419d0af0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419d0af0<Elem_1419d0af0>;
}   // namespace f4m_1419d0af0

// @f4 0x1419d0b40
// hkLocalBuffer<hkMatrix4f>::~hkLocalBuffer<hkMatrix4f>   hklocalbuffer.h:76
namespace f4m_1419d0b50 {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);

public:
    void blockFree(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize &&
            static_cast<char*>(p) + alignedSize == m_cur &&
            m_firstNonLifoEnd != p)
            m_cur = static_cast<char*>(p);
        else
            slowBlockFree(p, alignedSize);
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    ~hkLocalBuffer();
};

class hkMatrix4f {
    float elements[16];
};

// src: PC_PDB_2019 0x1419d0b50
template <>
hkLocalBuffer<hkMatrix4f>::~hkLocalBuffer()
{
    int numBytes = (m_size * static_cast<int>(sizeof(hkMatrix4f)) + 127) & ~127;
    hkMatrix4f* p = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator->blockFree(p, numBytes);
}
}   // namespace f4m_1419d0b50

// @f4 0x1419d0bf0
// hkArrayBase<hkDisplayGeometry *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419d0c00 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1419d0c00

// @f4 0x1419d0c80
// hkArray<hkDisplayGeometry *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419d0c90 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419d0c90)

struct hkMemoryAllocator_1419d0c90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419d0c90 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419d0c90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419d0c90*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419d0c90<Elem_1419d0c90>;
}   // namespace f4m_1419d0c90
