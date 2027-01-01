#pragma once
#include "havok/common/base/object/hkbaseobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

struct hknpShapeKeyMask : public hkBaseObject {
    virtual void setShapeKeyEnabled(unsigned int, bool) = 0;
    virtual bool commitChanges() = 0;
    virtual bool isShapeKeyEnabled(unsigned int) const = 0;
    virtual int calcSize() const = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpShapeKeyMask(hkFinishLoadedObjectFlag f);
    hknpShapeKeyMask();
    virtual ~hknpShapeKeyMask();
    static const hkInternalClassMember Members[0];
};
