#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/destruction/breakablematerial/hkpbreakablematerial.h"
#include "havok/physics2012/dynamics/destruction/breakablematerial/multimaterial/hkpbreakablemultimaterial.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkcdShape;
class hkpStaticCompoundShape;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkArray;

class hkpStaticCompoundShapeBreakableMaterial : public hkpBreakableMultiMaterial {
public:
    typedef hkpStaticCompoundShape StaticCompoundShape;
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkpStaticCompoundShapeBreakableMaterial);
    hkpStaticCompoundShapeBreakableMaterial(hkFinishLoadedObjectFlag);
    hkpStaticCompoundShapeBreakableMaterial(const hkpStaticCompoundShapeBreakableMaterial &);
    hkpStaticCompoundShapeBreakableMaterial(const hkArray<hkpBreakableMaterial *, hkContainerHeapAllocator> &, float);
    virtual const hkClass *getClassType() const;
    virtual hkpBreakableMaterial *duplicate();
    virtual void setDefaultMapping();
    virtual short getSubShapeMaterialIndex(const hkcdShape *, unsigned int) const;
    virtual hkpBreakableMaterial *getShapeKeyMaterial(const hkcdShape *, unsigned int) const;
    virtual unsigned int convertShapeKeyToSubShapeId(unsigned int) const;
    virtual void convertShapeKeysToSubShapeIds(hkArray<unsigned int, hkContainerHeapAllocator> &) const;
    virtual void getShapeKeysForSubShapes(const hkcdShape *, const unsigned int *, int, hkpBreakableMaterial::ShapeKeyCollector *) const;
    virtual void getSubShapeMaterialIndices(const hkcdShape *, const hkArray<unsigned int, hkContainerHeapAllocator> &, hkArray<short, hkContainerHeapAllocator> &) const;
    virtual void disableSubShapes(hkcdShape *, const short *, int);
    static const hkInternalClassMember Members[];
};
