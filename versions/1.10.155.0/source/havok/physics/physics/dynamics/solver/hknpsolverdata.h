#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkbaseobject.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpcollisionpair.h"
#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.h"

class hkThreadLocalBlockStreamAllocator;
class hknpMaterial;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hkpConstraintData;
struct hkContainerHeapAllocator;
struct hknpBodyId;
struct hknpContactJacobian;
struct hknpImmediateConstraintIdDiscriminant;
struct hknpManifold;
template <class T, T U, class V> struct hkHandle;
template <int SIZE> struct hknpMxContactJacobianBase;

class hknpSolverData : public hkBaseObject {
public:
    struct ThreadData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ThreadData);
        hknpCdPairStream m_activePairStream;
        hkBlockStream<unsigned char> m_jacMovingStream;
        hkBlockStream<unsigned char> m_jacFixedStream;
        hkBlockStream<unsigned char> m_jacConstraintsStream;
        hkBlockStream<unsigned char> m_solverTempsStream;
    };
    struct SimpleMaterial {
        SimpleMaterial() : m_friction(1.0f), m_maxImpulse(3.40282e+38f), m_fractionOfClippedImpulseToApply(1.0f) {}
        float m_friction;
        float m_maxImpulse;
        float m_fractionOfClippedImpulseToApply;
    };
    virtual void clear(hkThreadLocalBlockStreamAllocator *, hkThreadLocalBlockStreamAllocator *);
    virtual void addImmediateContactConstraint(hknpBodyId, hknpBodyId, const hknpManifold &, const hknpMaterial *, const hknpMaterial *, const SimpleMaterial &, hknpMxContactJacobianBase<1> **, int *);
    virtual void addImmediateContactConstraintUsingJacobian(const hknpContactJacobian *);
    virtual void addImmediateConstraint(hknpBodyId, hknpBodyId, hkpConstraintData *, hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant>, unsigned char);
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSolverData);
    hknpSolverData(const hknpSimulationThreadContext &, hkThreadLocalBlockStreamAllocator *, hkThreadLocalBlockStreamAllocator *, int, int, int);
    virtual ~hknpSolverData() {}
    void addImmediateConstraint(hknpBodyId, hknpBodyId, hkpConstraintData *);
    hknpCsContactJacGrid m_jacMovingGrid;
    hknpCsContactJacGrid m_jacFixedGrid;
    hknpCsAtomJacGrid m_jacConstraintsGrid;
    hkBlockStream<unsigned char> m_contactSolverTempsStream;
    hkArray<ThreadData, hkContainerHeapAllocator> m_threadData;
    hknpSimulationContext *m_simulationContext;
};

class hknpSingleThreadedSolverData : public hknpSolverData {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSingleThreadedSolverData);
    hknpSingleThreadedSolverData(const hknpSimulationThreadContext &, hkThreadLocalBlockStreamAllocator *, hkThreadLocalBlockStreamAllocator *);
};
