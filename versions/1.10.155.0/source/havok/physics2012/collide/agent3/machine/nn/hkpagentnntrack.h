#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/agent3/hkpagent3.h"

class hkpCollidable;
class hkpContactMgr;
class hkpLinkedCollidable;

enum hkpAgentNnTrackType {
    HK_AGENT3_INVALID_TRACK,
    HK_AGENT3_MIDPHASE_TRACK,
    HK_AGENT3_NARROWPHASE_TRACK,
};

struct hkpAgentNnEntry : public hkpAgentEntry {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAgentNnEntry);
    hkpCollidable *getCollidableA();
    hkpCollidable *getCollidableB();
    unsigned short m_agentIndexOnCollidable[2];
    hkpContactMgr *m_contactMgr;
    unsigned char m_collisionQualityIndex;
    unsigned char m_forceCollideOntoPpu;
    hkEnum<hkpAgentNnTrackType, unsigned char> m_nnTrackType;
    unsigned char m_padding;
    hkpLinkedCollidable *m_collidable[2];
};

struct hkpAgentNnSector {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAgentNnSector);
    hkpAgentNnEntry *getBegin();
    hkpAgentNnEntry *getEnd();
    unsigned char m_data[960];
};

struct hkpAgentNnTrack {
    hkpAgentNnTrack(hkpAgentNnTrackType);
    int getSectorSize(int) const;
    unsigned int getAgentSize() const { return m_nnTrackType.val() * 5 << 4; }
    static unsigned int getAgentSize(hkpAgentNnTrackType);
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAgentNnTrack);
    unsigned short m_bytesUsedInLastSector;
    hkEnum<hkpAgentNnTrackType, unsigned char> m_nnTrackType;
    unsigned char m_padding;
    hkInplaceArray<hkpAgentNnSector *, 1, hkContainerHeapAllocator> m_sectors;
};
