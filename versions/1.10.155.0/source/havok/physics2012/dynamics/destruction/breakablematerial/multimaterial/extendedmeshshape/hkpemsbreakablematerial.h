#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/destruction/breakablematerial/hkpbreakablematerial.h"
#include "havok/physics2012/dynamics/destruction/breakablematerial/multimaterial/hkpbreakablemultimaterial.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkcdShape;
class hkpExtendedMeshShape;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkArray;

class hkpExtendedMeshShapeBreakableMaterial : public hkpBreakableMultiMaterial {
public:
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkpExtendedMeshShapeBreakableMaterial);
    hkpExtendedMeshShapeBreakableMaterial(hkFinishLoadedObjectFlag);
    hkpExtendedMeshShapeBreakableMaterial(const hkpExtendedMeshShapeBreakableMaterial &);
    hkpExtendedMeshShapeBreakableMaterial(const hkArray<hkpBreakableMaterial *, hkContainerHeapAllocator> &, int, float);
    virtual const hkClass *getClassType() const;
    virtual hkpBreakableMaterial *duplicate();
    virtual short getSubShapeMaterialIndex(const hkcdShape *, unsigned int) const;
    virtual hkpBreakableMaterial *getShapeKeyMaterial(const hkcdShape *, unsigned int) const;
    virtual unsigned int convertShapeKeyToSubShapeId(unsigned int) const;
    virtual void convertShapeKeysToSubShapeIds(hkArray<unsigned int, hkContainerHeapAllocator> &) const;
    virtual void getShapeKeysForSubShapes(const hkcdShape *, const unsigned int *, int, hkpBreakableMaterial::ShapeKeyCollector *) const;
    virtual void getSubShapeMaterialIndices(const hkcdShape *, const hkArray<unsigned int, hkContainerHeapAllocator> &, hkArray<short, hkContainerHeapAllocator> &) const;
    virtual void createInverseMapping(const hkcdShape *);
    virtual void setDefaultMapping();
protected:
    static const hkpExtendedMeshShape *getExtendedMeshShape(const hkcdShape *);
public:
    static const hkInternalClassMember Members[];
};
