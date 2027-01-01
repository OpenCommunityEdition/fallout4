#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/utilities/dynamics/savecontactpoints/hkpserializedagentnnentry.h"

class hkBool;
class hkVector4f;
class hkpConstraintOwner;
class hkpDynamicsContactMgr;
class hkpEntity;
class hkpPhysicsSystemWithContacts;
class hkpWorld;
struct hkContainerHeapAllocator;
struct hkResult;
struct hkpAgent1nSector;
struct hkpAgent1nTrack;
struct hkpAgent3ProcessInput;
struct hkpAgentEntry;
struct hkpAgentNnEntry;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;
struct hkpSerializedTrack1nInfo;
template <class T, class U> class hkArray;

class hkpSaveContactPointsUtil {
public:
    struct SavePointsInput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SavePointsInput);
        SavePointsInput();
        bool m_useEntityIds;
        unsigned __int64 (*m_getIdForEntity)(const hkpEntity *);
    };
    struct LoadPointsInput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(LoadPointsInput);
        LoadPointsInput();
        bool m_removeSerializedAgentsWhenLoaded;
        bool m_zeroUserDataInContactPointProperties;
        hkpEntity *(*m_getEntityFromId)(unsigned __int64);
        bool m_fireContactPointAddedCallbacks;
        bool m_fireContactPointCallbacks;
        bool m_passCollidablePointersInCollisionCallbacks;
    };
    class EntitySelector {
    public:
        virtual ~EntitySelector() {}
        virtual unsigned int isEntityOk(const hkpEntity *) = 0;
    };
    typedef unsigned __int64 (*GetIdForEntityFunc)(const hkpEntity *);
    typedef hkpEntity *(*GetEntityFromIdFunc)(unsigned __int64);
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSaveContactPointsUtil);
    static void saveContactPoints(const SavePointsInput &, const hkpAgentNnEntry **, int, hkpPhysicsSystemWithContacts *);
    static void saveContactPoints(const SavePointsInput &, const hkpEntity **, int, hkpPhysicsSystemWithContacts *);
    static void saveContactPoints(const SavePointsInput &, const hkpWorld *, hkpPhysicsSystemWithContacts *);
    static void loadContactPoints(const LoadPointsInput &, hkpPhysicsSystemWithContacts *, hkpEntity **, int);
    static void loadContactPoints(const LoadPointsInput &, hkpPhysicsSystemWithContacts *, hkpWorld *);
private:
    static void loadContactPointsInternal(const LoadPointsInput &, hkpPhysicsSystemWithContacts *, hkpWorld *, EntitySelector &);
    static hkResult serializeCollisionEntry(const SavePointsInput &, const hkpAgentNnEntry *, const hkpProcessCollisionInput *, hkpSerializedAgentNnEntry &);
    static hkResult deserializeCollisionEntry(const LoadPointsInput &, const hkpSerializedAgentNnEntry &, hkpEntity *, hkpEntity *, const hkpProcessCollisionInput *, hkpAgentNnEntry *);
    static hkResult serializeEntry(const hkpAgentEntry *, hkBool, const hkpProcessCollisionInput *, int &, hkpSerializedAgentNnEntry::SerializedAgentType &, const hkpAgent1nTrack *&, hkpSerializedTrack1nInfo &);
    static hkResult destroyOldEntry(const hkpSerializedAgentNnEntry::SerializedAgentType, const hkpProcessCollisionInput *, hkpDynamicsContactMgr *, hkpConstraintOwner *, hkpAgentNnEntry *);
    static hkResult deserializeEntry(const hkpSerializedAgentNnEntry &, const hkpSerializedAgentNnEntry::SerializedAgentType, const hkpSerializedTrack1nInfo &, const hkpProcessCollisionInput *, hkpAgentNnEntry *);
    static hkResult serialize1nTrack(const hkArray<hkpAgent1nSector *, hkContainerHeapAllocator> &, const hkpProcessCollisionInput *, hkpSerializedTrack1nInfo &);
    static hkResult deserialize1nTrack(const hkpSerializedTrack1nInfo &, const hkpProcessCollisionInput *, hkArray<hkpAgent1nSector *, hkContainerHeapAllocator> &);
    static hkpSerializedAgentNnEntry::SerializedAgentType getSerializedAgentType(void *(*)(const hkpAgent3ProcessInput &, hkpAgentEntry *, void *, hkVector4f *, hkpProcessCollisionOutput &));
};
