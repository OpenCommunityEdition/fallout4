#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/agent/hkpprocesscollisiondata.h"

class hkpConstraintOwner;
struct hkpAgentEntry;
struct hkpProcessCdPoint;

struct hkpProcessCollisionOutput : public hkpProcessCollisionData {
    struct ContactRef {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ContactRef);
        hkpProcessCdPoint *m_contactPoint;
        hkpAgentEntry *m_agentEntry;
        void *m_agentData;
    };
    struct PotentialInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PotentialInfo);
        void reset() {
            m_firstFreePotentialContact = m_potentialContacts;
            m_firstFreeRepresentativeContact = m_representativeContacts;
        }
        ContactRef *m_firstFreePotentialContact;
        hkpProcessCdPoint **m_firstFreeRepresentativeContact;
        hkpProcessCdPoint *m_representativeContacts[256];
        ContactRef m_potentialContacts[256];
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpProcessCollisionOutput);
    hkpProcessCollisionOutput(hkpConstraintOwner *);
    void reset();
    hkpProcessCdPoint *reserveContactPoints(int) { return m_firstFreeContactPoint; }
    void commitContactPoints(int);
    void uncommitContactPoints(int);
    void abortContactPoints(int) {}
    hkPadSpu<PotentialInfo *> m_potentialContacts;
};
