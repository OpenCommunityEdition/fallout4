#pragma once
#include "havok/source/common/base/algorithm/sort/hkradixsort.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/hkbasedefs.h"

class hkAabb;
struct hkContainerHeapAllocator;
struct hkKeyPair;
template <class T, class U> class hkArray;
template <class T> class hkArrayBase;
template <class T> class hkPadSpu;

struct hkKeyPair {
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    unsigned int m_keyA;  // 0x0
    unsigned int m_keyB;  // 0x4
};

class hk1AxisSweep {
public:
    struct AabbInt : public hkAabbUint32 {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const unsigned int & getKey() const;
        unsigned int & getKey();
        const unsigned int & getUserData() const;
        unsigned int & getUserData();
        bool operator<(const hk1AxisSweep::AabbInt &) const;
        void operator=(const hk1AxisSweep::AabbInt &);
        void setEndMarker();
        void set(const hkAabb &, int);
        static unsigned int yzDisjoint(const hk1AxisSweep::AabbInt &, const hk1AxisSweep::AabbInt &);
    };
    struct IteratorAA {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        IteratorAA(const hk1AxisSweep::AabbInt *, int);
        unsigned int isValid() const;
        void next();
        void getKeyPair(hkKeyPair &);
    private:
        const hk1AxisSweep::AabbInt * m_aabbs;  // 0x0
        int m_numAabbs;  // 0x8
        int m_current;  // 0xc
        int m_potential;  // 0x10
    };
    struct IteratorAB {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        IteratorAB(hk1AxisSweep::AabbInt *, int, hk1AxisSweep::AabbInt *, int);
        unsigned int isValid() const;
        void next();
        void getKeyPair(hkKeyPair &);
    private:
        unsigned int m_aIsBigger;  // 0x0
        const hk1AxisSweep::AabbInt * m_currentPtr;  // 0x8
        const hk1AxisSweep::AabbInt * m_potentialPtr;  // 0x10
        const hk1AxisSweep::AabbInt * m_pa;  // 0x18
        const hk1AxisSweep::AabbInt * m_pb;  // 0x20
        int m_numA;  // 0x28
        int m_numB;  // 0x2c
        hkDebugOnlyMember<hk1AxisSweep::AabbInt const * __restrict> m_originalA;  // 0x30
        hkDebugOnlyMember<hk1AxisSweep::AabbInt const * __restrict> m_originalB;  // 0x38
        hkDebugOnlyMember<int> m_totalNumA;  // 0x40
        hkDebugOnlyMember<int> m_totalNumB;  // 0x44
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void collide(const hk1AxisSweep::AabbInt *, int, hkArray<hkKeyPair, hkContainerHeapAllocator> &);
    static int collide(const hk1AxisSweep::AabbInt *, int, hkKeyPair *, int, hkPadSpu<int> &);
    static void collide(const hk1AxisSweep::AabbInt *, int, const hk1AxisSweep::AabbInt *, int, hkArray<hkKeyPair, hkContainerHeapAllocator> &);
    static int collide(const hk1AxisSweep::AabbInt *, int, const hk1AxisSweep::AabbInt *, int, hkKeyPair *, int, hkPadSpu<int> &);
    static void sortAabbs(hk1AxisSweep::AabbInt *, int, hkArrayBase<hkRadixSort::SortData32> &, hkArrayBase<hk1AxisSweep::AabbInt> &);
    static void sortAabbs(hk1AxisSweep::AabbInt *, int);
};
