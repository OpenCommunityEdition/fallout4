#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/destruction/breakablematerial/hkpbreakablematerial.h"
#include "havok/physics2012/dynamics/destruction/breakablematerial/multimaterial/hkpbreakablemultimaterial.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkcdShape;
class hkpListShape;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkArray;

class hkpListShapeBreakableMaterial : public hkpBreakableMultiMaterial {
public:
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkpListShapeBreakableMaterial);
    hkpListShapeBreakableMaterial(hkFinishLoadedObjectFlag);
    hkpListShapeBreakableMaterial(const hkpListShapeBreakableMaterial &);
    hkpListShapeBreakableMaterial(const hkArray<hkpBreakableMaterial *, hkContainerHeapAllocator> &, float);
    virtual const hkClass *getClassType() const;
    virtual hkpBreakableMaterial *duplicate();
    virtual void setDefaultMapping();
    virtual short getSubShapeMaterialIndex(const hkcdShape *, unsigned int) const;
    virtual hkpBreakableMaterial *getShapeKeyMaterial(const hkcdShape *, unsigned int) const;
    virtual void disableSubShapes(hkcdShape *, const short *, int);
    virtual void getShapeKeysForSubShapes(const hkcdShape *, const unsigned int *, int, hkpBreakableMaterial::ShapeKeyCollector *) const;
    virtual void getSubShapeMaterialIndices(const hkcdShape *, const hkArray<unsigned int, hkContainerHeapAllocator> &, hkArray<short, hkContainerHeapAllocator> &) const;
protected:
    static const hkpListShape *getListShape(const hkcdShape *);
public:
    static const hkInternalClassMember Members[];
};
