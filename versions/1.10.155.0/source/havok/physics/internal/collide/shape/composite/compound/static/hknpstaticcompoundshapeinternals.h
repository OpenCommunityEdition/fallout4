#pragma once
#include "havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/static/hknpstaticcompoundshape.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpStaticCompoundShape;
struct hkInternalClassMember;
struct hknpStaticCompoundShapeTree;

class hknpStaticCompoundShapeInternals : public hknpStaticCompoundShape {
public:
    typedef hknpStaticCompoundShape ShapeType;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 p);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpStaticCompoundShapeInternals(hkFinishLoadedObjectFlag flag);
    hknpStaticCompoundShapeInternals();
    static const hknpStaticCompoundShapeTree & getTree(const hknpStaticCompoundShape & scs);
    static hknpStaticCompoundShapeTree & getTree(hknpStaticCompoundShape & scs);
    static const hkInternalClassMember Members[0];
};

struct hknpStaticCompoundShapeKeyMask : public hknpCompoundShapeInternalsKeyMask {
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpStaticCompoundShapeKeyMask(hkFinishLoadedObjectFlag shape);
    hknpStaticCompoundShapeKeyMask(const hknpStaticCompoundShape * shape);
    virtual bool commitChanges();
    static const hkInternalClassMember Members[0];
};
