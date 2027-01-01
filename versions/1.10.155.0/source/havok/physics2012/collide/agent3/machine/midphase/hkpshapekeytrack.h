#pragma once
#include "havok/common/base/container/blocklist/hkblocklist.h"

class hkpShapeKeyTrack : public hkBlockList<unsigned int, 512> {
public:
    hkpShapeKeyTrack();
};

class hkpShapeKeyTrackWriter : public hkBlockList<unsigned int, 512>::BatchWriter {
public:
    void writeBatch(const unsigned int *, int);
};

class hkpShapeKeyTrackConsumer : public hkBlockList<unsigned int, 512>::BatchConsumer {
public:
    unsigned int *getShapeKeysInBuffer(int);
    void freeShapeKeyBuffer(int, unsigned int *);
};
