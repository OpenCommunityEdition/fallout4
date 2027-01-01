#include "f4_common.h"
#include <cstdint>
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418f9600
// hknpSimulation::checkConsistencyOfCacheGrids   hknpsimulation.cpp:89
namespace f4m_1418f9610 {
class hknpWorld;
class hknpCollisionCache;
class hknpCollisionCacheStream;

// src: PC_PDB_2019 (hkBlockStream<T>)
template <class T>
class hkBlockStream {
public:
    uint8_t m_data[256];
};

// src: PC_PDB_2019 (hknpSimulation), 8 bytes
class hknpSimulation {
public:
    static void checkConsistencyOfCacheStream(hknpWorld* world, int checkFlags,
                                              hkBlockStream<hknpCollisionCache>& cacheStream,
                                              hknpCollisionCacheStream& childCacheStream,
                                              bool allowUnusedData);
};

// src: PC_PDB_2019 0x1418f9610
void hknpSimulation::checkConsistencyOfCacheStream(hknpWorld* world, int checkFlags,
                                                   hkBlockStream<hknpCollisionCache>& cacheStream,
                                                   hknpCollisionCacheStream& childCacheStream,
                                                   bool allowUnusedData)
{
}
}   // namespace f4m_1418f9610

// @f4 0x1418f9610
// hknpSimulation::checkConsistencyOfCacheStream   hknpsimulation.cpp:167
namespace f4m_1418f9620 {
void hknpSimulation_checkConsistencyOfCacheStream()
{
}
}   // namespace f4m_1418f9620
