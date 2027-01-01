#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/physics2012/dynamics/constraint/atom/hkpsimplecontactconstraintatom.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkpEntity;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkpAgent1nSector;
struct hkpSerializedSubTrack1nInfo;

struct hkpSerializedTrack1nInfo {
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSerializedTrack1nInfo);
    hkpSerializedTrack1nInfo(hkFinishLoadedObjectFlag);
    hkpSerializedTrack1nInfo() {}
    ~hkpSerializedTrack1nInfo();
    hkBool isEmpty() const { return hkBool(m_sectors.getSize() == 0); }
    static const hkInternalClassMember Members[];
    hkArray<hkpAgent1nSector *, hkContainerHeapAllocator> m_sectors;
    hkArray<hkpSerializedSubTrack1nInfo *, hkContainerHeapAllocator> m_subTracks;
};

struct hkpSerializedSubTrack1nInfo : public hkpSerializedTrack1nInfo {
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSerializedSubTrack1nInfo);
    hkpSerializedSubTrack1nInfo(hkFinishLoadedObjectFlag);
    hkpSerializedSubTrack1nInfo();
    static const hkInternalClassMember Members[];
    int m_sectorIndex;
    int m_offsetInSector;
};

struct hkpSerializedAgentNnEntry : public hkReferencedObject {
    enum SerializedAgentType {
        INVALID_AGENT_TYPE,
        BOX_BOX_AGENT3,
        CAPSULE_TRIANGLE_AGENT3,
        PRED_GSK_AGENT3,
        PRED_GSK_CYLINDER_AGENT3,
        CONVEX_LIST_AGENT3,
        LIST_AGENT3,
        BV_TREE_AGENT3,
        COLLECTION_COLLECTION_AGENT3,
        COLLECTION_AGENT3,
    };
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkpSerializedAgentNnEntry);
    unsigned int &endianCheckUint32();
    hkpSerializedAgentNnEntry(hkFinishLoadedObjectFlag);
    hkpSerializedAgentNnEntry();
    virtual ~hkpSerializedAgentNnEntry();
    static const hkInternalClassMember Members[];
    hkpEntity *m_bodyA;
    hkpEntity *m_bodyB;
    unsigned __int64 m_bodyAId;
    unsigned __int64 m_bodyBId;
    hkBool m_useEntityIds;
    hkEnum<SerializedAgentType, signed char> m_agentType;
    __declspec(align(16)) hkpSimpleContactConstraintAtom m_atom;
    hkArray<unsigned char, hkContainerHeapAllocator> m_propertiesStream;
    hkArray<hkContactPoint, hkContainerHeapAllocator> m_contactPoints;
    hkArray<unsigned char, hkContainerHeapAllocator> m_cpIdMgr;
    unsigned char m_nnEntryData[192];
    hkpSerializedTrack1nInfo m_trackInfo;
    unsigned char m_endianCheckBuffer[4];
    unsigned int m_version;
};
