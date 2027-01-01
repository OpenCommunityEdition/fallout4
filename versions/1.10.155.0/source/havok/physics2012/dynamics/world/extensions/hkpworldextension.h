#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkpWorld;

enum hkpKnownWorldExtensionIds {
    HK_WORLD_EXTENSION_ANONYMOUS = -1,
    HK_WORLD_EXTENSION_BREAK_OFF_PARTS = 1000,
    HK_WORLD_EXTENSION_COLLISION_CALLBACK,
};

class hkpWorldExtension : public hkReferencedObject {
public:
    virtual void performAttachments(hkpWorld *) = 0;
    virtual void performDetachments(hkpWorld *) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkpWorldExtension);
    int getId() const { return m_id; }
    hkpWorld *getWorld() const;
protected:
    hkpWorldExtension(int);
public:
    void addedToWorld(hkpWorld *);
    void removedFromWorld(hkpWorld *);
protected:
    hkpWorld *m_world;
    int m_id;
    unsigned short m_attachmentCount;
};
