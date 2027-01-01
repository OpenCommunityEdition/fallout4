#pragma once

class hk4xVector2f;
class hkSimdFloat32;
class hkTransformf;
class hkVector4f;
class hkVector4fComparison;
struct hknpManifold;

class hknpGskUtil {
public:
    static void debugDisplayManifold(hknpManifold &, const hkTransformf &, const hkVector4f *, const hkTransformf &, const hkVector4f *, const hkVector4f &);
    static int findBestQuad2D_isFlat(const hk4xVector2f &, int, const float *, const float *, const hkVector4fComparison *, int *);
    static int findBestQuad2D_flatDeprecated(const hk4xVector2f &, int, const hk4xVector2f *, const hkVector4fComparison *, int *);
    static void getVertexAt(const hk4xVector2f *, int, hk4xVector2f &);
    static unsigned int vertexIsValid(const hkVector4fComparison * activePoints, int index);
    static int findBestQuad2D_isNotFlat2(const float * contacts_u, const float * contacts_v, int numContacts, const hkVector4fComparison * activePoints, const float * distances, const hkSimdFloat32 & collisionAccuracy, int * const quadOut, int * totalNumberOfValidPoints);
};
