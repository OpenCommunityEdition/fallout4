#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

struct hknpCharacterSurfaceInfo;

struct hknpCharacterSurfaceInfo {
    enum SupportedState {
        UNSUPPORTED,
        SLIDING,
        SUPPORTED,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpCharacterSurfaceInfo(const hkVector4f &, const hkVector4f &, const hknpCharacterSurfaceInfo::SupportedState, hkBool);
    hknpCharacterSurfaceInfo();
    void set(const hknpCharacterSurfaceInfo &);
    hkBool isValid() const;
    hkBool m_isSurfaceDynamic;  // 0x0
    hkEnum<hknpCharacterSurfaceInfo::SupportedState, unsigned char> m_supportedState;  // 0x1
    float m_surfaceDistanceExcess;  // 0x4
    hkVector4f m_surfaceNormal;  // 0x10
    hkVector4f m_surfaceVelocity;  // 0x20
};
