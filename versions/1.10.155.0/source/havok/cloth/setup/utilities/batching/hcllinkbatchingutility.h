#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkContainerHeapAllocator;

struct hclTwoParticleLinks {
    struct Input {
        struct Link {
            unsigned short m_particleA;
            unsigned short m_particleB;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Input);
        Input();
        hkArray<Input::Link, hkContainerHeapAllocator> m_links;
        int m_numParticles;
        int m_batchSize;
        int m_minLinksPerBatch;
    };
    struct Output {
        struct Link {
            Link();
            void set(const Input::Link &, int);
            unsigned short m_particleA;
            unsigned short m_particleB;
            int m_originalLinkId;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Output);
        hkArray<Output::Link, hkContainerHeapAllocator> m_batchedLinks;
        hkArray<Output::Link, hkContainerHeapAllocator> m_singleLinks;
        int m_numDummies;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclTwoParticleLinks);
    static bool findDummy(const Output::Link *, int, int, int, int, Output::Link &);
};

struct hclFourParticleLinks {
    struct Input {
        struct Link {
            unsigned short m_particleA;
            unsigned short m_particleB;
            unsigned short m_particleC;
            unsigned short m_particleD;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Input);
        Input();
        hkArray<Input::Link, hkContainerHeapAllocator> m_links;
        int m_numParticles;
        int m_batchSize;
        int m_minLinksPerBatch;
    };
    struct Output {
        struct Link {
            Link();
            void set(const Input::Link &, int);
            unsigned short m_particleA;
            unsigned short m_particleB;
            unsigned short m_particleC;
            unsigned short m_particleD;
            int m_originalLinkId;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Output);
        hkArray<Output::Link, hkContainerHeapAllocator> m_batchedLinks;
        hkArray<Output::Link, hkContainerHeapAllocator> m_singleLinks;
        int m_numDummies;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclFourParticleLinks);
    static bool findDummy(const Output::Link *, int, int, int, int, Output::Link &);
};

class hclLinkBatchingUtility {
public:
    static void batchTwoParticleLinks(const hclTwoParticleLinks::Input &, hclTwoParticleLinks::Output &);
    static void batchFourParticleLinks(const hclFourParticleLinks::Input &, hclFourParticleLinks::Output &);
};
