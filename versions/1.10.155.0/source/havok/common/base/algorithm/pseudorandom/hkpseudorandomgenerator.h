#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkQuaternionf;
class hkRotationf;
class hkVector4f;

class hkPseudoRandomGenerator {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkPseudoRandomGenerator);
    hkPseudoRandomGenerator(int aiValue) : m_seed(aiValue), m_current(aiValue) {}
    void setSeed(int s) {
        m_seed = s;
        m_current = s;
    }
    int getSeed();
    int getCurrent();
    unsigned int getRand32() {
        unsigned int uiM_current = m_current;
        m_current = uiM_current * 0x19660D + 0x3C6EF35F;
        return uiM_current * 0x19660D + 0x3C6EF35F;
    }
    unsigned int getRandChar(int aiValue) {
        m_current = m_current * 0x19660D + 0x3C6EF35F;
        return (m_current >> 13) % aiValue;
    }
    unsigned int getRandInt16(int);
    float getRandReal01();
    float getRandReal11() { return getRandReal01() * 2.0f - 1.0f; }
    float getRandRange(float afValue, float afValue2) { return getRandReal01() * (afValue2 - afValue) + afValue; }
    void getRandomRotation(hkQuaternionf &);
    void getRandomRotation(hkRotationf &);
    void getRandomVector11(hkVector4f &);
    void getRandomVectorRange(const hkVector4f &, const hkVector4f &, hkVector4f &);
    void getRandomVectorRange(float, hkVector4f &);
    void getRandomVector01(hkVector4f &);
    void getRandomPointInTriangle(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &);
    void randomizeMemory(void *, int);
private:
    unsigned int m_seed;
    unsigned int m_current;
};
