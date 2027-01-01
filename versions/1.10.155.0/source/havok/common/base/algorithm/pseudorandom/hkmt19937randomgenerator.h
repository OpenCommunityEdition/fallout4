#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkMT19937RandomGenerator;

class hkMT19937RandomGenerator {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMT19937RandomGenerator);
private:
    hkMT19937RandomGenerator(const hkMT19937RandomGenerator &);
public:
    hkMT19937RandomGenerator();
    ~hkMT19937RandomGenerator();
    void initialize(unsigned int);
    unsigned int getRand();
protected:
    void generateNumbers();
private:
    hkMT19937RandomGenerator &operator=(const hkMT19937RandomGenerator &);
protected:
    unsigned short m_index;
    unsigned int *m_state;
};
