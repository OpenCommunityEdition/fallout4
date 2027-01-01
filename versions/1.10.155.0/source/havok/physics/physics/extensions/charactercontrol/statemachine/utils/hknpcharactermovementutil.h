#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hknpCharacterMovementUtil {
public:
    struct hknpMovementUtilInput {
        enum DesiredVelocitySpace {
            SURFACE_SPACE,
            WORLD_SPACE,
            DEFAULT_SPACE = 0,
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hknpMovementUtilInput();
        hkVector4f m_forward;  // 0x0
        hkVector4f m_up;  // 0x10
        hkVector4f m_surfaceNormal;  // 0x20
        hkVector4f m_currentVelocity;  // 0x30
        hkVector4f m_desiredVelocity;  // 0x40
        hkVector4f m_surfaceVelocity;  // 0x50
        float m_gain;  // 0x60
        float m_maxVelocityDelta;  // 0x64
        hkEnum<hknpCharacterMovementUtil::hknpMovementUtilInput::DesiredVelocitySpace, unsigned char> m_desiredVelocitySpace;  // 0x68
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void calculateMovement(const hknpCharacterMovementUtil::hknpMovementUtilInput &, hkVector4f &);
};
