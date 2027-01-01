#pragma once
#include "havok/common/serialize/util/hkbuiltintyperegistry.h"

class hkClassNameRegistry;
class hkTypeInfoRegistry;
class hkVtableClassRegistry;

class hkDefaultBuiltinTypeRegistry : public hkBuiltinTypeRegistry {
public:
    hkDefaultBuiltinTypeRegistry();
    void init();
    virtual hkTypeInfoRegistry *getTypeInfoRegistry();
    virtual hkClassNameRegistry *getClassNameRegistry();
    virtual hkVtableClassRegistry *getVtableClassRegistry();
    virtual void reinitialize();
};
