#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1409b4040
// CombatSharedPath::SendMovementRequest   combatsharedpath.cpp:38
namespace f4m_1409b4050 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class CombatSharedObject
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

class CombatMovementRequest : public CombatSharedObject
{
public:
    int32_t Flags;              // 0x10

    uint32_t GetPriority() const { return (Flags >> 29) & 7; }
};

class CombatMovementRequestEvent
{
public:
    CombatMovementRequestEvent(CombatMovementRequest* apRequest) throw();
    ~CombatMovementRequestEvent() throw()
    {
        CombatMovementRequest* held = spRequest;
        if (held && AtomicDecrement(&held->refCount) == 0)
            held->DeleteThis();
    }

    CombatMovementRequest* spRequest;
};

struct CombatInfo_1409b4050 { char pad00[0x48]; uint32_t flags; };

class CombatController
{
public:
    char pad00[0x58];
    CombatInfo_1409b4050* pInfo;    // 0x58

    bool CombatEventSource_NotifyInternal(const CombatMovementRequestEvent& arEvent) throw();
};

class Actor
{
public:
    char pad00[0x328];
    CombatController* pCombatController;   // 0x328
};

extern uint32_t DAT_145a5c828;

namespace CombatSharedPath
{
    bool SendMovementRequest(Actor& arPartner, CombatMovementRequest* apMovementRequest);
}

// src: PC_PDB_2019 0x1409b4050
bool CombatSharedPath::SendMovementRequest(Actor& arPartner, CombatMovementRequest* apMovementRequest)
{
    CombatController* pController = arPartner.pCombatController;
    return !((DAT_145a5c828 & pController->pInfo->flags) > 0)
        && pController->CombatEventSource_NotifyInternal(CombatMovementRequestEvent(apMovementRequest))
        && apMovementRequest->GetPriority() != 3;
}
}   // namespace f4m_1409b4050

// @f4 0x1409b4240
// CombatSharedPath::CreatePartnerFollowPath   combatsharedpath.cpp:69
namespace f4m_1409b4250 {
class Actor;
class NiPoint3;
class BSPathingLocation {
public:
    BSPathingLocation(const NiPoint3&, const BSPathingLocation&);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation&);
    char locationData[0x2b];
    unsigned char flags;
    int locationState;
};
struct PathRequest {
    char requestInfo[0x58];
    BSPathingLocation goal;
    char searchOptions[0xc8];
    float searchDistance;

    void SetGoal(const BSPathingLocation& location) {
        unsigned char savedFlags = goal.flags;
        goal = location;
        goal.flags = savedFlags;
    }
};
struct AvoidNode { float geometry[8];
    AvoidNode(const AvoidNode&); };
class CombatPath {
public:
    virtual void destroy();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void finalize();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual PathRequest* request();
    void CombatPath_AddAvoidNode(const AvoidNode& node);
};
CombatPath* CombatPathUtilities_CreateFollowPath(Actor*, Actor*, float, int64_t);
AvoidNode CombatPathUtilities_CreateActorAvoidNode(const Actor&, float);
extern float DAT_1437218d8;
class CombatSharedPath {
public:
    static CombatPath* CreatePartnerFollowPath(Actor&, Actor&, const NiPoint3&, float);
};

// src: PC_PDB_2019 0x1409b4250
CombatPath* CombatSharedPath::CreatePartnerFollowPath(Actor& actor, Actor& partner,
    const NiPoint3& destination, float searchDistance) {
    CombatPath* path = CombatPathUtilities_CreateFollowPath(&partner, &actor, DAT_1437218d8, 0x16);
    path->CombatPath_AddAvoidNode(CombatPathUtilities_CreateActorAvoidNode(partner, FLT_MAX));
    path->request()->searchDistance = searchDistance;
    path->request()->SetGoal(BSPathingLocation(destination, path->request()->goal));
    path->finalize();
    return path;
}
}   // namespace f4m_1409b4250
