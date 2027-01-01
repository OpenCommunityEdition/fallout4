#pragma once
#include "bscore/bstarray.h"
#include "bspathfinding/bspathingsolution.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/combatbehaviormovementrequest.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatpath.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSPathingLocation;
class BSPathingSolution;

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

bool FindPartner(Actor &arActor, CombatFlagsT<__int64> aParameters, BSTArray<BSPointerHandle<Actor> > &arPartnerArray);
bool SendMovementRequest(Actor &arPartner, CombatMovementRequest *apMovementRequest);
CombatPath *CreatePartnerPath(const Actor &arActor, Actor &arPartner, const CombatPathingRequest &arRequest,
                              const BSPathingLocation &arStart, const BSPathingLocation &arDestination, float afSearchDistance);
CombatPath *CreatePartnerFollowPath(Actor &arActor, Actor &arPartner, const NiPoint3 &arDestination, float afSearchDistance);
BSPointerHandle<Actor> GetPartner(const CombatPath &arPath);

// The parameters for a path that two actors share, who stay at the distance from each other.
inline CombatFlagsT<__int64> Parameters(CombatFlagsT<__int64> aParameters, float afDistance) {
    aParameters.Set(ENABLE, true);
    aParameters.SetValue(DISTANCE_OFFSET, DISTANCE_MASK, static_cast<unsigned int>(afDistance));
    return aParameters;
}

}  // namespace CombatSharedPath

// A path of class T that an actor follows together with a partner. They meet first, and then one of them leads.
template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT(Actor *apActor, CombatFlagsT<__int64> aParameters);
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    BSPointerHandle<Actor> QPartner() const {
        return PartnerArray.QSize() ? PartnerArray.GetFirst() : BSUntypedPointerHandle<>::hNull;
    }
    virtual void BuildRequest(CombatFlagsT<__int64> aParameters);
    virtual void Update();
    virtual void Start();
    virtual void Queue();
    virtual bool GetPathDestination(BSPathingLocation &arDestination) const;
    virtual bool GetPathDistance(float &arfPathDistance) const;
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText &arDebugText) const;
#endif
    virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatSharedPath") ^ T::GetClassType();
        return uiclassType;
    }
protected:
    CombatPath::STATE QInternalState() const { return eInternalState; }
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
    // The upper half of the parameters is kept in the internal flags.
    bool QInternalFlag(CombatSharedPath::FLAGS aeFlags) const { return InternalFlags.Check(static_cast<int>(aeFlags >> 32)); }
    float QPartnerSearchDistance() const { return 0.0f; }
    const BSPathingLocation &QDestination() const { return spPath->GetLastNode()->GetLocation(); }
    BSTSmartPointer<BSPathingSolution> spPath;
    NiPointer<CombatPath> spMeetPartnerPath;
    NiPointer<CombatPath> spPartnerPath;
    NiPointer<CombatPath> spPartnerFollowPath;
    NiPointer<CombatMovementRequest> spMovementRequest;
    BSTArray<BSPointerHandle<Actor>> PartnerArray;
    CombatPath::STATE eInternalState;
    CombatFlagsT<int> InternalFlags;
    AITimer UpdateTimer;
    float fPathLength;
    float fFollowPathLength;
};

#include "game/ai/combat/combatsharedpath.inl"
