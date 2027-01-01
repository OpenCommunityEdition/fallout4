#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/havokenums.h"

class hclSimClothInstance;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
struct hkInternalClassMember;

class hclAction : public hkReferencedObject {
public:
    virtual void apply(hclSimClothInstance *, float, hkVector4f *) const = 0;
    virtual hclActionSpuDispatchId getSpuDispatchId() const;
    virtual hkBool isActive() const;
    HK_DECLARE_CLASS_ALLOCATOR(hclAction);
    static const hkClass & staticClass();
    hclAction(hkFinishLoadedObjectFlag &flag) : hkReferencedObject(flag) {}
    hclAction() {}
    static const hkInternalClassMember Members[0];
};
