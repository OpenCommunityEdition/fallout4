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
    HK_DECLARE_CLASS_ALLOCATOR(hkbSceneModifier);
};

class hkbAttachmentSceneModifier : public hkbSceneModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbAttachmentSceneModifier);
    hkbAttachmentSceneModifier() : m_attachmentManager(0) {}
    virtual void modify(hkbSceneCharacters &, float);
    hkbAttachmentManager * m_attachmentManager;  // 0x10
};

class hkbAttachmentFixupSceneModifier : public hkbSceneModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbAttachmentFixupSceneModifier);
    hkbAttachmentFixupSceneModifier() : m_attachmentManager(0) {}
    virtual void modify(hkbSceneCharacters &, float);
    hkbAttachmentManager * m_attachmentManager;  // 0x10
};

class hkbRagdollSceneModifier : public hkbSceneModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbRagdollSceneModifier);
    hkbRagdollSceneModifier() : m_physicsInterface(0) {}
    virtual void modify(hkbSceneCharacters &, float);
    hkbPhysicsInterface * m_physicsInterface;  // 0x10
};

class hkbCharacterControllerSceneModifier : public hkbSceneModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbCharacterControllerSceneModifier);
    hkbCharacterControllerSceneModifier() : m_physicsInterface(0), m_stepPhysicsOnlyIfNecessary(false) {}
    virtual void modify(hkbSceneCharacters &, float);
    hkbPhysicsInterface * m_physicsInterface;  // 0x10
    bool m_stepPhysicsOnlyIfNecessary;  // 0x18
};

class hkbFootIkSceneModifier : public hkbSceneModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbFootIkSceneModifier);
    virtual void modify(hkbSceneCharacters &, float);
};

class hkbHandIkSceneModifier : public hkbSceneModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbHandIkSceneModifier);
    virtual void modify(hkbSceneCharacters &, float);
};

class hkbHandIkFixupSceneModifier : public hkbSceneModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbHandIkFixupSceneModifier);
    virtual void modify(hkbSceneCharacters &, float);
};

class hkbDockingSceneModifier : public hkbSceneModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbDockingSceneModifier);
    virtual void modify(hkbSceneCharacters &, float);
};

class hkbSceneModifierUtils {
public:
    static void applySceneModifiers(hkbSceneCharacters &, hkbSceneModifier **, int, float);
};
