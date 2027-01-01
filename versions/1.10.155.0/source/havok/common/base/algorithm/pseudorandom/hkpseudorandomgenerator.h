#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkQuaternionf;
class hkRotationf;
class hkVector4f;

class hkPseudoRandomGenerator {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkPseudoRandomGenerator);
    hkPseudoRandomGenerator(int);
    void setSeed(int s) {
        m_seed = s;
        m_current = s;
    }
    int getSeed();
    int getCurrent();
    unsigned int getRand32();
    unsigned int getRandChar(int);
    unsigned int getRandInt16(int);
    float getRandReal01();
    float getRandReal11();
    float getRandRange(float, float);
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
