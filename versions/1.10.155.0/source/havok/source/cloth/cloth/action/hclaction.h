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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclAction(hkFinishLoadedObjectFlag &);
    hclAction();
    static const hkInternalClassMember Members[0];
};
