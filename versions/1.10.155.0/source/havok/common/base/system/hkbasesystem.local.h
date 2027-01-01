#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/object/hksingleton.h"

class hkDummySingleton;

class hkDummySingleton : public hkReferencedObject, public hkSingleton<hkDummySingleton> {
public:
    virtual void forceLinkage();
    hkDummySingleton();
};
