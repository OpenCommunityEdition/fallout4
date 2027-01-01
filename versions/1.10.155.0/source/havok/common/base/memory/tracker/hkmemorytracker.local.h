#pragma once
#include "havok/common/base/memory/tracker/hkmemorytracker.h"

class hkDummyMemoryTrackerImpl : public hkMemoryTracker {
public:
    virtual void onNewReferencedObject(const char *, unsigned __int64, void *);
    virtual void onDeleteReferencedObject(void *);
    virtual void onNewObject(const char *, unsigned __int64, void *);
    virtual void onDeleteObject(void *);
    virtual void onNewRaw(const char *, unsigned __int64, void *);
    virtual void onDeleteRaw(void *);
    virtual void addTypeDefinition(const hkMemoryTracker::TypeDefinition &);
    virtual const hkMemoryTracker::TypeDefinition * findTypeDefinition(const char *);
    virtual unsigned __int64 getTypeDefinitions(const hkMemoryTracker::TypeDefinition **);
    virtual void clearTypeDefinitions();
};
