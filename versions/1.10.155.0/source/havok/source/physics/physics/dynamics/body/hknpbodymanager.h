#pragma once
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

class hkStringPtr;
class hknpBody;
class hknpBodyManager;
class hknpMotionManager;
class hknpWorld;
struct hkAabb16;
struct hkContainerHeapAllocator;
struct hkResult;
struct hknpBodyCinfo;
template <class T> struct hkMapOperations;

class hknpBodyManager {
public:
    class BodyIterator {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void next();
        bool isValid() const;
        hknpBodyId getBodyId() const;
        const hknpBody & getBody() const;
    private:
        BodyIterator(const hknpBodyManager & manager);
        const hknpBodyManager & m_bodyManager;  // 0x0
        int m_bodyIndex;  // 0x8
    };
    struct PropertyBuffer {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static hknpBodyManager::PropertyBuffer * construct(int, int, const hknpBodyManager::PropertyBuffer *);
        static void destruct(hknpBodyManager::PropertyBuffer *);
        int m_bufferSize;  // 0x0
        int m_propertySize;  // 0x4
        hkBitField m_occupancy;  // 0x8
        void * m_properties;  // 0x20
    };
    enum ScheduledBodyFlagsEnum {
        ADD_ACTIVE = 1,
        ADD_INACTIVE = 4,
        REBUILD_MASS_PROPERTIES = 8,
        DESTROYED = 16,
        MOVED_STATIC = 32,
    };
    struct ScheduledBodyChange {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void clear();
        hknpBodyId m_bodyId;  // 0x0
        hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum, unsigned short> m_scheduledBodyFlags;  // 0x4
        unsigned int m_pendingAddIndex;  // 0x8
    };
    typedef hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum, unsigned short> ScheduledBodyFlags;
    typedef unsigned int BodyIndexType;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpBodyManager(hknpWorld *, hknpBody *, unsigned int);
    ~hknpBodyManager();
    unsigned int getCapacity() const;
    const hknpBody * getBodyBuffer() const;
    hknpBody * accessBodyBuffer();
    bool isFull() const;
    hkBool relocateBodyBuffer(hknpBody *, unsigned int);
    hkResult allocateBody(hknpBodyId);
    hknpBodyId allocateBody();
    void initializeStaticBody(hknpBody *, hknpBodyId, const hknpBodyCinfo &);
    void initializeDynamicBody(hknpBody *, hknpBodyId, const hknpBodyCinfo &);
    void destroyBody(hknpBodyId);
    int freeDestroyedBodyIds();
    unsigned int getNumAllocatedBodies() const;
    hknpBodyId getPeakBodyId() const;
    hknpBodyManager::BodyIterator getBodyIterator() const;
    void rebuildFreeList();
    void getBodyCinfo(hknpBodyId, hknpBodyCinfo &) const;
    const hknpBody & getBody(hknpBodyId id) const;
    hknpBody & accessBody(hknpBodyId id);
    void setBodyName(hknpBodyId, const char *);
    const char * getBodyName(hknpBodyId) const;
    hknpBodyId findBodyByName(const char *);
    void clearProperty(hknpBodyId, unsigned short);
    void clearPropertyFromAllBodies(unsigned short);
    void clearAllPropertiesFromBody(hknpBodyId);
    void clearAllPropertiesFromAllBodies();
    unsigned int getNumActiveBodies() const;
    const hkArray<hknpBodyId, hkContainerHeapAllocator> & getActiveBodies();
    void prefetchActiveBodies();
    void rebuildActiveBodyArray();
    const hkArray<hkAabb16, hkContainerHeapAllocator> & getPreviousAabbs() const;
    hkArray<hkAabb16, hkContainerHeapAllocator> & accessPreviousAabbs();
    unsigned char getCellIndex(hknpBodyId) const;
    void rebuildBodyIdToCellIndexMap();
    void updatePreviousAabbsOfActiveBodies();
    void resetPreviousAabbsAndFlagsOfStaticBodies();
    void checkConsistency() const;
protected:
    void addActiveBodyGroup(hknpBodyId);
    void removeActiveBodyGroup(hknpBodyId);
    void addSingleBodyToActiveGroup(hknpBodyId);
    void removeSingleBodyFromActiveList(hknpBodyId);
    void updateBodyToCellIndexTable(hknpBodyId firstId, unsigned char cellIndex);
    unsigned int removeSingleBodyFromPendingAddLists(hknpBodyId);
    bool isBodyWaitingToBeAdded(hknpBodyId) const;
    void appendToPendingAddList(const hknpBodyId *, int, hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum, unsigned short>);
    void clearPendingAddLists();
    void setScheduledBodyFlags(hknpBodyId, hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum, unsigned short>);
    void clearScheduledBodyFlags(hknpBodyId, hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum, unsigned short>);
    hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum, unsigned short> getScheduledBodyFlags(hknpBodyId) const;
    void clearAllScheduledBodyChanges();
    hknpWorld * m_world;  // 0x0
    hknpMotionManager * m_motionManager;  // 0x8
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;  // 0x10
    hkBool m_bodyBufferIsUserOwned;  // 0x20
    hknpBodyId m_firstFreeBodyId;  // 0x24
    hkArray<hkAabb16, hkContainerHeapAllocator> m_previousAabbs;  // 0x28
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_bodyNames;  // 0x38
    hkMap<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>, hkContainerHeapAllocator> m_propertyMap;  // 0x48
    unsigned int m_numAllocatedBodies;  // 0x58
    unsigned int m_numMarkedBodies;  // 0x5c
    unsigned int m_peakBodyIndex;  // 0x60
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_activeBodyIds;  // 0x68
    hkArray<unsigned char, hkContainerHeapAllocator> m_bodyIdToCellIndexMap;  // 0x78
    hkArray<hknpBodyManager::ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;  // 0x88
    hkArray<unsigned int, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;  // 0x98
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;  // 0xa8
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;  // 0xb8
};
