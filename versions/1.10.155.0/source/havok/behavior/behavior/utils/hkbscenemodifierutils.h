#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkbAttachmentManager;
class hkbPhysicsInterface;
class hkbSceneModifier;
struct hkbSceneCharacters;

enum hkbSceneModifierIndexEnum {
    HKB_SCENE_MODIFIER_ATTACHMENT,
    HKB_SCENE_MODIFIER_DOCKING,
    HKB_SCENE_MODIFIER_CHARACTER_CONTROLLER,
    HKB_SCENE_MODIFIER_FOOT_IK,
    HKB_SCENE_MODIFIER_HAND_IK,
    HKB_SCENE_MODIFIER_RAGDOLL,
    HKB_SCENE_MODIFIER_ATTACHMENT_FIXUP,
    HKB_SCENE_MODIFIER_HAND_IK_FIXUP,
};

class hkbSceneModifier : public hkReferencedObject {
public:
    virtual void modify(hkbSceneCharacters &, float) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};

class hkbAttachmentSceneModifier : public hkbSceneModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbAttachmentSceneModifier();
    virtual void modify(hkbSceneCharacters &, float);
    hkbAttachmentManager * m_attachmentManager;  // 0x10
};

class hkbAttachmentFixupSceneModifier : public hkbSceneModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbAttachmentFixupSceneModifier();
    virtual void modify(hkbSceneCharacters &, float);
    hkbAttachmentManager * m_attachmentManager;  // 0x10
};

class hkbRagdollSceneModifier : public hkbSceneModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbRagdollSceneModifier();
    virtual void modify(hkbSceneCharacters &, float);
    hkbPhysicsInterface * m_physicsInterface;  // 0x10
};

class hkbCharacterControllerSceneModifier : public hkbSceneModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbCharacterControllerSceneModifier();
    virtual void modify(hkbSceneCharacters &, float);
    hkbPhysicsInterface * m_physicsInterface;  // 0x10
    bool m_stepPhysicsOnlyIfNecessary;  // 0x18
};

class hkbFootIkSceneModifier : public hkbSceneModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual void modify(hkbSceneCharacters &, float);
};

class hkbHandIkSceneModifier : public hkbSceneModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual void modify(hkbSceneCharacters &, float);
};

class hkbHandIkFixupSceneModifier : public hkbSceneModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual void modify(hkbSceneCharacters &, float);
};

class hkbDockingSceneModifier : public hkbSceneModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual void modify(hkbSceneCharacters &, float);
};

class hkbSceneModifierUtils {
public:
    static void applySceneModifiers(hkbSceneCharacters &, hkbSceneModifier **, int, float);
};
