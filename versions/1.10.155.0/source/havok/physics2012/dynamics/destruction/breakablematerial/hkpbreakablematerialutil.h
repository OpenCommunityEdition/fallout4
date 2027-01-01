#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkBool;
class hkUFloat8;
class hkcdShape;
class hkpBreakableMaterial;
class hkpSimpleBreakableMaterial;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkpBreakableMaterialUtil {
public:
    typedef short MaterialId;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBreakableMaterialUtil);
    static hkBool getSubShapeMaterialStrength(const hkpBreakableMaterial *, const hkcdShape *, unsigned int, hkUFloat8 &);
protected:
    static void downloadShapeOnSpu(const hkcdShape *, hkcdShape *&);
public:
    static hkpBreakableMaterial *getMaterialAtShapeKey(const hkpBreakableMaterial *, const hkcdShape *, unsigned int);
    static hkpSimpleBreakableMaterial *cloneAsSimpleMaterial(const hkpBreakableMaterial *);
    static void copyMaterialData(hkpBreakableMaterial *, const hkpBreakableMaterial *);
    static void collectMaterialsRecursive(const hkpBreakableMaterial *, hkArray<const hkpBreakableMaterial *, hkContainerHeapAllocator> &);
    static short getSubShapeMaterialIndex(const hkpBreakableMaterial *, const hkcdShape *, unsigned int);
    static void getSubShapeMaterialIndices(const hkpBreakableMaterial *, const hkcdShape *, const hkArray<unsigned int, hkContainerHeapAllocator> &, hkArray<short, hkContainerHeapAllocator> &);
};
