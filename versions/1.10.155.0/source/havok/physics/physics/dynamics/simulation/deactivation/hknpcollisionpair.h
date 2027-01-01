#pragma once
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/types/hkhandle.h"

struct hknpCollisionPair;
struct hknpSolverIdDiscriminant;

struct hknpCollisionPair {
    hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> m_id[2];  // 0x0
    unsigned char m_cell[2];  // 0x8
};

class hknpCdPairWriter : public hkBlockStream<hknpCollisionPair>::Writer {
};

class hknpCdPairStream : public hkBlockStream<hknpCollisionPair> {
};
