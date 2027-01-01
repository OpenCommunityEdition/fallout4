#pragma once
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkCriticalSection;
class hkbAttachmentSetup;
class hkbCharacter;
class hkbPhysicsInterface;
struct hkContainerHeapAllocator;
struct hkbAttachmentInstance;
struct hkbAttachmentTargets;
struct hkbSceneCharacters;

class hkbAttachmentManager {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbAttachmentManager(hkbPhysicsInterface *);
    ~hkbAttachmentManager();
    hkbAttachmentInstance * attach(hkbAttachmentSetup *, const hkbAttachmentTargets &);
    unsigned int detach(hkbAttachmentInstance *, bool);
    void detachCharacter(hkbCharacter *);
    void update(float, hkbSceneCharacters &, bool);
    const hkArray<hkbAttachmentInstance *, hkContainerHeapAllocator> & getAttachments() const;
    void setPhysicsInterface(hkbPhysicsInterface *);
    const hkbPhysicsInterface * getPhysicsInterface() const;
private:
    void insert(hkbAttachmentInstance *);
    void updateKeyframeRigidBody(float, hkbAttachmentInstance *, hkbSceneCharacters &);
    void updateSetWorldFromModel(float, hkbAttachmentInstance *, hkbSceneCharacters &, bool);
    void addConstraint(hkbAttachmentInstance *);
    void removeConstraint(hkbAttachmentInstance *);
    hkArray<hkbAttachmentInstance *, hkContainerHeapAllocator> m_attachments;  // 0x0
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;  // 0x10
    hkCriticalSection * m_criticalSection;  // 0x18
};
