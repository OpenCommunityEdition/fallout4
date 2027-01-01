#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h"
#include "havok/physics/physics/collide/shape/composite/compound/static/hknpstaticcompoundshape.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpStaticCompoundShape;
struct hkInternalClassMember;
struct hknpStaticCompoundShapeTree;

class hknpStaticCompoundShapeInternals : public hknpStaticCompoundShape {
public:
    typedef hknpStaticCompoundShape ShapeType;
    HK_DECLARE_CLASS_ALLOCATOR(hknpStaticCompoundShapeInternals);
    static const hkClass &staticClass();
    hknpStaticCompoundShapeInternals(hkFinishLoadedObjectFlag flag) : hknpStaticCompoundShape(flag) {}
    hknpStaticCompoundShapeInternals();
    static const hknpStaticCompoundShapeTree &getTree(const hknpStaticCompoundShape &scs);
    static hknpStaticCompoundShapeTree &getTree(hknpStaticCompoundShape &scs);
    static const hkInternalClassMember Members[];
};

struct hknpStaticCompoundShapeKeyMask : public hknpCompoundShapeInternalsKeyMask {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpStaticCompoundShapeKeyMask);
    static const hkClass &staticClass();
    hknpStaticCompoundShapeKeyMask(hkFinishLoadedObjectFlag flag) : hknpCompoundShapeInternalsKeyMask(flag) {}
    hknpStaticCompoundShapeKeyMask(const hknpStaticCompoundShape *shape);
    virtual bool commitChanges();
    static const hkInternalClassMember Members[];
};
