#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkaSkeleton;
class hkbGenerator;
class hkbModifier;
struct hkContainerHeapAllocator;
struct hkbNodePartitionInfo;
struct hkbNodePartitionInfoInternal;
template <class T, class U> class hkArray;

struct hkbNodePartitionInfo {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    int m_cpuOutputIndex;  // 0x0
    int m_numNodesInPartition;  // 0x4
    int m_numGeneratorsInPartition;  // 0x8
    hkBool m_runOnSpu;  // 0xc
    hkBool m_requiresOwnOutput;  // 0xd
};

struct hkbNodePartitionInfoInternal {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    int m_partitionIndex;  // 0x0
    int m_nodeIndexInPartition;  // 0x4
    int m_spuOutputIndex;  // 0x8
    int m_numNodeSetups;  // 0xc
    hkEnum<hkbNodeType, int> m_generatorType;  // 0x10
    hkBool m_outputOnCpu;  // 0x14
};

class hkbCpuUtils {
public:
    static int computeSpuNodePartitionInfo(hkbBehaviorGraph &, hkbNodePartitionInfo *, hkbNodePartitionInfoInternal *, int, hkbBehaviorGraph::GenerateWorkingData &, short *);
    static bool canGenerateOnSpu(hkbGenerator *, hkbNodeType, hkbBehaviorGraph &);
    static bool canModifyOnSpu(hkbModifier *, hkbBehaviorGraph &);
    static int computeSpuBytes(hkbModifier *, hkbBehaviorGraph::GenerateWorkingData &);
    static int computeSpuBytes(hkbGenerator *, hkbNodeType, hkbBehaviorGraph::GenerateWorkingData &);
    static int computeSpuBytesForBehavior(const hkbBehaviorGraph &);
    static int computeSpuBytesForMirroredSkeleton(const hkaSkeleton &);
    static void flattenModifiers(hkbModifier *, hkbBehaviorGraph &, hkArray<hkbModifier *, hkContainerHeapAllocator> &);
};
