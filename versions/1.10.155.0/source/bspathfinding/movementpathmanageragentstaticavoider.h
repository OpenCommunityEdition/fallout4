#pragma once
#include "bspathfinding/imovementdebugrenderinginterface.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/imovementpathmanageragent.h"
#include "bspathfinding/imovementstaticavoider.h"
#include "bspathfinding/movementerror.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSPathingRequest;
class BSPathingSolution;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
struct MovementPathManagerAgentReturnData;
struct MovementPathManagerUpdateData;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class MovementPathManagerAgentStaticAvoider : public MovementPathManagerAgent, public IMovementQueryStaticAvoider, public IMovementSetStaticAvoider
#ifdef BETAVERSION
    , public IMovementDebugRenderingInterface
#endif
{
public:
    enum STATE {
        IDLE,
        IGNORING,
    };
    MovementPathManagerAgentStaticAvoider();
    virtual ~MovementPathManagerAgentStaticAvoider();
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual void Activate();
    virtual void Init(BSPathingStreamRead &);
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData & arUpdateData, MovementPathManagerAgentReturnData & arReturnData);
    virtual void AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest);
    virtual void ClearPath();
    virtual const MovementErrorTracker & GetErrorTracker() const;
    virtual bool GetIsBlocked() const;
    virtual bool GetHadTimeToFindErrors() const;
    virtual void ResetErrorTracker();
    virtual void SetTriggerPathFailure(bool abTriggerFailures);
    virtual void SaveGame(BSPathingStreamWrite & arStream) const;
    virtual void LoadGame(BSPathingStreamRead & arStream);
#ifdef BETAVERSION
    virtual IMovementDebugRenderingInterface *GetDebugRenderingInterface();
    virtual void EnableDebugRendering();
    virtual void DisableDebugRendering();
#endif
    const MovementErrorTracker & QErrorTracker() const { return ErrorTracker; }
private:
    unsigned int MyID;  // 0x30
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x38
    MovementErrorTracker ErrorTracker;  // 0x40
    BSTSmallArray<BSPathingAvoidNode, 1> AvoidNodes;  // 0x78
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0xb0
    float fErrorDistanceThreshold;  // 0xb8
    float fErrorTimeThreshold;  // 0xbc
    MovementPathManagerAgentStaticAvoider::STATE eState;  // 0xc0
#ifdef BETAVERSION
    NiPointer<NiNode> spDebugGeometry;
#endif
#ifdef BETAVERSION
private:
    void ClearDebugGeometry();
    void CreateDebugGeometry();
#endif
};
