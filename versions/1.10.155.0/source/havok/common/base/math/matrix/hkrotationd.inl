#pragma once

__forceinline const hkRotationd &hkRotationd::getIdentity() {
    return reinterpret_cast<const hkRotationd &>(g_vectordConstants[HK_QUADREAL_1000]);
}
