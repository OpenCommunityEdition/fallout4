#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbContext;
class hkbGeneratorOutput;
struct hkInternalClassMember;

class hkbAlignBoneModifier : public hkbModifier {
public:
    enum AlignModeABAM {
        ALIGN_MODE_CHARACTER_WORLD_FROM_MODEL,
        ALIGN_MODE_ANIMATION_SKELETON_BONE,
    };
    enum AlignTargetMode {
        ALIGN_TARGET_MODE_CHARACTER_WORLD_FROM_MODEL,
        ALIGN_TARGET_MODE_RAGDOLL_SKELETON_BONE,
        ALIGN_TARGET_MODE_ANIMATION_SKELETON_BONE,
        ALIGN_TARGET_MODE_USER_SPECIFIED_FRAME_OF_REFERENCE,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbAlignBoneModifier(hkFinishLoadedObjectFlag);
    hkbAlignBoneModifier();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    static const hkInternalClassMember Members[0];
    hkEnum<hkbAlignBoneModifier::AlignModeABAM, signed char> m_alignMode;  // 0x58
    hkEnum<hkbAlignBoneModifier::AlignTargetMode, signed char> m_alignTargetMode;  // 0x59
    hkBool m_alignSingleAxis;  // 0x5a
    hkVector4f m_alignAxis;  // 0x60
    hkVector4f m_alignTargetAxis;  // 0x70
    hkQuaternionf m_frameOfReference;  // 0x80
    float m_duration;  // 0x90
    int m_alignModeIndex;  // 0x94
    int m_alignTargetModeIndex;  // 0x98
private:
    float m_time;  // 0x9c
    float m_timeSinceLastModify;  // 0xa0
};
