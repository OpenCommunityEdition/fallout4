#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"

class hkLocalFrame;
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
    friend class hknpWorld;
    friend class hknpMotionManager;
public:
    class BodyIterator {
    public:
        friend class hknpBodyManager;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BodyIterator);
        void next();
        bool isValid() const { return m_bodyIndex != -1; }
        hknpBodyId getBodyId() const;
        const hknpBody &getBody() const;
    private:
        BodyIterator(const hknpBodyManager &manager);
        const hknpBodyManager &m_bodyManager;
        int m_bodyIndex;
    };
    struct PropertyBuffer {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PropertyBuffer);
        static PropertyBuffer *construct(int, int, const PropertyBuffer *);
        static void destruct(PropertyBuffer *);
        int m_bufferSize;
        int m_propertySize;
        hkBitField m_occupancy;
        void *m_properties;
    };
    enum ScheduledBodyFlagsEnum {
        ADD_ACTIVE = 1,
        ADD_INACTIVE = 4,
        REBUILD_MASS_PROPERTIES = 8,
        DESTROYED = 16,
        MOVED_STATIC = 32,
    };
    struct ScheduledBodyChange {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ScheduledBodyChange);
        void clear();
        hknpBodyId m_bodyId;
        hkFlags<ScheduledBodyFlagsEnum, unsigned short> m_scheduledBodyFlags;
        unsigned int m_pendingAddIndex;
    };
    typedef hkFlags<ScheduledBodyFlagsEnum, unsigned short> ScheduledBodyFlags;
    typedef unsigned int BodyIndexType;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpBodyManager);
    template <class T>
    T *getProperty(hknpBodyId bodyId, unsigned short key) const;
    template <class T>
    void setProperty(hknpBodyId bodyId, unsigned short key, const T &value);
    hknpBodyManager(hknpWorld *, hknpBody *, unsigned int);
    ~hknpBodyManager();
    unsigned int getCapacity() const;
    const hknpBody *getBodyBuffer() const;
    hknpBody *accessBodyBuffer();
    bool isFull() const;
    hkBool relocateBodyBuffer(hknpBody *, unsigned int);
    hkResult allocateBody(hknpBodyId);
    hknpBodyId allocateBody();
    void initializeStaticBody(hknpBody *, hknpBodyId, const hknpBodyCinfo &);
    void initializeDynamicBody(hknpBody *, hknpBodyId, const hknpBodyCinfo &);
    void destroyBody(hknpBodyId id);
    int freeDestroyedBodyIds();
    unsigned int getNumAllocatedBodies() const { return m_numAllocatedBodies; }
    hknpBodyId getPeakBodyId() const;
    BodyIterator getBodyIterator() const;
    void rebuildFreeList();
    void getBodyCinfo(hknpBodyId, hknpBodyCinfo &) const;
    const hknpBody &getBody(hknpBodyId id) const;
    hknpBody &accessBody(hknpBodyId id);
    void setBodyName(hknpBodyId, const char *);
    const char *getBodyName(hknpBodyId id) const;
    hknpBodyId findBodyByName(const char *);
    void clearProperty(hknpBodyId, unsigned short);
    void clearPropertyFromAllBodies(unsigned short);
    void clearAllPropertiesFromBody(hknpBodyId);
    void clearAllPropertiesFromAllBodies();
    unsigned int getNumActiveBodies() const;
    const hkArray<hknpBodyId, hkContainerHeapAllocator> &getActiveBodies();
    void prefetchActiveBodies();
    void rebuildActiveBodyArray();
    const hkArray<hkAabb16, hkContainerHeapAllocator> &getPreviousAabbs() const { return m_previousAabbs; }
    hkArray<hkAabb16, hkContainerHeapAllocator> &accessPreviousAabbs() { return m_previousAabbs; }
    unsigned char getCellIndex(hknpBodyId bodyId) const;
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
    unsigned int removeSingleBodyFromPendingAddLists(hknpBodyId id);
    bool isBodyWaitingToBeAdded(hknpBodyId id) const;
    void appendToPendingAddList(const hknpBodyId *, int, hkFlags<ScheduledBodyFlagsEnum, unsigned short>);
    void clearPendingAddLists();
    void setScheduledBodyFlags(hknpBodyId id, hkFlags<ScheduledBodyFlagsEnum, unsigned short> flags);
    void clearScheduledBodyFlags(hknpBodyId, hkFlags<ScheduledBodyFlagsEnum, unsigned short>);
    hkFlags<ScheduledBodyFlagsEnum, unsigned short> getScheduledBodyFlags(hknpBodyId) const;
    void clearAllScheduledBodyChanges();
    hknpWorld *m_world;
    hknpMotionManager *m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer *, hkMapOperations<unsigned short>, hkContainerHeapAllocator> m_propertyMap;
    unsigned int m_numAllocatedBodies;
    unsigned int m_numMarkedBodies;
    unsigned int m_peakBodyIndex;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_activeBodyIds;
    hkArray<unsigned char, hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<unsigned int, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};

#include "havok/physics/physics/dynamics/body/hknpbodymanager.inl"
