#pragma once
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSPathingSolution;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatPath;
class CombatPathBuilder;
class CombatPathStartedEvent;
class CombatPathTeleportEvent;
class CombatPathingRequest;
class CombatTargetSelector;
struct BSFastNavmeshEdgeHandle;
template <class T, class U> class AStarNode;
template <class T, class U> struct BSTTuple;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class CombatPathingSearchPolicyTunnel;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

template <class T>
class CombatPathingSearchPolicyTunnel : public T {
    // TODO CombatPathingSearchPolicyTunnel: its parameters differ between instantiations
public:
    void Setup(CombatNavmeshSearch * apSearch);
    bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * apNode, BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> > & arConnectionArray);
    float CalculateCost(const CombatNavmeshSearchNode & arStartLocation, const CombatNavmeshSearchNode & arEndLocation, const BSFastNavmeshEdgeHandle & arConnection, float afDistance);
    bool QTunneled() const;
protected:
    float fTunnelCost;
    bool bTunneled;
};

template <class T, class U>
class CombatNavmeshSearchTunnel : public CombatNavmeshSearchT<T, CombatPathingSearchPolicyTunnel<U> > {
public:
    CombatNavmeshSearchTunnel(CombatPathBuilder * apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest);
    virtual CombatNavmeshSearch::STATE Search();
};

class CombatTunnelPathController : public CombatPathController {
public:
    enum FLAGS {
        STARTED = 1,
    };
    CombatTunnelPathController(Actor * apActor);
    CombatTunnelPathController();
    virtual ~CombatTunnelPathController();
    bool QFlag(int aFlags) const;
    bool QFlags(int) const;
    void SetFlag(int aFlags, bool abValue);
    virtual void Init(CombatPath * apPath);
    virtual void Start(CombatPath *);
    virtual void Update(CombatPath * apPath);
    void ProcessEvent(const CombatPathStartedEvent & arEvent);
    void ProcessEvent(const CombatPathTeleportEvent & arEvent);
    static float CalculateTunnelCost(const CombatPathingRequest & arRequest);
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatTunnelPathController");
        return uiclassType;
    }
protected:
    void EnterTunnel(Actor * apActor, CombatPath * apPath);
    void ExitTunnel(Actor * apActor, CombatPath * apPath);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x18
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;  // 0x20
    NiPointer<CombatTargetSelector> spTargetSelector;  // 0x28
    AITimer TunnelTimer;  // 0x30
    AITimer UpdateTimer;  // 0x38
    CombatFlagsT<int> Flags;  // 0x40
};
