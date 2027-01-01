#include "havok/source/behavior/behavior/generator/hkbgeneratorpartitioninfo.h"

namespace hkString { void memSet(void *, int, int); }
namespace hkString { void memCpy(void *, const void *, int); }

hkbGeneratorPartitionInfo::hkbGeneratorPartitionInfo() : m_numBones(0), m_numMaxPartitions(0) {
    hkString::memSet(m_partitionMask, 0, 4);
    hkString::memSet(this, 0, 32);
}

hkbGeneratorPartitionInfo::hkbGeneratorPartitionInfo(const hkbGeneratorPartitionInfo &arHkbGeneratorPartitionInfo) :
                                                     m_numBones(arHkbGeneratorPartitionInfo.m_numBones),
                                                     m_numMaxPartitions(arHkbGeneratorPartitionInfo.m_numMaxPartitions) {
    hkString::memCpy(m_partitionMask, arHkbGeneratorPartitionInfo.m_partitionMask, 4);
    hkString::memCpy(this, &arHkbGeneratorPartitionInfo, 32);
}
