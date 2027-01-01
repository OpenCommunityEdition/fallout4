#pragma once
#include "bshavok/bhkallocator.h"
#include "bscore/bscoremath.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstset.h"
#include "bscore/memorymanager.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/physics/physics/dynamics/world/commands/hknpcommands.h"

class BSCriticalSection;
class BSSemaphore;
class hkOstream;
class hkTask;
class hknpBSWorld;
class hknpScaledConvexShape;
class hknpWorld;
struct hkTaskGraph;
struct hknpBodyId;
struct hknpSetBodyMassCommand;
struct hknpSetBodyPositionCommand;
struct hknpSetBodyTransformCommand;
struct hknpSetBodyVelocityCommand;
template <class T> struct BSTScatterTableDefaultHashPolicy;
namespace DeferredPhysicsWorld { struct hknpBSScaleConvexShapeCommand; template <class T> struct Command; }

namespace {

class bhkTaskSchedule {
public:
    struct ChildLink {
        unsigned short Task;
        unsigned short Next;
    };
    struct TaskDesc {
        hkTask *pTask;
        BSTAtomicValue<volatile int> RemainingRuns;
        BSTAtomicValue<volatile unsigned int> RemainingParents;
        unsigned int TotalRuns;
        unsigned short ChildLink;
    };
private:
    void OnTaskFinish(const TaskDesc &);
public:
    bhkTaskSchedule(hkTaskGraph &);
    ~bhkTaskSchedule();
    void SetupThreads(unsigned int);
    void Process();
    unsigned int QTotalRuns() const;
private:
    static const unsigned int UnfilledC;
    static const unsigned short NullLinkC;
    static BSCriticalSection TaskArrayLock;
    static BSSemaphore TasksAvailSema;
    MemoryManager::AutoScrapBuffer MemoryRoot;
    TaskDesc *pTaskA;
    ChildLink *pLinksA;
    const unsigned int TotalTasks;
    BSTAtomicValue<volatile unsigned int> RemainingTasks;
    unsigned int TotalRuns;
    unsigned int ThreadCount;
    unsigned int InitialRunnable;
};

}  // namespace

namespace DeferredPhysicsWorld {

struct hknpBSScaleConvexShapeCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpBSScaleConvexShapeCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpBSScaleConvexShapeCommand(hknpBodyId id, hknpScaledConvexShape *apShape, const hkVector4f &scale, hknpShape::ScaleMode mode);
    hkVector4f m_scale;
    hkRefPtr<hknpScaledConvexShape> spScaledConvexShape;
    hknpShape::ScaleMode m_scaleMode;
};

template <class T>
struct Command {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    Command();
    Command(const T &arNPCommand, hknpBSWorld *apPhysicsWorld);
    T NPCommand;
    hknpBSWorld *pPhysicsWorld;
};

struct ThreadLocalCommands {
    BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator> SetBodyTransformCmdA;
    BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator> SetBodyVelocityCmdA;
    BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator> SetBodyMassCmdA;
    BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator> SetBodyPosCmdA;
    BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator> ScaleCvxShapeCmdA;
    BSTSet<hknpBSWorld *, BSTScatterTableDefaultHashPolicy> CommandPhysicsWorldSet;
};

}  // namespace DeferredPhysicsWorld
