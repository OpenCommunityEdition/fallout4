#pragma once
#include "havok/common/base/algorithm/pseudorandom/hkmt19937randomgenerator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/object/hksingleton.h"

class hkUuidPseudoRandomGenerator;

class hkUuidPseudoRandomGenerator : public hkReferencedObject, public hkSingleton<hkUuidPseudoRandomGenerator> {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkUuidPseudoRandomGenerator();
    unsigned int getRand32();
protected:
    hkMT19937RandomGenerator m_randomGenerator;  // 0x10
};

union hkUuidImpl {
    union {
        struct {
            unsigned int m_timeLow;
            unsigned short m_timeMid;
            unsigned short m_timeHiAndVersion;
            unsigned char m_clockSeqHiAndReserved;
            unsigned char m_clockSeqLow;
            unsigned char m_node[6];
        } m_uuid;
        unsigned int m_val[4];  // 0x0
    };
};
