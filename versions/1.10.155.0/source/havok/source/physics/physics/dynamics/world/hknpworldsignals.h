#pragma once
#include "havok/source/common/base/types/hksignalslots.hxx"

class hkVector4f;
class hknpBodyManager;
class hknpConstraint;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpMotionManager;
class hknpShape;
class hknpSolverData;
class hknpWorld;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpConstraintIdDiscriminant;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpStepInput;
template <class T, int U, class V> struct hkHandle;
template <class T> class hkRefPtr;

struct hknpWorldSignals {
    struct WorldDestroyedSignal : public hkSignal1<hknpWorld *> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        WorldDestroyedSignal(const hknpWorldSignals::WorldDestroyedSignal &);
        WorldDestroyedSignal();
    };
    struct WorldShiftedSignal : public hkSignal2<hknpWorld *, const hkVector4f &> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        WorldShiftedSignal(const hknpWorldSignals::WorldShiftedSignal &);
        WorldShiftedSignal();
    };
    struct BodyBufferFullSignal : public hkSignal2<hknpWorld *, hknpBodyManager *> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        BodyBufferFullSignal(const hknpWorldSignals::BodyBufferFullSignal &);
        BodyBufferFullSignal();
    };
    struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *, hknpBodyManager *> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        BodyBufferChangedSignal(const hknpWorldSignals::BodyBufferChangedSignal &);
        BodyBufferChangedSignal();
    };
    struct BodyCreatedSignal : public hkSignal3<hknpWorld *, const hknpBodyCinfo *, hknpBodyId> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        BodyCreatedSignal(const hknpWorldSignals::BodyCreatedSignal &);
        BodyCreatedSignal();
    };
    struct BodyAddedSignal : public hkSignal2<hknpWorld *, hknpBodyId> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        BodyAddedSignal(const hknpWorldSignals::BodyAddedSignal &);
        BodyAddedSignal();
    };
    struct BodyRemovedSignal : public hkSignal2<hknpWorld *, hknpBodyId> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        BodyRemovedSignal(const hknpWorldSignals::BodyRemovedSignal &);
        BodyRemovedSignal();
    };
    struct BodyDestroyedSignal : public hkSignal2<hknpWorld *, hknpBodyId> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        BodyDestroyedSignal(const hknpWorldSignals::BodyDestroyedSignal &);
        BodyDestroyedSignal();
    };
    struct MotionBufferFullSignal : public hkSignal2<hknpWorld *, hknpMotionManager *> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        MotionBufferFullSignal(const hknpWorldSignals::MotionBufferFullSignal &);
        MotionBufferFullSignal();
    };
    struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *, hknpMotionManager *> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        MotionBufferChangedSignal(const hknpWorldSignals::MotionBufferChangedSignal &);
        MotionBufferChangedSignal();
    };
    struct MotionCreatedSignal : public hkSignal3<hknpWorld *, const hknpMotionCinfo *, hknpMotionId> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        MotionCreatedSignal(const hknpWorldSignals::MotionCreatedSignal &);
        MotionCreatedSignal();
    };
    struct MotionDestroyedSignal : public hkSignal2<hknpWorld *, hknpMotionId> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        MotionDestroyedSignal(const hknpWorldSignals::MotionDestroyedSignal &);
        MotionDestroyedSignal();
    };
    struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *, hknpBodyId> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        StaticBodyMovedSignal(const hknpWorldSignals::StaticBodyMovedSignal &);
        StaticBodyMovedSignal();
    };
    struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *, hknpBodyId, bool> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        BodySwitchStaticDynamicSignal(const hknpWorldSignals::BodySwitchStaticDynamicSignal &);
        BodySwitchStaticDynamicSignal();
    };
    struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *, hknpBodyId, hknpBodyId> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        BodyAttachToCompoundSignal(const hknpWorldSignals::BodyAttachToCompoundSignal &);
        BodyAttachToCompoundSignal();
    };
    struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *, hknpBodyId, hknpMotionId> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        BodyDetachToCompoundSignal(const hknpWorldSignals::BodyDetachToCompoundSignal &);
        BodyDetachToCompoundSignal();
    };
    struct BodyShapeSetSignal : public hkSignal3<hknpWorld *, hknpBodyId, hkRefPtr<const hknpShape> &> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        BodyShapeSetSignal(const hknpWorldSignals::BodyShapeSetSignal &);
        BodyShapeSetSignal();
    };
    struct BodyChangedSignal : public hkSignal2<hknpWorld *, hknpBodyId> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        BodyChangedSignal(const hknpWorldSignals::BodyChangedSignal &);
        BodyChangedSignal();
    };
    struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *, hknpConstraintManager *> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ConstraintBufferFullSignal(const hknpWorldSignals::ConstraintBufferFullSignal &);
        ConstraintBufferFullSignal();
    };
    struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *, hknpConstraintManager *> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ConstraintBufferChangedSignal(const hknpWorldSignals::ConstraintBufferChangedSignal &);
        ConstraintBufferChangedSignal();
    };
    struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *, const hknpConstraintCinfo *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> > {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ConstraintCreatedSignal(const hknpWorldSignals::ConstraintCreatedSignal &);
        ConstraintCreatedSignal();
    };
    struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> > {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ConstraintDestroyedSignal(const hknpWorldSignals::ConstraintDestroyedSignal &);
        ConstraintDestroyedSignal();
    };
    struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> > {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ConstraintEnabledSignal(const hknpWorldSignals::ConstraintEnabledSignal &);
        ConstraintEnabledSignal();
    };
    struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> > {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ConstraintDisabledSignal(const hknpWorldSignals::ConstraintDisabledSignal &);
        ConstraintDisabledSignal();
    };
    struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *, hknpConstraint *> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ImmediateConstraintAddedSignal(const hknpWorldSignals::ImmediateConstraintAddedSignal &);
        ImmediateConstraintAddedSignal();
    };
    struct PreCollideSignal : public hkSignal2<hknpWorld *, const hknpStepInput &> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        PreCollideSignal(const hknpWorldSignals::PreCollideSignal &);
        PreCollideSignal();
    };
    struct PostCollideSignal : public hkSignal2<hknpWorld *, hknpSolverData *> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        PostCollideSignal(const hknpWorldSignals::PostCollideSignal &);
        PostCollideSignal();
    };
    struct PreSolveSignal : public hkSignal2<hknpWorld *, hknpSolverData *> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        PreSolveSignal(const hknpWorldSignals::PreSolveSignal &);
        PreSolveSignal();
    };
    struct PostSolveSignal : public hkSignal1<hknpWorld *> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        PostSolveSignal(const hknpWorldSignals::PostSolveSignal &);
        PostSolveSignal();
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;  // 0x0
    hknpWorldSignals::WorldShiftedSignal m_worldShifted;  // 0x8
    hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;  // 0x10
    hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;  // 0x18
    hknpWorldSignals::BodyCreatedSignal m_bodyCreated;  // 0x20
    hknpWorldSignals::BodyAddedSignal m_bodyAdded;  // 0x28
    hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;  // 0x30
    hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;  // 0x38
    hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;  // 0x40
    hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;  // 0x48
    hknpWorldSignals::MotionCreatedSignal m_motionCreated;  // 0x50
    hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;  // 0x58
    hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;  // 0x60
    hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;  // 0x68
    hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;  // 0x70
    hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;  // 0x78
    hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;  // 0x80
    hknpWorldSignals::BodyChangedSignal m_bodyChanged;  // 0x88
    hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;  // 0x90
    hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;  // 0x98
    hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;  // 0xa0
    hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;  // 0xa8
    hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;  // 0xb0
    hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;  // 0xb8
    hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;  // 0xc0
    hknpWorldSignals::PreCollideSignal m_preCollide;  // 0xc8
    hknpWorldSignals::PostCollideSignal m_postCollide;  // 0xd0
    hknpWorldSignals::PreSolveSignal m_preSolve;  // 0xd8
    hknpWorldSignals::PostSolveSignal m_postSolve;  // 0xe0
};
