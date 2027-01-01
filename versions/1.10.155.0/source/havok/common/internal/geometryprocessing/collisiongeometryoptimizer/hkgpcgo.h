#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkVector4f;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkgpCgo;
template <class T, class Allocator> class hkArray;

struct hkgpCgo {
    struct Tracker {
        virtual ~Tracker();
        virtual void edgeFlip(int, int) = 0;
        virtual void edgeCollapse(int, int, const hkVector4f &, float) = 0;
        virtual void setClusterId(const int *, int, int);
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Tracker);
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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Config);
        Config();
        Config::VertexSemantic m_semantic;
        Config::VertexCombinator m_combinator;
        float m_maxDistance;
        float m_maxShrink;
        float m_maxAngle;
        float m_minEdgeRatio;
        float m_maxAngleDrift;
        float m_weldDistance;
        float m_updateThreshold;
        float m_degenerateTolerance;
        int m_maxVertices;
        hkBool m_inverseOrientation;
        hkBool m_proportionalShrinking;
        hkBool m_multiPass;
        hkBool m_multiThreaded;
        hkBool m_protectNakedBoundaries;
        hkBool m_protectMaterialBoundaries;
        hkBool m_decimateComponents;
        Tracker *m_tracker;
        Config::SolverAccuracy m_solverAccuracy;
        float m_minDistance;
        float m_minConvergence;
        hkBool m_project;
        hkBool m_buildClusters;
        hkBool m_useAccumulatedError;
        hkBool m_useLegacySolver;
    };
    struct IProgress {
        virtual ~IProgress();
        virtual bool step(const Config &, float, int, int) = 0;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(IProgress);
    };
    struct ClusterData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ClusterData);
        bool operator<(const ClusterData &) const;
        float m_errorRange[2];
        int m_numVertices;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkgpCgo);
    static void optimize(const Config &, hkGeometry &, IProgress *, hkArray<ClusterData, hkContainerHeapAllocator> *);
protected:
    hkgpCgo(const hkgpCgo &);
    hkgpCgo() {}
};
