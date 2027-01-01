#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

struct hknpCharacterSurfaceInfo;

struct hknpCharacterSurfaceInfo {
    enum SupportedState {
        UNSUPPORTED,
        SLIDING,
        SUPPORTED,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCharacterSurfaceInfo);
    hknpCharacterSurfaceInfo(const hkVector4f &, const hkVector4f &, const SupportedState, hkBool);
    hknpCharacterSurfaceInfo();
    void set(const hknpCharacterSurfaceInfo &);
    hkBool isValid() const;
    hkBool m_isSurfaceDynamic;
    hkEnum<SupportedState, unsigned char> m_supportedState;
    float m_surfaceDistanceExcess;
    hkVector4f m_surfaceNormal;
    hkVector4f m_surfaceVelocity;
};

#include "havok/physics/physics/extensions/charactercontrol/hknpcharactersurfaceinfo.inl"
