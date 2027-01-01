#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkIntSpaceUtil;
class hknpBody;
class hknpCollisionCacheStream;
class hknpMotion;
class hknpSpaceSplitter;
class hknpWorld;
struct hknpSolverInfo;
template <class T> class hkBlockStream;

class hknpModifierSharedData {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpModifierSharedData);
    void initSt(hknpWorld *);
    hkPadSpu<hkBlockStream<char> *> m_lastFrameContactData;
    hkPadSpu<hknpSpaceSplitter *> m_spaceSplitter;
    hkPadSpu<unsigned int> m_spaceSplitterSize;
    hkPadSpu<const hknpSolverInfo *> m_solverInfo;
    hkSimdFloat32 m_collisionTolerance;
};

class hknpInternalCollideSharedData : public hknpModifierSharedData {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpInternalCollideSharedData);
    hknpInternalCollideSharedData(hknpWorld *);
    hknpInternalCollideSharedData() {}
    hkPadSpu<hknpBody *> m_bodies;
    hkPadSpu<hknpMotion *> m_motions;
    hkPadSpu<hkIntSpaceUtil *> m_intSpaceUtil;
    hkPadSpu<hknpCollisionCacheStream *> m_cacheStreamInPpu;
    hkPadSpu<hknpCollisionCacheStream *> m_cacheStreamIn2Ppu;
    hkPadSpu<hknpCollisionCacheStream *> m_childCacheStreamInPpu;
    hkPadSpu<hknpCollisionCacheStream *> m_childCacheStreamIn2Ppu;
    hkPadSpu<unsigned int> m_enableRebuildCollisionCaches1;
    hkPadSpu<unsigned int> m_enableRebuildCollisionCaches2;
};
