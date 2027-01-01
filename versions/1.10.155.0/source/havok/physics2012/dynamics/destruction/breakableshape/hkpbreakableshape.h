#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/dynamics/destruction/breakablematerial/hkpbreakablematerial.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkUFloat8;
struct hkInternalClassMember;

class hkpBreakableShape : public hkReferencedObject {
public:
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkpBreakableShape);
    hkpBreakableShape(hkFinishLoadedObjectFlag);
    hkpBreakableShape(const hkcdShape *, hkpBreakableMaterial *);
    const hkcdShape *getPhysicsShape() const;
    hkpBreakableMaterial *getMaterial();
    const hkpBreakableMaterial *getMaterial() const;
    void setPhysicsShape(const hkcdShape *);
    void setMaterial(hkpBreakableMaterial *);
    static hkBool getShapeKeyStrength(const hkpBreakableShape *, const hkpBreakableMaterial *, unsigned int, hkUFloat8 &);
    static const hkInternalClassMember Members[];
protected:
    hkRefPtr<const hkcdShape> m_physicsShape;
    hkRefPtr<hkpBreakableMaterial> m_material;
};
