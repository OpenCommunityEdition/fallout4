#pragma once
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/types/hkhandle.h"

struct hknpCollisionPair;
struct hknpSolverIdDiscriminant;

struct hknpCollisionPair {
    hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> m_id[2];
    unsigned char m_cell[2];
};

class hknpCdPairWriter : public hkBlockStream<hknpCollisionPair>::Writer {
};

class hknpCdPairStream : public hkBlockStream<hknpCollisionPair> {
};
