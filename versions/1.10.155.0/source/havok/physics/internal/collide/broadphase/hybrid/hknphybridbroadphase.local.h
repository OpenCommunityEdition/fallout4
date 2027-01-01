#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridbroadphase.h"

class hknpBody;
struct hkContainerHeapAllocator;
struct hknpBodyId;

namespace {

class hkBitFieldEx : public hkBitField {
    hkBitFieldEx();
};

class hknpHybridBroadPhaseInternals : public hknpHybridBroadPhase {
public:
    void assignBodiesToTrees(hknpBodyId *, unsigned char *, int, hknpBody *);
    void fullRebuild(hknpBody *, unsigned char);
private:
    hknpHybridBroadPhaseInternals();
};

template <int N>
class DirtyBodyDispatcher {
public:
    DirtyBodyDispatcher(hknpHybridBroadPhaseInternals *, hknpBody *);
    ~DirtyBodyDispatcher();
    void onBitSet(int);
private:
    void flush();
    hknpHybridBroadPhaseInternals *m_bpi;
    hknpBody *m_bodies;
    hkInplaceArray<hknpBodyId, N, hkContainerHeapAllocator> m_bodyIds;
    unsigned char m_layerIndices[256];
};

}  // namespace
