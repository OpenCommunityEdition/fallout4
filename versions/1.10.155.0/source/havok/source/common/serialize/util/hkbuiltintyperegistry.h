#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/object/hksingleton.h"

class hkBuiltinTypeRegistry;
class hkClass;
class hkClassNameRegistry;
class hkTypeInfo;
class hkTypeInfoRegistry;
class hkVtableClassRegistry;

class hkBuiltinTypeRegistry : public hkReferencedObject, public hkSingleton<hkBuiltinTypeRegistry> {
public:
    virtual hkTypeInfoRegistry * getTypeInfoRegistry() = 0;
    virtual hkClassNameRegistry * getClassNameRegistry() = 0;
    virtual hkVtableClassRegistry * getVtableClassRegistry() = 0;
    virtual void addType(const hkTypeInfo *, const hkClass *);
    virtual void reinitialize() = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkTypeInfoRegistry * getLoadedObjectRegistry();
    static const hkTypeInfo * const StaticLinkedTypeInfos[0];
    static const hkClass * const StaticLinkedClasses[0];
};
