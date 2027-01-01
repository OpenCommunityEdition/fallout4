#include "f4_common.h"
#include "BSFixedString.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <intrin.h>
#include "BSTArray.h"


// 1.10.163: 0x140dae240
namespace f4m_140dae240 {
// src: PC_PDB_2019 0x140dae240
// Sets the actor's pathfinding goal from a pathing location.

class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;

// The pathing cell of a location; the game's concrete cells extend it.
class PathingCell
{
public:
    TESWorldSpace* GetWorldSpace() const;
    TESObjectCELL* GetCell() const;
};

class BSPathingCell : public PathingCell
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class TRefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// A point together with the pathing cell it was resolved against.
class BSPathingLocation
{
public:
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;

    NiPoint3 Location; // 0x00
};

class ActorMover
{
public:
    bool SetGoal(const NiPoint3& aLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace,
        float afTargetRadius, BSPathingAvoidNodeArray* apAvoidNodes);
};

class Actor
{
public:
    ActorMover* GetCurrentActorMover() const;
    bool SetPathfindingGoal(BSPathingLocation& aGoalLocation, float afTargetRadius,
        BSPathingAvoidNodeArray* apAvoidNodes);
};

// Selects the thread's memory context for the duration of a scope and puts the
// previous one back when the scope ends.
struct ThreadMemoryContextScope
{
    explicit ThreadMemoryContextScope(uint32_t aContext) : m_savedContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = aContext;
    }
    ~ThreadMemoryContextScope() { DAT_146a8c9c0 = m_savedContext; }

    uint32_t m_savedContext;
};

bool Actor::SetPathfindingGoal(BSPathingLocation& aGoalLocation, float afTargetRadius,
    BSPathingAvoidNodeArray* apAvoidNodes)
{
    ThreadMemoryContextScope l_contextScope(0x4a);

    BSPathingCell* l_pCell = aGoalLocation.GetCell().pPtr;
    TESWorldSpace* l_pWorldSpace = l_pCell->GetWorldSpace();
    TESObjectCELL* l_pCellObj = l_pCell->GetCell();
    return GetCurrentActorMover()->SetGoal(aGoalLocation.Location, l_pCellObj, l_pWorldSpace,
        afTargetRadius, apAvoidNodes);
}
}   // namespace f4m_140dae240

// 1.10.163: 0x140dae740
namespace f4m_140dae740 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
public:
    void Deallocate(void* memory, bool aligned);

    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

enum MEM_CONTEXT { kPathingContext = 0x4a };

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    uint32_t previous;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* object) { object->IncRefCount(); }
    template <class T> static void Release(T* object) { object->DecRefCount(); }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    BSTSmartPointer(const BSTSmartPointer& other)
    {
        T* object = other.pointer;
        if (object)
            Policy::Acquire(object);
        pointer = object;
    }
    ~BSTSmartPointer()
    {
        if (pointer)
            Policy::Release(pointer);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pointer;
        if (previous != other.pointer) {
            if (other.pointer)
                Policy::Acquire(other.pointer);
            pointer = other.pointer;
            if (previous)
                Policy::Release(previous);
        }
        return *this;
    }
    operator bool() const { return pointer != nullptr; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <class T, class Allocator>
class BSTArrayRefCounted : public Allocator, public BSTArrayBase {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount();

private:
    uint32_t arrayPadding;
    long refCount;
};

class BSPathingAvoidNode;
class BSPathingRestrictions {
public:
    typedef BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator> AvoidNodes;
    BSTSmartPointer<AvoidNodes> GetAvoidNodes() const { return avoidNodes; }
    void SetAvoidNodes(const BSTSmartPointer<AvoidNodes>& nodes) { avoidNodes = nodes; }

private:
    BSTSmartPointer<AvoidNodes> avoidNodes;
};

class BSPathingRequest {
public:
    BSPathingRestrictions& GetRestrictions() { return restrictions; }

private:
    char beforeRestrictions[0x98];
    BSPathingRestrictions restrictions;
};

class BSPathingSolution {
public:
    ~BSPathingSolution();
    void SpliceStart(float progress, const BSTSmartPointer<BSPathingSolution>& oldSolution, bool keepStart);
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            this->~BSPathingSolution();
            MemoryManager::Instance().Deallocate(this, false);
        }
    }

private:
    long refCount;
};

class BSFixedString;
extern "C" const BSFixedString DAT_1465948e0;

class IMovementInterface {
public:
    virtual ~IMovementInterface();
};

class IMovementQueryPathFollowing : public IMovementInterface {
public:
    virtual bool IsFinished() const = 0;
    virtual void Slot02() const = 0;
    virtual float GetPathProgress() const = 0;
};

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface(const BSFixedString&, IMovementInterface*);
    virtual IMovementInterface* GetMutableInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
};

class ActorMover {
public:
    bool GetCurrentSolution(BSTSmartPointer<BSPathingSolution>& solution) const;
    bool SetRequestAndPath(const BSTSmartPointer<BSPathingRequest>& request,
                           const BSTSmartPointer<BSPathingSolution>& solution);
};

class AIProcess;
class Actor {
public:
    bool SetPathfindingRequestAndPath(const BSTSmartPointer<BSPathingRequest>& request,
                                      BSTSmartPointer<BSPathingSolution>& solution, bool spliceStart);
    ActorMover* GetCurrentActorMover() const;

private:
    char beforeProcess[0x300];
    AIProcess* currentProcess;
    char beforeMovementController[0x318 - 0x308];
    const IMovementControllerRegisterInterface* movementController;
};

// src: PC_PDB_2019 0x140dae740
bool Actor::SetPathfindingRequestAndPath(const BSTSmartPointer<BSPathingRequest>& request,
                                        BSTSmartPointer<BSPathingSolution>& solution, bool spliceStart)
{
    AutoMemContext context(kPathingContext);
    if (request && solution && currentProcess)
        request->GetRestrictions().SetAvoidNodes(request->GetRestrictions().GetAvoidNodes());

    if (spliceStart) {
        BSTSmartPointer<BSPathingSolution> oldSolution;
        if (GetCurrentActorMover()->GetCurrentSolution(oldSolution) && movementController) {
            const IMovementQueryPathFollowing* path =
                static_cast<const IMovementQueryPathFollowing*>(movementController->GetInterface(DAT_1465948e0));
            if (path)
                solution->SpliceStart(path->GetPathProgress(), oldSolution, false);
        }
    }
    return GetCurrentActorMover()->SetRequestAndPath(request, solution);
}
}   // namespace f4m_140dae740
