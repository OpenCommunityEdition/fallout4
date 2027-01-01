#pragma once

class hkVector4f;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkpTriangleUtil {
public:
    static void calcNormal(hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    static void calcCentroid(hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    static bool inFront(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    static bool containsPoint(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    static float dot3fullAcc(const hkVector4f &, const hkVector4f &);
    static bool isDegenerate(const hkVector4f &, const hkVector4f &, const hkVector4f &, float);
    static void calcPlaneIntersection(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, hkArray<hkVector4f, hkContainerHeapAllocator> &, float);
protected:
    hkpTriangleUtil();
};
