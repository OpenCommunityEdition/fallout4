#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"

class hkSphere;
struct hkContainerHeapAllocator;
template <class T> class hkArrayBase;

namespace  {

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
        hkVector4f posAndRadSq;
        hkVector4f descriptor;
        hkSimdFloat32 radPlusEpsSq;
        hkInplaceArray<hkVector4f, 4, hkContainerHeapAllocator> simplex;
        hkInplaceArray<hkVector4f, 2, hkContainerHeapAllocator> unused;
    };
    MinBoundingSphereFinder(hkVector4f *, int);
    hkSphere Find();
private:
    void FindRecurse(hkVector4f *, int, int);
    hkVector4f *verts;
    int numVerts;
    int current;
    SimplexBoundingSphere sphere[5];
};

}  // namespace
