#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h"
#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkInternalClassMember;
struct hkcdRay;
struct hkcdStaticMeshTreeDefaultDataRun;
struct hkcdStaticMeshTreeNormalConfig;
struct hkcdStaticPvs;
namespace hkcdStaticTree { class DynamicStorage5; class DynamicStorage6; }

struct hkcdStaticPvs {
    struct LruCache {
        struct Block {
            static void * operator new(unsigned __int64, void *);
            static void * operator new(unsigned __int64);
            static void operator delete(void *, void *);
            static void operator delete(void *, unsigned __int64);
            static void * operator new[](unsigned __int64, void *);
            static void operator delete[](void *, void *);
            int m_cellRange[2];  // 0x0
            int m_blockIndex;  // 0x8
            unsigned char m_blockData[32768];  // 0xc
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void setSize(int);
        hkArray<hkcdStaticPvs::LruCache::Block, hkContainerHeapAllocator> m_blocks;  // 0x0
        hkArray<int, hkContainerHeapAllocator> m_queue;  // 0x10
        unsigned int m_misses;  // 0x20
    };
    struct ICollector {
        virtual ~ICollector();
        virtual void append(int) = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    };
    struct BlockHeader {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned int m_offset;  // 0x0
        unsigned int m_length;  // 0x4
    };
    typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> StaticTree;
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkcdStaticPvs(hkFinishLoadedObjectFlag f);
    hkcdStaticPvs();
    bool isCompressed() const;
    int getNumCells() const;
    int locateCell(const hkVector4f &) const;
    void getCellAabb(int, hkAabb &) const;
    void collectVisibles(int, hkArray<int, hkContainerHeapAllocator> &, hkcdStaticPvs::LruCache *) const;
    void collectVisibles(int, hkcdStaticPvs::ICollector *, hkcdStaticPvs::LruCache *) const;
    void compress();
    void decompress();
    static const hkInternalClassMember Members[0];
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> m_cells;  // 0x0
    int m_bytesPerCells;  // 0x30
    int m_cellsPerBlock;  // 0x34
    hkArray<unsigned char, hkContainerHeapAllocator> m_pvs;  // 0x38
    hkArray<unsigned short, hkContainerHeapAllocator> m_map;  // 0x48
    hkArray<hkcdStaticPvs::BlockHeader, hkContainerHeapAllocator> m_blocks;  // 0x58
};

struct hkcdPvsBuilder {
    struct Model {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkcdStaticMeshTree<hkcdStaticMeshTreeNormalConfig, hkcdStaticMeshTreeDefaultDataRun> m_mesh;  // 0x0
        hkcdSimdTree m_simdTree;  // 0xa0
        hkArray<unsigned int, hkContainerHeapAllocator> m_connectivity;  // 0xb8
    };
    struct Instance {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkTransformf m_transform;  // 0x0
        hkAabb m_aabb;  // 0x40
        int m_model;  // 0x60
    };
    struct SceneQueries {
        struct VisibilityConfig {
            VisibilityConfig();
            float m_maxError;  // 0x0
            int m_maxSubdivisions;  // 0x4
            int m_maxIterations;  // 0x8
        };
        virtual ~SceneQueries();
        virtual bool isVisible(const hkAabb &, const hkAabb &, const hkcdPvsBuilder::SceneQueries::VisibilityConfig &) = 0;
        virtual bool isVisible(const hkVector4f &, const hkVector4f &) = 0;
        virtual bool isVisibleClipped(const hkVector4f &, const hkVector4f &, const hkAabb *, int) = 0;
        virtual bool isColliding(const hkAabb &) const = 0;
        virtual int countOverlaps(const hkAabb &) const = 0;
        virtual void collectSliceSegments(const hkVector4f &, hkArray<hkVector4f, hkContainerHeapAllocator> &) const = 0;
        virtual bool rayCast(const hkcdRay &, hkSimdFloat32 &) const = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    };
    struct StaticPvsBuildConfig {
        struct IControl {
            virtual ~IControl();
            virtual bool isCellValid(const hkAabb &) const;
            virtual bool forceSubdivision(const hkAabb &) const;
            virtual void cellAdded(const hkAabb &, int) const;
            virtual int getNumCustomCells() const;
            virtual void getCustomCell(int, hkAabb &) const;
            virtual bool warmupProgress(float);
            virtual bool beginIteration(int, int);
            virtual bool iterationProgress(int, int);
            virtual bool endIteration(int, int);
            static void * operator new(unsigned __int64, void *);
            static void * operator new(unsigned __int64);
            static void operator delete(void *, void *);
            static void operator delete(void *, unsigned __int64);
            static void * operator new[](unsigned __int64, void *);
            static void operator delete[](void *, void *);
        };
        typedef hkcdPvsBuilder::SceneQueries::VisibilityConfig VisCfg;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        StaticPvsBuildConfig();
        hkAabb m_domain;  // 0x0
        hkcdPvsBuilder::StaticPvsBuildConfig::IControl * m_control;  // 0x20
        bool m_multiThreaded;  // 0x28
        int m_maxCells;  // 0x2c
        int m_warmupSamples;  // 0x30
        int m_maxWarmupTime;  // 0x34
        hkcdPvsBuilder::SceneQueries::VisibilityConfig m_visCfg;  // 0x38
    };
    typedef hkcdStaticMeshTree<hkcdStaticMeshTreeNormalConfig, hkcdStaticMeshTreeDefaultDataRun> StaticMeshTree;
    typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> StaticTree;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    ~hkcdPvsBuilder();
    int addModel(const hkGeometry &);
    int addInstance(const hkTransformf &, int);
    void buildScene();
    void getSceneDomain(hkAabb &) const;
    hkcdPvsBuilder::SceneQueries * newSceneQueries() const;
    void buildStaticPvsFromCellsToObjects(const hkcdPvsBuilder::StaticPvsBuildConfig &, const hkAabb *, int, int, hkcdStaticPvs &) const;
    hkArray<hkcdPvsBuilder::Model *, hkContainerHeapAllocator> m_models;  // 0x0
    hkArray<hkcdPvsBuilder::Instance, hkContainerHeapAllocator> m_instances;  // 0x10
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> m_sceneTree;  // 0x20
};
