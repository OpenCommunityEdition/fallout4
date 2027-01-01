#pragma once
#include "bspathfinding/imovementdebugrenderinginterface.h"
#include "bscore/bsreadwritelock.h"
#include "bspathfinding/imovementpathmanageragent.h"
#include "bspathfinding/movementavoidboxquery.h"
#include "bspathfinding/movementavoidboxresultsignal.h"
#include "bssystem/bstsmartpointer.h"
#ifdef BETAVERSION
class NiColorA;
#endif

class BSFixedString;
class BSPathingDoor;
class BSPathingLockData;
class BSPathingRequest;
class BSPathingSolution;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
class IMovementQueryPathFollowing;
struct MovementPathManagerUpdateData;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class MovementPathManagerAgentAvoidBox : public MovementPathManagerAgent
#ifdef BETAVERSION
    , public IMovementDebugRenderingInterface
#endif
{
public:
    enum STATE {
        IDLE,
        WAITING_FOR_RESULT,
        WAITING_FOR_DOOR,
    };
    MovementPathManagerAgentAvoidBox();
    virtual ~MovementPathManagerAgentAvoidBox();
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual void Activate();
    virtual void Deactivate();
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspSolution);
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData & arUpdateData, MovementPathManagerAgentReturnData & arReturnData);
    virtual void AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &);
    virtual void ClearPath();
    virtual void SaveGame(BSPathingStreamWrite & arStream) const;
    virtual void LoadGame(BSPathingStreamRead & arStream);
#ifdef BETAVERSION
    virtual IMovementDebugRenderingInterface *GetDebugRenderingInterface();
    virtual void EnableDebugRendering();
    virtual void DisableDebugRendering();
#endif
private:
    MovementPathManagerAgentReturnData::AGENT_RESULT Update(const MovementPathManagerUpdateData &);
    bool DoMinimalDoorUpdate();
    bool ProcessDoorOnPath(BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & aspDoor, const IMovementQueryPathFollowing * apPathFollowing);
    unsigned int MyID;  // 0x20
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x28
    MovementPathManagerAgentAvoidBox::STATE eState;  // 0x30
    float fNormalizedDeceleration;  // 0x34
    MovementAvoidBoxQuery AvoidBoxQuery;  // 0x38
    MovementAvoidBoxResultSignal AvoidBoxResult;  // 0x78
    BSReadWriteLock Lock;  // 0x90
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spLastDoor;  // 0x98
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData;  // 0xa0
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPathingSolution;  // 0xa8
    bool bCanOpenDoors;  // 0xb0
#ifdef BETAVERSION
    NiPointer<NiNode> spDebugGeometry;
#endif
#ifdef BETAVERSION
private:
    void ClearDebugGeometry();
    void CreateDebugGeometry(const NiColorA &arColor);
#endif
};
