#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkbaseobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

struct hknpShapeKeyMask : public hkBaseObject {
    virtual void setShapeKeyEnabled(unsigned int, bool) = 0;
    virtual bool commitChanges() = 0;
    virtual bool isShapeKeyEnabled(unsigned int) const = 0;
    virtual int calcSize() const = 0;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpShapeKeyMask);
    static const hkClass &staticClass();
    hknpShapeKeyMask(hkFinishLoadedObjectFlag flag) : hkBaseObject(flag) {}
    hknpShapeKeyMask();
    virtual ~hknpShapeKeyMask() {}
    static const hkInternalClassMember Members[];
};
