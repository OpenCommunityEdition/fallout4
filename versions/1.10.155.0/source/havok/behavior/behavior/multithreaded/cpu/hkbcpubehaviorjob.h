#pragma once
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"

class hkbGenerateNodesJob;
struct hkbGenerateNodesJobNodeSetup;
struct hkbNodePartitionInfoInternal;

class hkbCpuBehaviorJob {
public:
    static hkJobQueue::JobStatus processGenerateBehaviorGraphJob(hkJobQueue &, hkJobQueue::JobQueueEntry &);
    static hkJobQueue::JobStatus processGenerateNodesJob(hkJobQueue &, hkJobQueue::JobQueueEntry &);
    static hkJobQueue::JobStatus processUpdateCharacterJob(hkJobQueue &, hkJobQueue::JobQueueEntry &);
private:
    static void initNodeSetup(hkbGenerateNodesJobNodeSetup &, hkbGenerateNodesJob &, hkbBehaviorGraph::GenerateWorkingData &);
    static void initSpuJob(hkbBehaviorGraph::GenerateWorkingData &, hkbNodePartitionInfoInternal *, const int);
    static void addSpuJob(hkJobQueue &, hkbBehaviorGraph::GenerateWorkingData &);
    static void simulateCpuJob(hkbBehaviorGraph::GenerateWorkingData &);
    static void computeChildren(hkbGenerateNodesJob &, hkbBehaviorGraph::GenerateWorkingData &, hkbNodePartitionInfoInternal *, short *, const int, const int);
};
