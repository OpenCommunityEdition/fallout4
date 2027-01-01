#pragma once
#include "bscore/bscoremath.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstset.h"
#include "bscore/memorymanager.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/physics/dynamics/world/commands/hknpcommands.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"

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

namespace `anonymous-namespace' {

class bhkTaskSchedule {
public:
    struct ChildLink {
        unsigned short Task;  // 0x0
        unsigned short Next;  // 0x2
    };
    struct TaskDesc {
        hkTask * pTask;  // 0x0
        BSTAtomicValue<volatile int> RemainingRuns;  // 0x8
        BSTAtomicValue<volatile unsigned int> RemainingParents;  // 0xc
        unsigned int TotalRuns;  // 0x10
        unsigned short ChildLink;  // 0x14
    };
private:
    void OnTaskFinish(const `anonymous-namespace'::bhkTaskSchedule::TaskDesc &);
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
    MemoryManager::AutoScrapBuffer MemoryRoot;  // 0x0
    `anonymous-namespace'::bhkTaskSchedule::TaskDesc * pTaskA;  // 0x8
    `anonymous-namespace'::bhkTaskSchedule::ChildLink * pLinksA;  // 0x10
    const unsigned int TotalTasks;  // 0x18
    BSTAtomicValue<volatile unsigned int> RemainingTasks;  // 0x1c
    unsigned int TotalRuns;  // 0x20
    unsigned int ThreadCount;  // 0x24
    unsigned int InitialRunnable;  // 0x28
};

}  // namespace `anonymous-namespace'

namespace DeferredPhysicsWorld {

struct hknpBSScaleConvexShapeCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpBSScaleConvexShapeCommand(hknpBodyId id, hknpScaledConvexShape * apShape, const hkVector4f & scale, hknpShape::ScaleMode mode);
    hkVector4f m_scale;  // 0x10
    hkRefPtr<hknpScaledConvexShape> spScaledConvexShape;  // 0x20
    hknpShape::ScaleMode m_scaleMode;  // 0x28
};

template <class T>
struct Command {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 apPtr);
    static void operator delete(void *, void *);
    static void operator delete(void * ptr);
    // TODO Command: its parameters differ between instantiations
    // TODO Command: its parameters differ between instantiations
    T NPCommand;
    hknpBSWorld * pPhysicsWorld;
};

struct ThreadLocalCommands {
    BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator> SetBodyTransformCmdA;  // 0x0
    BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator> SetBodyVelocityCmdA;  // 0x18
    BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator> SetBodyMassCmdA;  // 0x30
    BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator> SetBodyPosCmdA;  // 0x48
    BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator> ScaleCvxShapeCmdA;  // 0x60
    BSTSet<hknpBSWorld *, BSTScatterTableDefaultHashPolicy> CommandPhysicsWorldSet;  // 0x78
};

}  // namespace DeferredPhysicsWorld
