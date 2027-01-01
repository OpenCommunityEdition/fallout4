#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

struct hkAabb16;
struct hkKeyPair;

struct _TriangleCache {
    _TriangleCache();
    hkVector4f m_e01;  // 0x0
    hkVector4f m_e02;  // 0x10
    hkVector4f m_e12;  // 0x20
    hkVector4f m_normal;  // 0x30
    hkVector4f m_lengths;  // 0x40
    hkVector4f m_b0;  // 0x50
    hkVector4f m_b1;  // 0x60
    hkVector4f m_b2;  // 0x70
};

class hclAabb16Sorter {
public:
    hclAabb16Sorter(const hkAabb &);
    static void setEndMarker(hkAabb16 &);
    void setAabb16(const hkAabb &, unsigned short, hkAabb16 &);
    static void sort(int, hkAabb16 *);
private:
    hkAabb m_clothAabb;  // 0x0
    int m_majorAxis;  // 0x20
    hkVector4f m_factor;  // 0x30
};

struct IteratorAB {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    IteratorAB(const hkAabb16 *, int, const hkAabb16 *, int);
    unsigned int isValid() const;
    void next();
    void getKeyPair(hkKeyPair &);
private:
    unsigned int m_aIsBigger;  // 0x0
    const hkAabb16 * m_currentPtr;  // 0x8
    const hkAabb16 * m_potentialPtr;  // 0x10
    const hkAabb16 * m_pa;  // 0x18
    const hkAabb16 * m_pb;  // 0x20
    int m_numA;  // 0x28
    int m_numB;  // 0x2c
};
