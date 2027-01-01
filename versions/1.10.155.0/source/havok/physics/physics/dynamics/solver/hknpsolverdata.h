#pragma once
#include "havok/common/base/object/hkbaseobject.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpcollisionpair.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"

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
template <class T, int U, class V> struct hkHandle;
template <int T> struct hknpMxContactJacobianBase;

class hknpSolverData : public hkBaseObject {
public:
    struct ThreadData {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hknpCdPairStream m_activePairStream;  // 0x0
        hkBlockStream<unsigned char> m_jacMovingStream;  // 0x100
        hkBlockStream<unsigned char> m_jacFixedStream;  // 0x200
        hkBlockStream<unsigned char> m_jacConstraintsStream;  // 0x300
        hkBlockStream<unsigned char> m_solverTempsStream;  // 0x400
    };
    struct SimpleMaterial {
        SimpleMaterial();
        float m_friction;  // 0x0
        float m_maxImpulse;  // 0x4
        float m_fractionOfClippedImpulseToApply;  // 0x8
    };
    virtual void clear(hkThreadLocalBlockStreamAllocator *, hkThreadLocalBlockStreamAllocator *);
    virtual void addImmediateContactConstraint(hknpBodyId, hknpBodyId, const hknpManifold &, const hknpMaterial *, const hknpMaterial *, const hknpSolverData::SimpleMaterial &, hknpMxContactJacobianBase<1> **, int *);
    virtual void addImmediateContactConstraintUsingJacobian(const hknpContactJacobian *);
    virtual void addImmediateConstraint(hknpBodyId, hknpBodyId, hkpConstraintData *, hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant>, unsigned char);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpSolverData(const hknpSimulationThreadContext &, hkThreadLocalBlockStreamAllocator *, hkThreadLocalBlockStreamAllocator *, int, int, int);
    virtual ~hknpSolverData();
    void addImmediateConstraint(hknpBodyId, hknpBodyId, hkpConstraintData *);
    hknpCsContactJacGrid m_jacMovingGrid;  // 0x10
    hknpCsContactJacGrid m_jacFixedGrid;  // 0x20
    hknpCsAtomJacGrid m_jacConstraintsGrid;  // 0x30
    hkBlockStream<unsigned char> m_contactSolverTempsStream;  // 0x40
    hkArray<hknpSolverData::ThreadData, hkContainerHeapAllocator> m_threadData;  // 0x140
    hknpSimulationContext * m_simulationContext;  // 0x150
};

class hknpSingleThreadedSolverData : public hknpSolverData {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpSingleThreadedSolverData(const hknpSimulationThreadContext &, hkThreadLocalBlockStreamAllocator *, hkThreadLocalBlockStreamAllocator *);
};
