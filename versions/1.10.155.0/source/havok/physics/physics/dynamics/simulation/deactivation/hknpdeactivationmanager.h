#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/physics/physics/hknptypes.h"

class hkBitField;
class hkUnionFind;
class hknpActivationListener;
class hknpCdPairStream;
class hknpCollisionCacheRange;
class hknpCollisionCacheReader;
class hknpCollisionCacheStream;
class hknpCollisionCacheWriter;
class hknpDeactivatedIsland;
class hknpModifierSharedData;
class hknpSimulationThreadContext;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hknpBodyId;
struct hknpBodyIdPair;
struct hknpDeactivationState;
struct hknpDeactivationThreadData;
struct hknpIdxRange;
struct hknpIslandIdDiscriminant;
struct hknpMotionId;
template <class T, class U, class V> class hkPointerMap;
template <class T, T U, class V> struct hkHandle;
template <class T> class hkFixedArray;
template <class TYPE> class hknpGrid;

class hknpDeactivatedIsland {
public:
    struct ActivationInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ActivationInfo);
        hknpActivationListener *m_activationListener;
        void *m_userData;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpDeactivatedIsland);
    hknpDeactivatedIsland();
    void deleteAllCaches();
    int findActivationInfo(const ActivationInfo &);
    void setIslandId(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> id);
    hknpCollisionCacheRange m_inactiveCaches;
    hknpCollisionCacheRange m_inactiveChildCaches;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;
    hkArray<ActivationInfo, hkContainerHeapAllocator> m_activationListeners;
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_bodyPairsWithoutCache;
    hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> m_islandId;
    hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> m_nextConnectedIslandId;
    hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> m_headConnectedIslandId;
    unsigned short m_garbageIndex;
    hkBool m_useExclusiveCacheRanges;
    hkBool m_isMarkedForActivation;
};

class hknpDeactivationManager {
public:
    enum AddInactiveBodyResult {
        AIB_RESULT_ADD_ACTIVE,
        AIB_RESULT_ADD_INACTIVE,
        AIB_RESULT_ALREADY_HANDLED,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpDeactivationManager);
    hknpDeactivationManager(int);
    ~hknpDeactivationManager();
    void initDeactivationManager(hknpWorld *world) { m_world = world; }
    const hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> &getBodyLinks() const { return m_bodyLinks; }
    void addBodyLink(hknpBodyId, hknpBodyId);
    void removeBodyLink(hknpBodyId, hknpBodyId);
    void reserveNumMotions(int);
    hknpDeactivationState *getAllDeactivationStates();
    void setBodyDeactivation(hknpBodyId, bool);
    void deactivateIsland(const hknpSimulationThreadContext &, hknpDeactivatedIsland *);
    void clearAndTrackIslandForDeactivatingCaches();
    static void deactivateCaches(const hknpSimulationThreadContext &, const hknpModifierSharedData &, bool, hknpCollisionCacheReader &, hknpCollisionCacheStream &, hknpCollisionCacheWriter &, hknpCollisionCacheWriter &, hkArray<hknpBodyIdPair, hkContainerHeapAllocator> &);
    void markBodyForActivation(hknpBodyId);
    void forceIslandOfBodyToDeactivate(hknpBodyId);
    void removeInvalidBodiesScheduledForDeactivation();
    void markIslandForActivation(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>);
    void markIslandsForActivationFromNewPairs(hkBlockStream<hknpBodyIdPair>::Reader *);
    bool isNewlyDeactivatedIslandScheduledForActivation();
    void activateMarkedIslands(bool);
    void moveActivatedCaches(const hknpSimulationThreadContext &, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hkBlockStream<hknpBodyIdPair> *, hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator> *);
    void removeStaticBody(hknpBodyId);
    void garbageCollectInactiveCaches(const hknpSimulationThreadContext &, hknpCollisionCacheStream *, hknpCollisionCacheStream *, bool);
    void garbageCollectAllInactiveCaches(const hknpSimulationThreadContext &, hknpCollisionCacheStream *, hknpCollisionCacheStream *);
    void resetDeactivationFrameCounter(hknpMotionId motionId);
    bool addInactiveBody(hknpBodyId);
    void connectDeactivatedIslands(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>, hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>);
    bool areIslandsConnected(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>, hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>);
    void sortIslandsMarkedForActivation();
    void clearIslandsMarkedForDeactivation();
    hknpWorld *m_world;
    hkArray<hknpDeactivationState, hkContainerHeapAllocator> m_deactivationStates;
    hkArray<hknpDeactivatedIsland *, hkContainerHeapAllocator> m_deactivatedIslands;
    hkArray<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>, hkContainerHeapAllocator> m_freeIslandIds;
    hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> m_bodyLinks;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;
    hkArray<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>, hkContainerHeapAllocator> m_islandsMarkedForActivation;
#if HK_SOURCE_STATE
    hknpDeactivatedIsland *m_newlyDeactivatedIsland;
#else
    hkArray<hknpDeactivatedIsland *, hkContainerHeapAllocator> m_newlyDeactivatedIslands;
#endif
    __declspec(align(16)) hkArray<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>, hkContainerHeapAllocator> m_inactiveIslands;
    int m_totalGarbage;
    int m_garbageIterator;
    int m_garbageIteratorEnd;
    int m_largeIslandSize;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_newActivatedBodyIds;
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_activatedBodyPairsWithoutCache;
    hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator> m_newActivatedCacheRanges;
};

struct __declspec(align(16)) hknpDeactivationThreadData {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpDeactivationThreadData);
    hkBitField m_solverVelOkToDeactivate;
};

class hknpDeactivationStepInfo {
public:
    hknpDeactivationStepInfo(int, int);
private:
    hknpDeactivationStepInfo();
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpDeactivationStepInfo);
    ~hknpDeactivationStepInfo();
    hknpDeactivationThreadData &getThreadData(int);
    void addBodyPair(const hknpWorld &, hknpBodyId, hknpBodyId, const hknpGrid<hknpIdxRange> &);
    void addBodyPairSt(const hknpWorld &, hknpBodyId, hknpBodyId);
    void addAllBodyLinks(const hknpWorld &, const hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> &, const hknpGrid<hknpIdxRange> &);
    void addAllBodyLinksSt(const hknpWorld &, const hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> &);
    void addActiveBodyPairsBegin();
    void addActiveBodyPairs(const hknpCdPairStream &, const hknpGrid<hknpIdxRange> &);
    void addActiveBodyPairs(const hknpCdPairStream &);
    void addActiveBodyPairsEnd();
    void combineActivityBitFields(hkBitField &);
    hknpDeactivatedIsland *createDeactivatedIsland(const hknpWorld &, const hkBitField &, hknpGrid<hknpIdxRange> *, bool);
    hkUnionFind *getUnionFind() { return m_unionFind; }
private:
    hkUnionFind *m_unionFind;
    hkFixedArray<int> *m_buffer;
public:
    hknpDeactivationThreadData m_data[12];
    int m_numBodies;
    int m_numThreads;
    bool m_canAddEdges;
};

#include "havok/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.inl"
