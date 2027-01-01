#pragma once
#include "havok/common/base/algorithm/sort/hkradixsort.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasedefs.h"

class hkAabb;
struct hkContainerHeapAllocator;
struct hkKeyPair;
template <class T, class Allocator> class hkArray;
template <class T> class hkArrayBase;
template <class T> class hkPadSpu;

struct hkKeyPair {
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    unsigned int m_keyA;
    unsigned int m_keyB;
};

class hk1AxisSweep {
public:
    struct AabbInt : public hkAabbUint32 {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AabbInt);
        const unsigned int &getKey() const { return reinterpret_cast<const unsigned int &>(m_expansionMin); }
        unsigned int &getKey() { return reinterpret_cast<unsigned int &>(m_expansionMin); }
        const unsigned int &getUserData() const;
        unsigned int &getUserData();
        bool operator<(const AabbInt &) const;
        
        void operator=(const AabbInt &other) {
            const __m128 max = _mm_load_ps(reinterpret_cast<const float *>(&other.m_max));
            const __m128 min = _mm_load_ps(reinterpret_cast<const float *>(&other.m_min));
            _mm_store_ps(reinterpret_cast<float *>(&m_min), min);
            _mm_store_ps(reinterpret_cast<float *>(&m_max), max);
        }

        void setEndMarker() { m_min[0] = 0xFFFFFFFF; }
        void set(const hkAabb &, int);
        
        static unsigned int yzDisjoint(const AabbInt &a, const AabbInt &b) {
            const unsigned int ab = (b.m_max[1] - a.m_min[1]) | (b.m_max[2] - a.m_min[2]);
            const unsigned int ba = (a.m_max[1] - b.m_min[1]) | (a.m_max[2] - b.m_min[2]);
            return (ab | ba) & 0x80000000;
        }
    };
    struct IteratorAA {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(IteratorAA);
        IteratorAA(const AabbInt *, int);
        unsigned int isValid() const;
        void next();
        void getKeyPair(hkKeyPair &);
    private:
        const AabbInt *m_aabbs;
        int m_numAabbs;
        int m_current;
        int m_potential;
    };
    struct IteratorAB {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(IteratorAB);
        IteratorAB(AabbInt *, int, AabbInt *, int);
        unsigned int isValid() const;
        void next();
        void getKeyPair(hkKeyPair &);
    private:
        unsigned int m_aIsBigger;
        const AabbInt *m_currentPtr;
        const AabbInt *m_potentialPtr;
        const AabbInt *m_pa;
        const AabbInt *m_pb;
        int m_numA;
        int m_numB;
        hkDebugOnlyMember<AabbInt const *__restrict> m_originalA;
        hkDebugOnlyMember<AabbInt const *__restrict> m_originalB;
        hkDebugOnlyMember<int> m_totalNumA;
        hkDebugOnlyMember<int> m_totalNumB;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hk1AxisSweep);
    static void collide(const AabbInt *, int, hkArray<hkKeyPair, hkContainerHeapAllocator> &);
    static int collide(const AabbInt *, int, hkKeyPair *, int, hkPadSpu<int> &);
    static void collide(const AabbInt *, int, const AabbInt *, int, hkArray<hkKeyPair, hkContainerHeapAllocator> &);
    static int collide(const AabbInt *, int, const AabbInt *, int, hkKeyPair *, int, hkPadSpu<int> &);
    static void sortAabbs(AabbInt *, int, hkArrayBase<hkRadixSort::SortData32> &, hkArrayBase<AabbInt> &);
    static void sortAabbs(AabbInt *, int);
};
