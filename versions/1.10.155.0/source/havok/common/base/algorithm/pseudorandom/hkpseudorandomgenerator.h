#pragma once

class hkQuaternionf;
class hkRotationf;
class hkVector4f;

class hkPseudoRandomGenerator {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkPseudoRandomGenerator(int);
    void setSeed(int s);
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
    unsigned int m_seed;  // 0x0
    unsigned int m_current;  // 0x4
};
