#pragma once
#include "havok/common/base/types/geometry/hkgeometry.h"

class hkAabb;
class hkBool;
class hkDisplayGeometry;
class hkDisplayGeometryBuilder;
class hkMatrix4f;
class hkQsTransformf;
class hkQuaternionf;
class hkReferencedObject;
class hkTransformf;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class Allocator> class hkArray;
template <class T> class hkArrayBase;

class hkDebugDisplayHandler {
public:
    typedef unsigned __int64 Hash;
    virtual ~hkDebugDisplayHandler() {}
    virtual hkResult addGeometry(hkDisplayGeometry *, unsigned __int64, int, unsigned __int64);
    virtual hkResult addGeometry(const hkArrayBase<hkDisplayGeometry *> &, const hkTransformf &, unsigned __int64, int, unsigned __int64, hkGeometry::GeometryType) = 0;
    virtual hkResult addGeometryInstance(unsigned __int64, const hkTransformf &, unsigned __int64, int, unsigned __int64) = 0;
    virtual hkResult setGeometryPickable(hkBool, unsigned __int64, int) = 0;
    virtual hkResult setGeometryVisibility(int, bool, unsigned __int64, int) = 0;
    virtual hkResult setGeometryColor(unsigned int, unsigned __int64, int) = 0;
    virtual hkResult setGeometryTransparency(float, unsigned __int64, int) = 0;
    virtual hkResult updateGeometry(const hkTransformf &, unsigned __int64, int) = 0;
    virtual hkResult updateGeometry(const hkMatrix4f &, unsigned __int64, int) = 0;
    virtual hkResult updateGeometries(const hkTransformf *, const unsigned __int64 *, int, int);
    virtual hkResult skinGeometry(unsigned __int64 *, int, const hkMatrix4f *, int, const hkMatrix4f &, int) = 0;
    virtual void addTextureSearchPath(const char *) {}
    virtual void clearTextureSearchPaths() {}
    virtual hkResult removeGeometry(unsigned __int64, int, unsigned __int64) = 0;
    virtual hkResult updateCamera(const hkVector4f &, const hkVector4f &, const hkVector4f &, float, float, float, const char *) = 0;
    virtual hkResult displayPoint(const hkVector4f &, unsigned int, int, int) = 0;
    virtual hkResult displayLine(const hkVector4f &, const hkVector4f &, unsigned int, int, int) = 0;
    virtual hkResult displayTriangle(const hkVector4f &, const hkVector4f &, const hkVector4f &, unsigned int, int, int) = 0;
    virtual hkResult displayText(const char *, unsigned int, int, int) = 0;
    virtual hkResult display3dText(const char *, const hkVector4f &, unsigned int, int, int) = 0;
    virtual hkResult displayPoint2d(const hkVector4f &, unsigned int, int, int) = 0;
    virtual hkResult displayLine2d(const hkVector4f &, const hkVector4f &, unsigned int, int, int) = 0;
    virtual hkResult displayTriangle2d(const hkVector4f &, const hkVector4f &, const hkVector4f &, unsigned int, int, int) = 0;
    virtual hkResult displayText2d(const char *, const hkVector4f &, float, unsigned int, int, int) = 0;
    virtual hkResult displayAnnotation(const char *, int, int) { return hkResult(HK_SUCCESS); }
    virtual hkResult displayBone(const hkVector4f &, const hkVector4f &, const hkQuaternionf &, unsigned int, int) {
        return hkResult(HK_SUCCESS);
    }
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry *> &, const hkTransformf &, unsigned int, int, int) = 0;
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry *> &, unsigned int, int, int) = 0;
    virtual hkResult sendMemStatsDump(const char *, int) = 0;
    virtual hkResult holdImmediate() = 0;
    virtual void lockForUpdate() {}
    virtual void unlockForUpdate() {}
    virtual hkResult addGeometryLazily(const hkReferencedObject *, hkDisplayGeometryBuilder *, const hkTransformf &, unsigned __int64, int, unsigned __int64);
    virtual hkBool doesSupportHashes() const { return hkBool(false); }
    virtual hkResult addGeometryHash(const hkReferencedObject *, hkDisplayGeometryBuilder *, const unsigned __int64 &, const hkAabb &, unsigned int, const hkTransformf &, unsigned __int64, int) {
        return hkResult(HK_FAILURE);
    }
    virtual hkResult updateGeometryVerts(unsigned __int64, const hkArray<hkVector4f, hkContainerHeapAllocator> &, int) {
        return hkResult(HK_SUCCESS);
    }
    hkResult updateGeometry(const hkQsTransformf &, unsigned __int64, int);
    hkResult skinGeometry(unsigned __int64 *, int, const hkQsTransformf *, int, const hkQsTransformf &, int);
    void displayFrame(const hkTransformf &, float, int, int);
    void displayFrame(const hkQsTransformf &, float, int, int);
    void displayArrow(const hkVector4f &, const hkVector4f &, unsigned int, int, int);
    void displayStar(const hkVector4f &, float, unsigned int, int, int);
    void displayModelSpacePose(int, const short *, const hkQsTransformf *, const hkQsTransformf &, unsigned int, int, int);
    void displayLocalSpacePose(int, const short *, const hkQsTransformf *, const hkQsTransformf &, unsigned int, int, int);
    hkResult addGeometryHash(const hkReferencedObject *, hkDisplayGeometryBuilder *, const unsigned __int64 &, unsigned __int64, int);
};
