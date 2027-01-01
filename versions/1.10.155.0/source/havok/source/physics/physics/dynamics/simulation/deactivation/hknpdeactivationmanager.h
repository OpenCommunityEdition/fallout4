#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/hknptypes.h"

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
template <class T, int U, class V> struct hkHandle;
template <class T> class hkFixedArray;
template <class T> class hknpGrid;

class hknpDeactivatedIsland {
public:
    struct ActivationInfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hknpActivationListener * m_activationListener;  // 0x0
        void * m_userData;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpDeactivatedIsland();
    void deleteAllCaches();
    int findActivationInfo(const hknpDeactivatedIsland::ActivationInfo &);
    void setIslandId(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>);
    hknpCollisionCacheRange m_inactiveCaches;  // 0x0
    hknpCollisionCacheRange m_inactiveChildCaches;  // 0x10
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;  // 0x20
    hkArray<hknpDeactivatedIsland::ActivationInfo, hkContainerHeapAllocator> m_activationListeners;  // 0x30
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_bodyPairsWithoutCache;  // 0x40
    hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> m_islandId;  // 0x50
    hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> m_nextConnectedIslandId;  // 0x52
    hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> m_headConnectedIslandId;  // 0x54
    unsigned short m_garbageIndex;  // 0x56
    hkBool m_useExclusiveCacheRanges;  // 0x58
    hkBool m_isMarkedForActivation;  // 0x59
};

class hknpDeactivationManager {
public:
    enum AddInactiveBodyResult {
        AIB_RESULT_ADD_ACTIVE,
        AIB_RESULT_ADD_INACTIVE,
        AIB_RESULT_ALREADY_HANDLED,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpDeactivationManager(int);
    ~hknpDeactivationManager();
    void initDeactivationManager(hknpWorld *);
    const hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> & getBodyLinks() const;
    void addBodyLink(hknpBodyId, hknpBodyId);
    void removeBodyLink(hknpBodyId, hknpBodyId);
    void reserveNumMotions(int);
    hknpDeactivationState * getAllDeactivationStates();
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
    void resetDeactivationFrameCounter(hknpMotionId);
    bool addInactiveBody(hknpBodyId);
    void connectDeactivatedIslands(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>, hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>);
    bool areIslandsConnected(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>, hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>);
    void sortIslandsMarkedForActivation();
    void clearIslandsMarkedForDeactivation();
    hknpWorld * m_world;  // 0x0
    hkArray<hknpDeactivationState, hkContainerHeapAllocator> m_deactivationStates;  // 0x8
    hkArray<hknpDeactivatedIsland *, hkContainerHeapAllocator> m_deactivatedIslands;  // 0x18
    hkArray<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>, hkContainerHeapAllocator> m_freeIslandIds;  // 0x28
    hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> m_bodyLinks;  // 0x38
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;  // 0x48
    hkArray<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>, hkContainerHeapAllocator> m_islandsMarkedForActivation;  // 0x58
    hknpDeactivatedIsland * m_newlyDeactivatedIsland;  // 0x68
    hkArray<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>, hkContainerHeapAllocator> m_inactiveIslands;  // 0x70
    int m_totalGarbage;  // 0x80
    int m_garbageIterator;  // 0x84
    int m_garbageIteratorEnd;  // 0x88
    int m_largeIslandSize;  // 0x8c
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_newActivatedBodyIds;  // 0x90
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_activatedBodyPairsWithoutCache;  // 0xa0
    hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator> m_newActivatedCacheRanges;  // 0xb0
};

struct hknpDeactivationThreadData {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkBitField m_solverVelOkToDeactivate;  // 0x0
};

class hknpDeactivationStepInfo {
public:
    hknpDeactivationStepInfo(int, int);
private:
    hknpDeactivationStepInfo();
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    ~hknpDeactivationStepInfo();
    hknpDeactivationThreadData & getThreadData(int);
    void addBodyPair(const hknpWorld &, hknpBodyId, hknpBodyId, const hknpGrid<hknpIdxRange> &);
    void addBodyPairSt(const hknpWorld &, hknpBodyId, hknpBodyId);
    void addAllBodyLinks(const hknpWorld &, const hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> &, const hknpGrid<hknpIdxRange> &);
    void addAllBodyLinksSt(const hknpWorld &, const hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> &);
    void addActiveBodyPairsBegin();
    void addActiveBodyPairs(const hknpCdPairStream &, const hknpGrid<hknpIdxRange> &);
    void addActiveBodyPairs(const hknpCdPairStream &);
    void addActiveBodyPairsEnd();
    void combineActivityBitFields(hkBitField &);
    hknpDeactivatedIsland * createDeactivatedIsland(const hknpWorld &, const hkBitField &, hknpGrid<hknpIdxRange> *, bool);
    hkUnionFind * getUnionFind();
private:
    hkUnionFind * m_unionFind;  // 0x0
    hkFixedArray<int> * m_buffer;  // 0x8
public:
    hknpDeactivationThreadData m_data[12];  // 0x10
    int m_numBodies;  // 0x190
    int m_numThreads;  // 0x194
    bool m_canAddEdges;  // 0x198
};
