#include <xmmintrin.h>
#include "havok/common/base/algorithm/pseudorandom/hkpseudorandomgenerator.h"
#include "havok/common/base/math/vector/hkvector4f.h"

float hkPseudoRandomGenerator::getRandReal01() {
    m_current = m_current * 0x19660D + 0x3C6EF35F;
    return static_cast<float>(m_current) * 2.3283064e-10f;
}

void hkPseudoRandomGenerator::getRandomVector11(hkVector4f &arVector4f) {
    arVector4f.m_quad.m128_f32[0] = getRandReal01() * 2.0f - 1.0f;
    arVector4f.m_quad.m128_f32[1] = getRandReal01() * 2.0f - 1.0f;
    arVector4f.m_quad.m128_f32[2] = getRandReal01() * 2.0f - 1.0f;
    arVector4f.m_quad.m128_f32[3] = getRandReal01() * 2.0f - 1.0f;
}

void hkPseudoRandomGenerator::getRandomVectorRange(float afValue, hkVector4f &arVector4f) {
    arVector4f.m_quad.m128_f32[0] = (getRandReal01() * 2.0f - 1.0f) * afValue;
    arVector4f.m_quad.m128_f32[1] = (getRandReal01() * 2.0f - 1.0f) * afValue;
    arVector4f.m_quad.m128_f32[2] = (getRandReal01() * 2.0f - 1.0f) * afValue;
    arVector4f.m_quad.m128_f32[3] = (getRandReal01() * 2.0f - 1.0f) * afValue;
}

void hkPseudoRandomGenerator::getRandomVector01(hkVector4f &arVector4f) {
    arVector4f.m_quad.m128_f32[0] = getRandReal01();
    arVector4f.m_quad.m128_f32[1] = getRandReal01();
    arVector4f.m_quad.m128_f32[2] = getRandReal01();
    arVector4f.m_quad.m128_f32[3] = getRandReal01();
}
