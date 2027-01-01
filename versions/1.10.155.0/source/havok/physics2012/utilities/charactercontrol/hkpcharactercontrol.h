#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

struct hkpSurfaceInfo {
    enum SupportedState {
        UNSUPPORTED,
        SLIDING,
        SUPPORTED,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSurfaceInfo);
    hkpSurfaceInfo(const hkVector4f &, const hkVector4f &, const SupportedState, hkBool);
    hkpSurfaceInfo();
    void set(const hkpSurfaceInfo &);
    hkBool isValid() const;
    SupportedState m_supportedState;
    hkVector4f m_surfaceNormal;
    hkVector4f m_surfaceVelocity;
    float m_surfaceDistanceExcess;
    hkBool m_surfaceIsDynamic;
};

struct hkpSurfaceInfoDeprecated {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSurfaceInfoDeprecated);
    hkBool m_isSupported;
    hkBool m_isSliding;
    hkVector4f m_surfaceNormal;
    hkVector4f m_surfaceVelocity;
};
