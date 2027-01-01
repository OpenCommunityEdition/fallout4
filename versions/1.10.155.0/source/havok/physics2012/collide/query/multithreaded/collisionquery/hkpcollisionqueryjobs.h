#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/physics2012/collide/query/castutil/hkplinearcastinput.h"
#include "havok/physics2012/internal/collide/mopp/code/hkpmoppcode.h"

class hkSemaphore;
class hkpBroadPhase;
class hkpCollidable;
class hkpShapeCollectionFilter;
struct hkpProcessCollisionInput;
struct hkpRootCdPoint;

struct __declspec(align(16)) hkpCollisionQueryJobHeader {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCollisionQueryJobHeader);
    int m_openJobs;
};

struct hkpCollisionQueryJob : public hkJob {
    enum JobSubType {
        COLLISION_QUERY_MOPP_AABB,
        COLLISION_QUERY_PAIR_GET_CLOSEST_POINTS,
        COLLISION_QUERY_WORLD_GET_CLOSEST_POINTS,
        COLLISION_QUERY_PAIR_LINEAR_CAST,
        COLLISION_QUERY_WORLD_LINEAR_CAST,
        COLLISION_QUERY_JOB_END,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCollisionQueryJob);
    void atomicIncrementAndReleaseSemaphore() const;
protected:
    hkpCollisionQueryJob(JobSubType, unsigned short);
public:
    __declspec(align(16)) hkSemaphore *m_semaphore;
    hkpCollisionQueryJobHeader *m_sharedJobHeaderOnPpu;
    const hkpProcessCollisionInput *m_collisionInput;
    unsigned int *m_jobDoneFlag;
};

struct hkpPairLinearCastCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpPairLinearCastCommand);
    hkVector4f m_from;
    hkVector4f m_to;
    const hkpCollidable *m_collidableA;
    const hkpCollidable *m_collidableB;
    hkpRootCdPoint *m_results;
    int m_resultsCapacity;
    int m_numResultsOut;
    hkpRootCdPoint *m_startPointResults;
    int m_startPointResultsCapacity;
    int m_startPointNumResultsOut;
};

struct hkpPairLinearCastJob : public hkpCollisionQueryJob {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpPairLinearCastJob);
    hkpPairLinearCastJob();
    hkpPairLinearCastJob(const hkpProcessCollisionInput *, hkpCollisionQueryJobHeader *, const hkpPairLinearCastCommand *, int, const hkpShapeCollectionFilter *, float, hkSemaphore *, int);
    void setRunsOnSpuOrPpu();
protected:
    hkJobQueue::JobPopFuncResult popJobTask(hkpPairLinearCastJob &);
public:
    float m_tolerance;
    float m_maxExtraPenetration;
    float m_iterativeLinearCastEarlyOutDistance;
    int m_iterativeLinearCastMaxIterations;
    int m_numCommandsPerTask;
    const hkpPairLinearCastCommand *m_commandArray;
    int m_numCommands;
};

struct hkpWorldLinearCastCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpWorldLinearCastCommand);
    hkpLinearCastInput m_input;
    const hkpCollidable *m_collidable;
    hkpRootCdPoint *m_results;
    int m_resultsCapacity;
    int m_numResultsOut;
};

struct hkpWorldLinearCastJob : public hkpCollisionQueryJob {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpWorldLinearCastJob);
    hkpWorldLinearCastJob(const hkpProcessCollisionInput *, hkpCollisionQueryJobHeader *, const hkpWorldLinearCastCommand *, int, const hkpBroadPhase *, hkSemaphore *, int);
    void setRunsOnSpuOrPpu();
protected:
    hkJobQueue::JobPopFuncResult popJobTask(hkpWorldLinearCastJob &);
public:
    int m_numCommandsPerTask;
    const hkpWorldLinearCastCommand *m_commandArray;
    int m_numCommands;
    const hkpBroadPhase *m_broadphase;
};

struct hkpMoppAabbCommand {
    typedef unsigned int QueryOutput[2048];
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppAabbCommand);
    hkAabb m_aabbInput;
    unsigned int (*m_results)[2048];
};

struct hkpMoppAabbJob : public hkpCollisionQueryJob {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppAabbJob);
    hkpMoppAabbJob(const hkpProcessCollisionInput *, hkpCollisionQueryJobHeader *, const hkpMoppAabbCommand *, int, const unsigned char *, const hkpMoppCode::CodeInfo &, hkSemaphore *, int);
protected:
    hkJobQueue::JobPopFuncResult popJobTask(hkpMoppAabbJob &);
public:
    hkpMoppCode::CodeInfo m_moppCodeInfo;
    const unsigned char *m_moppCodeData;
    int m_numCommandsPerTask;
    const hkpMoppAabbCommand *m_commandArray;
    int m_numCommands;
};

struct __declspec(align(16)) hkpPairGetClosestPointsCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpPairGetClosestPointsCommand);
    const hkpCollidable *m_collidableA;
    const hkpCollidable *m_collidableB;
    hkpRootCdPoint *m_results;
    int m_resultsCapacity;
    int m_numResultsOut;
    unsigned int *m_indexIntoSharedResults;
};

struct hkpPairGetClosestPointsJob : public hkpCollisionQueryJob {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpPairGetClosestPointsJob);
    hkpPairGetClosestPointsJob();
    hkpPairGetClosestPointsJob(const hkpProcessCollisionInput *, hkpCollisionQueryJobHeader *, const hkpPairGetClosestPointsCommand *, int, float, hkSemaphore *, int);
    void setRunsOnSpuOrPpu();
protected:
    hkJobQueue::JobPopFuncResult popJobTask(hkpPairGetClosestPointsJob &);
public:
    float m_tolerance;
    int m_numCommandsPerTask;
    const hkpPairGetClosestPointsCommand *m_commandArray;
    int m_numCommands;
};

struct hkpWorldGetClosestPointsCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpWorldGetClosestPointsCommand);
    const hkpCollidable *m_collidable;
    hkpRootCdPoint *m_results;
    int m_resultsCapacity;
    unsigned int m_numResultsOut;
};

struct hkpWorldGetClosestPointsJob : public hkpCollisionQueryJob {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpWorldGetClosestPointsJob);
    hkpWorldGetClosestPointsJob(const hkpProcessCollisionInput *, hkpCollisionQueryJobHeader *, const hkpWorldGetClosestPointsCommand *, int, const hkpBroadPhase *, float, hkSemaphore *, int);
    void setRunsOnSpuOrPpu();
protected:
    hkJobQueue::JobPopFuncResult popJobTask(hkpWorldGetClosestPointsJob &);
public:
    const hkpBroadPhase *m_broadphase;
    float m_tolerance;
    int m_numCommandsPerTask;
    const hkpWorldGetClosestPointsCommand *m_commandArray;
    int m_numCommands;
};
