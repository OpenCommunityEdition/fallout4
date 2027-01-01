#pragma once
#include "havok/common/base/types/geometry/aabb/hkaabb.h"

inline void hkcdFourAabb::setEmpty() {
    m_lx.setConstant<HK_QUADREAL_MAX>();
    m_ly.setConstant<HK_QUADREAL_MAX>();
    m_lz.setConstant<HK_QUADREAL_MAX>();
    m_hx.setConstant<HK_QUADREAL_MINUS_MAX>();
    m_hy.setConstant<HK_QUADREAL_MINUS_MAX>();
    m_hz.setConstant<HK_QUADREAL_MINUS_MAX>();
}

inline void hkcdFourAabb::getCompoundAabb(hkAabb *__restrict aabb) const {
    aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
}

inline void hkcdFourAabb::setAabb(int index, const hkAabb &aabb) {
    m_lx.setComponent(index, aabb.m_min.getComponent<0>());
    m_hx.setComponent(index, aabb.m_max.getComponent<0>());
    m_ly.setComponent(index, aabb.m_min.getComponent<1>());
    m_hy.setComponent(index, aabb.m_max.getComponent<1>());
    m_lz.setComponent(index, aabb.m_min.getComponent<2>());
    m_hz.setComponent(index, aabb.m_max.getComponent<2>());
}
