#pragma once

class hkSimdFloat32;
class hkVector4f;

class hkcdDistancePointConvex {
public:
    static bool hkcdPointConvex(const hkVector4f &, const hkVector4f *, int, hkVector4f &, hkVector4f &, hkSimdFloat32 &, int &);
    static bool hkcdPointConvex(const hkVector4f &, const hkVector4f *, int, const hkSimdFloat32 &, hkVector4f &, hkVector4f &, hkSimdFloat32 &, int &);
    static bool hkcdPointConvexApprox(const hkVector4f &, const hkVector4f *, int, hkVector4f &, hkVector4f &, hkSimdFloat32 &);
private:
    static bool _hkcdPointConvex(const hkVector4f & point, const hkVector4f * planes, int numPlanes, const hkSimdFloat32 & maxDistanceSquared, int maxNumIterations, hkVector4f & pointOnSurface, hkVector4f & surfaceNormalOut, hkSimdFloat32 & signedDistanceOut, int & numIterationsOut);
};
