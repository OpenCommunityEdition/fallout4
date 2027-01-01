#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatpath.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSPathingLocation;
class BSPathingSolution;
class BSTArrayHeapAllocator;
class CombatMovementRequest;
template <class T, class U> class BSPointerHandle;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

namespace CombatSharedPath {

enum FLAGS : unsigned __int64 {
    ENABLE = 0x8000,
    RANGED = 0x100000000,
    TARGET_OBSTRUCTED = 0x200000000,
    PARTNER_REQUIRED = 0x400000000,
    CONTINUE_WITHOUT_PARTNER = 0x800000000,
    DISTANCE_OFFSET = 48,
    DISTANCE_MASK = 0xffff,
};

}  // namespace CombatSharedPath

template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT(Actor * apActor, CombatFlagsT<__int64> aParameters);
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QPartner() const;
    virtual void BuildRequest(CombatFlagsT<__int64> aParameters);
    virtual void Update();
    virtual void Start();
    virtual void Queue();
    virtual bool GetPathDestination(BSPathingLocation & arDestination) const;
    virtual bool GetPathDistance(float & arfPathDistance) const;
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    static unsigned int GetClassType();
protected:
    CombatPath::STATE QInternalState() const;
    void SetStates(CombatPath::STATE aeState, CombatPath::STATE aeInternalState);
    void BeginPath();
    void RetryPath();
    bool StartQueuedPath();
    void UpdateQueuedPath();
    void UpdatePartnerSearch();
    void UpdatePartner();
    void UpdatePath();
    void BuildPartnerPath();
    void ClearCurrentPartner();
    bool QInternalFlag(CombatSharedPath::FLAGS aeFlags) const;
    float QPartnerSearchDistance() const;
    const BSPathingLocation & QDestination() const;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    NiPointer<CombatPath> spMeetPartnerPath;
    NiPointer<CombatPath> spPartnerPath;
    NiPointer<CombatPath> spPartnerFollowPath;
    NiPointer<CombatMovementRequest> spMovementRequest;
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> PartnerArray;
    CombatPath::STATE eInternalState;
    CombatFlagsT<int> InternalFlags;
    AITimer UpdateTimer;
    float fPathLength;
    float fFollowPathLength;
};
