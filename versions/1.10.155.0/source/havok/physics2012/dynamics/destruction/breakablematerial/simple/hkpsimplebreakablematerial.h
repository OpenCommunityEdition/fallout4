#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/destruction/breakablematerial/hkpbreakablematerial.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkcdShape;
struct hkInternalClassMember;

class hkpSimpleBreakableMaterial : public hkpBreakableMaterial {
public:
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkpSimpleBreakableMaterial);
    hkpSimpleBreakableMaterial(const hkpSimpleBreakableMaterial &);
    hkpSimpleBreakableMaterial(hkFinishLoadedObjectFlag);
    hkpSimpleBreakableMaterial(float);
    virtual const hkClass *getClassType() const;
    virtual hkpBreakableMaterial *duplicate();
    virtual void setDefaultMapping();
    virtual hkpBreakableMaterial *getShapeKeyMaterial(const hkcdShape *, unsigned int) const;
    static const hkInternalClassMember Members[];
};
