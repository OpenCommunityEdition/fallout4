#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/source/common/base/types/hkbasetypes.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initSt(hknpWorld *);
    hkPadSpu<hkBlockStream<char> *> m_lastFrameContactData;  // 0x0
    hkPadSpu<hknpSpaceSplitter *> m_spaceSplitter;  // 0x8
    hkPadSpu<unsigned int> m_spaceSplitterSize;  // 0x10
    hkPadSpu<const hknpSolverInfo *> m_solverInfo;  // 0x18
    hkSimdFloat32 m_collisionTolerance;  // 0x20
};

class hknpInternalCollideSharedData : public hknpModifierSharedData {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpInternalCollideSharedData(hknpWorld *);
    hknpInternalCollideSharedData();
    hkPadSpu<hknpBody *> m_bodies;  // 0x30
    hkPadSpu<hknpMotion *> m_motions;  // 0x38
    hkPadSpu<hkIntSpaceUtil *> m_intSpaceUtil;  // 0x40
    hkPadSpu<hknpCollisionCacheStream *> m_cacheStreamInPpu;  // 0x48
    hkPadSpu<hknpCollisionCacheStream *> m_cacheStreamIn2Ppu;  // 0x50
    hkPadSpu<hknpCollisionCacheStream *> m_childCacheStreamInPpu;  // 0x58
    hkPadSpu<hknpCollisionCacheStream *> m_childCacheStreamIn2Ppu;  // 0x60
    hkPadSpu<unsigned int> m_enableRebuildCollisionCaches1;  // 0x68
    hkPadSpu<unsigned int> m_enableRebuildCollisionCaches2;  // 0x6c
};
