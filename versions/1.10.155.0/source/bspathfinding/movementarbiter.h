#pragma once
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
class IMovementDebugRenderingInterface;
class MovementAgent;
class MovementArbiter;
struct IMovementState;
struct MovementUpdateDataLargeDelta;
struct MovementUpdateDataSmallDelta;
template <class T, class U, int V> class BSTCreateFactoryManager;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class MovementArbiter : public BSIntrusiveRefCounted {
public:
    enum ArbiterType {
        ARBITER_MOVEMENT_HANDLER,
        ARBITER_MOVEMENT_PATH_MANAGER,
        ARBITER_MOVEMENT_PLANNER,
        ARBITER_MOVEMENT_POST_UPDATE,
        ARBITER_MOVEMENT_TWEENER,
        ARBITER_MOVEMENT_TWEENER_PASSTHROUGH,
        BASE_ARBITER_COUNT,
        ARBITER_GAME_TYPE_START = 128,
    };
    virtual ~MovementArbiter();
    virtual const BSFixedString & GetPipelineStage() const = 0;
    virtual const BSFixedString & GetArbiterType() const = 0;
    virtual unsigned char GetArbiterSaveType() const = 0;
    virtual void RegisterWithController(IMovementControllerRegisterInterface &);
    virtual IMovementDebugRenderingInterface * GetDebugRenderingInterface();
    virtual void Activate();
    virtual void Init(BSPathingStreamRead &);
    virtual void UpdateSmallDelta(MovementUpdateDataSmallDelta &) = 0;
    virtual void UpdateLargeDelta(MovementUpdateDataLargeDelta &) = 0;
    virtual void Kill();
    virtual void Deactivate();
    virtual void UnregisterWithController();
    virtual void SaveGame(BSPathingStreamWrite &) const;
    virtual void LoadGame(BSPathingStreamRead &);
    virtual bool AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> &);
    virtual bool RemoveAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> &);
    virtual void RemoveAllAgents();
private:
    MovementArbiter(const MovementArbiter &);
public:
    MovementArbiter();
    void SetMovementState(const IMovementState & arState) { pMovementState = &arState; }
    const IMovementState & QMovementState() const { return *pMovementState; }
    static void RegisterSaveType(unsigned char aucSaveType, const BSFixedString & asArbiterType);
    static bool GetTypeFromSaveType(unsigned char aucSaveType, BSFixedString & arsArbiterType);
private:
    const MovementArbiter & operator=(const MovementArbiter &);
    const IMovementState * pMovementState;  // 0x10
};

template <class T>
struct AutoRegisterMovementArbiterCreator : public AutoRegisterCreator<T, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32> > {
    AutoRegisterMovementArbiterCreator(const BSFixedString & arIdentifier, unsigned char aucSaveType);
};
