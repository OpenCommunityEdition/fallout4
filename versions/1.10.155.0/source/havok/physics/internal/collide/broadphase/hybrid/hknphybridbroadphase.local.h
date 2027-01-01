#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridbroadphase.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"

class hknpBody;
struct hkContainerHeapAllocator;
struct hknpBodyId;

namespace `anonymous-namespace' {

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

template <int T>
class DirtyBodyDispatcher {
    // TODO DirtyBodyDispatcher: DEPENDENT DirtyBodyDispatcher(`anonymous-namespace'::hknpHybridBroadPhaseInternals *, hknpBody *)
    // TODO ~DirtyBodyDispatcher: DEPENDENT ~DirtyBodyDispatcher()
    // TODO onBitSet: DEPENDENT onBitSet(DEPENDENT)
    // TODO flush: DEPENDENT flush()
    // TODO m_layerIndices: its type differs between instantiations, such as ?
    `anonymous-namespace'::hknpHybridBroadPhaseInternals * m_bpi;
    hknpBody * m_bodies;
    hkInplaceArray<hknpBodyId, T, hkContainerHeapAllocator> m_bodyIds;
};

}  // namespace `anonymous-namespace'
