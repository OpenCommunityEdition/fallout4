#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/event/hkbeventpayload.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbParticleSystemEventPayload : public hkbEventPayload {
public:
    enum SystemType {
        DEBRIS,
        DUST,
        EXPLOSION,
        SMOKE,
        SPARKS,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkbParticleSystemEventPayload);
    static const hkClass & staticClass();
    hkbParticleSystemEventPayload(hkFinishLoadedObjectFlag flag) : hkbEventPayload(flag) {}
    hkbParticleSystemEventPayload();
    static const hkInternalClassMember Members[0];
    hkEnum<hkbParticleSystemEventPayload::SystemType, unsigned char> m_type;  // 0x10
    short m_emitBoneIndex;  // 0x12
    hkVector4f m_offset;  // 0x20
    hkVector4f m_direction;  // 0x30
    int m_numParticles;  // 0x40
    float m_speed;  // 0x44
};
