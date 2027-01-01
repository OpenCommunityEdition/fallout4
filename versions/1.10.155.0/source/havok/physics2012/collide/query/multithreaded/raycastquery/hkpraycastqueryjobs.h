#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/query/castutil/hkpworldraycastinput.h"
#include "havok/physics2012/collide/shape/query/hkpshaperaycastinput.h"

class hkSemaphore;
class hkpBroadPhase;
class hkpCollidable;
struct hkpCollisionQueryJobHeader;
struct hkpProcessCollisionInput;
struct hkpWorldRayCastOutput;

struct hkpRayCastQueryJob : public hkJob {
    enum JobSubType {
        RAYCAST_QUERY_SHAPE_RAYCAST,
        RAYCAST_QUERY_WORLD_RAYCAST,
        RAYCAST_QUERY_JOB_END,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpRayCastQueryJob);
    void atomicIncrementAndReleaseSemaphore() const;
protected:
    hkpRayCastQueryJob(JobSubType, unsigned short);
public:
    __declspec(align(16)) hkSemaphore *m_semaphore;
    hkpCollisionQueryJobHeader *m_sharedJobHeaderOnPpu;
    unsigned int *m_jobDoneFlag;
    const hkpProcessCollisionInput *m_collisionInput;
};

struct hkpShapeRayCastCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpShapeRayCastCommand);
    hkpShapeRayCastInput m_rayInput;
    unsigned int m_filterType;
    int m_filterSize;
    const hkpCollidable **m_collidables;
    int m_numCollidables;
    hkpWorldRayCastOutput *m_results;
    int m_resultsCapacity;
    int m_numResultsOut;
    hkBool m_useCollector;
};

struct hkpShapeRayCastJob : public hkpRayCastQueryJob {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpShapeRayCastJob);
    hkpShapeRayCastJob(const hkpProcessCollisionInput *, hkpCollisionQueryJobHeader *, const hkpShapeRayCastCommand *, int, hkSemaphore *, int);
    void setRunsOnSpuOrPpu();
    hkJobQueue::JobPopFuncResult popJobTask(hkpShapeRayCastJob &);
    int m_numCommandsPerTask;
    const hkpShapeRayCastCommand *m_commandArray;
    int m_numCommands;
};

struct hkpWorldRayCastCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpWorldRayCastCommand);
    hkpWorldRayCastCommand();
    hkpWorldRayCastInput m_rayInput;
    hkpWorldRayCastOutput *m_results;
    int m_resultsCapacity;
    int m_numResultsOut;
    hkBool m_useCollector;
    hkBool m_stopAfterFirstHit;
};

struct hkpWorldRayCastBundleCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpWorldRayCastBundleCommand);
    hkpWorldRayCastInput m_rayInput[4];
    int m_numActiveRays;
    hkBool m_stopAfterFirstHit;
    hkpWorldRayCastOutput *m_results[4];
    __declspec(align(16)) int m_numResultsOut[4];
    hkBool m_useCollector;
};

struct hkpWorldRayCastJob : public hkpRayCastQueryJob {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpWorldRayCastJob);
    hkpWorldRayCastJob(const hkpProcessCollisionInput *, hkpCollisionQueryJobHeader *, const hkpWorldRayCastCommand *, int, const hkpBroadPhase *, hkSemaphore *, int);
    void setRunsOnSpuOrPpu();
protected:
    hkJobQueue::JobPopFuncResult popJobTask(hkpWorldRayCastJob &);
public:
    int m_numCommandsPerTask;
    const hkpWorldRayCastCommand *m_commandArray;
    int m_numCommands;
    const hkpWorldRayCastBundleCommand *m_bundleCommandArray;
    int m_numBundleCommands;
    const hkpBroadPhase *m_broadphase;
};
