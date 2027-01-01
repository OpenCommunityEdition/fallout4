#pragma once
#include "havok/common/base/types/hkbasetypes.h"

class hkVector4f;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkgpCgo;
template <class T, class U> class hkArray;

struct hkgpCgo {
    struct Tracker {
        virtual ~Tracker();
        virtual void edgeFlip(int, int) = 0;
        virtual void edgeCollapse(int, int, const hkVector4f &, float) = 0;
        virtual void setClusterId(const int *, int, int);
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    };
    struct Config {
        enum VertexSemantic {
            VS_NONE,
            VS_WEIGHT,
            VS_DISTANCE,
            VS_FACTOR,
            VS_OFFSET,
        };
        enum VertexCombinator {
            VC_MIN,
            VC_MAX,
            VC_MEAN,
        };
        enum SolverAccuracy {
            SA_FAST = 4,
            SA_NORMAL = 8,
            SA_ACCURATE = 16,
            SA_HIGH = 64,
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Config();
        hkgpCgo::Config::VertexSemantic m_semantic;  // 0x0
        hkgpCgo::Config::VertexCombinator m_combinator;  // 0x4
        float m_maxDistance;  // 0x8
        float m_maxShrink;  // 0xc
        float m_maxAngle;  // 0x10
        float m_minEdgeRatio;  // 0x14
        float m_maxAngleDrift;  // 0x18
        float m_weldDistance;  // 0x1c
        float m_updateThreshold;  // 0x20
        float m_degenerateTolerance;  // 0x24
        int m_maxVertices;  // 0x28
        hkBool m_inverseOrientation;  // 0x2c
        hkBool m_proportionalShrinking;  // 0x2d
        hkBool m_multiPass;  // 0x2e
        hkBool m_multiThreaded;  // 0x2f
        hkBool m_protectNakedBoundaries;  // 0x30
        hkBool m_protectMaterialBoundaries;  // 0x31
        hkBool m_decimateComponents;  // 0x32
        hkgpCgo::Tracker * m_tracker;  // 0x38
        hkgpCgo::Config::SolverAccuracy m_solverAccuracy;  // 0x40
        float m_minDistance;  // 0x44
        float m_minConvergence;  // 0x48
        hkBool m_project;  // 0x4c
        hkBool m_buildClusters;  // 0x4d
        hkBool m_useAccumulatedError;  // 0x4e
        hkBool m_useLegacySolver;  // 0x4f
    };
    struct IProgress {
        virtual ~IProgress();
        virtual bool step(const hkgpCgo::Config &, float, int, int) = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    };
    struct ClusterData {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        bool operator<(const hkgpCgo::ClusterData &) const;
        float m_errorRange[2];  // 0x0
        int m_numVertices;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void optimize(const hkgpCgo::Config &, hkGeometry &, hkgpCgo::IProgress *, hkArray<hkgpCgo::ClusterData, hkContainerHeapAllocator> *);
protected:
    hkgpCgo(const hkgpCgo &);
    hkgpCgo();
};
