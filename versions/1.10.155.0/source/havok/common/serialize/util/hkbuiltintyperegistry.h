#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/object/hksingleton.h"

class hkBuiltinTypeRegistry;
class hkClass;
class hkClassNameRegistry;
class hkTypeInfo;
class hkTypeInfoRegistry;
class hkVtableClassRegistry;

class hkBuiltinTypeRegistry : public hkReferencedObject, public hkSingleton<hkBuiltinTypeRegistry> {
public:
    virtual hkTypeInfoRegistry *getTypeInfoRegistry() = 0;
    virtual hkClassNameRegistry *getClassNameRegistry() = 0;
    virtual hkVtableClassRegistry *getVtableClassRegistry() = 0;
    virtual void addType(const hkTypeInfo *, const hkClass *);
    virtual void reinitialize() = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkBuiltinTypeRegistry);
    hkTypeInfoRegistry *getLoadedObjectRegistry() { return getTypeInfoRegistry(); }
    static const hkTypeInfo *const StaticLinkedTypeInfos[0];
    static const hkClass *const StaticLinkedClasses[0];
};
