#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hknpCharacterMovementUtil {
public:
    struct hknpMovementUtilInput {
        enum DesiredVelocitySpace {
            SURFACE_SPACE,
            WORLD_SPACE,
            DEFAULT_SPACE = 0,
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpMovementUtilInput);
        hknpMovementUtilInput() : m_desiredVelocitySpace(DEFAULT_SPACE) {}
        hkVector4f m_forward;
        hkVector4f m_up;
        hkVector4f m_surfaceNormal;
        hkVector4f m_currentVelocity;
        hkVector4f m_desiredVelocity;
        hkVector4f m_surfaceVelocity;
        float m_gain;
        float m_maxVelocityDelta;
        hkEnum<hknpMovementUtilInput::DesiredVelocitySpace, unsigned char> m_desiredVelocitySpace;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCharacterMovementUtil);
    static void calculateMovement(const hknpMovementUtilInput &, hkVector4f &);
};
