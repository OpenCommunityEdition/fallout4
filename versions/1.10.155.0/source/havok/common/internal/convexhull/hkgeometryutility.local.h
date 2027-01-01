#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"

class hkSphere;
struct hkContainerHeapAllocator;
template <class T> class hkArrayBase;

namespace `anonymous-namespace' {

class MinBoundingSphereFinder {
public:
    class SimplexBoundingSphere {
    public:
        SimplexBoundingSphere();
        void Expand(const hkVector4f &);
        bool Contains(const hkVector4f &) const;
        hkSphere GetHkSphere() const;
    private:
        int GetFirstExternalVert(const hkArrayBase<hkVector4f> &, const hkVector4f &);
        hkVector4f posAndRadSq;  // 0x0
        hkVector4f descriptor;  // 0x10
        hkSimdFloat32 radPlusEpsSq;  // 0x20
        hkInplaceArray<hkVector4f, 4, hkContainerHeapAllocator> simplex;  // 0x30
        hkInplaceArray<hkVector4f, 2, hkContainerHeapAllocator> unused;  // 0x80
    };
    MinBoundingSphereFinder(hkVector4f *, int);
    hkSphere Find();
private:
    void FindRecurse(hkVector4f *, int, int);
    hkVector4f * verts;  // 0x0
    int numVerts;  // 0x8
    int current;  // 0xc
    `anonymous-namespace'::MinBoundingSphereFinder::SimplexBoundingSphere sphere[5];  // 0x10
};

}  // namespace `anonymous-namespace'
