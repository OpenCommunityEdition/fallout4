#pragma once

__forceinline const hkRotationf &hkRotationf::getIdentity() {
    return reinterpret_cast<const hkRotationf &>(g_vectorfConstants[HK_QUADREAL_1000]);
}
