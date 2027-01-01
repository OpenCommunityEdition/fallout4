#pragma once
#include "havok/common/base/debugutil/multithreadcheck/hkmultithreadcheck.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkAabb;
class hkCriticalSection;
class hkpBroadPhaseCastCollector;
class hkpBroadPhaseHandle;
class hkpBroadPhaseHandlePair;
class hkpCollidable;
struct hkAabbUint32;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;
template <class T> class hkArrayBase;

class hkpBroadPhase : public hkReferencedObject {
public:
    enum BroadPhaseType {
        BROADPHASE_16BIT,
        BROADPHASE_32BIT,
        BROADPHASE_TREE_16BIT,
        BROADPHASE_TREE_32BIT,
    };
    enum Capabilities {
        SUPPORT_SPU_RAY_CAST = 1,
        SUPPORT_SPU_LINEAR_CAST,
        SUPPORT_SPU_AABB_QUERY = 4,
        SUPPORT_SPU_CLOSEST_POINTS = 8,
        SUPPORT_SPU_CHAR_PROXY_INT = 16,
        SUPPORT_FLOAT_AABB = 32,
        ISA_SWEEP_AND_PRUNE = 0x1000,
    };
    struct hkpCastRayInput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCastRayInput);
        hkpCastRayInput();
        hkVector4f m_from;
        int m_numCasts;
        const hkVector4f *m_toBase;
        int m_toStriding;
        const char *m_aabbCacheInfo;
    };
    struct hkpCastAabbInput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCastAabbInput);
        hkpCastAabbInput();
        hkVector4f m_from;
        hkVector4f m_to;
        hkVector4f m_halfExtents;
        const char *m_aabbCacheInfo;
    };
    class Enable32BitBroadPhase {
    public:
        Enable32BitBroadPhase();
        ~Enable32BitBroadPhase();
    private:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Enable32BitBroadPhase);
    public:
        hkpBroadPhase *(*m_originalCreateBroadPhaseFunc)(const hkVector4f &, const hkVector4f &, int);
    };
    class Enable32BitTreeBroadPhase {
    public:
        Enable32BitTreeBroadPhase();
        ~Enable32BitTreeBroadPhase();
    private:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Enable32BitTreeBroadPhase);
    public:
        hkpBroadPhase *(*m_originalCreateBroadPhaseFunc)(hkpBroadPhase *);
    };
    class Enable32BitHybridBroadPhase {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Enable32BitHybridBroadPhase);
        Enable32BitBroadPhase m_enable32BitBroadPhase;
        Enable32BitTreeBroadPhase m_enable32BitTreeBroadPhase;
    };
    typedef hkpBroadPhase *(*createSweepAndPruneBroadPhaseFunc)(const hkVector4f &, const hkVector4f &, int);
    typedef hkpBroadPhase *(*createTreeBroadPhaseFunc)(hkpBroadPhase *);
    typedef void (*updateTreeBroadPhaseFunc)(hkpBroadPhase *, float);
    virtual BroadPhaseType getType() const = 0;
    virtual const hkpBroadPhase *getCapabilityDelegate(Capabilities) const;
    virtual void addObject(hkpBroadPhaseHandle *, const hkAabbUint32 &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &, bool) = 0;
    virtual void addObject(hkpBroadPhaseHandle *, const hkAabb &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &, bool) = 0;
    virtual void addObjectBatch(const hkArrayBase<hkpBroadPhaseHandle *> &, const hkArrayBase<hkAabb> &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &) = 0;
    virtual void removeObject(hkpBroadPhaseHandle *, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &) = 0;
    virtual void removeObjectBatch(const hkArrayBase<hkpBroadPhaseHandle *> &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &) = 0;
    virtual int getNumObjects() const = 0;
    virtual void updateAabbs(hkpBroadPhaseHandle **, const hkAabb *, int, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &) = 0;
    virtual void updateAabbsUint32(hkpBroadPhaseHandle **, const hkAabbUint32 *, int, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &) = 0;
    virtual void defragment() = 0;
    virtual void checkDeterminism() {}
    virtual void getAllAabbs(hkArray<hkAabb, hkContainerHeapAllocator> &) const = 0;
    virtual void getAabb(const hkpBroadPhaseHandle *, hkAabb &) const = 0;
    virtual void getExtents(hkVector4f &, hkVector4f &) const = 0;
    virtual void querySingleAabb(const hkAabb &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &) const = 0;
    virtual void reQuerySingleObject(const hkpBroadPhaseHandle *, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &) const = 0;
    virtual void querySingleAabbWithCollector(const hkAabb &, hkpBroadPhaseCastCollector *) const = 0;
    virtual bool areAabbsOverlapping(const hkpBroadPhaseHandle *, const hkpBroadPhaseHandle *) const = 0;
    virtual void shiftAllObjects(const hkVector4f &, hkVector4f &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &) = 0;
    virtual void shiftBroadPhase(const hkVector4f &, hkVector4f &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &) = 0;
    virtual void getOffsetLowHigh32bit(hkVector4f &, hkVector4f &) const = 0;
    virtual void castRay(const hkpCastRayInput &, hkpBroadPhaseCastCollector *, int) const = 0;
    virtual int getAabbCacheSize() const = 0;
    virtual void calcAabbCache(const hkAabb &, char *) const = 0;
    virtual void calcAabbCache(const hkArrayBase<hkpCollidable *> &, char *) const = 0;
    virtual void castAabb(const hkpCastAabbInput &, hkpBroadPhaseCastCollector &) const = 0;
    virtual void set32BitOffsetAndScale(const hkVector4f &, const hkVector4f &, const hkVector4f &) = 0;
    hkpBroadPhase(BroadPhaseType, int, int);
    virtual ~hkpBroadPhase();
    HK_DECLARE_CLASS_ALLOCATOR(hkpBroadPhase);
    void enableMultiThreading(int);
    const hkMultiThreadCheck &getMultiThreadCheck() const;
    hkMultiThreadCheck &getMultiThreadCheck() { return m_multiThreadCheck; }
    void markForRead() const;
    void markForWrite() {}
    void unmarkForRead() const;
    void unmarkForWrite() {}
    void lock() {
        if (m_criticalSection)
            lockImplementation();
    }
    void unlock() {
        if (m_criticalSection)
            unlockImplementation();
    }
protected:
    void lockImplementation();
    void unlockImplementation();
public:
    static hkpBroadPhase *(*s_createSweepAndPruneBroadPhaseFunction)(const hkVector4f &, const hkVector4f &, int);
    static hkpBroadPhase *(*s_createTreeBroadPhaseFunction)(hkpBroadPhase *);
    static void (*s_updateTreeBroadPhaseFunction)(hkpBroadPhase *, float);
    static void (*s_updateTreeBroadPhaseFunction32)(hkpBroadPhase *, float);
    const unsigned short m_type;
    const unsigned short m_size;
    const unsigned int m_caps;
protected:
    hkMultiThreadCheck m_multiThreadCheck;
    hkCriticalSection *m_criticalSection;
};
