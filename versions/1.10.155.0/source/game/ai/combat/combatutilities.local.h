#pragma once
#include "bscore/bscoretypes.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "havok/source/physics/physics/collide/query/collector/hknpclosesthitcollector.h"

class EquippedItem;
class TESObjectREFR;
class hknpBSWorld;
struct BSFastNavmeshEdgeHandle;
struct hknpCollisionResult;

class ProjectileLOSCollector : public hknpClosestHitCollector {
public:
    ProjectileLOSCollector(const hknpBSWorld * apWorld, float afProjectileForce);
    virtual void addHit(const hknpCollisionResult & arHit);
protected:
    const hknpBSWorld * pWorld;  // 0x90
    float fProjectileForce;  // 0x98
};

class CheckMagicFunctor {
public:
    enum FLAGS {
        SPELL = 1,
        SHOUT,
        STAFF = 4,
        SCROLL = 8,
        FOUND = -2147483648,
    };
private:
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(int aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
public:
    CheckMagicFunctor(CombatFlagsT<int> aFlags);
    BSContainer::ForEachResult operator()(const EquippedItem & arItem);
    bool QMagic() const;
protected:
    CombatFlagsT<int> Flags;  // 0x0
};

namespace CombatNavmeshUtilities {

struct CheckNavmeshLineOfSightFilter {
    bool operator()(const BSFastNavmeshEdgeHandle &, const BSFastNavmeshEdgeHandle &, const EDGE_EXTRA_INFO_TYPE) const;
};

struct CheckPathingLineOfSightFilter {
    bool operator()(const BSFastNavmeshEdgeHandle &, const BSFastNavmeshEdgeHandle &, const EDGE_EXTRA_INFO_TYPE) const;
};

class CheckStraightPathLineOfSightFilter : public CombatPathingSearchPolicyStandard {
public:
    CheckStraightPathLineOfSightFilter(TESObjectREFR * apRef);
    bool operator()(const BSFastNavmeshEdgeHandle & arStartEdge, const BSFastNavmeshEdgeHandle & arEndEdge, const EDGE_EXTRA_INFO_TYPE aEdgeType) const;
};

}  // namespace CombatNavmeshUtilities
