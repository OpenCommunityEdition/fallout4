#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbAttachmentSetup;
struct hkInternalClassMember;

class hkbAttachmentSetup : public hkReferencedObject {
public:
    enum AttachmentType {
        ATTACHMENT_TYPE_KEYFRAME_RIGID_BODY,
        ATTACHMENT_TYPE_BALL_SOCKET_CONSTRAINT,
        ATTACHMENT_TYPE_RAGDOLL_CONSTRAINT,
        ATTACHMENT_TYPE_SET_WORLD_FROM_MODEL,
        ATTACHMENT_TYPE_NONE,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkbAttachmentSetup);
    static const hkClass & staticClass();
    hkbAttachmentSetup(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkbAttachmentSetup(const hkbAttachmentSetup &);

    hkbAttachmentSetup()
        : m_blendInTime(0.0f), m_moveAttacherFraction(0.0f), m_gain(0.3f), m_extrapolationTimeStep(0.0f), m_fixUpGain(0.0f),
          m_maxLinearDistance(1.0f), m_maxAngularDistance(1.8e+02f), m_attachmentType(ATTACHMENT_TYPE_KEYFRAME_RIGID_BODY) {}

    static const hkInternalClassMember Members[0];
    float m_blendInTime;  // 0x10
    float m_moveAttacherFraction;  // 0x14
    float m_gain;  // 0x18
    float m_extrapolationTimeStep;  // 0x1c
    float m_fixUpGain;  // 0x20
    float m_maxLinearDistance;  // 0x24
    float m_maxAngularDistance;  // 0x28
    hkEnum<hkbAttachmentSetup::AttachmentType, signed char> m_attachmentType;  // 0x2c
};
